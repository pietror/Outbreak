# Outbreak | Architecture and timing archaeology

Reconstructed from Pietro Mokrosh's surviving DOS sources and data, December 2026.

**The central design decision was to make the world a Turbo Vision window and deliver the passage of a display frame as an event.** That connects the editor, player controls, animation, timing and video hardware. The best starting point for reading the engine is [EVENT.CPP](SRC/DIALOG/EVENT.CPP), followed by the two handlers in [WORLDMAP.CPP](SRC/WORLD/WORLDMAP.CPP#L751) and [WINDOW.CPP](SRC/DIALOG/WINDOW.CPP#L287).

Pietro confirmed that Borland's Turbo Vision was the starting template. The assembler identifies its timing routine as the long-period Zen Timer. Interpretations of design intent below are inferences unless attributed to Pietro or to a source comment.

## What survives

The [README](README.TXT) combines a release note dated 12 August 1995 with later recollections. It describes a disk crash, a last backup, and a Watcom C++ 9.5 and Turbo Assembler build. The [makefile](SRC/MAKEFILE) selects DOS/4G, the 386 register calling convention, a 16 KiB stack and speed optimizations. The [startup directory](SRC/STARTUP) preserves both register and stack variants. Pietro recalls that suppressing the startup banner motivated the original changes, followed by calling convention experiments.

The archive spans several development stages. The root PRF is dated May 1995, the EXE July, the map August, and OBJECT.CPP and MAIN.RSF December. File dates alone cannot establish build provenance. More decisively, [MAIN.RSF](RES/MAIN.RSF) declares a different resource sequence from the directory in the root OUTBREAK.PRF. Rebuilding the script cannot be assumed to reproduce the shipped handles.

This analysis used static source inspection and direct decoding of WORK.MAP and the root OUTBREAK.PRF. The executable was neither rebuilt nor run. The reported 70 FPS on a 486/50 comes from the README. No new hardware benchmark was performed.

## 1. Following one frame

[main()](SRC/STARTUP/MAIN.CPP) prepares memory, creates the profiler, resource manager and world, installs the keyboard handler, selects VESA mode 100h, initializes the palette and mouse, and calls `World->execute()`. The map starts empty. Ctrl+L loads WORK.MAP and creates the player separately.

```text
WorldMap::execute()
  Window::getEvent()
    pending event first, otherwise rotate through VSync, mouse, keyboard
  WorldMap::handleEvent()
    on evVsync with a player
      sample held keys and send cmNpcCtrl if needed
      deliver evVsync to the player
    Window::handleEvent()
      on evVsync
        PageFlip()           expose the page already drawn
        RedrawAll()          draw the next image on the hidden page
        update status line
    process remaining editor commands
```

The order matters. A player update changes the image about to be drawn. The flip immediately following that update exposes the previously prepared image. The new pose becomes visible on a subsequent flip.

The [window framework](SRC/DIALOG/WINDOW.CPP) supplies child ownership, focus, exclusive routing, mouse hit testing, modal execution and redraw propagation. The world inherits those facilities. F5 runs two nested window loops to select a shape and a frame. Ctrl+O and Ctrl+M run the offset editor and dump MAN.OFS. This explains how the game doubled as its own asset and map editor.

There are two input paths. The keyboard interrupt queue supplies discrete key-down and key-up events. On a frame event, [GetPlayerCtrlEvent()](SRC/DIALOG/EVENT.CPP) samples the held-key map and combines actions into a bit mask. That lets continuous controls operate independently of keyboard repeat.

## 2. How the clock was assembled

### One hardware timer, several software stopwatches

The clock called the RTC in our discussion uses PIT channel 0 and the BIOS time-of-day tick count. The timing path contains no CMOS RTC reads.

| Hardware | Role |
|---|---|
| PIT control port 43h | Select mode 2 and latch channel 0 |
| PIT data port 40h | Load and read the 16-bit countdown |
| BIOS data at linear address 046Ch | Count complete timer intervals |
| VGA port 03DAh, bit 3 | Observe vertical retrace during calibration |

In [_TIMER.ASM](SRC/SYSTEM/_TIMER.ASM#L56), `_TimerOn` programs mode 2, loads zero for a full 65,536-count interval, saves the BIOS tick count, then reloads the PIT to begin measurement. `_TimerOff` latches the counter, records the BIOS count and negates the remaining 16-bit count to get elapsed ticks. Despite its name, this routine takes a snapshot. The next `_TimerOn` restarts the interval.

[_TimerCount](SRC/SYSTEM/_TIMER.ASM#L210) combines the coarse and fine components with integer arithmetic.

```text
elapsed_us = BIOS_tick_delta * 54925
           + floor(elapsed_PIT_ticks * 8381 / 10000)
```

The nominal PIT tick is about 0.8381 microseconds. The routine also handles a midnight rollover and signals excessively long intervals with all bits set. The assembler comments describe a long-period stopwatch. The C++ layer repurposes it as a frequently sampled clock.

[TimerDriver::get()](SRC/SYSTEM/TIMER.CPP#L35) performs a read, adds the interval to a global offset, restarts the PIT and returns the offset. Individual `Timer` instances store timestamps and subtract them. This is how `VsyncClock`, `TotalTime` and the [profiler](SRC/DEBUG/PROFILER.CPP) can share one physical timer. The profiler stops its own stopwatch around logging to exclude its reporting overhead.

There are three consequences worth keeping in mind when reading measurements.

- Reading time changes the hardware. Frequent restarts can postpone BIOS ticks and cause DOS timekeeping to fall behind. The assembler explicitly warns of lost time. The alternative `_TimerLap` declaration is commented out and marked `bug!`.
- Time between latching and restarting is omitted from the accumulated clock. Even the [status line](SRC/DIALOG/STATLINE.CPP) calls `TotalTime.Get()` four times while formatting one timestamp. Resolution and achieved accuracy are different quantities here.
- A 32-bit microsecond offset wraps after about 71.6 minutes. The test for an unsigned 32-bit result greater than 0xffffffff cannot detect that wrap. High-word fields exist but the public clock returns only the low word. Short unsigned differences can still work across a wrap.

### Turning retrace into an event

[InitVsyncClock()](SRC/DIALOG/EVENT.CPP#L42) calls two [VGA polling macros](SRC/H/XMAC.INC#L166). The first waits for retrace to end. The second waits for the next retrace to begin.

```text
             retrace                         retrace
             +-----+                         +-----+
-------------+     +-------------------------+     +-------
                   ^                         ^
              start timer                read timer
                   |<---- VsyncPeriod ------>|
```

The measured interval excludes the retrace pulse. It is slightly shorter than a full refresh cycle. The code samples it once and computes `VsyncPeriodZone = P - (P / 100) * 5` using integer division. At a nominal 70 Hz, a complete cycle lasts about 14.29 ms. Five percent of that is roughly 0.71 ms. These are illustrative values.

During ordinary operation, [GetVsyncEvent()](SRC/DIALOG/EVENT.CPP#L70) checks elapsed software time since the last flip. It does not poll the VGA port again. The event is synthesized on demand, with no queue of retraces. The likely purpose of the early threshold was to leave time for event dispatch, player processing and the display-start call.

| Elapsed time t, threshold Z, measured period P | Result |
|---|---|
| t < Z | No event |
| Z < t < P | evVsync with skipped = 0 |
| t = Z or t >= P | evVsync with skipped = floor(t / P) + 1 |

The equality case follows from the strict comparisons. Each flip restarts the clock, so the software prediction can drift relative to the monitor unless the display driver itself synchronizes the call.

### What the two FPS readings measure

[PageFlip()](SRC/DIALOG/EVENT.CPP#L22) toggles `VideoPage` between zero and all bits set using bitwise complement. The ternary expressions then choose opposite pages for drawing and display.

```text
Previous PageFlip ends and VsyncClock starts
  draw hidden page, process events, sample controls, update player
  read elapsed time A                    fps  = 1000000 / (A + 1)
  setActivePage()                        change drawing destination
  setVisualPage()                        ask VESA to change display start
  read elapsed time B                    rfps = 1000000 / (B + 1)
Restart VsyncClock
```

[computePageInfo()](SRC/SVGA/SVGA.C#L138) rounds each page up to a 64 KiB boundary. With a 640-byte scanline and 400 lines, 256,000 visible bytes occupy a 262,144-byte page. Two pages then fit in 512 KiB. The actual pitch comes from the video mode.

- [setActivePage()](SRC/SVGA/_SVGA.ASM#L331) multiplies the page index by the aligned page size and splits the address into a bank and an offset for drawing.
- [setVisualPage()](SRC/SVGA/_SVGA.ASM#L355) divides the byte address by the scanline pitch to obtain display coordinates and invokes INT 10h with AX=4F07h and BX=0. Changing the display origin avoids copying the framebuffer.

For example, A = 13,600 us and B = 14,280 us would display **73/70 fps**. The two samples span approximately 680 us of page selection, VESA work and measurement overhead. Both rates include time spent processing or waiting for events. Neither isolates rendering cost. The displayed integers also discard fractional precision.

The source calls the second value physical FPS. More precisely, it measures through return from the VESA call. The flip path contains no explicit retrace wait and requests no explicit wait flag. The timing of actual presentation on Pietro's card and UniVBE setup remains an open hardware question.

## 3. World geometry and drawing order

[WORLDMAP.H](SRC/H/WORLDMAP.H) defines the common drawing primitive. A `MapNode` holds two links, a three-dimensional point, a shape handle, a frame index and a node type. Static scenery uses the node directly. An `Object` embeds a node and adds high-precision position, direction and animation state. Both participate in the same draw list. This corrects the README's recollection of a pointer to a separate node.

```text
screen_x = (world_x - world_y) / 4
screen_y = (world_x + world_y) / 8 - world_z / 4
```

Projection uses integer division. The camera origin is subtracted afterward. The inverse computes a ground-plane location. The editor snaps X and Y to multiples of 128 and supplies elevation separately. A 128-unit square projects to a 64 by 32 diamond. The surviving floor pieces span 256 units per side, twice that grid spacing. Bitmap offsets register differently cropped poses to a common world anchor.

The compiled TypeFlags entries give physical extents independently of bitmap dimensions. The box extends from the anchor toward decreasing X and Y and increasing Z.

| Resource | X size | Y size | Z size |
|---|---:|---:|---:|
| DCK_FLOOR1 | 256 | 256 | 0 |
| DCKLWALL2 | 256 | 1 | 256 |
| DCKDOOR1 | 256 | 32 | 256 |
| MAN_A | 100 | 100 | 180 |

[InsertNode()](SRC/WORLD/WORLDMAP.CPP#L146) initially orders nodes by Y, then X, then Z. [show()](SRC/WORLD/WORLDMAP.CPP#L493) scans later nodes for possible occlusion, swaps a conflicting pair in the list and rechecks before drawing. The corrected order persists across frames. This saves repeating some swaps, though even an already ordered list still receives a quadratic number of pair comparisons.

Two signs of work in progress survive. The Y-row index is maintained, yet insertion ignores the supplied starting node and scans from the head. Also, the manual [SortMap()](SRC/WORLD/WORLDMAP.CPP#L315) and live drawing path compare different X edges for walls. Alt+S and ordinary drawing can therefore disagree.

### Why three dirty-rectangle stacks exist

When page A becomes the drawing target again, it contains the scene from two presentations ago. Changes from the intervening frame still matter. [Object::Redraw()](SRC/WORLD/OBJECT.CPP#L253) records bitmap bounds before and after a visual change. [BoundStack::Join()](SRC/WORLD/BOUNDSTK.CPP) combines current and previous changes into a working stack. The renderer clips each node against that stack, rotates the two history stacks and clears the new current one.

Join interleaves rectangles without merging overlaps. The renderer still traverses the list. The optimization reduces pixel work while retaining traversal and clipping costs. In this snapshot `ClearScreen` starts true, so a full-screen region is added every frame. F12 switches modes.

### Optimizing the innermost loop

[PUTSHP.ASM](SRC/SVGA/PUTSHP.ASM) handles clipping and splitting runs across video banks. [MOVELINE.MAC](SRC/SVGA/MOVELINE.MAC) assumes a bank-safe run, reads four pixels at once and chooses writes according to which bytes are transparent. Four zeroes skip the write, four opaque pixels take a single 32-bit store, and mixed groups use narrower stores as needed.

Selected original timings from [MOV.TXT](SRC/SVGA/MOV.TXT) show why this mattered. The file gives benchmark durations, with no basis for treating each duration as a game frame.

| Masked write method | 386/20 Paradise | 486/50 Cirrus VLB |
|---|---:|---:|
| 8-bit | 315 ms | 36 ms |
| R32bit/W8bitOLD | 228 ms | 27 ms |
| R32W8skip32 | 172 ms | 19 ms |
| R32Wpolynom | 136 ms | 16 ms |

## 4. Assets and the surviving room

The README describes rendering 3D Studio models, using MKIMG to assemble images for a common indexed palette, then splitting them again. The resource compiler packed named shapes containing anonymous frames. The in-game offset editor closed the loop by exporting registration adjustments for the build script.

[Resource](SRC/RESOURCE/RESOURCE.CPP) reads a final 32-bit directory count and an array of 22-byte entries immediately before it. Each holds a position, size, type and 13-byte name field. A handle indexes that directory. The [cache lookup](SRC/H/RESOURCE.H) loads a missing shape on demand. Slot zero contains the frame count. Subsequent offsets are converted in place into pointers relative to the loaded block. The cache retains loaded shapes. Locking and access metadata suggest plans for eviction.

[WRLDFILE.CPP](SRC/WORLD/WRLDFILE.CPP) serializes only static tiles. WORK.MAP contains 840 bytes, exactly 84 little-endian records of three signed 16-bit coordinates followed by an unsigned 16-bit handle and frame. Every referenced handle and frame fits the root PRF. The file carries no resource names, so directory order is part of the map format.

| Decoded contents | Count |
|---|---:|
| DCK_FLOOR1 in a 7 by 5 grid | 35 |
| Walls, windows, posts and frames | 48 |
| DCKDOOR1 at (1792, 256, 0) | 1 |

The Z distribution is 55 nodes at 0, nine at 124, two at 248 and eighteen at 496. The player starts separately at (560, 712, 1). The PRF contains twelve MAN shapes and six MANDRAW shapes with sixteen directional frames each, giving **288 player bitmaps**.

## 5. Where animation development stopped

The older movement code survives in comments in [OBJECT.CPP](SRC/WORLD/OBJECT.CPP#L201). It removes the node, adds or subtracts direction vectors from coordinates scaled by 4096, updates the walking phase and reinserts the node. Direction has 64 logical values. Turning selects a directional bitmap within a shape. Animation advances between shapes, so facing and pose occupy different axes of the asset layout.

The newer [player tables](SRC/WORLD/PLAYER.CPP) describe a state machine interpreted by [SwitchAnim()](SRC/WORLD/OBJECT.CPP#L78). The weapon sequence reuses the same resources in reverse for holstering.

```text
StandStill --W--> Draw --> StandDraw --W--> UnDraw --> StandStill
StandStill --Forward--> SRStep --> RSStep --> StandStill
```

The second line represents intended transitions. Several independent details explain why the surviving code may behave differently.

1. **Walking is unreachable through the standing table.** Entry zero declares one transition. Forward occupies entry two, which the interpreter never visits. The old movement bodies are also commented out. Fixing the table count alone would not translate the player.
2. **Animation consumes a discontinuous time value.** The player adds or subtracts `vsync.skipped` directly. An event at 0.97 periods contributes zero, one at 1.01 periods contributes two, and one at 2.10 contributes three. A succession of on-time events can leave the pose frozen.
3. **Command consumption crosses state boundaries.** After selecting a transition, SwitchAnim changes the active table and then checks the same event index in the destination table to decide whether to clear the pending command. That can leave a command pending unexpectedly.

These are source-level findings. Their exact appearance in the archived executable remains unverified. Pietro's README independently identifies SwitchAnim as the last unfinished work.

## Architectural reading

The strongest pattern is the reuse of small mechanisms across very different jobs. A stopwatch becomes a shared clock. A predicted display deadline becomes a window event. A player embeds the same primitive as a floor tile. The editor uses the engine's own rendering, input and resources. The cost of this integration is visible at the boundaries, especially where presentation timing drives animation and where one linked list serves both spatial lookup and painter ordering.

The most useful remaining historical questions are which resource script built the surviving PRF, whether the original VESA driver waited during display-start changes, and which animation revision reached the July executable. Those questions require evidence beyond the current source text.
