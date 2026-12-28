;@ME.FORMAT                                                                           

	IDEAL

	INCLUDE "prologue.inc"
	INCLUDE "svga.inc"



CRTC    EQU 3D4h        		; Port of CRTC registers


	DATASEG

originOffset	DW	?				; Offset of current page in buffer
bankOffset		DW	?				; Bank offset in total video memory


;----------------------------------------------------------------------------
; PixelAddr	Determine buffer address of pixel in SVGA 256 color modes
;----------------------------------------------------------------------------
;
; Entry:		AX	-	y-coordinate
;				BX	-	x-coordinate
;
; Exit:			BX	-	byte offset in buffer
;				DX	-	64k bank number of the address
;
; Registers:	None.
;
;----------------------------------------------------------------------------
CPROC	PixelAddr

		mul		[bytesperline]		; DX:AX := y * bytesperline
		add		bx,ax
		adc		dx,0				; DX:BX := y * BytesPerLine + x
		add		bx,[originOffset]
		adc		dl,[BYTE bankOffset]; DL := bank number
		ret

ENDP


;----------------------------------------------------------------------------
; void cls(int color)
;----------------------------------------------------------------------------
; Routine to clear the screen. Assumes pages begin on bank boundaries
; for simplicity of coding.
;----------------------------------------------------------------------------
CPROC   cls
USES	ebx, ecx, edx, esi, edi

		ARG		color:DWORD

		xor		eax,eax
		mov		al,[BYTE color]
		mov		ebx,eax
		shl		ebx,8
		or		eax,ebx
		mov		ebx,eax
		shl		ebx,16
		or		eax,ebx
		mov		[color],eax			; Color = 32 bit color value

        mov     eax,[maxy]
        inc     ax
        mul     [bytesperline]      ; DX:AX := number of bytes to fill
        mov     bx,ax               ; BX := bytes in last bank to fill
        mov     dh,dl               ; DH := number of full banks to fill

		mov		edi,0a0000h			; ES:_DI -> start of video memory
		add     di,[originOffset]
		mov     dl,[BYTE bankOffset]; DL := starting bank number
        cld                         ; Moves go up in memory

        or      dh,dh               ; More than one bank to fill?
        jz      $$SingleBank        ; No, only fill a single bank

; Fill all of the full 64k banks first

$$OuterLoop:
		mov     al,dl
		call    setBank_
		mov		eax,[color]
		mov     ecx,4000h           ; Need to set 4000h double USHORTs per bank
	rep stosd
		mov		edi,0a0000h			; ES:_DI -> start of video memory
		inc     dl
        dec     dh
        jnz     $$OuterLoop

; Now fill the last partial bank

$$SingleBank:
		mov     al,dl
		call    setBank_
		mov		eax,[color]
		xor     ecx,ecx
        mov     cx,bx
		shr     ecx,2               ; _CX := number of double USHORTs to set
    rep stosd

		ret
ENDP


;----------------------------------------------------------------------------
; void putPixel(int x,int y,int color)
;----------------------------------------------------------------------------
; Routine sets the value of a pixel in native VGA graphics modes.
;
; Entry:        x       -   X coordinate of pixel to draw
;               y       -   Y coordinate of pixel to draw
;               color   -   Color of pixel to draw
;
;----------------------------------------------------------------------------
CPROC	putPixel
USES	ebx, dx
		ARG     x:DWORD, y:DWORD, color:DWORD

		mov     eax,[y]
        mul     [bytesperline]
		mov     ebx,[x]
        add     ax,bx
        adc     dx,0                ; DX:AX := y * BytesPerLine + x
		add     ax,[originOffset]
		adc     dl,[BYTE bankOffset]; DL := bank number
        mov     bx,ax               ; BX := Offset in buffer
        cmp     dl,[BYTE curBank]
        je      $$NoChange

        mov     al,dl
        call    setBank_

$$NoChange:
		mov     al,[BYTE color]
		mov     [0a0000h+ebx],al        ; Replace the pixel

		ret

ENDP


;----------------------------------------------------------------------------
; void line(int x1,int y1,int x2,int y2, int color)
;----------------------------------------------------------------------------
; Routine draws a line in native VGA graphics modes.
;
; Differentiates between horizontal, vertical and sloping lines. Horizontal
; and vertical lines are special cases and can be drawn extremely quickly.
; The sloping lines are drawn using the Midpoint line algorithm.
;
; Entry:		x1		- X1 coordinate of line to draw
;				y1		- Y1 coordinate of line to draw
;				x2		- X2 coordinate of line to draw
;				y2		- Y2 coordinate of line to draw
;				color	- color to draw the line in
;
;----------------------------------------------------------------------------
CPROC	line
USES	ebx, ecx, edx, esi, edi

		ARG		x1:DWORD, y1:DWORD, x2:DWORD, y2:DWORD, color:DWORD
		LOCAL	Routine:DWORD, VertInc:DWORD, EIncr:DWORD, NEIncr:DWORD

		mov		si,[bytesperline]	; Increment for video buffer
		mov		[WORD VertInc+2],0	; Zero out sign for vertical increment

		mov		eax,[x2]
		sub		eax,[x1]			; EAX := X2 - X1

; Force X1 < X2

		jns		$$X2Greater			; Jump if X2 > X1
		neg		eax					; EAX := X1 - X2

		mov		ebx,[x2]			; Exchange X1 and X2
		xchg	ebx,[x1]
		mov		[x2],ebx

		mov		ebx,[y2]			; Exchange Y1 and Y2
		xchg	ebx,[y1]
		mov		[y2],ebx

; calcluate dy = ABS(Y2-Y1)

$$X2Greater:
		mov		ebx,[y2]
		sub		ebx,[y1]			; EBX := Y2 - Y1
		jns		$$Y2Greater			; Jump if slope is positive

		neg		ebx					; _BX := Y1 - Y2
		neg		si					; negative increment for buffer
		mov		[WORD VertInc+2],0FFFFh	; ensure vert increment is negative

; select appropriate routine for slope of line

$$Y2Greater:
		mov		[WORD VertInc],si	; save increment
		mov		[Routine],offset $$LoSlopeLine
		cmp		ebx,eax
		jle		$$LoSlope			; Jump if dy <= dx (Slope <= 1)
		mov		[Routine],offset $$HiSlopeLine
		xchg	ebx,eax				; exchange dy and dx

; calculate initial decision variable and increments

$$LoSlope:
		shl		ebx,1				; EBX := 2 * dy
		mov		[EIncr],ebx			; EIncr := 2 * dy
		sub		ebx,eax				; d = 2 * dy - dx
		mov		edi,ebx				; EDI := initial decision variable
		sub		ebx,eax
		mov		[NEIncr],ebx		; NEIncr := 2 * (dy - dx)

; calculate first pixel address

		push	eax					; preserve dx
		mov		eax,[y1]
		mov		ebx,[x1]
		call	PixelAddr			; EBX -> buffer

		pop		ecx					; Restore dx
		inc		ecx					; CX := # pixels to draw

		jmp     [Routine]           ; jump to appropriate routine

;****************************************************************************
;
; Routine for dy <= dx (slope <= 1)
;						EBX -> video buffer
;						ECX = # pixels to draw
;						EDX = Bank number for first pixel
;						EDI = decision variable
;						EIncr	- East pixel increment
;						NEIncr	- North East pixel increment
;
;****************************************************************************

$$LoSlopeLine:
		mov		al,0
		call	setBank_
		mov		al,[BYTE color]		; AL := pixel value to fill
		mov		dh,[BYTE curBank]	; DH := current bank number

$$LoopLo:
		cmp		dl,dh
		je		$$SetLo

		mov		dh,al				; DH := color value
		mov		al,dl				; AL := new bank number
		call	setBank_			; Program this bank
		mov		al,dh				; AL := color value
		mov		dh,dl				; DH := current bank number

$$SetLo:
		mov		[0a0000h+ebx],al	; Set pixel value in buffer
		add		bx,1				; Increment x coordinate
		adc		dl,0				; Adjust bank number
		or		edi,edi				; Test sign of d
		jns		$$LoPosDi			; Jump if d >= 0

		add		edi,[EIncr]			; d := d + EIncr
		loop	$$LoopLo			; Loop for remaining pixels
		jmp		$$Exit				; We are all done

$$LoPosDi:
		add		edi,[NEIncr]		; d := d + NEIncr
		add		bx,[WORD VertInc]	; increment y
		adc		dl,[BYTE VertInc+2]	; adjust page number
		loop	$$LoopLo			; Loop for remaining pixels
		jmp		$$Exit				; We are all done

;****************************************************************************
;
; Routine for dy > dx (slope > 1)
;						EBX -> video buffer
;						ECX = # pixels to draw
;						EDX = Bank number for first pixel
;						EDI = decision variable
;						EIncr	- East pixel increment
;						NEIncr	- North East pixel increment
;
;****************************************************************************

$$HiSlopeLine:
		mov		al,[BYTE color]		; AL := pixel value to fill
		mov		dh,[BYTE curBank]	; DH := current bank number

$$LoopHi:
		cmp		dh,dl
		je		$$SetHi

		mov		dh,al				; DH := color value
		mov		al,dl				; AL := new bank number
		call	setBank_			; Program this bank
		mov		al,dh				; AL := color value
		mov		dh,dl				; DH := current bank number

$$SetHi:
		mov		[0a0000h+ebx],al	; Set pixel value in buffer
		add		bx,[WORD VertInc]	; increment y
		adc		dl,[BYTE VertInc+2]	; Adjust bank number
		or		edi,edi				; Test sign of d
		jns		$$HiPosDi			; Jump if d >= 0

		add		edi,[EIncr]			; d := d + EIncr
		loop	$$LoopHi			; Loop for remaining pixels
		jmp		$$Exit				; We are all done

$$HiPosDi:
		add		edi,[NEIncr]		; d := d + NEIncr
		add		bx,1				; Increment x
		adc		dl,0				; Adjust bank number
		loop	$$LoopHi			; Loop for remaining pixels

$$Exit:
		ret

ENDP


;----------------------------------------------------------------------------
; void setActivePage(int which)
;----------------------------------------------------------------------------
; Routine to set the video page for active output.
;
; Entry:        page    - Page number of page to use
;
;----------------------------------------------------------------------------
CPROC	setActivePage
		ARG     which:DWORD

; Calculate 18 bit address of page in video memory

		xor     eax,eax
		mov     eax,[which]         ; EAX := page number
		mul     [pagesize]         ; EDX:EAX := result
		mov     [originOffset],ax   ; Save video buffer offset
		shr     eax,16
		mov     [bankOffset],ax     ; Save video bank offset

		ret
ENDP


;----------------------------------------------------------------------------
; void setVisualPage(int which)
;----------------------------------------------------------------------------
; Routine to set the visible video page.
;
; Entry:        page    - Page number of page to use
;
;----------------------------------------------------------------------------
CPROC	setVisualPage
USES	ebx, ecx, edx
		ARG     which:DWORD

; Calculate 18 bit address of page in video memory

		xor     eax,eax
		mov     eax,[which]         ; EAX := page number
		mul     [pagesize]         	; EAX := starting address in memory
		mov     edx,eax
		shr     edx,16              ; DX:AX := starting address in memory

		div     [bytesperline]     	; AX := starting scanline,
									; DX := starting byte
		mov     cx,dx
		mov     bx,ax               ; BX := starting scanline in buffer

		mov     eax,04F07h
		mov     edx,ebx             ; DX := starting scanline number
		xor     ebx,ebx             ; BX := 0 - set display start
		int     10h                 ; Set the display start address
		ret

ENDP


;----------------------------------------------------------------------------
; setBank_   Sets the read/write bank from assembly language
;----------------------------------------------------------------------------
;
; Entry:        AL  - New read/write bank number
;
; Exit:         AL  - New read/write bank number
;
; Registers:    All preserved!
;
; Note that some VESA BIOSes and TSR's set the first window to be
; write only and the second window to be read only, so we need to set both
; windows for most common operations to the same value. The Universal
; VESA VBE sets both the read and write banks to the same value for
; Window A, and changed the read bank only for Window B, hence the second
; call is _not_ required when the Universal VESA VBE is installed. You can
; determine what the window does by looking at the WindowAAttributes in
; the SuperVGAInfo block returned by function 00h. You could use this
; information to optimise bank switching when using faster VBE's like
; the Universal VESA VBE (but I have no bothered to do that here).
;----------------------------------------------------------------------------

PUBLIC	setBank_
PROC	NOLANGUAGE setBank_

		push	edx
		mov     [curBank],al      ; Save current write bank number
		cmp     [writeBank],0
		je      $$VESABank
		mov	    edx,eax             ; DX := bank number
		call    [writeBank]        ; Call relocated version
		pop		edx
		ret

$$VESABank:
		push    eax
		push    ebx
		push	ecx
		mov		cl,[BYTE bankShift]; Adjust to VESA granularity
		shl		al,cl
		push    eax
        mov     edx,eax             ; DX := bank number
        xor     ebx,ebx             ; BX := select window A

; Use the int 10h interface if the bankSwitch routine is NULL, which will
; be the case in protected mode until VBE 2.0 (unless UniVBE 5.0 or above
; is installed).

        mov     eax,04F05h
        int     10h
        pop     edx
        inc     ebx
        mov     eax,04F05h
		int     10h

$$Exit:	pop     ecx
		pop     ebx
		pop     eax
		pop		edx
		ret
ENDP


;----------------------------------------------------------------------------
; setReadBank_   Sets the read bank from assembly language
;----------------------------------------------------------------------------
;
; Entry:        AL  - New read bank number
;
; Exit:         AL  - New read bank number
;
; Registers:    All preserved!
;
;----------------------------------------------------------------------------
CPROC	setReadBank_

		push	edx
		mov     [curBank],-1       ; Ensure banking will be re-loaded
		cmp     [readBank],0        ;Using QUICK PM interface?
		je      $$VESABank
		mov	    edx,eax             ; DX := bank number
		call    [readBank]         ; Call relocated version
		pop		edx
		ret

$$VESABank:
        push    eax
        push    ebx
		push    ecx
		mov		cl,[BYTE bankShift]; Adjust to VESA granularity
		shl		al,cl
		mov     edx,eax             ; DX := bank number
        mov     ebx,1               ; BX := select window B

; Use the int 10h interface if the bankSwitch routine is NULL, which will
; be the case in protected mode until VBE 2.0 (unless UniVBE 4.4 or above
; is installed).

        mov     eax,04F05h
		int     10h

$$Exit:	pop     ecx
		pop     ebx
		pop     eax
		pop		edx
        ret

ENDP


;----------------------------------------------------------------------------
; void setBank(int bank)
;----------------------------------------------------------------------------
; Sets the new read/write bank number from C
;----------------------------------------------------------------------------
CPROC   setBank
		ARG     bank:DWORD

        mov     eax,[bank]
		call    setBank_
        ret
ENDP


;----------------------------------------------------------------------------
; void setReadBank(int bank)
;----------------------------------------------------------------------------
; Sets the new reading bank number from C
;----------------------------------------------------------------------------
CPROC	setReadBank
		ARG     bank:DWORD

        mov     eax,[bank]
		call    setReadBank_
        ret
ENDP




CPROC	WaitForVsyncStart
USES	edx
		WaitVsyncStart
		ret
ENDP


CPROC	WaitForVsyncEnd
USES	edx
		WaitVsyncEnd
		ret
ENDP

		END
