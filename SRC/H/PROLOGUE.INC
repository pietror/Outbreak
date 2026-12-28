;-------------------------------------------------+
;PROLOGUE.INC                                     |
;(c)1994 by PietroArts                            |
;                                                 |
;Setup of common Tasm directives                  |
;to be included by each .asm                      |
;-------------------------------------------------+

	;.386p
	IDEAL

	P386					;why P386P is not working?
	%NOINCL

	JUMPS

CONV3R	= 1


;IFIDNI CONVENTION <3r>
IFDEF CONV3R

	;DISPLAY "386 Register Calling Convention"

	MODEL FLAT,C
	MACRO	CPROC	name
		CODESEG
		PUBLIC	name
		PROC name
	ENDM


ELSE
;IFIDNI CONVENTION <3s>

	;DISPLAY "386 Stack Calling Convention"

	MODEL FLAT,PROLOG
	MACRO	CPROC	name
		CODESEG
		PUBLIC	_&name
		PROC _&name
		&name&:
	ENDM

;ELSE
;	DISPLAY "Calling Convention must be either 3r (Register) or 3s (Stack)"
;	ERR "Undefined Calling Convention"

ENDIF

	LOCALS $$

	INCLUDE "xdef.inc"
	INCLUDE "xmac.inc"

