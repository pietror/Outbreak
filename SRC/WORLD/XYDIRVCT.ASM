;-------------------------------------------------+
;XYDIRVCT.ASM                                     |
;(c)1995 by PietroArts                            |
;                                                 |
; Table of X/Y Direction Vectors for 64 phases    |
;                                                 |
;-------------------------------------------------+


	IDEAL

	INCLUDE "prologue.inc"
	DATASEG

PUBLIC	Xdirvectors, Ydirvectors

Xdirvectors:	dw	  0
	dw	1606
	dw	3196
	dw	4756
	dw	6270
	dw	7723
	dw	9102
	dw	10394
	dw	11585
	dw	12665
	dw	13623
	dw	14449
	dw	15137
	dw	15679
	dw	16069
	dw	16305
	dw	16384
	dw	16305
	dw	16069
	dw	15679
	dw	15137
	dw	14449
	dw	13623
	dw	12665
	dw	11585
	dw	10394
	dw	9102
	dw	7723
	dw	6270
	dw	4756
	dw	3196
	dw	1606
	dw	  0
	dw	-1606
	dw	-3196
	dw	-4756
	dw	-6270
	dw	-7723
	dw	-9102
	dw	-10394
	dw	-11585
	dw	-12665
	dw	-13623
	dw	-14449
	dw	-15137
	dw	-15679
	dw	-16069
	dw	-16305
	dw	-16384
	dw	-16305
	dw	-16069
	dw	-15679
	dw	-15137
	dw	-14449
	dw	-13623
	dw	-12665
	dw	-11585
	dw	-10394
	dw	-9102
	dw	-7723
	dw	-6270
	dw	-4756
	dw	-3196
	dw	-1606


Ydirvectors:	dw	-16384
	dw	-16305
	dw	-16069
	dw	-15679
	dw	-15137
	dw	-14449
	dw	-13623
	dw	-12665
	dw	-11585
	dw	-10394
	dw	-9102
	dw	-7723
	dw	-6270
	dw	-4756
	dw	-3196
	dw	-1606
	dw	  0
	dw	1606
	dw	3196
	dw	4756
	dw	6270
	dw	7723
	dw	9102
	dw	10394
	dw	11585
	dw	12665
	dw	13623
	dw	14449
	dw	15137
	dw	15679
	dw	16069
	dw	16305
	dw	16384
	dw	16305
	dw	16069
	dw	15679
	dw	15137
	dw	14449
	dw	13623
	dw	12665
	dw	11585
	dw	10394
	dw	9102
	dw	7723
	dw	6270
	dw	4756
	dw	3196
	dw	1606
	dw	  0
	dw	-1606
	dw	-3196
	dw	-4756
	dw	-6270
	dw	-7723
	dw	-9102
	dw	-10394
	dw	-11585
	dw	-12665
	dw	-13623
	dw	-14449
	dw	-15137
	dw	-15679
	dw	-16069
	dw	-16305

	END
