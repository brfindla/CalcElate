/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY -  4/90 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/******       UTILITY ROUTINES - GENERAL PURPOSE UTILITY ROUTINES.      ******/
/*****************************************************************************/


#include <stdio.h>               /* ANSI AND OSI  C ".H" FILE                */
#include <ctype.h>               /* ANSI AND OSI  C ".H" FILE                */
#include <stdlib.h>              /* ANSI AND OSI  C ".H" FILE                */
#include <string.h>              /* ANSI AND OSI  C ".H" FILE                */

extern FILE *ERRFILE;            /* OUTPUT ERROR STREAM, SEE CONTROL.C       */
extern int sys_err(FILE *outerr, int errnum);

/*****************************************************************************/
/***  FUNCTION get_str() - This function allocates a string the length     ***/
/***  of the string (+1) passed in by the pointer argument, a pointer      ***/
/***  to the string is pass back by the calling function. The contents     ***/
/***  of the string pointer are copyed into the newly allocated string.    ***/
/*****************************************************************************/

char *get_str(char *str)
{
char *p;

p =  (char *)calloc(strlen(str) + 1, sizeof (char));
if(!p)
   {
   sys_err(ERRFILE, 1);                             /* CALL ERROR MESSAGE #1 */
   exit(1);
   }
strcpy( p, str);
return(p);
}

/*****************************************************************************/
/***********************************  FINIS  *********************************/
/*****************************************************************************/