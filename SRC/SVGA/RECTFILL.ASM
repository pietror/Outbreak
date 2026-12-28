;-------------------------------------------------+
;RECTFILL.ASM                                     |
;(c)1995 by PietroArts                            |
;                                                 |
;                                                 |
;                                                 |
;-------------------------------------------------+

	IDEAL

	INCLUDE "prologue.inc"
	INCLUDE "svga.inc"

;
;-----------------------------------------------------------------------------

CPROC	RectFill

ARG     	X:DWORD, Y:DWORD, XSIZE:DWORD, YSIZE:DWORD, COLOR:DWORD
	USES	ebx,ecx,edx,esi,edi

	mov	eax,[COLOR]
	mov	ah,al
	mov	di,ax
	shl	eax,16
	mov	ax,di
	mov	[COLOR],eax

	mov	edi,[Y]
;-------------------------------------------
;show one line (Y = DI)
;setup initial bank.
;check if bank switch will occur during copy.

$$NextLine:
	push	edi

	mov	eax,edi
	mov	ebx,[X]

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
	add	bx,[WORD XSIZE]
	mov	ecx,[XSIZE]
	jc	$$CopyWithCheck		;bank switch will occur

	mov	eax,[COLOR]
	shr	ecx,1			;hi bit of # of more move
	pushf
	shr	ecx,1			;lo bit of # of more move
	pushf
	rep stosd

	popf			;b2
	rcl	ecx,1
	popf
	rcl	ecx,1
	rep stosd

$$back:
	pop	edi
	inc	edi			;next line
	dec	[YSIZE]
	jnz	$$NextLine

$$OuttaHere:
;return TRUE  -- something was inside the boundary
	mov	eax, 1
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
	mov	eax,[COLOR]
	shr	ecx,1			;hi bit of # of more move
	pushf
	shr	ecx,1			;lo bit of # of more move
	pushf
	rep stosd
	popf			;b2
	rcl	ecx,1
	popf
	rcl	ecx,1
	rep stosd
	pop	edx

	pop	ecx		;other bank count
	inc	dl		;next bank
	mov	al,dl
	call	setBank_
	mov	edi,0a0000h

	push	edx
	mov	eax,[COLOR]
	shr	ecx,1			;hi bit of # of more move
	pushf
	shr	ecx,1			;lo bit of # of more move
	pushf
	rep stosd
	popf			;b2
	rcl	ecx,1
	popf
	rcl	ecx,1
	rep stosd
	pop	edx

	jmp	$$back


ENDP


	END
