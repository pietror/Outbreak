;-------------------------------------------------+
;SVGA.INC                                         |
;(c)1995 by PietroArts                            |
;                                                 |
; Included to access all SVGA functions & data    |
;                                                 |
;-------------------------------------------------+

	DATASEG	;reference made to USE32 DGROUP based segment


;SHAPE structure
STRUC	SHAPE

	XSIZE		dw	?
	YSIZE		dw	?
	XOFFSET	dw	?
	YOFFSET	dw	?
	IMGDATA	db	?
ENDS


GLOBAL	originOffset:WORD
GLOBAL	bankOffset:WORD

GLOBAL 	maxx:DWORD
GLOBAL 	maxy:DWORD
GLOBAL 	maxpage:DWORD
GLOBAL 	bytesperline:WORD		;MUST BE WORD!!! (add/adc banking)
GLOBAL 	pagesize:DWORD
GLOBAL 	curBank:BYTE
GLOBAL 	bankShift:BYTE
GLOBAL 	writeBank:DWORD		; Relocated write bank routine
GLOBAL 	readBank:DWORD			; Relocated read bank routine

GLOBAL	setBank_:PROC


;BOUND Data
GLOBAL	TopBound:DWORD
GLOBAL	BottomBound:DWORD
GLOBAL	LeftBound:DWORD
GLOBAL	RightBound:DWORD

GLOBAL	STopBound:DWORD
GLOBAL	SBottomBound:DWORD
GLOBAL	SLeftBound:DWORD
GLOBAL	SRightBound:DWORD



