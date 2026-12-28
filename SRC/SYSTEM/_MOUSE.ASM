;-------------------------------------------------+
;_MOUSE.ASM                                       |
;(c)1995 by PietroArts                            |
;                                                 |
;Low Level Mouse Functions                        |
;                                                 |
;-------------------------------------------------+

	IDEAL

	INCLUDE "prologue.inc"

	DATASEG
PUBLIC	MouseInstalled, MouseXMotion, MouseYMotion, MouseButton
MouseInstalled	dd	0

MouseXMotion		dd	0
MouseYMotion		dd	0

MouseButton		dd	0


CPROC	_MouseInit
USES	ebx, ecx, edx, esi, edi

	xor	eax,eax
	int	33h

	and	eax,0ffffh
	mov	[MouseInstalled],eax
	or	ax,ax
	jz	$$Done

	;mov	eax,02			;Hide Cursor
	;int	33h			;(hide the mouse driver's default cursor)

	mov	eax,01			;Show Cursor
	int	33h

	mov	eax,[MouseInstalled]	;Return MouseInstalled flag
$$Done:
	ret

ENDP


;
;FUNCTION:	_READMOUSE
;SYNOPSIS:
;RETURNS:	-
;CODED:	22-NOV-94 01:52
;BY:	Pietro Mokrosh
;HISTORY:	25-APR-95 00:31 Read only relative motion (for Events)
;DESCRIPT:
;-----------------------------------------------------------------------------

CPROC	_ReadMouse
USES	ebx, ecx, edx, esi, edi

	cmp	[MouseInstalled],0
	jz	$$nomouse

	mov	ax,11			;get motion
	int	33h
	movsx	ecx,cx
	mov	[MouseXMotion],ecx
	movsx	edx,dx
	mov	[MouseYMotion],edx

	mov	ax,3
	int	33h
	and	ebx,7			;max. 3 buttons...
	mov	[MouseButton],ebx


$$nomouse:	ret

ENDP

;
;FUNCTION:	XGETDIST
;SYNOPSIS:	int xGetDist(short xdif, short ydif);
;RETURNS:	Distance
;CODED:	29/01/95 14:51
;BY:	Pietro Mokrosh
;HISTORY:	-
;DESCRIPT:	Computes distance by sqrt(abs(xdif*xdif) + abs(ydif*ydif))
;-----------------------------------------------------------------------------

CPROC	_GetDist

	ARG	xdif:DWORD, ydif:DWORD
	USES	ebx, ecx, edx

	movzx	eax,[word ptr xdif]
	mul	eax
	mov	ebx,eax

	movzx	eax,[word ptr ydif]
	mul	eax

	push	ebp
	mov	ebp,ebx

	add	ebp,eax
	xor	ebx,ebx
	mov	edx,ebx
	mov	ax,bx
	mov	cx,16

$$sqr:
	shld	edx,ebp,2
	shl	ebp,2
	mov	bx,ax
	shl	ebx,2
	or	bl,1
	cmp	edx,ebx
	jc	$$sqr2
	sub	edx,ebx

$$sqr2:	cmc
	rcl	ax,1
	dec	cx
	jnz	$$sqr

	movzx	eax,ax

	pop	ebp
	ret

ENDP
	END
