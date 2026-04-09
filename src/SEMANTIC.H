/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY -  4/90 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/******       SYMANTIC.H - HAS STRUCTURES NECESSARY TO EVALUATE         ******/
/******       SEMANTIC CORRECTNESS AND RESOLVE EQUATIONS.               ******/
/*****************************************************************************/

#define  ID     0X0004        /* SOME SHORTENINGS OF ALREADY USED LABELS    */
#define  INT    0x8001
#define  FLT    0X8002
#define  ENUM   0X4106
#define  PARENT 0X1100        /* NEW LABEL TO DEFINE PARENT OF ENUM TYPES   */
#define  NAME   0X2550        /* LEXEME name USED AS HASH KEY               */

struct eval
	{
	unsigned basic_type;   /* BASIC TYPE := INT, FLT, ID, ENUM, PARENT   */
	unsigned id_number;    /* IF VAR, UNIQUE NUMBER OF VARIABLE          */
	unsigned is_write;     /* FLAG > 0 IF WRITE IS ALLOWED               */
	unsigned is_read;      /* FLAG > 0 IF READ IS ALLOWED                */
	unsigned array_index;  /* ARRAY INDEX TYPE = INT, ID                 */
	unsigned parent;       /* UNIQUE ID NUM OF PARENT IF ENUM OR PARENT  */
	struct cdr *ptr;       /* POINTER TO AST STRUCTURE                   */
	};


      /*  BIT MASKS USED FOR attrib BYTE IN STRUCT SYMTABLE      */

#define _INITIALIZE 0X01                       /* IF TOKEN WAS INITIALIZED  */
#define _FLOAT      0X02                       /* VAR DEFINED AS FLOAT      */
#define _READ       0X08                       /* VAR HAS READ PRIVILIDGE   */
#define _WRITE      0X10                       /* VAR HAS WRITE PRIVILIDGE  */
#define _PARENT     0X20                       /* IDENTIFIER IS PARENT      */
#define _CHILD      0X40                       /* IDENTIFIER IS CHILD       */


	      /* STRUCT USED IN SYMBOL TABLE STRUCTURE  */

struct SYMTABLE
	{
	unsigned token;                    /* RESERVED WORD OR VARIABLE  */
	unsigned id;                       /* IF VAR, WHICH ONE?         */
	char *symbol;                      /* POINTER TO LEXEME          */
	unsigned attrib;                   /* VARS ONLY -IS FVAL OR IVAL */
	long ival;                         /* VARIABLE IVAL              */
	double fval;                       /* VARIABLE FVAL              */
	struct SYMTABLE *next;             /* NEEDED FOR HASH TABLE      */
	};

