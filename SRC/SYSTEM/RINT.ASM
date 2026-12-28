;-------------------------------------------------+
;RINT.ASM                                         |
;(c)1995 by PietroArts                            |
;Simulated Real Mode Interrupt with Segment Regs  |
;                                                 |
;-------------------------------------------------+

	IDEAL

	INCLUDE "prologue.inc"

	DATASEG

REALSTACKSIZE	= 1024/16			;1kb stack ough be enough


LABEL	RREGS	dword
redi	dd	0
resi	dd	0
rebp	dd	0
rres0	dd	0
rebx	dd	0
redx	dd	0
recx	dd	0
reax	dd	0
rflags	dw	0
res	dw	0
rds	dw	0
rfs	dw	0
rgs	dw	0
rip	dw	0
rcs	dw	0
rsp	dw	0		;WORD, REAL mode is USE16 code!
rss	dw	0

RealSS	dw	0
RealSSel	dw	0

CPROC	RInt386x
	ARG	RInt:DWORD, InRegs:DWORD, OutRegs:DWORD, SRegs:DWORD
	USES	ebx, ecx, esi, edi

	;cmp	[RealSSel],0
	;jnz	$$HaveStack

	;mov	ax,100h		;DPMI get DosLowMem
	;mov	ebx,REALSTACKSIZE	;size wanted in paragraphs
	;int	31h
	;jc	$$error
	;mov	[RealSSel],dx	;Selector returned by DPMI
	;mov	[RealSS],ax	;dpmi real stack seg
$$HaveStack:
				;load regs first
	mov	esi,[InRegs]
	mov	eax,[esi]	;eax
	mov	[reax],eax
	mov	eax,[esi+4]	;ebx
	mov	[rebx],eax
	mov	eax,[esi+8]	;ecx
	mov	[recx],eax
	mov	eax,[esi+12]	;edx
	mov	[redx],eax
	mov	eax,[esi+16]	;esi
	mov	[resi],eax
	mov	eax,[esi+20]	;edi
	mov	[redi],eax
	mov	ax,[esi+24]	;cflag
	mov	[rflags],ax
	;load segregs
	mov	esi,[SRegs]
	mov	ax,[esi]	;es
	mov	[res],ax
	mov	ax,[esi+2]	;cs
	mov	[rcs],ax
	mov	ax,[esi+6]	;ds
	mov	[rds],ax
	mov	ax,[esi+8]	;fs
	mov	[rfs],ax
	mov	ax,[esi+10]	;gs
	mov	[rgs],ax

	;mov	[rsp],REALSTACKSIZE*16-4
	mov	[rsp],0
	;mov	ax,[RealSS]
	;mov	[rss],ax
	mov	[rss],0

	mov	ax,0300h
	xor	ebx,ebx		;bh=flags
	mov	ecx,ebx		;copy stack
	mov	bl,[byte ptr RInt]
	mov	edi, offset RREGS
	int	31h
	jc	$$error

	;save segregs
	mov	esi,[SRegs]

	mov	ax,[res]	;es
	mov	[esi],ax
	mov	ax,[rcs]	;cs
	mov	[esi+2],ax
	mov	ax,[rss]	;ss
	mov	[esi+4],ax
	mov	ax,[rds]	;ds
	mov	[esi+6],ax
	mov	ax,[rfs]	;fs
	mov	[esi+8],ax
	mov	ax,[rgs]	;gs
	mov	[esi+10],ax

	;save regs
	mov	esi,[OutRegs]

	mov	eax,[reax]	;eax
	mov	[esi],eax
	mov	eax,[rebx]	;ebx
	mov	[esi+4],eax
	mov	eax,[recx]	;ecx
	mov	[esi+8],eax
	mov	eax,[redx]	;edx
	mov	[esi+12],eax
	mov	eax,[resi]	;esi
	mov	[esi+16],eax
	mov	eax,[redi]	;edi
	mov	[esi+20],eax
	xor	eax,eax
	mov	ax,[rflags]	;flags
	mov	[esi+24],eax


	mov	eax,TRUE
	ret
$$error:	mov	eax,FALSE
	ret
ENDP

	END


