/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY -  4/90 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/******       PARSING SECTION - THIS FILE CONTAINS A RECURSIVE          ******/
/******       DESCENT PARSER. IT BUILDS A AST (Abstract Syntax Tree)    ******/
/******       THAT IS A REPRESENTATION OF THE INPUT SOURCE CODE.        ******/
/******       THE PARSER ALSO INVOKES THE SEMANTIC ANALIZER/INTERPRETER ******/
/******       FOR EACH STATEMENT SO THAT THE INPUT IS COMPLETELY        ******/
/******       RESOLVED STATEMENT BY STATEMENT, RATHER THAN PROCESSING   ******/
/******       THE ENTIRE INPUT INTO AN AST AND THEN PROCESSING IT.      ******/
/*****************************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>
#include "reserved.h"     /* CONTAINS TOKEN NUMBERS                          */
#include "common.h"       /* INCLUDES ALL OF THE GLOBAL VARS AND FUNCTIONS   */
#include "parser.h"       /* PARSER TREE TOKENS                              */
#include "struct.h"       /* STRUCTURES USED IN TREE                         */

extern void walk_tree(struct cdr *);
extern void delete_tree(struct cdr *);
extern int delete(struct SYMTABLE **table[], char *symbol);

struct SYMTABLE *CUR;     /* CURRENT TOKEN BEING ANALIZED                    */
struct cdr *CU;           /* POINTER TO TOP OF ABSTRACT SYNTACTS TREE        */
struct cdr *HOOK = NULL;  /* POINTER USED TO MAKE AST FROM LEFT TO RIGHT     */
			  /* GLOBAL THAT DEFINES WHAT MODE (RAD,DEG,GRAD) OF */
			  /* CONVERSION FOR ALL TRIG FUNCS. DEFAULT DEGREES  */
double TRIG_CONV = 180/3.14159265358979323846;
char *PRT_PREC;           /* THE GLOBAL STRING POINTER USED FOR PRINTING     */
int WALK_FLAG = 0;        /* TELLS FUNC statement IF AST has been WALKED     */
unsigned LAST_LINE = 0;   /* USED TO DECTECT FATAL RECURSION ERRORS          */
unsigned LAST_COLUMN = 0; /* USED TO DETECT FATAL RECURSION ERRORS           */
unsigned NEGATE_NEXT = 0; /* USED TO RESOLVE MULTIPLE + & - SIGNS            */
unsigned LAST_OPERATION=0;/* USED TO SPECIFY LAST OPERATION                  */
int DECLARING_MACRO = 0;  /* != ZERO WHEN A MACRO DEFINITION IS OCCURING     */
int DONE = 0;             /* EXIT PROGRAM WHEN NON ZERO, SET BY QUIT & EXIT  */


/*****************************************************************************/
/***   FUNCTION line_whizzer() - This function is called when an error is  ***/
/***   encountered with the current line which is being read. The rest of  ***/
/***   the line is trashed until the first token for the next line is      ***/
/***   present to be read.                                                 ***/
/*****************************************************************************/

void line_whizzer(FILE *strm)
{
int cur_line = CUR->line;
int col, lin;

lin = CUR->line;
col = CUR->column;

while (( cur_line >= CUR->line)&&(CUR->token != TK_EOF))
	{
	lexical(strm);
	}

CUR->line = lin;
CUR->column = col;

}

/*****************************************************************************/
/***  FUNCTION token_scope - This function takes the value of the global   ***/
/***  struct cdr CUR and copies it into another struc and pushes it onto   ***/
/***  a stack. When POPPED, the function copies the struct popped back     ***/
/***  into struct cdr CUR. To push: token_scope(CUR);                      ***/
/***  To pop: token_scope(NULL);                                           ***/
/***  THIS FUNCTION ONLY TO BE USED WHEN PROCESSING ANOTHER FILE THROUGH   ***/
/***  LEX AND PARSER.                                                      ***/
/*****************************************************************************/

void token_scope(struct SYMTABLE *p)
{
extern void *duplicate(int, void*);       /* FUNCTION IN FILE SEMANTIC.C     */
extern void *token_stack(void *);         /* FUNCTION IN FILE STACK.C        */
struct SYMTABLE *s;
char *str;

if(p)                                     /* PUSH THE "CUR" STRUCT ON STACK  */
   {
   s = duplicate(sizeof(struct SYMTABLE), CUR);
   s->symbol = (char *)calloc(120, sizeof(char));
   strcpy(s->symbol, CUR->symbol);
   token_stack(s);                        /* PUSH "CUR" ONTO STACK           */
   LINE = 1;                              /* RESET LINE AND COLUMN NUMBER    */
   COLUMN = 1;                            /* FOR NEXT FILE TO BE PROCESSED   */
   LAST_LINE = -1;                        /* SET THE RECURSIVE TEST FLAGS    */
   LAST_COLUMN = -1;                      /* TO IMPOSSIBLE VALUES            */
   }
 else                                     /* POP OFF STACK                   */
   {
   s = token_stack(NULL);                 /* POP IT OFF AND COPY TO CUR      */
   str = CUR->symbol;                     /* HEY BUD, HOLD THIS STRING A SEC */
   memcpy(CUR, s, sizeof(struct SYMTABLE));
   LINE = s->line;                        /* RESTORE CURRENT FILE LINE AND   */
   COLUMN = s->line;                      /* COLUMN NUMBERS                  */
   CUR->symbol = str;                     /* HAND IT BACK                    */
   strcpy(CUR->symbol, s->symbol);
   free(s->symbol);                       /* FREE ALL OF IT, IT'S FINISHED   */
   free(s);
   LAST_LINE = -1;                        /* SET THE RECURSIVE TEST FLAGS    */
   LAST_COLUMN = -1;                      /* TO IMPOSSIBLE VALUES            */
   }
}

/*****************************************************************************/
/***  FUNCTION recursion_test - This function tests to see if the program  ***/
/***  is running in a fatal recursive loop. If it is it trashes the        ***/
/***  current line and issues an error. Func rets 0 if ok, else 1.         ***/
/*****************************************************************************/

int recursion_test(FILE *strm)
{
if((LAST_LINE == CUR->line)&&(LAST_COLUMN == CUR->column)
	&&(CUR->token != TK_EOF))
	{
	syntax_err(ERRFILE, 20);           /* FLAG ERROR                     */
	line_whizzer(strm);                /* TRASH REST OF LINE             */
	return(1);
	}
     else
	{                                  /* SET TO TEST CURRENT TOKEN      */
	LAST_LINE = CUR->line;
	LAST_COLUMN = CUR->column;
	return(0);
	}
}

/*****************************************************************************/
/***  FUNCTION match() - This function does a comparison and gets the next ***/
/***  token into *CUR.                                                     ***/
/*****************************************************************************/

int match(unsigned test, FILE *strm, int syntax, int error)
{

switch(CUR->token)                      /* SET HERE AND IN THE MATH FUNCTION */
	{
	case EXPONENT :
	case MULTIPLY :
	case DIVIDE   :
	case TK_ROOT  :
	case TK_AND   :
	case TK_OR    :
	case TK_NOR   :
	case TK_NAND  :
	case TK_XNOR  :
	case TK_XOR   : LAST_OPERATION = TERM; break;
	default       : LAST_OPERATION = 0; break;
	};

if(CUR->token == test)
	{
	lexical(strm);
	CUR = &TOKEN;
	return(1);
	}
    else
	{
	if(error)
		{
		if(CUR->token == TK_EOF)
			{
			syntax_err(ERRFILE, syntax);
			syntax_err(ERRFILE,11);
			flushall();
			}
		     else
			{
			line_whizzer(strm);
			syntax_err(ERRFILE, syntax);
			return(0);
			}
		}
	    else
		{
		return(0);
		}
	return(0);
	}
}
/*****************************************************************************/
/***  FUNCTION get_cdr() - This function allocates a structure of CDR      ***/
/***  IT returns a pointer to the structure to the caller.                 ***/
/*****************************************************************************/

struct cdr *get_cdr(void)
{
struct cdr *p;

p = (struct cdr *) malloc(sizeof (struct cdr));
if(p == NULL)
	sys_err(ERRFILE, 3);
p->line = CUR->line;
p->column = CUR->column;
p->prod = CUR->token;
p->attrib = CUR->attrib;
if(NEGATE_NEXT)                   /* NEGATE_NEXT set by resolve_plus_minus() */
	{
	p->attrib |= _NEGATE;
	NEGATE_NEXT = 0;
	}
p->symbol = get_str(CUR->symbol);
return(p);
}

/*****************************************************************************/
/***** FUNCTION misc_literal - This function creates a struct that will   ****/
/***** be resolved by the semantic analizer.                              ****/
/***** functions resolved here are PROMPT'';, PREC'';.                    ****/
/*****************************************************************************/

struct cdr *misc_literal(FILE *strm, unsigned operation)
{
struct cdr *p;
int reqd;

p = get_cdr();
p->prod = MISC;
p->u.odd.operation = operation;

switch (operation)
    {
    case TK_PROMPT : reqd = 0;
		     break;
    case TK_PREC   : reqd = 1;
		     break;
    default        : reqd = 1;
		     break;
    };

match(operation, strm, 20, REQ);

if(CUR->token == LITERAL)
	p->u.odd.str = get_str(CUR->symbol);
     else
	p->u.odd.str = NULL;

if(reqd)
	match(LITERAL, strm, 29, REQ);
      else
	match(LITERAL, strm, 29, OPT);

p->u.odd.code = NULL;
match(SEMICOLON, strm, 28, OPT);
return(p);
}

/*****************************************************************************/
/***** FUNCTION misc_make - This function creats a structure for several  ****/
/***** functions that will be resolved in the semantic analizer.          ****/
/***** functs resolved here are, CLS;, DEG;, RAD;,GRAD;, RTRIG;, & RPREC; ****/
/*****************************************************************************/

struct cdr *misc_make(FILE *strm, unsigned operation)
{
struct cdr *p;

p = get_cdr();
p->prod= MISC;
p->u.odd.operation = operation;
match(operation, strm, 20, REQ);
p->u.odd.str = NULL;
p->u.odd.code = NULL;
match(SEMICOLON, strm, 28, OPT);
return(p);
}

/*****************************************************************************/
/***** FUNCTION _include - this function opens the include file(s) and   *****/
/***** reads in and processes the data in the same manner as a regular   *****/
/***** file except that the output stream is directed at a NULL device.  *****/
/***** any calls from inside the include file to other include files is  *****/
/***** not allowed and an error message is echoed.  Static is_include    *****/
/***** is used to determine if an include file is currently being        *****/
/***** processed.                                                        *****/
/*****************************************************************************/

void x_include(FILE *strm)
{
extern void push_file(unsigned, void *);
extern void *pop_file(unsigned);
extern struct cdr *compilation_unit(FILE *);
static int is_include = 0;
FILE *new_input;
char *file_nm;


if(is_include)     /* IF IT TESTS TRUE, AN INCLUDE FILE HAS BEEN CALLED FROM */
	{          /* AN INCLUDE FILE, AND THAT'S NOT ALLOWED                */
	syntax_err(ERRFILE, 24);
	return;
	}

is_include = 1;                       /* SET STATIC FLAG FOR RECURSIVE CALLS */

match( TK_INCLUDE, strm, 8, REQ);

if(CUR->token != LITERAL)             /* CHECK IT BUT DON'T MATCH, NEED INFO */
      {
      match( LITERAL, strm, 29, REQ);
      return;
      }

if(CUR->attrib & _LOCAL)
	{
	file_nm = CUR->symbol;
	new_input = fopen(CUR->symbol, "rb");   /* OPEN LOCAL INCLUDE FILE   */
	if(new_input)
		{
		copy_file(new_input);           /* BUFFER THE ENTIRE FILE    */
		if(!COMMANDLINE)
		     {
		     printf("\n                   ");
		     printf("LOADING:  %s", CUR->symbol);
		     }
		}
	}
     else
	{
	file_nm = search_path(CUR->symbol);     /* SEARCH DIR PATH FOR FILE  */
	if(file_nm)
	    {
	    new_input = fopen(file_nm, "rb");   /* OPEN DISTANT INCLUDE FILE */
	    if(new_input)
	       {
	       copy_file(new_input);            /* BUFFER THE ENTIRE FILE    */
	       if(!COMMANDLINE)
		     {
		     printf("\n                   ");
		     printf("LOADING:  %s", CUR->symbol);
		     }
	       }
	    }
	 else
	    new_input = NULL;
	}

push_file( 1, get_str(IN_FILE));     /* PUSH FILE NAME ONTO STACK 1          */
push_file( 2, INFILE);               /* PUSH FILE PNTR ONTO STACK 2          */
IN_FILE = get_str(file_nm);

if(!new_input)                       /* TEST TO SEE IF OPENED OK.            */
	{
	sys_err(ERRFILE, 5);         /* ERROR AND RETURN IF NOT.             */
	INFILE = pop_file(2);        /* POP FILE POINTER OFF STACK 1         */
	free(IN_FILE);               /* FREE THE MALLOC'ED STRING            */
	IN_FILE = pop_file(1);       /* POP FILE NAME OFF OF STACK 2         */
	return;
	}

match(LITERAL, strm, 29, REQ);
push_file(3, OUTFILE);               /* PUSH OUTPUT FILE ONTO STACK 3        */
OUTFILE = NULL;                      /* WRITE ALL TO NULL FILE               */
token_scope(CUR);                    /* SAVE THE CURRENT TOKEN               */
lexical(new_input);                  /* QUE UP PARSER ON FIRST TOKEN         */
compilation_unit(new_input);         /* PARSE THE FILE                       */
fclose(new_input);                   /* DUMP EXCESS BAGGAGE OF INCLUDE FILE  */
token_scope(NULL);                   /* RESTORE THE PREVIOUS "CUR" TOKEN     */
OUTFILE = pop_file(3);               /* RESTORE PREVIOUS OUTPUT FILE PNTR    */
INFILE = pop_file(2);                /* RESTORE THE INPUT FILE               */
free(IN_FILE);                       /* FREE THE MALLOC'ED STRING            */
IN_FILE = pop_file(1);               /* POP FILE NAME OFF OF STACK           */
match( SEMICOLON, strm, 28, OPT);    /* TEST FOR ";" AT END. #include "dog"; */
is_include = 0;                      /* SET FALSE FOR NEXT INCLUDE FILE      */
WALK_FLAG = 1;                       /* DON'T WALK TREE ON RETURN TO CALLER  */
}

/*****************************************************************************/
/***** FUNCTION get_macro_struct - This function gets a MACRO struct and  ****/
/***** NULLs or fills the fields as necessary.                            ****/
/*****************************************************************************/

struct MACRO *get_macro_struct(void)
{
struct MACRO *p;
p = (struct MACRO *)malloc(sizeof(struct MACRO));

if(!p)
  {
  sys_err( ERRFILE, 6);
  exit(1);
  }
else
  {
  p->next_arg = NULL;
  p->arg = NULL;
  p->used = NULL;
  p->used_next = NULL;
  p->arg_stack = NULL;
  return(p);
  }
return(NULL);
}

/*****************************************************************************/
/***** FUNCTION macro - This function resolves all macro definitions      ****/
/***** and makes the varible assignments as necessary.                    ****/
/***** void pointer mac_express in struct SYMTABLE has a dual purpose;    ****/
/***** In the macro identifier it is used as a pointer to the macro       ****/
/***** expression, with the macro args, it is a pointer to the macro id   ****/
/***** structure.                                                         ****/
/*****************************************************************************/

void macro(FILE *strm)
{
extern struct cdr *expression(FILE *);
struct SYMTABLE *s, *d;
struct MACRO *last_arg;
char *description;
int abort = 0;
int first = 1;

match (TK_MACRO, strm, 20, REQ);

if(CUR->token == LITERAL)
     description = get_str(CUR->symbol);
  else
     description = NULL;

match(LITERAL, strm, 20, OPT);

    /* MAKE SURE YOU HAVE AN IDENTIFER THAT HASN'T BEEN PREVIOUSLY DEFINED */

if((CUR->token == IDENTIFIER)&&(CUR->attrib ^ _INIT))
	{
	s =  search(HASH, CUR->symbol);
	s->token = TK_MACRO_ID;
	match( IDENTIFIER, strm, 8, REQ);
	s->comment = description;
	}
     else
	{
	free(description);
	line_whizzer(strm);
	syntax_err(ERRFILE, 8);
	return;
	}

DECLARING_MACRO = 1;           /* SET FLAG TRUE FOR PARSING MACRO EXPRESSION */
match(LEFT_PAREN, strm, 12, REQ);

   /* MAKE LINKED LIST OF MACRO ARGUMENTS THAT THAT CAN BE ACCESSED FROM     */
   /* THE MACRO IDENTIFIER STRUCTURE. ALSO HOW MANY ARGS FOLLOW THE MACRO_ID */

while((CUR->token != RIGHT_PAREN)&&(!abort))
     {
     if(CUR->token == IDENTIFIER)
	{
	if(first)
		{
		s->macro = get_macro_struct();
		s->macro->arg = get_str(CUR->symbol);
		d = search(HASH, CUR->symbol);
		match(IDENTIFIER, strm, 8, REQ);
		d->token = TK_MACRO_ARG;
		d->mac_express = s;
		macro_stack(d);
		match( COMMA, strm, 18, OPT);
		last_arg = s->macro;
		first = 0;
		}
	      else
		{
		last_arg->next_arg = get_macro_struct();
		last_arg->next_arg->arg = get_str(CUR->symbol);
		last_arg = last_arg->next_arg;
		d = search(HASH, CUR->symbol);
		match(IDENTIFIER, strm, 8, REQ);
		d->token = TK_MACRO_ARG;
		d->mac_express = s;
		macro_stack(d);
		match( COMMA, strm, 18, OPT);
		}
	s->macro_args++;
	}
     else
	{
	match(IDENTIFIER, strm, 8, REQ);
	abort++;
	}
     }

if(!abort)
	{
	match(RIGHT_PAREN, strm, 13, REQ);
	s->mac_express = expression(strm);     /* PARSE EXPRESS FOLLOWING */
	match(SEMICOLON, strm, 28, REQ);       /* FIND THE END.           */
	}
     else
       {
	s->token = IDENTIFIER;
	s->attrib = 0;
	free(s->macro);
	free(s->comment);
       }

	   /* DELETE ALL THE ENTRIES ON THE MACRO STACK  FROM THE HASH TABLE */
	   /* SO THAT THE MACRO ARGS CAN BE USED AGAIN AS SOMETHING ELSE.    */

d = macro_stack(NULL);
while(d)
     {
     delete(HASH, d->symbol);
     d = macro_stack(NULL);
     }
DECLARING_MACRO = 0;                   /* SET FLAG FALSE FOR FUTURE PARSING  */
}

/*****************************************************************************/
/***** FUNCTION preprocessor - This function resolves all the processes   ****/
/***** that are predefined with the POUND "#" sign.                       ****/
/*****************************************************************************/

void preprocessor(FILE *strm)
{
extern struct cdr *object(FILE *strm);
extern struct cdr *expression(FILE *strm);
struct cdr *p, *e;
struct SYMTABLE *ex;
struct EVAL *s;
char *description;

match( POUND, strm, 8, REQ);
switch(CUR->token)
	{
	case TK_MACRO   : macro(strm);
			  WALK_FLAG = 1;
			  break;
	case TK_INCLUDE : x_include(strm);
			  break;
	case TK_OUTOFF  : match(TK_OUTOFF, strm, 20, REQ);
			  push_file(4, OUTFILE);
			  match(SEMICOLON, strm, 28, OPT);
			  OUTFILE = NULL;
			  WALK_FLAG = 1;
			  break;
	case TK_OUTON   : OUTFILE = pop_file(4);
			  fprintf(OUTFILE,"\n#");             /* COSMETICS   */
                          match(TK_OUTON, strm, 20, REQ);
			  match(SEMICOLON, strm, 28, OPT);
			  WALK_FLAG = 1;
			  break;
	case TK_CONST   : match(TK_CONST, strm, 20, REQ);
			  if(CUR->token == LITERAL)
			     description = get_str(CUR->symbol);
			  else
			     description = NULL;
			  match(LITERAL, strm, 20, OPT);
			  p = object(strm);
			  e = expression(strm);
			  walk_tree(e);
			  s = pop();
			  ex = search(HASH, p->u.o.symbol);
			  ex->comment = description;
			  ex->fval = s->fval;
			  ex->attrib |= _READ + _INIT;
			  match(SEMICOLON, strm, 28, REQ);
			  WALK_FLAG = 1;
			  break;
	default         : match(SEMICOLON, strm, 28, REQ);
			  break;
	};

}

/*****************************************************************************/
/***** FUNCTION postfix - this function resolves all the postfix         *****/
/***** notation used by; floats, ints, objects, expressions, and         *****/
/***** the math functions. The postfix operation are: CAT! (factorial),  *****/
/***** CAT**3 (POWER).                                                   *****/
/*****************************************************************************/
/*** !!!!!!! NOTE: THIS FUNCTION LEAVES DANGLING POINTERS ON ERROR, FIX. *****/
/*****************************************************************************/

unsigned postfix(FILE *strm, struct cdr **p, unsigned allowed, unsigned token)
{
extern struct cdr *factor(FILE *);
unsigned test;


switch (token)             /* MATCH THE TOKEN WITH THE BITWISE OPERATOR  */
	{
	case TK_FACT  : test = _FACT; break;
	case EXPONENT : test = _EXP;
			break;
	default       : test = 0; break;
	}

if(allowed & test)              /* IF A LEGAL POSTFIX OPERATION WAS SELECTED */
	{
	if(match( TK_FACT, strm, 4, OPT))
	    {
	    *p = NULL;
	    }
	else
	    {
	    match(CUR->token, strm, 4, REQ);
		*p = factor(strm);
	    }
	return(token);
	}
     else                     /* ELSE NO POSTFIX OR ILLEGAL POSTFIX SELECTED */
	{
	if(test)              /* IF AN ILLEGAL POSTFIX SELECTED              */
	  {
	  *p = NULL;
	  if(test == _FACT)
		{
		match(TK_FACT, strm, 4, REQ);
		syntax_err(ERRFILE, 32);
		return(NOP);
		}

	  if(test == _EXP)
		{
		match(EXPONENT, strm, 4, REQ);
		syntax_err(ERRFILE, 34);
		*p = factor(strm);          /* COLLECT THE REST OF THE TRASH */
		return(NOP);
		}

	  }                  /* ELSE NO POSTFIX WAS SELECTED                 */
       else
	 *p = NULL;
	return(NOP);
	}
}

/*****************************************************************************/
/***  FUNCTION object()  - This function resolves identifiers and          ***/
/***  returns a pointer to the identifier structure.                       ***/
/*****************************************************************************/

struct cdr *object(FILE *strm)
{
extern struct cdr *factor(FILE *);
struct cdr *p;

p = get_cdr();
p->prod = OBJECT;
p->u.o.symbol = get_str(CUR->symbol);
p->u.o.id_number = CUR->id;
if(CUR->token != TK_CORELEFT)
	match( IDENTIFIER, strm, 8, REQ);
    else
	{
	match( TK_CORELEFT, strm, 8, REQ);
	p->prod = TK_CORELEFT;
	}

p->u.o.op2 = postfix(strm, &p->u.o.exponent, _FACT | _EXP, CUR->token);

return(p);
}

/*****************************************************************************/
/***  FUNCTION number - This function builds the AST for INTS and FLTS.    ***/
/*****************************************************************************/

struct cdr *number(FILE *strm)
{
struct cdr *p;

p = get_cdr();
p->prod = CUR->token;
p->u.n.i = CUR->ival;
p->u.n.f = CUR->fval;
match(CUR->token, strm, 14, REQ);
p->u.n.op2 = postfix(strm, &p->u.n.exponent, _FACT | _EXP, CUR->token);
return(p);
}

/*****************************************************************************/
/***  FUNCTION get - This function gets an input from the stdin and puts   ***/
/***  puts the expression entered from the stdin into the equation when    ***/
/***  used like this:  "2 + 3 - get() =". When used like this:             ***/
/***  "2 - 3 + get("ENTER NUM: ") =" the func gets the expres from the     ***/
/***  stdin, resolves it, places the value into the equation. Any literal  ***/
/***  within the parens will be echoed to the stdout.  PARENS REQUIRED.    ***/
/*****************************************************************************/

struct cdr *get(FILE *strm)
{
extern struct cdr *expression(FILE *);
struct cdr *exp, *t;
struct EVAL *e;
FILE *temp, *outfile;
char cmdline[80];
char let;
int inc;

match(TK_GET, strm, 4, REQ);
exp = get_cdr();

if(DECLARING_MACRO)
    {
    exp->prod = TK_GET;               /* USE OBJECT STRUCT FOR LATER GET */
    exp->u.o.op2=postfix(strm, &exp->u.o.exponent, _FACT| _EXP,CUR->token);
    match(LEFT_PAREN, strm, 12, REQ);
    if(CUR->token == LITERAL)
	{
	exp->u.o.symbol = get_str(CUR->symbol);
	}
     else
	{
	exp->u.o.symbol = get_str("ENTER : ");
	}
    match(LITERAL, strm, 29, OPT);           /* WAS REQUIRED CHANGED 7/90 */
    match(RIGHT_PAREN, strm, 13, REQ);
    return(exp);
    }

exp->prod = FLOAT;
exp->u.n.op2 =postfix(strm, &exp->u.n.exponent, _FACT| _EXP,CUR->token);

outfile = OUTFILE;
push_file(5, OUTFILE);            /* PUSH OUTPUT FILE POINTER ONTO STACK #5  */
match(LEFT_PAREN, strm, 12, REQ);
OUTFILE = NULL;                   /* WRITE OUTPUT TO NULL FILE               */
if(CUR->token == LITERAL)
	{
	if(!COMMANDLINE)              /* IF INPUT NOT FROM THE COMMAND LINE  */
		{                     /* IF THE OUTPUT FILE ISN'T CRT, PRINT */
		if((outfile != stdout)&&(outfile != NULL))
		    {
		    fprintf(outfile,"\"%s\"", CUR->symbol);
		    printf("\n");     /* PRINT CRLF BEFORE IT GOES TO CRT    */
		    }
		}
	printf(" %s", CUR->symbol);   /* PRINT THE LITERAL TO CRT            */
	match(LITERAL, strm, 29, REQ);
	}
     else
	{
	printf(" ENTER: ");
	};


temp = tmpfile();                          /* OPEN A FILE TO PROCESS INPUT  */
push_file(7, temp);                        /* PUSH FILE *TEMP ONTO STACK #7 */

for(inc = 0, cmdline[inc] = getche(); cmdline[inc] != '\r'; )
    {
    let = getch();
    if(let == 0x08)
       {
       if(inc >= 0)
	    {
	    inc--;
	    printf("%c", let);
	    printf(" ");
	    printf("%c", let);
	    }
       }
    else
       {
       cmdline[++inc] = let;
       if(let != '\r') printf("%c", let);
       }
    }

cmdline[inc] = '\0';
fprintf(temp,"%s", cmdline);
if(outfile != stdout)                  /* IF THE OUTPUT FILE ISN'T CRT,      */
    fprintf(outfile,"%s", cmdline);    /* PRINT THE INPUT TO THAT FILE.      */
rewind(temp);
token_scope(CUR);                 /* SAVE THE CURRENT TOKEN                  */
push_file(6, INFILE);             /* PUSH INPUT FILE POINTER ONTO STACK #6   */
lexical(temp);
t = expression(temp);
walk_tree(t);
e = pop();
temp = pop_file(7);                  /* POP FILE *TEMP OFF OF STACK #7       */
fclose(temp);                        /* SO IT CAN BE DISPOSED OF             */
exp->u.n.f = e->fval;
free(e);

INFILE = pop_file(6);                /* POP INPUT *FILE PNTR OFF OF STACK #6 */
token_scope(NULL);                   /* RESTORE THE CURRENT TOKEN            */

if(CUR->token == RIGHT_PAREN)
	{
	fprintf(outfile,")");
	}
OUTFILE = pop_file(5);        /* POP PREVIOUS OUTPUT FILE PNTR FROM STACK #5 */
match(RIGHT_PAREN, strm, 13, REQ);
return(exp);
}

/*****************************************************************************/
/***  FUNCTION macro_id - This  funct resolves all of the AST building     ***/
/***  needed in construction of the macro (after macro is defined).        ***/
/***  This func is called when macro is encountered in expression.         ***/
/*****************************************************************************/

struct cdr *macro_id(FILE *strm)
{
extern void *macro_arg_stack( void *, void *);
extern struct cdr *expression(FILE *);
struct cdr *c, *ret;
struct SYMTABLE *t;
struct MACRO *m;
int cnt;

if(DECLARING_MACRO)               /* ILLEGAL IF MACRO USED IN DEFINING MACRO */
	{
	line_whizzer(strm);
	syntax_err(ERRFILE, 19);  /* TELL'EM WHAT YOU THINK OF THAT          */
	return(NULL);
	}

t = search(HASH, CUR->symbol);    /* LOOK UP PREVIOUSLY DEFINED MACRO        */
m = t->macro;                     /* GET THE POINTER TO MACRO ARGUMENT LIST  */

ret = get_cdr();                    /* GET STRUCT FOR AST WHEN MACRO CALLED  */
ret->u.f.express = t->mac_express;  /* GIVE IT THE PNTR TO THE MACRO EXPRESS */

match(TK_MACRO_ID, strm, 20, REQ);  /* YES! MACRO CAN BE POSTFIXED           */
ret->u.f.op2 = postfix(strm, &ret->u.f.exponent, _FACT | _EXP, CUR->token);
match(LEFT_PAREN, strm, 12, REQ);

for(cnt = 0; cnt < t->macro_args; cnt++)  /* PROCESS AS MANY ARGS AS DEFINED */
    {
    c = expression(strm);                 /* GET ARGUMENT EXPRESSION  AST    */
    if(c == NULL)
	match(EXPRESSION, strm, 21, REQ);
    macro_arg_stack(&(m->arg_stack), c);  /* STUFF IT ONTO STACK MAINTAINED  */
    m = m->next_arg;                      /* BY ARG LOCATED AT ARG STRUCT    */
    if(m)                                 /* IF THERE'S ANOTHR ARG GET COMMA */
       match(COMMA, strm, 18, REQ);
    }
match(RIGHT_PAREN, strm, 13, REQ);
return(ret);
}

/*****************************************************************************/
/***  FUNCTION macro_arg - This  funct substitutes a FLOAT struct for the  ***/
/***  macro args, and links the AST location used to the MACRO_ID struct.  ***/
/***  This function can only occur when the MACRO DEFINITION's expression  ***/
/***  is being parsed, at the end of the MACRO DEFINITION, all macro args  ***/
/***  are deleted from the hash table.  The resulting struct is part of    ***/
/***  the macro's AST. And not that of the general program being parsed.   ***/
/*****************************************************************************/

struct cdr *macro_arg(FILE *strm)
{
struct cdr *p;
struct SYMTABLE *h;
struct MACRO *m;


p = get_cdr();                                        /* MAKE IT A FACTOR    */
p->prod = FACTOR;

h = search(HASH, CUR->symbol);                        /* LOOK UP MACRO ARG   */
h = h->mac_express;                                   /* GET PARENT MACRO ID */
m = h->macro;

             /* FIND THE RIGHT ARG IN THE LINKED LIST */

while((strcmp(m->arg, CUR->symbol))&&(m->next_arg))
	m = m->next_arg;

    /* FIND THIS MACRO_ARG IN MACRO_ID ARG LIST AND GIVE IT A POINTER      */
    /* TO THIS STRUCT (p) SO IT KNOWS WHERE TO PLACE ARG EXPRESSIONS LATER */

while(m->used)
    {
    if(m->used_next)
         m = m->used_next;
      else
         m->used_next = get_macro_struct();
    }
m->used = p;
match(TK_MACRO_ARG, strm, 20, REQ);     /* NO, YOU CAN'T POSTFIX AN ARGUMENT */
p->u.f.op2 =postfix(strm, &p->u.f.exponent, _FACT | _EXP , CUR->token);
p->u.f.operation = EXPRESSION;
p->u.f.express = NULL;

return(p);
}

/*****************************************************************************/
/***  FUNCTION math - this function resolves all of the trig, log and      ***/
/***  other odd math functions AST's that are required by this program.    ***/
/***  All of these functions have tokens of 0X8000 or greater.             ***/
/*****************************************************************************/

struct cdr *math(FILE *strm)
{
struct cdr *factor(FILE *strm);
struct cdr *p;


p = get_cdr();
p->u.m.operation = CUR->token;
match(CUR->token, strm, 4, REQ);
p->prod = MATH;

   /****************************************/
   /*                2                   2 */
   /* POSTFIX FOR SIN (EXP) NOT SIN (EXP)  */
   /****************************************/

switch(p->u.m.operation)
	{
	case TK_SIN :
	case TK_COS :
	case TK_TAN :
	case TK_CSC :
	case TK_SEC :
	case TK_ASIN:
	case TK_ACOS:
	case TK_ATAN:
	case TK_ACOT:
	case TK_ASEC:
	case TK_ACSC:
	case TK_SINH:
	case TK_COSH:
	case TK_TANH:
	case TK_COTH:
	case TK_SECH:           /* FOR TRIG FUNCTIONS ONLY ALLOW EXP */
	case TK_CSCH:
		      p->u.m.op2 = postfix(strm, &p->u.m.exponent,
					       _EXP, CUR->token);
		      break;    /* FOR ALL OTHERS, ALL EXCEPT ROOT   */
	default     : p->u.m.op2 = postfix(strm, &p->u.m.exponent,
				      _FACT | _EXP , CUR->token);
		      break;
	}

		  /* IF INC() OR DEC() FUNCTION GET ONLY OBJECT */

if((p->u.m.operation == TK_INC)||(p->u.m.operation == TK_DEC))
   {
   if( match(LEFT_PAREN, strm, 0, OPT))
	{
	p->u.m.express = object(strm);
	match(RIGHT_PAREN, strm, 13, REQ);
	}
     else
	p->u.m.express = object(strm);
   }
else
   {
   LAST_OPERATION = TERM;
   p->u.m.express = factor(strm);
   }

if(p->u.m.express == NULL)
	{
	syntax_err(ERRFILE,21);
	free(p);
	WALK_FLAG = 1;
	return(NULL);
	}

return(p);
}

/*****************************************************************************/
/***  FUNCTION resolve_plus_minus - This func resolves singular or         ***/
/***  multiple "+" & "-" signs that succeed * / \ operation.               ***/
/*****************************************************************************/

void resolve_plus_minus(FILE *strm)
{
unsigned sign;
sign = CUR->token;

if(LAST_OPERATION != TERM)
	return;

match( CUR->token, strm, 4, REQ);    /* MUST COME AFTER TEST FOR TERM */

while((CUR->token == ADD)||(CUR->token == SUBTRACT))
	{
	if(((sign == ADD)&&(CUR->token == SUBTRACT))||
	   ((sign == SUBTRACT)&&(CUR->token == ADD)))
		sign = SUBTRACT;
	  else
		sign = ADD;
	match(CUR->token, strm, 4, REQ);
	}
if(sign == SUBTRACT) NEGATE_NEXT = 1;
}

/*****************************************************************************/
/***  FUNCTION Factor - This function is for the highest precidence level  ***/
/***  operators, any structure allocated here will be amoungst the first   ***/
/***  to be resolved in any given expression.                              ***/
/*****************************************************************************/

struct cdr *factor(FILE *strm)
{
extern struct cdr *expression(FILE *);
struct cdr *p;


recursion_test(strm);                                   /* ADDED ON VER 1.02 */

if((CUR->token == ADD)||(CUR->token == SUBTRACT))
	   resolve_plus_minus(strm);

if(CUR->token >= 0X8000)       /* THEN IT'S A MATH FUNCTION ie SIN, COS ETC. */
	return( math(strm));



switch(CUR->token)
   {
   case TK_MACRO_ID : p = macro_id(strm); break;
   case TK_MACRO_ARG: p = macro_arg(strm); break;
   case TK_GET      : p = get(strm); break;
   case LEFT_PAREN  : p = get_cdr();
		      p->prod = FACTOR;
		      p->u.f.operation = EXPRESSION;
		      match( LEFT_PAREN, strm, 12, REQ);
		      p->u.f.express = expression(strm);
		      if(!p->u.f.express)     /* IF THE EXPRESSION WAS EMPTY */
			  {
			  WALK_FLAG = 1;
			  syntax_err(ERRFILE, 27);
			  free(p);
			  match( RIGHT_PAREN, strm, 13, REQ);
			  return(NULL);
			  }
		      match( RIGHT_PAREN, strm, 13, REQ);
		      p->u.f.op2 = postfix(strm, &p->u.f.exponent,
				      _FACT | _EXP, CUR->token);
		      break;
   case INTEGER    :
   case FLOAT      :  p = number(strm);
		      break;
   case TK_CORELEFT:
   case IDENTIFIER :  p = object(strm);
		      break;
   default         :  p = NULL;      /* IF NO MATCH NULL OUT RETURNING PNTR! */
		      break;
   }

return(p);
}


/*****************************************************************************/
/***  FUNCTION bitwise - This function resolves all of the bitwise         ***/
/***  operators in building the AST (Abstract Syntacts Tree).              ***/
/***  It has the second highest precidence level.                          ***/
/*****************************************************************************/

struct cdr *bitwise(FILE *strm)
{
struct cdr *p, *d;

if(HOOK)           /* SEE IF PREVIOUS BITWISE STRUC WAS LEFT HANGING ON HOOK */
       {
       p = HOOK;
       HOOK = NULL;
       }
    else
	   p = factor(strm);

switch(CUR->token)
	{
	case TK_AND :
	case TK_OR  :
	case TK_NOR :
	case TK_NAND:
	case TK_XNOR:
	case TK_XOR : d = p;
		      p = get_cdr();
		      p->u.b.operation = CUR->token;
		      match(CUR->token, strm, 4, REQ);
		      p->prod = BIT;
		      p->u.b.express1 = d;
			  p->u.b.express2 = factor(strm);
		      HOOK = p;
		      return(bitwise(strm));
	}

return(p);
}

/*****************************************************************************/
/***  FUNCTION Term2 - This func has the third highest precidence level.   ***/
/***  It resolves all AST expressions dealing with the ROOT i.e. 2\4.      ***/
/*****************************************************************************/

struct cdr *term2(FILE *strm)
{
extern struct cdr *term(FILE *);
struct cdr *p, *d;

if(HOOK)             /* SEE IF PREVIOUS TERM2 STRUC WAS LEFT HANGING ON HOOK */
      {
      p = HOOK;
      HOOK = NULL;
      }
  else
      p = bitwise(strm);

if(CUR->token == TK_ROOT)
	{
	LAST_OPERATION = TERM;
	d = p;
	p = get_cdr();
	p->prod = TERM;
	p->u.t.factor = d;
	p->u.t.operation = CUR->token;
	match( TK_ROOT, strm, 4, REQ);
	p->u.t.term = bitwise(strm);
	HOOK = p;
	return(term2(strm));
	}

return(p);
}

/*****************************************************************************/
/***  FUNCTION Term - This function has the fourth highest precidence.     ***/
/***  It resolves all the AST expressions dealing with division.           ***/
/*****************************************************************************/

struct cdr *term1(FILE *strm)
{
extern struct cdr *term(FILE *);
struct cdr *p, *d;

if(HOOK)             /* SEE IF PREVIOUS TERM1 STRUC WAS LEFT HANGING ON HOOK */
     {
     p = HOOK;
     HOOK = NULL;
     }
  else
     p = term2(strm);

if(CUR->token == DIVIDE)
	{
	LAST_OPERATION = TERM;
	d = p;
	p = get_cdr();
	p->prod = TERM;
	p->u.t.factor = d;
	p->u.t.operation = CUR->token;
	match( DIVIDE, strm, 4, REQ);
	p->u.t.term = term2(strm);
	HOOK = p;
	return(term1(strm));
	}

return(p);
}

/*****************************************************************************/
/***  FUNCTION Term - This function is the fifth highest precidence level. ***/
/***  It resolves all of the AST expressions dealing with multiplication.  ***/
/*****************************************************************************/

struct cdr *term(FILE *strm)
{
struct cdr *p, *d;

if(HOOK)              /* SEE IF PREVIOUS TERM STRUC WAS LEFT HANGING ON HOOK */
     {
     p = HOOK;
     HOOK = NULL;
     }
  else
     p = term1(strm);

if(CUR->token == MULTIPLY)
	{
	LAST_OPERATION = TERM;
	d = p;
	p = get_cdr();
	p->prod = TERM;
	p->u.t.factor = d;
	p->u.t.operation = CUR->token;
	match( MULTIPLY, strm, 4, REQ);
	p->u.t.term = term1(strm);
	HOOK = p;
	return(term(strm));
	}

return(p);
}

/*****************************************************************************/
/***  FUNCTION resolve_p_m - This func resolves singular or                ***/
/***  multiple "+" & "-" signs in an ADD or SUBTRACT operation.            ***/
/***  SEE ALSO func resolve_plus_minus for operation preceeded by *,/,\    ***/
/*****************************************************************************/

struct cdr *resolve_p_m(FILE *strm, struct cdr *p)
{
struct cdr *ret;
unsigned sign;

sign = CUR->token;
ret = get_cdr();
ret->prod = EXPRESSION;
ret->u.e.term = p;
match( CUR->token, strm, 4, REQ);

while((CUR->token == ADD)||(CUR->token == SUBTRACT))
	{
	if(((sign == ADD)&&(CUR->token == SUBTRACT))||
	   ((sign == SUBTRACT)&&(CUR->token == ADD)))
		sign = SUBTRACT;
	  else
		sign = ADD;
	match(CUR->token, strm, 4, REQ);
	}

ret->u.e.operation = sign;
return(ret);
}

/*****************************************************************************/
/***  FUNCTION express1 - This func has the sixth highest precidence level.***/
/***  It resolves all of the AST building dealing with subtraction.        ***/
/*****************************************************************************/

struct cdr *express1(FILE *strm)
{
extern struct cdr *expression(FILE *);
struct cdr *p, *d;

if(HOOK)        /* SEE IF PREVIOUS EXPRESSION STRUC WAS LEFT HANGING ON HOOK */
     {
     p = HOOK;
     HOOK = NULL;
     }
  else
     p = term(strm);

if(CUR->token == SUBTRACT)
	{
	d = resolve_p_m(strm, p);
	d->u.e.express = term(strm);
	HOOK = d;
	return(express1(strm));
	}

return(p);
}

/*****************************************************************************/
/***  FUNCTION expression - This func has the lowest level of precidence.  ***/
/***  It resolves all of the AST expressions dealing with ADDITION.        ***/
/*****************************************************************************/

struct cdr *expression(FILE *strm)
{
struct cdr *p, *d;

LAST_OPERATION = TERM;                       /* SET IN MATH, MATCH, AND HERE */
if(HOOK)
     {
     p = HOOK;
     HOOK = NULL;
     }
  else
     p = express1(strm);

if(CUR->token == ADD)
	{
	d = resolve_p_m(strm, p);
	d->u.e.express = express1(strm);
	HOOK = d;
	return(expression(strm));
	}

return(p);
}

/*****************************************************************************/
/***  FUNCTION x_coercion - This function resolves corecion declarations   ***/
/***  that must be resolved in the AST. Conversions to HEX, OCT, or BIN.   ***/
/***  This function is called by the assign function whenever the "=["     ***/
/***  COERCION token is encountered.                                       ***/
/*****************************************************************************/

struct cdr *x_coercion(FILE *strm, struct cdr *e)
{
struct cdr *p;

p = get_cdr();
match( COERCION, strm, 20, REQ);
p->prod = COERCION;
p->u.c.express = e;
p->u.c.coercion = CUR->token;
p->u.c.base = 0;
p->u.c.literal = NULL;

switch (CUR->token)
	{
	case TK_BIN  :
	case TK_HEX  :
	case TK_UNS  :
	case TK_OCT  : match(CUR->token, strm, 30, REQ); break;
	case INTEGER : p->u.c.base = TOKEN.ival;
		       match(INTEGER, strm, 30, REQ);
		       break;
	case LITERAL : p->u.c.literal = get_str(TOKEN.symbol);
		       match(LITERAL, strm, 30, REQ);
		       break;
	default      : match(TK_HEX, strm, 30, REQ);
		       p = NULL;
		       break;
	}

match(RIGHT_BRKT, strm, 31, REQ);

return(p);
}

/*****************************************************************************/
/***  FUNCTION equals - This function resolves any equal "=" equations.    ***/
/***  It is non_recursive. It should only be called a maximum of once per  ***/
/***  equation.                                                            ***/
/*****************************************************************************/

struct cdr *equals(FILE *strm, struct cdr *e)
{
struct cdr *p;

p = get_cdr();
match( EQUALS, strm, 23, REQ);
p->u.c.express = e;
p->prod = EQUALS;
p->u.a.id = NULL;
p->u.a.coercion = NOP;
return(p);
}

/*****************************************************************************/
/***  FUNCTION assign - This function resolves any assignment ":="         ***/
/***  equations.  It is recursive and may call itself, func coercion, or   ***/
/***  func equals.                                                         ***/
/*****************************************************************************/

struct cdr *assign(FILE *strm, struct cdr *e)
{
struct cdr *p;

p = get_cdr();
match( ASSIGN, strm, 23, REQ);
p->u.c.express = e;
p->prod = ASSIGN;
p->u.a.coercion = NOP;
p->u.a.id = object(strm);
if(p->u.a.id->u.o.op2 != NOP)
	{
	syntax_err(ERRFILE, 22);
	}

switch(CUR->token)
	{
	case  COERCION : return(x_coercion(strm, p));   /* COERCION ROUTINE  */
	case  EQUALS   : return(equals(strm, p));       /* COERCION ROUTINE  */
	case  ASSIGN   : return(assign(strm, p));       /* COERCION ROUTINE  */
	}

return(p);
}

/*****************************************************************************/
/***  FUNCTION resolve - This function resolves assignment statements.     ***/
/***  That is any "=", ":=" or "=[]" statements.                           ***/
/*****************************************************************************/

struct cdr *solve(FILE *strm)
{
struct cdr *o;

o = expression(strm);
if(!o) return(NULL);

switch(CUR->token)
	{
	case  COERCION : return(x_coercion(strm, o));   /* COERCION ROUTINE  */
	case  EQUALS   : return(equals(strm, o));       /* COERCION ROUTINE  */
	case  ASSIGN   : return(assign(strm, o));       /* COERCION ROUTINE  */
	default        : match( ASSIGN, strm, 23, REQ); /* FLAG ERROR        */
	}

return(NULL);
}

/*****************************************************************************/
/***  FUNCTION statement - This function  resolves any statement that      ***/
/***  are encountered in parsing the "FILE *strm".                         ***/
/*****************************************************************************/

struct cdr *statement(FILE *strm)
{
struct cdr *p;
p = get_cdr();

switch(CUR->token)
	{
	case  POUND      : p->u.s.states = NULL;
			   preprocessor(strm);
			   break;
	case TK_PROMPT   : p->u.s.states = misc_literal(strm, TK_PROMPT);
			   break;
	case TK_CLS      : p->u.s.states = misc_make(strm, TK_CLS);
			   break;
	case TK_DEG      : p->u.s.states = misc_make(strm, TK_DEG);
			   break;
	case TK_RAD      : p->u.s.states = misc_make(strm, TK_RAD);
			   break;
	case TK_GRAD     : p->u.s.states = misc_make(strm, TK_GRAD);
			   break;
	case TK_PREC     : p->u.s.states = misc_literal(strm, TK_PREC);
			   break;
	case TK_RTRIG    : p->u.s.states = misc_make(strm, TK_RTRIG);
			   break;
	case TK_RPREC    : p->u.s.states = misc_make(strm, TK_RPREC);
			   break;
	case TK_QUIT     :
	case TK_EXIT     : cls();
			   free(p);
			   DONE = 1;
			   return(NULL);
	case TK_EOF      : free(p);
			   return(NULL);
	default          : p->u.s.states = solve(strm);
			   break;
	}

p->prod = STATEMENT;
p->u.s.next = NULL;

if(WALK_FLAG)                      /* EXECUTE TREEWALK IF REQUIRED   */
	WALK_FLAG = 0;
     else
	walk_tree(p);

return(p);
}

/*****************************************************************************/
/***  FUNCTION statements - This function builds and AST in memory of all  ***/
/***  the statements non recursively, this was necessary due to stack      ***/
/***  overflow encountered when processing large files.                    ***/
/*****************************************************************************/

struct cdr *statements(FILE *strm)
{
struct  cdr *p, *d;


d = p = statement(strm);                 /* SAVE *p TO BE THE STATMENT RET'D */

while (d)
       {
       /*
       set_pos(1,15);
       printf(" MEMORY  = %ld        ", get_coreleft());
       set_pos(1,16);
       printf(" LINE  = %d           ", TOKEN.line);
       set_pos(1,17);
       printf(" COLUMN  = %d         ", TOKEN.column );
       set_pos(1,18);
       printf(" SYMBOL  = %s         ", TOKEN.symbol);
       */
       d->u.s.next = statement(strm);    /* GET THE REST OF THE STATEMENTS   */
       d = d->u.s.next;
       }

return(p);
}

/*****************************************************************************/
/***  FUNCTION compilation unit - This function produces the master node   ***/
/***  of the parse tree.                                                   ***/
/*****************************************************************************/

struct cdr *compilation_unit(FILE *strm)
{
struct cdr *p;

p = get_cdr();
p->prod = COMPILATION_UNIT;
p->u.cu.states = statements(strm);

return(p);
}

/*****************************************************************************/
/***  FUNCTION Parser - This function is the master control function for   ***/
/***  all the parsing routines.  It need only be invoked once per file.    ***/
/*****************************************************************************/

void parse( FILE *strm)
{
lexical(strm);                           /* GET FIRST LEXEME FROM INPUT FILE */
CUR = &TOKEN;
CU = compilation_unit(strm);
match( TK_EOF, strm, 23, OPT);
delete_tree(CU);
}

/*****************************************************************************/
/*****                           FINIS                                   *****/
/*****************************************************************************/
