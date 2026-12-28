
	IDEAL

	INCLUDE "prologue.inc"

; The long-period Zen timer. (LZTIMER.ASM)
; Uses the 8253 timer and the BIOS time-of-day count to time the
; performance of code that takes less than an hour to execute.
; Because interrupts are left on (in order to allow the timer
; interrupt to be recognized), this is less accurate than the
; precision Zen timer, so it is best used only to time code that takes
; more than about 54 milliseconds to execute (code that the precision
; Zen timer reports overflow on). Resolution is limited by the
; occurrence of timer interrupts.
;

CODESEG

PUBLIC	_TimerOn, _TimerOff, _TimerCount

;
; Set to 0 to assemble for use on a fully 8253-compatible
; system.  Set to 1 to assemble for use on non-8253-compatible
; systems, including PS/2 computers. In general, leave this
; set to 0 on non-PS/2 computers unless you get inconsistent
; or inaccurate readings.
;
BASE_8253	=	40h		;Base address of the 8253 timer chip.
TIMER_0_8253	=	BASE_8253 + 0	;The address of the timer 0 count registers in the 8253.
MODE_8253	=	BASE_8253 + 3	; The address of the mode register in the 8253.

TIMER_COUNT	equ	46ch	;The address of the BIOS timer count variable in the BIOS


; Macro to delay briefly to ensure that enough time has elapsed
; between successive I/O accesses so that the device being accessed
; can respond to both accesses even on a very fast PC.
;
MACRO	DELAY
	LOCAL	l1, l2, l3
	jmp	l1
l1:	jmp	l2
l2:	jmp	l3
l3:

ENDM


DATASEG

StartBIOSCount	dd	?	;BIOS count at the start of the timing period
EndBIOSCount		dd	?	;BIOS count at the end of the timing period
EndTimedCount		dw	?	;timer 0 count at the end of the timing period

;
CPROC	_TimerOn
	pushf
	cli
;
; Set timer 0 of the 8253 to mode 2 (divide-by-N), to cause
; linear counting rather than count-by-two counting. Also stops
; timer 0 until the timer count is loaded, except on PS/2
; computers.
;
	mov	al,00110100b	;mode 2
	out	MODE_8253,al
;
; Set the timer count to 0, so we know we won't get another
; timer interrupt right away.
; Note: this introduces an inaccuracy of up to 54 ms in the system
; clock count each time it is executed.
;
	DELAY
	xor	ax,ax
	out	TIMER_0_8253,al		;lsb
	DELAY
	out	TIMER_0_8253,al		;msb

; Store the timing start BIOS count.
; (Since the timer count was just set to 0, the BIOS count will
; stay the same for the next 54 ms, so we don't need to disable
; interrupts in order to avoid getting a half-changed count.)
;
	mov	eax,[TIMER_COUNT]
	mov	[StartBIOSCount],eax
;
; Set the timer count to 0 again to start the timing interval.
;
	mov	al,00110100b		;set up to load initial
	out	MODE_8253,al		;timer count
	DELAY
	sub	al,al
	out	TIMER_0_8253,al		;load count lsb
	DELAY
	out	TIMER_0_8253,al		;load count msb

	popf
	ret
ENDP

;
CPROC	_TimerOff
USES	ecx

	pushf
	cli

; In case interrupts are disabled, enable interrupts briefly to allow
; any pending timer interrupt to be handled. Interrupts must be
; enabled for at least 210 ns to allow time for that interrupt to
; occur. Here, 10 jumps are used for the delay to ensure that the
; delay time will be more than long enough even on a very fast PC.
;
; Latch the timer count.
;

	mov	al,00000000b
	out	MODE_8253,al		;latch timer 0 count
;
; This is where a one-instruction-long window exists on the PS/2.
; The timer count and the BIOS count can lose synchronization;
; since the timer keeps counting after it's latched, it can turn
; over right after it's latched and cause the BIOS count to turn
; over before interrupts are disabled, leaving us with the timer
; count from before the timer turned over coupled with the BIOS
; count from after the timer turned over. The result is a count
; that's 54 ms too long.


; Read the BIOS count. (Since interrupts are disabled, the BIOS
; count won't change.)
;
	mov	eax,[TIMER_COUNT]
	mov	[EndBIOSCount],eax

; Read the timer count and save it.

	in	al,TIMER_0_8253		;lsb
	DELAY
	mov	ah,al
	in	al,TIMER_0_8253		;msb
	xchg	ah,al
	neg	ax			;convert from countdown
					; remaining to elapsed
					; count
	mov	[EndTimedCount],ax
	popf

	ret
ENDP


;
CPROC	_TimerLap

	push	ebx

	mov	al,00000000b
	out	MODE_8253,al		;latch timer 0 count
	cli

	mov	eax,[TIMER_COUNT]
	mov	[EndBiosCount],eax

	in	al,TIMER_0_8253		;lsb
	DELAY

	mov    ah,al
	in	al,TIMER_0_8253		;msb
	xchg	ah,al
	neg	ax			;convert from countdown
					; remaining to elapsed
					; count
	mov	[EndTimedCount],ax
              sti

              mov    eax,[EndBiosCount]
              cmp    eax,[StartBiosCount]
              jae    short $$same
              add    [EndBiosCount],001800b0H
$$same:       mov    ax,[WORD EndBiosCount]
              sub    ax,[WORD StartBiosCount]
              mov    dx,0d68dH
              mul    dx
              mov    bx,ax
              mov    cx,dx

	xor	eax,eax
	push   esi
              mov    ax,[WORD EndTimedCount]
              mov    si,20bdH
              mul    si
              mov    si,2710H
              div    si
              pop    esi

	add    ax,bx
              adc    cx,0000H
              mov    edx,ecx
              shl    edx,10H
              or     eax,edx
              pop    ebx

	ret
ENDP



;
CPROC	_TimerCount
USES	ebx, ecx, edx, esi, edi



                mov     eax,[EndBiosCount]
                cmp     eax,[StartBiosCount]
                jae     $$L20
                add     [EndBiosCount],001800b0H
$$L20:          mov     ax,[WORD StartBiosCount+2]
                cmp     ax,[WORD EndBiosCount+2]
                je      $$CalcBiosTime
                inc     ax
                cmp     ax,[WORD EndBiosCount+2]
                jne     $$TestTooLong

                mov     ax,[WORD EndBiosCount]
                cmp     ax,[WORD StartBiosCount]
                jb      $$CalcBiosTime	;a single hour boundary
					; passed-that's OK, so long as
					; the total time wasn't more
					; than an hour

; Over an hour elapsed or midnight passed during timing, which
; renders the results invalid. Notify the user. This misses the
; case where a multiple of 24 hours has passed, but we'll rely
; on the perspicacity of the user to detect that case.

$$TestTooLong:  mov     eax,0ffffffffH
                jmp     $$GetOut				;return TRUE

; Convert the BIOS time to microseconds.
$$CalcBiosTime: mov     ax,[WORD EndBiosCount]
                sub     ax,[WORD StartBiosCount]
	  mov	   dx,54925		;number of microseconds each
					; BIOS count represents
                mul     dx
                mov     bx,ax
                mov     cx,dx

; Convert timer count to microseconds.

	  xor	   eax,eax
                mov     ax,[EndTimedCount]
                mov     si,8381
                mul     si
                mov     si,10000
	  div	   si			;* .8381 = * 8381 / 10000

; Add timer and BIOS counts together to get an overall time in microseconds.

	  add     ax,bx
                adc     cx,0000H
                mov     edx,ecx
                shl     edx,10H
                or      eax,edx
$$GetOut:
                ret
ENDP

	end
