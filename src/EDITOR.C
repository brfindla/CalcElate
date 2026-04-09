/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY - 11/89 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/******       CONTROL SECTION - THIS SECTION CONTROLS ALL OF THE        ******/
/******       INTERPRETER COMPONENTS. IT INVOKES THE PARSING SECTION    ******/
/******       WHICH INVOKES THE REST OF THE INTERPRETER. THIS SECTION   ******/
/******       ALSO RUNS THE COMMAND LINE ARGUMENT SWITCHES WHICH CAN    ******/
/******       BE USER CONFIGURED. IT ALSO CONTAINS ALL THE ERROR MSG    ******/
/******       ROUTINES, THE COMMAND LINE INTERPRETER, FILE BUFFERING    ******/
/******       ROUTINES, HELP AND REGISTRATION ROUTINES.                 ******/
/*****************************************************************************/

	/* THE ANSI C ".H" FILES ARE BETWEEN THE <> BRACKETS     */
	/* ALL PROGRAM ".H" FILES ARE BETWEEN THE "" BRACKETS    */

#include <stdio.h>
#include <string.h>
#include <conio.h>
#include "STRUCT.H"              /* STRUCTURES USED BY HASH TABLE            */
#include "COMMON.H"              /* CONTAINS ALL OF THE COMMON VARS          */
#include "RESERVED.H"            /* RESERVED WORD LIST                       */

extern int keypressed(void);
extern void parse( FILE *strm);

/*****************************************************************************/
/****  function display_header - This function prints out info header.    ****/
/*****************************************************************************/

void display_header(void)
{
int inc;
cls();
cursor(-1);
printf("\n          \xD5");
for ( inc = 0; inc < 56; inc++, printf("\xCD"));
printf("\xB8");
printf("\n          \xB3  CalcElate 1.1   (C) Copyright 1990   Brian R. Findlay \xB3");
printf("\n          \xB3     A Mathematics Interpreter  -  1990 - Rev %s      \xB3",
		      REVISION);
printf("\n          \xC6");
for ( inc = 0; inc < 56; inc++, printf("\xCD"));
printf("\xB5");
printf("\n          \xB3   USE:    \x18,   \x19,    Home,   End,   <esc> To Exit      \xB3");
printf("\n          \xB3        <ins> To Insert,   <del> To Delete              \xB3");
printf("\n          \xB3        <ctrl> Y To Erase line,   <F1> For Help.        \xB3");
printf("\n          \xD4");
for ( inc = 0; inc < 56; inc++, printf("\xCD"));
printf("\xBE");
cursor(0);
}

/*****************************************************************************/
/****  function display_find - This function prints out help info in a    ****/
/****  somewhat useable format.                                           ****/
/*****************************************************************************/

void display_find(struct SYMTABLE *fnd)
{
struct MACRO *mac;
int inc;

if(fnd)
  {
  switch(fnd->token)
	{
	case IDENTIFIER :
			  if(fnd->attrib & _WRITE)
				{
				if(fnd->comment)
					     printf("\n   %s -> %s",
					     fnd->symbol, fnd->comment);
				printf("\n   Variable %s = %G -> %s\n",
				fnd->symbol, fnd->fval, fnd->comment);
				}
			    else if ((fnd->attrib & _INIT)&&
				     (fnd->attrib & _READ))
				{
				if(fnd->comment)
					     printf("\n   %s -> %s",
					     fnd->symbol, fnd->comment);
				printf("\n   Constant %s = %G\n",
				fnd->symbol, fnd->fval);
				}
			   else if ((fnd->attrib ^ _INIT)&&
				    (fnd->attrib ^ _READ)&&
				    (fnd->attrib ^ _WRITE))
			      {
			       printf("\n   Symbol %s Entered But Undefined.\n"
			       , fnd->symbol);
			       }
			  break;
       case TK_MACRO_ID : if(fnd->comment) printf("\n   %s -> %s",
					     fnd->symbol, fnd->comment);
			  printf("\n   Macro %s(", fnd->symbol);
			  mac = fnd->macro;
			  for(inc = 0; inc < fnd->macro_args; inc++)
			     {
			     printf("%s",mac->arg);
			     mac = mac->next_arg;
			     if(mac) printf(", ");
			     }
			  printf(")\n");
			  break;
	default         : if((fnd->token > 0X7fff)&&(fnd->token != TK_NOT))
				 printf("\n   Function %s(<arg>) - %s\n",
					    fnd->symbol, fnd->comment);
			     else
				 printf("\n   Operator %s - %s\n",
					    fnd->symbol, fnd->comment);
			  break;
	}

  }



}

/*****************************************************************************/
/****  function help - This function performs a string search through     ****/
/****  every entry in the hash table looking for a match. Wild cards are  ****/
/****  ok to use.                                                         ****/
/*****************************************************************************/

void helpfind( char *str)
{
struct SYMTABLE *fnd;
char test;
int found = 0;
int inc;

if(str[0] != '\x1A')
    {
    str = strupr(str);
    for(inc = 0; ((str[inc])&&(str[inc] != '\x1A')); inc++);
    str[inc] = '\0';
    fnd = search(HASH, str);
    if(!fnd)
	printf("\n\n   ..... Sorry, No Primary Reference Found On %s .....\n",
	       str);
    else
       {
       printf("\n");
       display_find(fnd);
       }

    printf("\n   >>>>>>>> Search For All Occurences ");
    printf("Of %s In Memory ? (Y/n) <<<<<<<<\n", str);
    test = getch();
    if((test == 'N')||(test == 'n')) return;
    printf("\n   ...... Searching For All Occurrences Of %s In Memory ......\n",
									str);
    fnd = string_search_hash(HASH, NULL);
    fnd = string_search_hash(HASH, str);
    while((fnd)&&(!keypressed()))
	{
	found = 1;
	display_find(fnd);
	fnd = string_search_hash(HASH, str);
	}

    if(!found)
	printf("\n   \\\\\\\\   Sorry, No Reference Found On %s ////\n", str);
    }
else
    {
    set_pos(0,0);
    display_header();
    cursor(-1);
    set_pos(7,10);
    printf(">> SELECT NUMBER BELOW - OR ANY OTHER KEY TO RETURN TO EDITOR <<");
    set_pos(10, 12);
    printf("<1> REGISTRATION  <2> OPERATOR PRECEDENCE  <3> FUNCTIONS");
    test = getch();
    cls();
    switch(test)
	{
	case '1': regis1();
		  break;
	case '2': help1();
		  break;
	case '3': help2();
		  getch();
		  cls();
		  help3();
		  break;
	default : return;
	};
    test = getch();
    if(test == '\0')
	   getch();
    cls();
    cursor(0);
    }

}

/*****************************************************************************/
/*** Function lineditor - This function places CalcElate into a line       ***/
/*** editor/interpreter mode.                                              ***/
/*****************************************************************************/

void lineditor(void)
{
FILE *one;
char str[160], *pntr;
unsigned retval = 1;
int inhibit = 0;
int inc;

str[0] = 0x1A;
one = tmpfile();
fprintf(one," ");
rewind(one);
display_header();

if(OUTFILE == stdout) OUTFILE = NULL;           /* SILENTS THE ECHOED OUTPUT */

while (retval)
   {
   set_pos(1,24);
   printf(": ");
   retval = scrnscanf(75,"%[^\r]", str);
   strcat(str,"\x1A");
   switch (retval)
	{
	case '\0': return;
	case 0xF1   : helpfind(str);
		      inhibit = 1;
		      break;                               /* HELP KEY F1    */
	case '\x50' : pntr = rotate_editor_ringbuff(1);    /* FWD RINGBUFFER */
		   set_pos(1,24);
		   if(pntr) printf(": %s", pntr);
		   cursor(-1);
		   for( inc=(75 - strlen(pntr)); inc > 0; inc--, printf(" "));
		   cursor(0);
		   inhibit = 1;
		   break;
	case '\x48' : pntr = rotate_editor_ringbuff(-1);   /* REV RINGBUFFER */
		   set_pos(1,24);
		   if(pntr)printf(": %s", pntr);
		   cursor(-1);
		   for( inc=(75 - strlen(pntr)); inc > 0; inc--, printf(" "));
		   cursor(0);
		   inhibit = 1;
		   break;
	default  : if(str[0] != 0x1A)
			{
			if(retval != 256) ins_editor_ringbuff(str);
			inhibit = 0;
			}
		   break;
	}

   if(!inhibit)
	{
	fprintf(one,"%s",str);
	rewind(one);
	parse(one);                     /* SENT IT TO THE INPUT INTERPRETER  */
	if(DONE) return;
	COLUMN = 1;
	LAST_COLUMN = 0;
	printf("\n");
	rewind(one);
	}
   str[0] = '\0';
   };


}

/*****************************************************************************/
/********************************* FINIS *************************************/
/*****************************************************************************/
