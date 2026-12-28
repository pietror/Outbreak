;-------------------------------------------------+
;DOS_SEEK.ASM                                     |
;(c)1995 by PietroArts                            |
;Dos LSEEK 42H                                    |
;                                                 |
;-------------------------------------------------+

	IDEAL

	INCLUDE "prologue.inc"

	DATASEG

CPROC	_Dos_Seek
	ARG	handle:DWORD, pos:DWORD
	USES	ebx, ecx, edx

	mov	ax,4200h	;LSEEK from start
	mov	ebx,[handle]
	mov	cx,[WORD pos+2]	;msw
	mov	dx,[WORD pos]	;lsw
	int	21h
	jc	$$error
	mov	eax,TRUE
	ret
$$error:	mov	eax,FALSE
	ret
ENDP


CPROC	_Dos_Fsize
	ARG	handle:DWORD
	USES	ebx, ecx, edx
	LOCAL	tmp:DWORD

	push	[handle]
	call	_Dos_Ftell
	add	esp,4
	mov	[tmp],eax

	mov	ax,4202h	;LSEEK from end
	mov	ebx,[handle]
	xor	ecx,ecx
	mov	edx,ecx
	int	21h
;	jc	$$error
	xchg	ax,dx		;dx to ax
	shl	eax,16
	xchg	ax,dx

	push	eax		;this will be returned to caller
	push	[tmp]
	push	[handle]
	call	_Dos_Seek
	add	esp,8
	pop	eax

	ret
;$$error:	mov	eax,FALSE
;	ret
ENDP


CPROC	_Dos_Ftell
	ARG	handle:DWORD
	USES	ebx, ecx, edx

	mov	ax,4201h	;LSEEK from current
	mov	ebx,[handle]
	xor	ecx,ecx
	mov	edx,ecx
	int	21h
;	jc	$$error
	xchg	ax,dx		;dx to ax
	shl	eax,16
	xchg	ax,dx
	ret
;$$error:	mov	eax,FALSE
;	ret
ENDP

	END

