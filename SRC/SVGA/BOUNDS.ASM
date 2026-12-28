;-------------------------------------------------+
;BOUNDSTK.ASM                                     |
;(c)1995 by PietroArts                            |
;                                                 |
;Clipping Bounds Operations                       |
;                                                 |
;-------------------------------------------------+

	IDEAL

	INCLUDE "prologue.inc"
	INCLUDE "svga.inc"


;INSTANCE of global BOUND data

BOUNDSTACKSIZE = 32

STRUC	BSEntry
	TopBound	dd	?
	BottomBound	dd	?
	LeftBound	dd	?
	RightBound	dd	?
ENDS

BoundStack	dd	4*BOUNDSTACKSIZE dup (?)
BoundSP	dd	offset BoundStack		;bound stack pointer

TopBound	dd	0
BottomBound	dd	399
LeftBound	dd	0
RightBound	dd	639

;
;FUNCTION:	PUSHCLIPBOUNDS
;SYNOPSIS:	PushClipBounds(short TopBound,BottomBound, Left,Right);
;RETURNS:
;CODED:	11-APR-95 20:16
;BY:	Pietro Mokrosh
;HISTORY:	-
;DESCRIPT:	Push Clip Bound into SBound and set new Clip Bounds
;-----------------------------------------------------------------------------

IFDEF CONV3R
	EXTRN	Error_:PROC
ELSE
	EXTRN	Error:PROC
ENDIF

CPROC	PushClipBounds
ARG     	LB:DWORD, RB:DWORD, TB:DWORD, BB:DWORD
USES	edi

	mov	edi,[BoundSP]

	mov	eax,[TopBound]
	mov	[edi+BSEntry.TopBound],eax

	mov	eax,[BottomBound]
	mov	[edi+BSEntry.BottomBound],eax

	mov	eax,[LeftBound]
	mov	[edi+BSEntry.LeftBound],eax

	mov	eax,[RightBound]
	mov	[edi+BSEntry.RightBound],eax

	add	edi,4
	mov	[BoundSP],edi

	cmp	edi,(offset BoundStack)+4*BOUNDSTACKSIZE
	jl	$$ok
	mov	eax,1			;errBSOverflow
IFDEF CONV3R
	call	Error_
ELSE
	push	eax
	call	Error
ENDIF

$$ok:
	mov	eax,[TB]
	mov	[TopBound],eax
	mov	eax,[BB]
	mov	[BottomBound],eax
	mov	eax,[LB]
	mov	[LeftBound],eax
	mov	eax,[RB]
	mov	[RightBound],eax

	ret
ENDP

;
;FUNCTION:	POPCLIPBOUNDS
;SYNOPSIS:	PopClipBounds();
;RETURNS:
;CODED:	11-APR-95 20:21
;BY:	Pietro Mokrosh
;HISTORY:	-
;DESCRIPT:    Pop Clip Bounds from SBounds to Bounds
;-----------------------------------------------------------------------------
CPROC	PopClipBounds
USES	edi

	mov	edi,[BoundSP]
	sub	edi,4
	mov	[BoundSP],edi

	cmp	edi,offset BoundStack
	jge	$$ok
	mov	eax,2			;errBSUnderflow
	push	eax
IFDEF CONV3R
	call	Error_
ELSE
	push	eax
	call	Error
ENDIF

$$ok:
	mov	eax, [edi+BSEntry.TopBound]
	mov	[TopBound],eax

	mov	eax, [edi+BSEntry.BottomBound]
	mov	[BottomBound],eax

	mov	eax, [edi+BSEntry.LeftBound]
	mov	[LeftBound],eax

	mov	eax, [edi+BSEntry.RightBound]
	mov	[RightBound],eax

	ret
ENDP

;
;FUNCTION:	CHECKBOUNDS
;SYNOPSIS:	int CheckBounds();
;RETURNS:
;CODED:	11-APR-95 20:24
;BY:	Pietro Mokrosh
;HISTORY:	-
;DESCRIPT:	Check if Bitmap is visible (bounds)
;-----------------------------------------------------------------------------
CPROC	CheckBounds
ARG     	X:DWORD, Y:DWORD, Bitmap:DWORD
	USES	ebx,esi

	mov	esi, [Bitmap]

	mov 	eax, [Y]
	add	ax, [WORD esi + SHAPE.YOFFSET]
	adc	eax,0
	cmp 	eax, [BottomBound] 	;top edge below clipping box?
	jg 	$$GetOut

	xor	ebx,ebx
	mov 	bx, [esi + SHAPE.YSIZE]	;height of bitmap
	add 	ebx, eax		;YSIZE+Y
	dec 	ebx              	;bottom edge = Y + height - 1
	cmp 	ebx, [TopBound]
	jl 	$$GetOut

	mov 	eax, [X]
	add	ax, [WORD PTR esi + SHAPE.XOFFSET]
	adc	eax,0
	cmp 	eax, [RightBound]
	jg 	$$GetOut

	xor	ebx,ebx
	mov 	bx, [WORD PTR esi] 	;XSIZE

	add 	eax, ebx		;X+XSIZE
	dec 	eax              	;right edge=X+width in pixels-1
	cmp 	eax, [LeftBound]
	jl 	$$GetOut

	mov	eax,TRUE	;visible
	ret
$$GetOut:				;return FALSE -- invisible
	mov 	eax, FALSE
	ret
ENDP


	END
