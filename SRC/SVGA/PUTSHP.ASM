;-------------------------------------------------+
;PUTSHP.ASM                                       |
;(c)1995 by PietroArts                            |
;                                                 |
;                                                 |
;                                                 |
;-------------------------------------------------+

	IDEAL

	INCLUDE "prologue.inc"
	INCLUDE "svga.inc"


	INCLUDE "svga\moveline.mac"


;
;FUNCTION:	PUTSHAPE
;SYNOPSIS:	PutShape(short x, short y, char *Bitmap);
;RETURNS:	TRUE - something was drawed,
;	FALSE - nothing was drawed
;CODED:	31/01/95 00:45
;BY:	Pietro Mokrosh
;HISTORY:	12-APR-95 12:17 Rewrited for SVGA
;	20-APR-95 03:41 Polynomial 32bit outputing
;DESCRIPT:	Uses SHAPE structure, as defined above.
;	Writes only to current_page (hidden)!
;	Optimized speed if nothing is drawed (max 33 instr.)
;-----------------------------------------------------------------------------

CPROC	PutShape

ARG     	X:DWORD, Y:DWORD, Bitmap:DWORD

LOCAL   	ClippedHeight:DWORD, ClippedWidth:DWORD, ScrXBegin:DWORD, \
	bmXsize:DWORD, ScrY:DWORD, srcSkip:DWORD

	USES	ebx,ecx,edx,esi,edi

	mov	esi, [Bitmap]
					;check vertical position
	mov 	eax, [Y]
	add	ax, [WORD esi + SHAPE.YOFFSET]
	movsx	eax,ax
	mov	[Y], eax
	cmp 	eax, [BottomBound] 	;top edge below clipping box?
	jg 	$$GetOut

	movsx 	ecx, [WORD esi + SHAPE.YSIZE]	;height of bitmap
	mov 	ebx, ecx
	add 	ebx, eax
	dec 	ebx              	;bottom edge = Y + height - 1
	cmp 	ebx, [TopBound]
	jl 	$$GetOut
	sub 	ebx, [BottomBound] 	;bottom margin=bottom edge-BottomBound
	jle 	$$NoBottomBound
	sub 	ecx, ebx          	;clip bottom margin from height
$$NoBottomBound:
	mov 	ebx, [TopBound]
	sub 	ebx, eax          	;top margin = TopBound - Y
	jle 	$$NoTopBound
	add 	eax, ebx          	;top edge = Y + top margin
	sub 	ecx, ebx          	;clip top margin from height
	jmp 	$$KeepMargin
$$GetOut:					;return FALSE -- nothing was drawn
	mov 	eax, 0
	ret

$$NoTopBound:	xor 	ebx, ebx
$$KeepMargin:	mov 	[ClippedHeight], ecx

;AX = SCREEN Y TO START DRAW FROM
;BX = LINE OF SHAPE TO START DRAW FROM
;CX = # OF LINES TO COPY (ClipHeight)
					;check horizontal position
	mov 	edx, [X]
	add	dx, [WORD esi + SHAPE.XOFFSET]
	movsx	edx,dx
	cmp 	edx, [RightBound]
	jg 	$$GetOut
					;right check ok
;DX=START X
	mov	edi,eax			;save top y of image

	xor	eax,eax
	mov 	ax, [WORD esi] 		;XSIZE
	mov	ecx,eax

	add 	eax, edx		;AX=X+XSIZE
	dec 	eax              	;right edge=X+XSIZE-1
	cmp 	eax, [LeftBound]
	jl 	$$GetOut
;-------------------------------------------
;Something is visible!

	mov	[X],edx			;x+xoffset
	mov	[ScrXBegin],edx

;AX = Right Edge
;BX = LINE OF SHAPE TO START DRAW FROM
;CX = XSIZE (unclipped)
;DI = Y SCREEN

	mov 	[bmXsize], ecx		;ecx = xsize
	imul 	ebx,ecx			;unclipped xsize * top margin
	lea	esi,[esi+ebx+SHAPE.IMGDATA] ;ESI=SRC PTR TO Start COPY

	sub 	eax, [RightBound] 	;right margin=right edge-RightBound
	jle 	$$NoRightBound
	sub 	ecx, eax          	;sub clipped bytes from width
$$NoRightBound:
	mov 	eax, [LeftBound]
	sub 	eax, [X]		;left margin = LeftBound - X
	jle 	$$NoLeftBound

	sub	ecx,eax
	add 	esi, eax          	;move start pos in bitmap past margin
	add	[ScrXBegin],eax
$$NoLeftBound:
	mov	[ClippedWidth],ecx
	mov 	eax, [bmXsize]
	sub	eax, ecx 		;# to advance 1 line in bitmap
	mov	[srcSkip],eax

;-------------------------------------------
;show one line (Y = DI)
;setup initial bank.
;check if bank switch will occur during copy.

$$NextLine:
	push	edi

	mov	eax,edi
	mov	ebx,[ScrXBegin]

	mul	[bytesperline]		;DX:AX := y * bytesperline
	add	bx,ax
	adc	dx,0			;DX:BX := y * BytesPerLine + x
	add	bx,[originOffset]
	adc	dl,[BYTE bankOffset]	;DL := bank number

	cmp	dl, [curBank]
	jz	$$skipbankset
	mov	al,dl
	call	setBank_
$$skipbankset:
	mov	edi,ebx
	add	edi,0a0000h
	add	bx,[WORD ClippedWidth]
	mov	ecx,[ClippedWidth]
	jc	$$CopyWithCheck		;bank switch will occur
	push	edx
	MOVELINE
	pop	edx
$$back:	add	esi,[srcSkip]
	pop	edi
	inc	edi			;next line
	dec	[ClippedHeight]
	jnz	$$NextLine
$$OuttaHere:	mov	eax, 1		;return TRUE  -- something was vidible
	ret


$$CopyWithCheck:
;first bank count = 0 - pos
;other bank count = totalsize-first bank count
	mov	eax,ecx		;total size
	xor	ecx,ecx
	sub	ecx,edi		;first bank count
	and	ecx,0ffffh
	sub	eax,ecx		;other bank count
	push	eax

	push	edx
	MOVELINE
	pop	edx

	pop	ecx
	inc	dl		;next bank
	mov	al,dl
	call	setBank_
	;sub	edi,0ffffh	;- 64k bank
	mov	edi,0a0000h

	;or	ecx,ecx		;just at boundary?
	;jz	$$back
	push	edx
	MOVELINE
	pop	edx

	jmp	$$back

ENDP


	END
