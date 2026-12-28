
#define ERR_END				0
#define ERR_FILE			1
#define ERR_MEMORY			2
#define	ERR_RANGE			3
#define	ERR_SYNTAX			4
#define	ERR_PLANAR			5
#define ERR_NOTNUM			6
#define ERR_PROG			7
#define ERR_TGAFOR			8
#define ERR_TGAFOR256		9

#define ERR_MEMORYCORR		11


#define LOGFILE "tbird.log"

void Error(int errval,char *txt);
void LogIt(char *str,...);
