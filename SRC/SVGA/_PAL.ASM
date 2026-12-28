;-------------------------------------------------+
;_PAL.ASM                                         |
;(c)1995 by PietroArts                            |
;                                                 |
;Palette Operations                               |
;                                                 |
;-------------------------------------------------+

	IDEAL

	INCLUDE "prologue.inc"
	INCLUDE "svga.inc"

;
;FUNCTION:	X_SET_RGB
;SYNOPSIS:	void xSetRGB(int reg,int red,int green,int blue)
;RETURNS:	-
;CODED:	29/10/94 23:56
;BY:	Pietro Mokrosh
;HISTORY:	-
;DESCRIPT:	sets a single (rgb) vga palette register
;        	entry:	register = the dac # to modify (0-255)
;        		red      = the new red intensity (0-63)
;        		green    = the new green intensity (0-63)
;        		blue     = the new blue intensity (0-63)
;-----------------------------------------------------------------------------
CPROC	SetRGB
	ARG	reg:DWORD, red:DWORD, green:DWORD, blue:DWORD
	USES	dx

; select which dac register to modify

    	out_8   DAC_WRITE_ADDR, byte ptr [reg]

    	mov     dx, PEL_DATA_REG		;dac data register
    	out_8   dx, byte ptr [red]   			;set red intensity
    	out_8   dx, byte ptr [green] 			;set green intensity
    	out_8   dx, byte ptr [blue]			;set blue intensity
    	ret
ENDP

;
;FUNCTION:	X_SET_PAL
;SYNOPSIS:	void xSetPal(char *paldata,int from,int to,int sync)
;RETURNS:	-
;CODED:	29/10/94 23:56
;BY:	Pietro Mokrosh
;HISTORY:	-
;DESCRIPT:	sets a block of vga palette registers
; 	entry: paldata  = pointer to block of palette data
;        		startreg = first register # in range to set (0-255)
;        		endreg   = last register # in range to set (0-255)
;        		sync     = wait for vertical retrace flag (boolean)
; 	notes:	paldata is a lifar array of 3 byte palette values
;        		in the order: red  (0-63), green (0-63), blue (0-63)
;-----------------------------------------------------------------------------
CPROC	SetPal
	ARG	paldata:DWORD, startreg:DWORD, endreg:DWORD, sync:DWORD
	USES	ebx,ecx,edx,esi

    	mov     eax, [sync]  		;get vertical sync flag
    	or      ax, ax              	;is sync flag = 0?
    	jz      $$load           	;if so, skip call

	WaitVsyncStart

; determine register #'s, size to copy, etc

$$load:	mov     esi, [paldata]  	;esi -> palette data
    	mov     dx, DAC_WRITE_ADDR	;dac register # selector

    	clr     ax, bx                 ;clear for byte loads
    	mov     al, [byte ptr startreg]		;get start register
    	mov     bl, [byte ptr endreg]		;get end register

    	sub     bx, ax              	;bx = # of dac registers -1
    	inc     bx                  	;bx = # of dac registers
    	mov     cx, bx              	;cx = # of dac registers
    	add     cx, bx              	;cx =  "   " * 2
    	add     cx, bx              	;cx =  "   " * 3
    	cld                         	;block outs forward
    	out     dx, al              	;set up correct register #

; load a block of dac registers

    	mov     dx, PEL_DATA_REG    	;dac data register
    	movzx   ecx,cx

    	rep     outsb               	;block set dac registers

	ret
ENDP

END
