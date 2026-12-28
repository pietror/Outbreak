;-------------------------------------------------+
;GETLOMEM.ASM                                     |
;(c)1995 by PietroArts                            |
;Allocating & Freeing of Low Dos Memory           |
;                                                 |
;-------------------------------------------------+

	IDEAL

	INCLUDE "prologue.inc"

CPROC	GetLowMem
	ARG	Msize:DWORD, Sel:DWORD
	USES	ebx

	mov	ax,100h		;DPMI get DosLowMem
	mov	ebx,[Msize]	;size wanted in bytes
	shr	ebx,4		;size to paragraphs
	inc	ebx		;round up to segment
	cmp	ebx,0ffffh
	jg	$$error		;don't bother with >ffff paragraphs(fffff)
	int	31h		;they say DPMI uses nothing...
	jc	$$error
	mov	ebx,[Sel]	;ebx = &Sel
	mov	[ebx],dx	;*Sel = Selector returned by DPMI
	and	eax,0ffffh	;ax->eax (base)
	shl	eax,4		;segment to flat addres
	ret
$$error:	xor	eax,eax		;flat adress =0 = none allocated
	ret
ENDP

CPROC	FreeLowMem
	ARG	Sel:DWORD
	USES	edx

	mov	dx,[WORD PTR Sel]	;Selector to free
	mov	ax,101h
	int	31h			;DPMI
	ret
ENDP
	END


