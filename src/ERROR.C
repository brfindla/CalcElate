/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY - 11/89 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/******       ERROR SECTION - THIS SECTION PRINTS ERRORMSG AND HELP     ******/
/******       INFO, WITH OTHER RELATED ROUTINES.                        ******/
/*****************************************************************************/

	/* THE ANSI C ".H" FILES ARE BETWEEN THE <> BRACKETS     */
	/* ALL PROGRAM ".H" FILES ARE BETWEEN THE "" BRACKETS    */

#include <stdio.h>
#include <conio.h>
#include "PARSER.H"              /* CONTAINS PARSING TREE STRUCTURE          */
#include "STRUCT.H"              /* CONTAINS SYMBOL STRUCTS AND ALL OTHERS   */
#include "COMMON.H"              /* CONTAINS ALL OF THE COMMON VARS          */
#include "ERRORMSG.H"            /* CONTAINS ERROR ARRAYS USED BY PROGRAM    */
#include "HELP.H"                /* CONTAINS HELP INFORMATION FOR USER       */


/*****************************************************************************/
/***   Function sys_err  - this function prints out system errors to the   ***/
/***   stream passed to it.                                                ***/
/***   Returns a 0 if there is message printed, 1 if NULL pointer.         ***/
/*****************************************************************************/

int sys_err(FILE *outerr, int errnum)
{
int error;

if(SYSERR[errnum] != NULL)
	{
	fprintf(outerr, "\n%s > %s", IN_FILE, SYSERR[errnum]);
	error = 0;
	}
     else
	{
	fprintf(outerr,
	"\n INTERPRETER FLAGGED A SYSTEM ERROR MSG THAT DOESN'T EXIST \n");
	error = 1;
	}
return(error);
}

/*****************************************************************************/
/***   Function syntax_error  - this function prints out syntax errors to  ***/
/***   the stream passed to it.                                            ***/
/***   Returns a 0 if there is message printed, 1 if NULL pointer.         ***/
/*****************************************************************************/

int syntax_err(FILE *outerr, int errnum)
{
int error;

if(SYNTAX_ERR[errnum] != NULL)
	{
	fprintf(outerr,
	"\n%s > LN %d COL %d : %s", IN_FILE, TOKEN.line, TOKEN.column,
	SYNTAX_ERR[errnum]);
	error = 0;
	}
     else
	{
	fprintf(outerr,
	"\n INTERPRETER FLAGGED SYNTACTIC ERROR MSG THAT DOESN'T EXIST \n");
	error = 1;
	}
return(error);
}

/*****************************************************************************/
/***   Function semantic_error  - this function prints out semantic errors ***/
/***   to the stream passed to it.                                         ***/
/***   Returns a 0 if there is message printed, 1 if NULL pointer.         ***/
/*****************************************************************************/

int semantic_err(FILE *outerr, struct cdr *p, int errnum)
{
int error;

if(SEMANTIC_ERR[errnum] != NULL)
	{
	fprintf(outerr,"\n%s > LN %d COL %d : %s",
	IN_FILE, p->line, p->column, SEMANTIC_ERR[errnum]);
	error = 0;
	}
     else
	{
	fprintf(outerr,
	"\n INTERPRETER FLAGGED SEMANTICS ERROR MSG THAT DOESN'T EXIST \n");
	error = 1;
	}
return(error);
}

/*****************************************************************************/
/***   Function math_err - this function prints out mathamatics related    ***/
/***   errors to the stream passed to it.                                  ***/
/***   Returns a 0 if there is message printed, 1 if NULL pointer.         ***/
/*****************************************************************************/

int math_err(FILE *outerr, int line, int column, int errnum)
{
int error;

if(MATH_ERROR[errnum] != NULL)
	{
	fprintf(outerr,"\n%s > LN %d COL %d : %s", IN_FILE, line, column,
	MATH_ERROR[errnum]);
	error = 0;
	}
     else
	{
	fprintf(outerr,
	"\n INTERPRETER FLAGGED SEMANTICS ERROR MSG THAT DOESN'T EXIST \n");
	error = 1;
	}
return(error);
}
/*****************************************************************************/
/*****  Function regis - registration information to the user.           *****/
/*****************************************************************************/

void regis1(void)
{
int inc;
printf("  %s", PAGE_4[0]);
for (inc = 1; inc < 25; inc++)
	printf("\n  %s", PAGE_4[inc]);
}

/*****************************************************************************/
/*****  Function register - registration information to the user.        *****/
/*****************************************************************************/

void registration(void)
{

cls();
cursor(-1);
regis1();
getch();
cursor(0);
cls();
}
/*****************************************************************************/
/*****  Function help1 - messages to std out for the user.               *****/
/*****************************************************************************/

void help1(void)
{
int inc;
printf("  %s", PAGE_1[0]);
for (inc = 1; inc < 25; inc++)
	printf("\n  %s", PAGE_1[inc]);
}

/*****************************************************************************/
/*****  Function help2 - messages to std out for the user.               *****/
/*****************************************************************************/

void help2(void)
{
int inc;
printf("  %s", PAGE_2[0]);
for (inc = 1; inc < 25; inc++)
	printf("\n  %s", PAGE_2[inc]);
}

/*****************************************************************************/
/*****  Function help3 - messages to std out for the user.               *****/
/*****************************************************************************/

void help3(void)
{
int inc;
printf("  %s", PAGE_3[0]);
for (inc = 1; inc < 25; inc++)
	printf("\n  %s", PAGE_3[inc]);
}

/*****************************************************************************/
/*****  Function help - messages to std out for the user.                *****/
/*****************************************************************************/

void help(void)
{
cls();
cursor(-1);
help1();
getch();
cls();
help2();
getch();
cls();
help3();
getch();
cursor(0);
}

/*****************************************************************************/
/********************************   FINIS   **********************************/
/*****************************************************************************/
