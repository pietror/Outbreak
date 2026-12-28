12-AUG-1995

This is my abandoned project named OUTBREAK, an isometric game
looking like U8 or Crusader.

Compiled with Watcom c++ 9.5 (i tried lastly 10.5, it won't work 
                              without remake of src\startup files...)
and Turbo Assembler (3 or 4??)


The whole project is in very bad status, as it's my last backup
before my disc crashed down and i canceled the project.

So i decided now, after 1/2 year to give it to Public Domain 
for free use, yet before it will get rosted.

It still uses few trick's, making it possible to run at 70 FPS
at 640x400 in my 486/50...

see src\svga\mov.txt for timing of various methods.

the best one is implemented in moveline.mac.




maybe i'll remember and can tell you more. 


you can reach me at


Pietro Mokrosh

pietro@sknet.com
pietro@pietro.sk
http://www.pietro.sk
icq 3006915

KEYS:

alt = left alt!


alt x - quit
alt s - re-sort map manualy
alt arrows - scroll map

pgup/down = current z ++/--

f5 - shape chooser window. (to scroll the list, ctrl arrows)
f9 - player info
F10 - Position window toggle
F12 - Screen cleering after each frame toggle
ctrl L - Load world
ctrl s save world
ctrl pgup/down Gamma control

ctrl D - Dump world into ascii (work.dmp)
ctrl B  - Show Bound Box toggle

ctrl arrows - editx edity controll
ctrl home/end - etitz controll

ctrl o - shape adjustment controll (automaticaly saved to file ???)
ctrl m - "men" shape adjustment controll (automaticaly saved to file ???)

w - weapon draw


-------------------------------------------------------------------------------------------
i was studiing my old code and writing notices for myself - they can maybe help you: here they are:


As i decided I will continue my old work (and make it from scratch, only better) I realized I forgot almost 
everything I did in the code.
So this is for me, to remember what and how I did it and for anyone else who want to read it.


structure of directories:
self explaining: 
/src is holding all the sources, 

/mkimg is standalone utility (actualy 2 of them) to get all the pictures into one large bitmap - 
		i then used some commercial editor to contert it from 24bpp to indexed 8bit color table 
		with one common palette and then extract it again from the large bitmap to their respective small bitmaps

/res - all the resource stuff, (main.rsf is Resource File script for declaring what to store in resource and how)

/res/img there used to be all the source images i was puting into the resource

/res/img/arch - some backup dir

/res/img/meshes - 3ds4 meshes (.3ds files)

/res/img/projects - 3ds4 projects (.prj files)

/res/img/render - i rendered every frame (picture) into this dir

/resource - don't know, it seems it holds the resource compiler itself?

/src/debug/profiler.cpp - profiler to write debug output for measuring precise time for various functions, 
	later used as general debug log writer

/src/dialog event handler and all the various windows stuff

/src/H c/c++ headers - because the project was named TB before (TurboBee :)) tb.h is the main include

/src/resource - resource compiler & resource handling routines

/src/startup - customized versions of various Watcom startup functions (memory set-up etc) - 
				all of it was done mainly because i wanted to get rid of those (c) watcom extender.... 
				message when starting the application. later, i was experimenting with stack/register calling conventions

/src/svga - mixed assembler/c stuff for svga - using vesa extenson

/src/system - low level stuff - memory, keyboard, mouse, dpmi etc..

/src/world - high level game handling




now about how it all works:


terminology:

Screen Coordinates: 0,0 is upper-left corner. not necesserily limited to screen resolution - it's recalculated in draw time.

world coordinates: 30 grades rotated coordinates in isometric view




Data Structures:

Map ot the world is in one huge linked list - every object there named a Node. see class MapNode defined in H/worldmap.h.
it's doubly linked list with each node storing wx, wy, wz - which are WorldX,y,z coordinates of the lowest point in given 
bitmap.

bitmaps are stored in Shapes, which can hold many frames.
it uses its own graphics format,  frame is defined in H/defines.h as:

typedef struct
{
	USHORT	xsize;
	USHORT	ysize;
	SSHORT	xoffset;
	SSHORT	yoffset;
	UCHAR	data;

} BITMAP;

x/ysize is the size of bitmap. x/yoffset are the offset to the bitmap, which adds to x,y positions at draw time
that way i define the lowest point of the iso image (frame). usualy they are negative in x coordinate - for typical 
floor tile 64x32(x/y) it's -32,-32 - x middle, y lowest position. this is because of the following:
when i animated some movable object - from 7 directions - i end up with 7 bitmaps and everyone has different
xsize. but when i loop between them, imitating the object rotation, everyone must be in exact location in 
respect to the previous frames. so i always defixe x/y offset for every frame.

Object - every object need to define his location in more precise way than our World X/y/z coordinates 
(becuse of calculations) - we have his LongX LongY and LongZ World location. We have also pointer to 
the Node in the WorldMap. then there are some animation data.

BoundStack - simple Dirty Rectangle stack - i don't redraw everything on each frame - only the parts of
screen that has been changed. i mark them up here.


the most important routines are WorldToScreen and ScreenToWorld - which are self explaintory. the only relevant part is 	
sp.x = wp.x - wp.y;	sp.y = wp.y + wp.x; which do the real isometric to 2d space recalculation, the rest: 	sp.x /= 4;
sp.y = sp.y / 8 - wp.z/4; is just the plain re-scaling of coordinate systems. this is hard-coded to have 1 tile 64x32.


SHPHANDLE - all shapes and frames are handled thru resource file manager (i intended to put some caching there later)
the only things i can do are - ask resource manager to asign "Shape Handle" for a named part of resource for me
and then ask him to return me a pointer for given shapehandle. frames itself cannot be named.

the convention in the shape is - that the first frame in every shape (frame with index of [0] is used only for
definition of how much frames are stored and contains no data. (UINT cnt = (UINT) frame[0];)

The world x-y-z sizes of each shape are stored in TypeFlags entry in resource - which is simply an index of various 
types of objects and their sizes.


Now the idea behind YPointers was to accelerate the access to the map for searching purposes - to have linked
list of starts of y rows in the map. but it was never fully implemented.

now the function virtual void WorldMap::show() does all stuff about displayng.

it traverses the map and tries to show every node. but if the node would we overlapped by some node that
follows in the linked list, the nodes are swapped and the check is made once again.
this is the classical, from books taken Painters Algorithm.
so - i sort the map on the fly.

of course, only little portion of the map is shown, but call to displaing of a node is made everytime - it's the 
boundstack that is handling of skipping the draw code forunnecessary graphics.

there in the sources is implemented also some easy world editor.


here is the algorithm for displaing the map: (Spoint or SP is Screen Point, WP is World Point)


// (WPoint) StartDraw = (SPoint)ScreenStart.x+640
//   walk & draw wx, until (SP(WP(x+maxx)).x) <= 640+ScreenStart.x
//   skip rest of x to begin of next y
//   skip to  SP(WP(x-maxx)).x) >= SPScreenStart.x
// loop until after xskip is SP(WP(y+maxy)).y <= 400+ScreenStart.y




one word to mention - for making offsets for objects, there is a special command ctrl-o and ctrl-m - 
offses are then exported to man.ofs. ( to be included in /res/*.rsf)



-------------------------------------------------------------------------------------------
i'm just reading my old code - and i found something that can probably help you:

the handler that reads all those AnimSTabs etc. is defined in:

/world/object.cpp Object::SwitchAnim(). it's the last function i was 
	working on, so it's not debuged and not working properly - i remember i even 
	commented some code out because of some debug purposes... 
	(now i can't find no commented code there in, funny, maybe i just hardcoded some variables? :)

i remember i switched out the part of code for walking - you can only turn around and draw your weapon...



ah - one more look - i know already:

switchanim is called periodicaly after each frame to update the counters for each object - 
the object showing itself is handled in void Object::handleEvent( Event& event ) - you can see the whole
"if (event.message.infoInt & objcmdForward)"
part commented. can't remember why? :) 

-----------------------------------------------------------------------------------------------
