;-------------------------------------------------+
;_KEYBD.ASM                                       |
;(c)1995 by PietroArts                            |
;                                                 |
;Keyboard Int Management                          |
;Joystick Reading                                 |
;                                                 |
;-------------------------------------------------+



	IDEAL

	INCLUDE "prologue.inc"

;
;FUNCTION:	KBDIN
;SYNOPSIS:	char KbdIn(void);
;RETURNS:	-
;CODED:	02/11/94 16:22
;BY:	Pietro Mokrosh
;HISTORY:	-
;DESCRIPT:	Read Keyboard
;-----------------------------------------------------------------------------

CPROC	KbdIn
	xor	eax,eax
	in	al,60h
	ret
ENDP


;
;FUNCTION:	INT9SUBHANDLER
;SYNOPSIS:	int Int9SubHandler(void);
;RETURNS:	Scancode of press/released key
;CODED:	02/11/94 17:44
;BY:	Pietro Mokrosh
;HISTORY:	-
;DESCRIPT:	Subfunction of keyboard int9 handler. Reads ScanCode etc...
;-----------------------------------------------------------------------------

PIC_CMD	equ	20h
NONSPEC_EOI	equ	20h
KBD_DATA	equ	60h
KBD_CTRL	equ	61h
ENABLE_KBD	equ	80h

CPROC	Int9SubHandler
	USES	bx

	in	al,KBD_DATA		;read the key
	mov	bl,al
	in	al,KBD_CTRL
	mov	ah,al
	or	al,ENABLE_KBD
	out	KBD_CTRL,al
	xchg	ah,al
	out	KBD_CTRL,al

	mov	al,NONSPEC_EOI
	out	PIC_CMD,al		;8259 <-End Of Interrupt
	xor	eax,eax
	mov	al,bl
	ret
ENDP





	END

