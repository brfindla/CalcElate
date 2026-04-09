/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY -  4/90 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/******   FILE "STRUCT.H" - THIS FILE CONTAINS ALL THE STRUCTURES USED  ******/
/******   IN THIS PROGRAM. THIS INCLUDES THE SYMBOL TABLE STRUCTURES,   ******/
/******   AND THE MACRO STRUCTURE AS WELL AS THE ATTRIBUTE DEFINITIONS. ******/
/*****************************************************************************/

      /* DEFINE HASH TABLE SIZE OF INDEX */

#define TABLE 256                              /* HASH TABLE SIZE           */

     /*  BIT MASKS USED FOR attrib BYTE IN STRUCT SYMTABLE  BELOW  */

#define _INIT       0X01                       /* WAS VAR ASSIGNED A VALUE  */
#define _READ       0X02                       /* VAR HAS READ PRIVILEGE    */
#define _WRITE      0X04                       /* VAR HAS WRITE PRIVILEGE   */
#define _SIGN       0X08                       /* NUM WAS PREFIXED WITH +,- */
#define _NEGATE     0X10                       /* OBJECT  PREFIXED WITH -   */
#define _MATH       0X20                       /* IDENT IS +, -, * , or /   */
#define _LOCAL      0X40                       /* LTRL" =LOCAL, <,'=DISTANT */
#define _STALE      0X80                       /* IDENTIFIER HAS BEEN USED  */

	/* STRUCTURE USED FOR MACRO DEFINITIONS BY STRUCT SYMTABLE */

struct MACRO
	{
	struct MACRO *next_arg;
	char *arg;
	void *used;                       /* POINTER TO A cdr STRUCTURE */
	void *arg_stack;
	struct MACRO *used_next;
	};

    /* STRUCT USED IN SYMBOL TABLE STRUCTURE AND EXPRESSION EVALUATION */
    /* IT IS ALSO THE SAME TOKEN PASSED TO THE PARSER FORM THE LEX.    */

struct SYMTABLE
	{
	unsigned line;                     /* LINE WHERE SYMBOL FOUND    */
	unsigned column;                   /* COLUMN WHERE SYMBOL FOUND  */
	unsigned token;                    /* NUMERICAL REPRESENTATION   */
	unsigned id;                       /* IF VAR, WHICH ONE?         */
	char *symbol;                      /* POINTER TO LEXEME          */
	char *comment;                     /* PNTR TO COMMENT STRING     */
	unsigned attrib;                   /* VARS ONLY -IS FVAL OR IVAL */
	long ival;                         /* VARIABLE IVAL              */
	double fval;                       /* VARIABLE FVAL              */
	int macro_args;                    /* # OF ARGUMENT MACRO USES   */
	struct SYMTABLE *next;             /* HASH TABLE LINKED LIST PTR */
	struct MACRO *macro;               /* STRUCT *,  IF IT'S A MACRO */
	void *mac_express;                 /* PTR TO MACRO EXP OR PARENT */
	};

extern struct SYMTABLE *CUR;

struct EVAL                               /* EVALUATION STRUCTURE USED  */
	{                                 /* TO RESOLVE MATH IN RPN     */
	unsigned token;
	int line;
	int column;
	unsigned attrib;
	double fval;
	};


/*****************************************************************************/
/***                              FINIS                                    ***/
/*****************************************************************************/
