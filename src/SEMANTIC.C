/*****************************************************************************/
/******       CalcElate 1.1    (C) Copyright 1990     Brian R. Findlay  ******/
/******       All Rights Reserved   Date: JUL 1990  -  Version: 1.1     ******/
/******       Written by: Brian Robert Findlay -  4/90 - OS: DOS 3.3    ******/
/******       Compiler: Borland Turbo C - VER 2.0                       ******/
/*****************************************************************************/
/******       SYMANTIC ANALIZER - THIS FILE WALKS AND SOLVES THE AST    ******/
/******       (Abstract Syntax Tree) TO GIVE THE PROPER ANSWER.         ******/
/*****************************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <conio.h>
#include <math.h>         /* ANSI & OSI STANDARD .H FILES                    */
#include "common.h"       /* INCLUDES all of the global vars                 */
#include "parser.h"       /* PARSER TREE TOKENS                              */
#include "struct.h"       /* VONTAINS STRUCTURE DECLS                        */
#include "reserved.h"     /* RESERVED WORD LIST                              */


extern int semantic_err(FILE *outerr, struct cdr *p, int errnum);
extern void walk_tree(struct cdr *p);
extern void token_scope(struct SYMTABLE *p);

int INVALID_EXPRESS = 0;   /* IF SOMETHING WENT WRONG, DON'T PRINT RESULT    */
int MACRO_GET = 0;         /* IF GET() USED DURING MACRO, THEN SET           */

/*****************************************************************************/
/***  FUNCTION get_eval - Func gets a struct to be used for evaluating the ***/
/***  elements of the given math equation.                                 ***/
/*****************************************************************************/

struct EVAL *get_eval(void)
{
struct EVAL *p;

p = (struct EVAL *)malloc(sizeof(struct EVAL));
p->token = 0;
p->line = 0;
p->column = 0;
p->attrib = 0;
p->fval = 0.0;
return(p);
}

/*****************************************************************************/
/***  FUNCTION duplicate - Function copies the contents of an existing     ***/
/***  object into a newly created object. It does recreate the objects     ***/
/***  pointed to, it just assigns the same pointers to the new object.     ***/
/*****************************************************************************/

void *duplicate(int size, void *src)
{
void *p = NULL;

p = (void *)calloc(size, sizeof(char));
if(!p)
    {
    sys_err(ERRFILE, 4);
    exit(1);
    }
memcpy(p, src, size);
return(p);
}

/*****************************************************************************/
/***  FUNCTION test_operand - This func is passed a struct that should     ***/
/***  contain an math operand of +, -, \, *, /, &, |, ^, nand, xnor & nor. ***/
/***  It returns a one the struct passed was valid. If the struct is not   ***/
/***  valid, the  function returns a 0.                                    ***/
/*****************************************************************************/

int test_operand( struct EVAL *p)
{

if(!p)           /* THERE ABSOLUTELY, POSITIVELY HAS TO BE A MATH FUNCTION  */
	{
	syntax_err(ERRFILE, 25);
	return(0);
	}

if((p->token == ADD)||
   (p->token == SUBTRACT)||
   (p->token == MULTIPLY)||
   (p->token == DIVIDE)||
   (p->token == TK_AND)||
   (p->token == TK_OR)||
   (p->token == TK_XOR)||
   (p->token == TK_NAND)||
   (p->token == TK_XNOR)||
   (p->token == TK_NOR)||
   (p->token == TK_ROOT))
   return(1);
else
   return(0);

}

/*****************************************************************************/
/***  FUNCTION test_value  - This function is is passed a structure that   ***/
/***  should contain an integer, float or variable.  It returns a one if   ***/
/***  the struct passed was valid. If the struct is not valid, the         ***/
/***  the function returns a 0.                                            ***/
/*****************************************************************************/

int test_value ( struct EVAL *p)
{

if(!p)                                /* IF THERE IS NO STRUCT, IT'S NO GOOD */
	return(0);

	    /* IF INT OR FLOAT, AND YOU CAN READ IT, IT'S OK  */

if(((p->token == FLOAT)||(p->token == INTEGER))&&(p->attrib == _READ))
	{
	return(1);
	}

if(p->token == OBJECT)                  /* IF OBJECT, MAKE SURE IT'S LEGAL   */
	{
	if((p->attrib & _INIT)&&(p->attrib & _READ))
		{                        /* IF VAR HAS BEEN INITIALIZED WITH */
		return(1);               /* A VALUE AND HAS READ PRIVILEGE   */
		}
	    else
		{                        /* ELSE IT'S IN ERROR               */
		INVALID_EXPRESS = 1;
		return(0);
		}
	}

syntax_err(ERRFILE,26);                  /* IT SHOULD NEVER MAKE IT HERE     */
INVALID_EXPRESS = 1;
return(0);
}

/*****************************************************************************/
/***  FUNCTION sizetest - Function tests size of the double in the struct  ***/
/***  EVAL p->fval to see if it can be cast into the long int in           ***/
/***  the same structure. If it can, it does, if it can't, it writes an    ***/
/***  error and returns a zero in the long int cell of the struct.         ***/
/*****************************************************************************/

long sizetest(struct EVAL *p)
{
struct cdr temp;
temp.line = 0;
temp.column = 0;

if(!p)   /* IF INVOKED WITHOUT A STRUCT, JUST RETURN */
   {
   return(0);
   }
	 /* LONG_MAX,MIN DEFINED IN LIMITS.H */

if((p->fval > LONG_MAX)||(p->fval < LONG_MIN))      /* IF OUT OF TOL */
	{
	semantic_err(ERRFILE, &temp, 16);
	return(0);
	}
 else                                             /* ELSE RECAST AS LONG INT */
   {
   return((long)p->fval);
   }
}

/*****************************************************************************/
/***  FUNCTION resolve - This function solves the equation in the input    ***/
/***  file. It solves equations by popping vals off the expression stack   ***/
/***  in RPN (Reverse Polish Notation) and solving and placing the results ***/
/***  back on the stack. All values and operators are tested for validity. ***/
/*****************************************************************************/

void resolve(void)
{
struct EVAL *type1, *type2, *operand;
long t1, t2;

do                                   /* BEGIN DO WHILE LOOP                  */
   {
   type2 = pop();                    /* POP FIRST NUMBER OFF OF STACK        */

   if(!test_value(type2))            /* TEST FOR VALIDITY                    */
	{
	past_express();              /* RESTORE TYPE STACK TO AVOID CONFLICT */
	return;
	}

   type1 = pop();                    /* POP SECOND NUMBER OFF STACK          */
   if(!test_value(type1))            /* TEST FOR VALIDITY                    */
	{
	past_express();              /* RESTORE TYPE STACK TO AVOID CONFLICT */
	push(type2);                 /* PUSH LONE NUMBER ONTO PREVIOUS STACK */
	return;
	}

   operand = pop();                  /* POP OFF THE MATH OPERAND AND TEST    */
   if(!test_operand(operand))
	{
	return;
	}

	/* YOU NOW HAVE TWO NUMBERS AND A MATH OPERATOR, SO FIGURE IT OUT */

   switch(operand->token)                        /* SOLVE THE MATH FUNCTIONS */
	{
	case TK_NOR:
	     t2 = sizetest(type2);
	     t1 = sizetest(type1);
		 type2->fval = (double)~(t2 | t1);
	    break;
	case TK_NAND:
	     t2 = sizetest(type2);
	     t1 = sizetest(type1);
	     type2->fval = (double)~(t2 & t1);
	    break;
	case TK_XNOR:
	     t2 = sizetest(type2);
	     t1 = sizetest(type1);
	     type2->fval = (double)~(t2 ^ t1);
	    break;
	case TK_OR :
	     t2 = sizetest(type2);
	     t1 = sizetest(type1);
		 type2->fval = (double)(t2 | t1);
	    break;
	case TK_AND:
	     t2 = sizetest(type2);
	     t1 = sizetest(type1);
	     type2->fval = (double)(t2 & t1);
	    break;
	case TK_XOR:
	     t2 = sizetest(type2);
	     t1 = sizetest(type1);
	     type2->fval = (double)(t2 ^ t1);
	    break;
	case TK_ROOT :
		     if(type2->fval < 0)
			{
			math_err(ERRFILE, type2->line, type2->column, 2);
			INVALID_EXPRESS = 1;
			}
		     else
			type2->fval = pow(type2->fval, 1/type1->fval);
	      break;
	case ADD : type2->fval += type1->fval;
	      break;
	case SUBTRACT:
	      type2->fval -= type1->fval;
	      break;
	case MULTIPLY:
	      type2->fval *= type1->fval;
	      break;
	case DIVIDE:
		  if(type2->fval == 0)
		  {
		  type2->fval = 0;
		  math_err(ERRFILE, type2->line, type2->column, 1);
		  INVALID_EXPRESS = 1;
		  }
	       else
		  type2->fval = type1->fval / type2->fval;
	      break;
	}


   free(type1);                             /* SET THEM FREE AFTER USE       */
   free(operand);                           /* SET OPERAND FREE ALSO         */
   type1 = pop();                           /* SEE IF ANYTHING IS ON STACK   */
   operand = pop();
   if((!test_value(type1))||
      (!test_operand(operand)))             /* IF NOTHING ELSE ON THE STACK, */
	{                                   /* PUSH THE PREV ANSWER ON STACK */
	past_express();
	push(type2);
	}
    else                                    /* IF THERE'S SOMETHING ON STACK */
	{                                   /* PUSH THIS STUFF ON THE STACK  */
	push(operand);                      /* PUSH ALL 3 IN REVERSE ORDER   */
	push(type1);                        /* AND REPEAT THE DO WHILE LOOP  */
	push(type2);
	}
   } while(type1 && type2 && operand);      /* END DO WHILE LOOP             */

}

/*****************************************************************************/
/***  FUNCTION rpostfix - Function resolves post fix math operation of     ***/
/***  ! (factoral) and ** exponential, then returns the result.            ***/
/*****************************************************************************/

double  rpostfix(unsigned operation, struct EVAL *p, double d)
{
double inc, ret;
switch(operation)
	{
	case EXPONENT : return( pow(d, p->fval));
	case TK_FACT  : if(d > 170)
			  {
			  math_err(ERRFILE, p->line, p->column, 3);
			  INVALID_EXPRESS = 1;
			  return(0);
			  }
			if(d < 0)
			  {
			  math_err(ERRFILE, p->line, p->column, 6);
			  INVALID_EXPRESS = 1;
			  return(0);
			  }
			for(inc = 1, ret = 1; inc <= d; inc++)
			       ret *= inc;
			return( ret);
	}
return(0);
}

/*****************************************************************************/
/***  FUNCTION postfix - Function resolves post fix math operation of      ***/
/***  ! (factoral) and ** exponential, then returns the result.            ***/
/*****************************************************************************/

double post_fix(unsigned op2, struct cdr *exp, struct cdr *p, double d)
{
extern void walk_tree(struct cdr *);
struct EVAL *e;
double fval;

if(p->attrib & _NEGATE)                   /* IF PRECEEDED BY "-" THEN NEGATE */
	d *= -1;

if(op2 != NOP)                                 /* TEST AND RESOLVE POSTFIX   */
	{
	if(op2 != TK_FACT)
		{
		walk_tree(exp);                /* RESOLVE EXPONENT           */
		e = pop();
		}
	    else
	       e = get_eval();
	e->line = p->line;                     /* PUT LN AND COLUMN IN FOR   */
	e->column = p->column;                 /* ERR REPORTING IN post_fix  */
	fval = rpostfix(op2, e, d);
	free(e);
	return(fval);
	}
    else
	return(d);
}

/*****************************************************************************/
/***  FUNCTION walk_integer - creats variable struct and enters info       ***/
/***  then pushes onto expression stack to later be resolve().             ***/
/*****************************************************************************/

void walk_integer(struct cdr *p)
{
extern void walk_tree(struct cdr *);
struct EVAL *i;

i = get_eval();                                /* GET EVALUATION STRUCTURE   */
i->attrib |=  _READ;                           /* ASSIGN CORRECT ATTRIBUTES  */
i->token = INTEGER;
i->line = p->line;
i->column = p->column;
i->fval = post_fix(p->u.n.op2, p->u.n.exponent, p, (double)p->u.n.i);

push(i);                                                  /* PUSH ONTO STACK */
}

/*****************************************************************************/
/***  FUNCTION walk_float - creats variable struct and enters information  ***/
/***  then pushes onto expression stack to later be resolve().             ***/
/*****************************************************************************/

void walk_float(struct cdr *p)
{
extern void walk_tree(struct cdr *);
struct EVAL *i;

i = get_eval();                                  /* GET EVALUATION STRUCTURE */
i->attrib |=  _READ;                             /* SET FLAGS                */
i->token = FLOAT;
i->line = p->line;
i->column = p->column;
i->fval = post_fix(p->u.n.op2, p->u.n.exponent, p, p->u.n.f);

push(i);                                          /* PUSH ONTO STACK         */
}

/*****************************************************************************/
/***  FUNCTION walk_object - looks up variable in symbol table and pushes  ***/
/***  the value contained there onto the expression stack so it can later  ***/
/***  be resolved by resolve().                                            ***/
/*****************************************************************************/

void walk_object(struct cdr *p)
{
struct EVAL  *d;
struct SYMTABLE *o;

o = search(HASH, p->u.o.symbol);              /* LOOK UP SYMBOL IN TABLE     */

if(o == NULL)                                 /* IF NOT FOUND, ERROR         */
	{
	semantic_err(ERRFILE, p, 1);          /* UNDEFINED VARIABLE ERR      */
	return;
	}
d = get_eval();
d->line = p->line;
d->column = p->column;
d->token = OBJECT;
d->attrib = o->attrib;
d->fval = o->fval;

if((o->attrib & _INIT)&&(o->attrib & _READ))
	{
	d->fval = post_fix(p->u.o.op2, p->u.o.exponent, p, o->fval);
	push(d);
	}
    else
	{                        /* ELSE IT'S IN ERROR               */
	free(d);
	INVALID_EXPRESS = 1;
	semantic_err(ERRFILE, p, 13);
	}

}

/*****************************************************************************/
/***  FUNCTION walk_coreleft - This function checks the amount of memory   ***/
/***  left in the system, and returns that value as if it were a constant. ***/
/*****************************************************************************/

void walk_coreleft(struct cdr *p)
{

struct EVAL *o;

o = get_eval();
o->token = OBJECT;
o->attrib = _INIT & _READ;
o->fval = (double)get_coreleft();
o->line = p->line;
o->column = p->column;
o->fval = post_fix(p->u.o.op2, p->u.o.exponent, p, o->fval);
push(o);

}

/*****************************************************************************/
/***  FUNCTION round - This function round a double to the nearest integer ***/
/***  value. IE "rnd(5.5) = 5" and "rnd(5.5001) = 6"                       ***/
/*****************************************************************************/

double round(double num)
{
if(modf(num, NULL) <= 0.5)
	return(floor(num));
   else
	return(ceil(num));
}
/*****************************************************************************/
/***  FUNCTION walk_math - This function resolves all of the math funcs    ***/
/***  trig, log, and other math functions.                                 ***/
/*****************************************************************************/

void walk_math(struct cdr *p)
{
struct EVAL *t, *e;
struct SYMTABLE *o;

t = get_eval();
t->attrib |= _READ;
t->token = FLOAT;
t->line = p->line;
t->column = p->column;
walk_tree(p->u.m.express);
e = pop();

switch(p->u.m.operation)
	{
	case TK_LN     : if(e->fval < 0)
			    {
				math_err(ERRFILE, p->line, p->column, 4);
			    INVALID_EXPRESS = 1;
			    e->fval = 0;
			    }
			 else
			    t->fval = log(e->fval);
			    break;
	case TK_LOG    : if(e->fval < 0)
			    {
			    math_err(ERRFILE, p->line, p->column, 5);
			    INVALID_EXPRESS = 1;
			    e->fval = 0;
			    }
			 else
			    t->fval = log10(e->fval);
			    break;
	case TK_EX     : t->fval = exp(e->fval); break;
	case TK_EXP    : t->fval = pow(10, e->fval); break;
	case TK_SIN    : t->fval = sin(e->fval/TRIG_CONV); break;
	case TK_COS    : t->fval = cos(e->fval/TRIG_CONV); break;
	case TK_TAN    : t->fval = tan(e->fval/TRIG_CONV); break;
	case TK_CSC    : t->fval = 1/sin(e->fval/TRIG_CONV); break;
	case TK_SEC    : t->fval = 1/cos(e->fval/TRIG_CONV); break;
	case TK_COT    : t->fval = 1/tan(e->fval/TRIG_CONV); break;
	case TK_ASIN   : t->fval = asin(e->fval/TRIG_CONV); break;
	case TK_ACOS   : t->fval = acos(e->fval/TRIG_CONV); break;
	case TK_ATAN   : t->fval = atan(e->fval/TRIG_CONV); break;
	case TK_ACOT   : e->fval = e->fval/TRIG_CONV;
			 t->fval = (M_PI/2) + atan(-(e->fval));
			 break;
	case TK_ASEC   :if(e->fval >= 0)
			     {
			     if(e->fval == 0)
				{
				math_err(ERRFILE, p->line, p->column, 7);
				INVALID_EXPRESS = 1;
				t->fval = 0;
				break;
				}
			     e->fval = e->fval/TRIG_CONV;
			     e->fval = 1/e->fval;
			     if( e->fval <= 1)
				t->fval = acos(e->fval);
			     else
				{
				math_err(ERRFILE, p->line, p->column, 7);
				INVALID_EXPRESS = 1;
				}
			     }
			  else
			     t->fval = -1 * acos((1/(e->fval/TRIG_CONV)));
			     break;
	case TK_ACSC   : if(e->fval >= 0)
			     {
			     e->fval = e->fval/TRIG_CONV;
			     if(e->fval < 1)
				{
				math_err(ERRFILE, p->line, p->column, 7);
				INVALID_EXPRESS = 1;
				t->fval = 0;
				break;
				}
			     e->fval = pow((e->fval * e->fval - 1), 0.5);
			     if(e->fval == 0)
				{
				math_err(ERRFILE, p->line, p->column, 7);
				INVALID_EXPRESS = 1;
				t->fval = 0;
				break;
				}
			     t->fval = atan(1/e->fval);
			     }
			  else
			     t->fval = -(M_PI) - asin((1/(e->fval/TRIG_CONV)));
			     break;
	case TK_SINH   : t->fval = sinh(e->fval/TRIG_CONV); break;
	case TK_COSH   : t->fval = cosh(e->fval/TRIG_CONV); break;
	case TK_TANH   : t->fval = tanh(e->fval/TRIG_CONV); break;
	case TK_COTH   : t->fval = 1/tanh(e->fval/TRIG_CONV); break;
	case TK_SECH   : t->fval = 1/cosh(e->fval/TRIG_CONV); break;
	case TK_CSCH   : t->fval = 1/sinh(e->fval/TRIG_CONV); break;
	case TK_SQRT   : t->fval = pow(e->fval,0.5); break;
	case TK_ABS    : t->fval = fabs(e->fval); break;
	case TK_MOD    : t->fval = modf(e->fval,&e->fval); break;
	case TK_FLOOR  : t->fval = floor(e->fval); break;
	case TK_CEIL   : t->fval = ceil(e->fval); break;
	case TK_RND    : t->fval = round(e->fval); break;
	case TK_NOT    : t->fval = (double)(~(sizetest(e))); break;
	case TK_INC    : o = search(HASH, p->u.m.express->u.o.symbol);
			 /* TEST OBJECT FOR VALIDITY */
			if((!o)||(!((o->attrib & _INIT)&&(o->attrib & _READ))))
			     {
				  semantic_err(ERRFILE, p, 13);
			      INVALID_EXPRESS = 1;
			      }
			 else
			     {
			     ++(o->fval);
			     t->fval = e->fval + 1;
			     }
			 break;
	case TK_DEC    : o = search(HASH, p->u.m.express->u.o.symbol);
        			 /* TEST OBJECT FOR VALIDITY */
			if((!o)||(!((o->attrib & _INIT)&&(o->attrib & _READ))))
			     {
				  semantic_err(ERRFILE, p, 13);
			      INVALID_EXPRESS = 1;
			      }
			 else
			     {
			     --(o->fval);
			     t->fval = e->fval - 1;
			     }
			 break;
	default        :;
	};

free(e);
t->fval = post_fix(p->u.m.op2, p->u.m.exponent, p, t->fval);
push(t);
}

/*****************************************************************************/
/***  FUNCTION walk_factor - This function pushes the math operand onto    ***/
/***  the expression stack and walks tree down other branches of AST.      ***/
/*****************************************************************************/

void walk_factor(struct cdr *p)
{
extern void walk_tree(struct cdr *p);
struct EVAL *e;

walk_tree(p->u.f.express);
e = pop();
e->fval = post_fix(p->u.f.op2, p->u.f.exponent, p, e->fval);
push(e);
}

/*****************************************************************************/
/***  FUNCTION walk_get  - This function is used to resolve the get func   ***/
/***  primarilay when it is used in macros. It promps the user for input   ***/
/***  then parser and solves the input, then substitutes the sum in a      ***/
/***  in a float structure. The get cdr struct is of enum type object.     ***/
/*****************************************************************************/

void walk_get(struct cdr *p)
{
extern struct cdr *expression(FILE *);
extern void push_file(unsigned, void *);
extern void *pop_file(unsigned);
FILE *temp;
struct cdr *t;
struct EVAL *f, *e;
char cmdline[80];
char let;
int inc;

f = get_eval();
f->attrib |= _READ;
f->token = FLOAT;
MACRO_GET = 1;
if(p->u.o.symbol)
	 printf("\n%s", p->u.o.symbol);     /* PRINT THE LITERAL TO CRT      */
     else
	printf("\nENTER: ");                /* ELSE GENERIC PROMPT           */

temp = tmpfile();                          /* OPEN A FILE TO PROCESS INPUT  */
push_file(8, temp);                        /* PUSH TEMP *FP ONTO STACK #8   */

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
rewind(temp);
push_file(9, OUTFILE);                  /* PUSH OUTPUT FILE ONTO STACK #9    */
OUTFILE = NULL;                         /* WRITE ALL TO NULL FILE            */
token_scope(CUR);                       /* SAVE THE CURRENT TOKEN            */
push_file(10, INFILE);                  /* PUSH INPUT *FP ONTO STACK #10     */
lexical(temp);
t = expression(temp);
walk_tree(t);
e = pop();
temp = pop_file(8);                     /* POP TEMP *FP OFF OF STACK #8      */
fclose(temp);                           /* SO IT CAN BE DISPOSED OF          */
f->fval = e->fval;
INFILE = pop_file(10);                 /* RESTORE INPUT *FP BY POPPING #10   */
OUTFILE = pop_file(9);                 /* RESTORE OUTPUT *FP BY POPPING #9   */
token_scope(NULL);                     /* RESTORE THE CURRENT TOKEN          */
free(e);                               /* ADDED ON REV 1.02                  */
f->fval = post_fix(p->u.o.op2, p->u.o.exponent, p, f->fval);
push(f);				     /* END REV 1.02 ADDITION        */
}

/*****************************************************************************/
/***  FUNCTION walk_macro  -  This function pushes the right values into   ***/
/***  the macro AST so that the macro will be resolved with correct values.***/
/*****************************************************************************/

void walk_macro(struct cdr *p)
{
extern void walk_tree(struct cdr *);
extern struct cdr *expression(FILE *);
extern void *macro_arg_stack(void *, void*);
struct SYMTABLE *t;
struct EVAL *e;
struct cdr *c, *d;
struct MACRO *m, *mm;
int cnt;

	/* FIND THE MACRO_ID IN THE HASH TABLE AND GET THE ARG LIST */

t = search(HASH, p->symbol);
m = t->macro;
mm = t->macro;

	/* POP EACH ARG VALUE AND PLACE INTO PROPER PLACE IN MACRO AST */
	/* REPEAT THIS FOR EVERY ARG, AND EVERY OCCURANCE OF THAT ARG  */

for(cnt = 0; cnt < t->macro_args; cnt++)
    {
    c = macro_arg_stack(&(mm->arg_stack), NULL);
    d = m->used;
    d->u.f.express = c;
    while(m->used_next)
         {
	 m = m->used_next;
	 d = m->used;
	 d->u.f.express = c;
         }
    mm = mm->next_arg;
    m = mm;
    }

    /* ONCE THE PROPER VALUES ARE IN THE MACRO AST, WALK THE AST TO RESOLVE */

walk_tree(p->u.f.express);


e = pop();              /* ADDED WITH POST_FIX REV */
e->fval = post_fix(p->u.f.op2, p->u.f.exponent, p, e->fval);
push(e);
}

/*****************************************************************************/
/***  FUNCTION walk_bit - Pushes the bitwise functs onto the expression    ***/
/***  stack. AND, OR, XOR, NOR, XNOR, and NAND are the only math           ***/
/*** functions pushed here.                                                ***/
/*****************************************************************************/

void walk_bit(struct cdr *p)
{
struct EVAL *t;
next_express();
t = get_eval();
t->attrib |= _READ;
t->token = p->u.b.operation;
push(t);
walk_tree(p->u.b.express1);        /* RECURSE DOWN TERM NODE     */
walk_tree(p->u.b.express2);        /* RECURSE DOWN FACTOR NODE   */
resolve();
}

/*****************************************************************************/
/***  FUNCTION walk_term - Pushes the math functions onto the expression   ***/
/***  stack. MULTIPLY and DIVIDE are the only math functions pushed here.  ***/
/*****************************************************************************/

void walk_term(struct cdr *p)
{
struct EVAL *t;
next_express();
t = get_eval();
t->attrib |= _READ;
t->token = p->u.t.operation;
push(t);
walk_tree(p->u.t.factor);      /* RECURSE DOWN FACTOR NODE   */
walk_tree(p->u.t.term);        /* RECURSE DOWN TERM NODE     */
resolve();
}

/*****************************************************************************/
/***  FUNCTION walk_expression - Pushes the math funcs onto the expression ***/
/***  stack. ADD and SUBTRACT are the only math functions pushed here.     ***/
/*****************************************************************************/

void walk_expression(struct cdr *p)
{
struct EVAL *e;

next_express();
e = get_eval();
e->attrib |= _READ;
e->token = p->u.e.operation;
push(e);
walk_tree(p->u.e.express);     /* RECURSE DOWN EXPRESS NODE  */
walk_tree(p->u.e.term);        /* RECURSE DOWN TERM NODE     */
resolve();
}

/*****************************************************************************/
/***  FUNCTION dec_to_bin - This function converts a decimal number to     ***/
/***  binary and prints it to the stream passed.                           ***/
/*****************************************************************************/

void dec_to_bin(FILE *strm, unsigned long num)
{
unsigned long cnt;
int space;
int quiet = 1;
fprintf(strm,"= ");
cnt = 0x8000;
cnt <<= 16;

for( space = 0; cnt > 0; cnt >>= 1, space++)
    {
    if(space == 4)
	{
	if(!quiet) fprintf(strm, " ");
	space = 0;
	}

    if(cnt & num)
	{
	fprintf(strm, "1");
	quiet = 0;
	}
    else
	if(!quiet)
		fprintf(strm, "0");
    }

if(quiet)fprintf(strm, "0");                  /* IF EQUAL TO ZERO PRINT ZERO */
}

/*****************************************************************************/
/***  FUNCTION base_coercion - This function is used to print the output   ***/
/***  in a floating point format for any base between 2 to 36.  It is for  ***/
/***  the coercion <expr> =[36]= zztop.afterburner .  All symbols greater  ***/
/***  than 9 are the letters A - Z  ( Z being = 35 base 10).               ***/
/*****************************************************************************/

void base_coercion(struct cdr *p)
{
struct EVAL *e;
double mantissa, modulus, w1;
double max_man;
int exp = 1;
int precision = 1;
unsigned outnum;


max_man = (pow(16, 13) * 2) - 1;   /* CALCULATE MAX VALUE OF DOUBLE MANTISSA */
e = pop();
if((p->u.c.base < 2)||(p->u.c.base > 36)) /* TEST DOMAIN OF OF BASE COERCION */
	{
	math_err(ERRFILE, p->line, p->column, 9);
	free(e);
	return;
	}

if(e->fval < 0)                        /* IF NEGATIVE PRINT EQUALS OUT SIGN  */
	{
	if(ED) fprintf(stdout,"= -");
	fprintf(OUTFILE,"= -");
	e->fval *= -1;
	}
     else
       {
       if(ED) fprintf(stdout,"= ");
       fprintf(OUTFILE,"= ");
       }

modulus = modf(e->fval, &mantissa);       /* SPLIT VALUE INTO MANTISSA & MOD */
free(e);

     /* CALCULATE OUTPUT PRINTING PRECISION OF BASE FROM TRUE PRECISION */
while( max_man > pow((double)p->u.c.base, (double)precision)) ++precision;
precision -= 2;
     /* CALCULATE STARTING POINT OF EXPONENT (MAX) TO START CONVERSION */
while( mantissa >= pow((double)p->u.c.base, (double)exp)) ++exp;
--exp;

while ((exp >= 0)||(precision >= 0)) /* RESOLVE AND PRINT COUNTING NUMBERS */
	{
	w1 = pow((double)p->u.c.base, (double)exp);
	if(exp < 0)
		outnum = (unsigned)floor(modulus /w1);
	    else
		outnum = (unsigned)floor(mantissa /w1);
	if(outnum < 10)                            /* PRINT THE NUMBER 0-9   */
		{
		if(ED) fprintf(stdout, "%c", outnum + 0x30);
		fprintf(OUTFILE,"%c", outnum + 0x30);
		}
	   else		                          /* PRINT THE CHARACTER A-Z  */
		{
		if(ED) fprintf(stdout, "%c", outnum + 0x37);
		fprintf(OUTFILE,"%c", outnum + 0x37);
		}

	if(exp == 0)                       /* IF ZERO, NOW PRINT THE DECIMAL */
		{
		if(modulus != 0)           /* RESOLVE AND PRINT DECIMAL PART */
			{
			if(ED) fprintf(stdout, ".");
			fprintf(OUTFILE,".");
			}
		     else               /* IF NO DECIMAL PART, THEN BAIL OUT */
			return;
		}

	if(exp < 0)                                  /* DECREMENT AND REPEAT */
		modulus -= outnum * w1;
	    else
		mantissa -= outnum * w1;
	--precision;
	--exp;
	}
}

/*****************************************************************************/
/***  FUNCTION walk_coersion - This function is similar to the walk_assign ***/
/***  function except that it causes a coersion of the output into on of   ***/
/***  several notation, including BINARY, HEXADECIMAL, and OCTAL.          ***/
/*****************************************************************************/

void walk_coercion(struct cdr *p)
{
char *tp;
struct EVAL *e;


walk_tree(p->u.c.express);
e = pop();                                      /* GET SUM OF EXPRESSION     */

if((p->u.c.coercion == TK_BIN)||(p->u.c.coercion == TK_OCT)||
   (p->u.c.coercion == TK_HEX)||(p->u.c.coercion == TK_UNS))
	{
	e->fval = round(e->fval);
	if((e->fval > LONG_MAX)||(e->fval < LONG_MIN))
	    {
	    semantic_err(ERRFILE, p, 16);
	    return;
	    }
	}

if(MACRO_GET)                          /* IF PRECEDED BY MACRO GET THEN CRLF */
	{
	MACRO_GET = 0;
	fprintf(OUTFILE,"\n");
	}

if(!INVALID_EXPRESS)
	{
	switch(p->u.c.coercion)
		{
		case TK_BIN     : if(ED) dec_to_bin(stdout,(long)e->fval);
				  dec_to_bin(OUTFILE,(long)e->fval);
				  break;
		case TK_OCT     : if(ED) fprintf(stdout,"= %lo",(long)e->fval);
				  fprintf(OUTFILE,"= %lo", (long)e->fval);
				  break;
		case TK_HEX     : if(ED) fprintf(stdout,"= %lX",(long)e->fval);
				  fprintf(OUTFILE,"= %lX", (long)e->fval);
				  break;
		case TK_UNS     : if(ED) fprintf(stdout,"= %lu",(long)e->fval);
				  fprintf(OUTFILE,"= %lu", (long)e->fval);
				  break;
		case INTEGER    : push(e);
				  base_coercion(p);
				  return;
		case LITERAL    : tp = (char *)calloc
				  (strlen(p->u.c.literal) + 3, sizeof(char));
				  strcpy(tp, "= ");
				  strcat(tp, p->u.c.literal);
				  free(p->u.c.literal);
				  p->u.c.literal = tp;
				  if(ED)
				     fprintf(stdout, p->u.c.literal, e->fval);
				  fprintf(OUTFILE, p->u.c.literal, e->fval);
				  break;
		default         : INVALID_EXPRESS = 1;
				  break;
		}
	}
    else
	INVALID_EXPRESS = 0;
free(e);
}

/*****************************************************************************/
/***  FUNCTION walk_assign - This function assigns values to variables     ***/
/***  and prints out the resolved values of the expression.                ***/
/*****************************************************************************/

void walk_assign(struct cdr *p)
{
struct SYMTABLE *a;
struct EVAL *e;

if(MACRO_GET)                          /* IF PRECEDED BY MACRO GET THEN CRLF */
	{
	MACRO_GET = 0;
	if(ED) fprintf(stdout,"\n =");
	fprintf(OUTFILE,"\n =");
	}


if(p->prod == ASSIGN)                          /* ':=' MEANS STICK INTO VAR  */
	{
	a = search(HASH, p->u.a.id->u.o.symbol);/* GET VAR TO RIGHT OF '='   */
	e = pop();                              /* GET SUM OF EXPRESSION     */
	if(!(a->attrib & _INIT))                /* TEST IF NOT INITIALIZED   */
	   {                                    /* SET ATTRIBUTES & PRIVS    */
	   a->attrib |= _INIT + _READ + _WRITE; /* TO THAT OF A VARIABLE     */
	   a->fval = e->fval;                   /* STICK VAL IN VAR          */
	   }
	else                                    /* IF IT HAS BEEN INIT'ED    */
	   {                                    /* TEST FOR WRITE PRIVS      */
	   if(a->attrib & _WRITE)
		{
		a->fval = e->fval;              /* STICK VAL IN VAR          */
		}
	     else                               /* ELSE WRITE PROTECTED      */
		{                               /* COULD BE LOOP VAR, CONST  */
		semantic_err(ERRFILE, p, 11);
		}
	   }
	push(e);
	}

if((p->prod == EQUALS)&&(!INVALID_EXPRESS))   /* EQUALS "=" MEANS PRINT IT   */
	{
	e = pop();
	if(ED)                                /* IF IN LINE EDITOR MODE     */
	   {
	   fprintf( stdout, " ");
	   fprintf( stdout, PRT_PREC, e->fval);
	   }
	fprintf( OUTFILE, " ");
	fprintf( OUTFILE, PRT_PREC, e->fval);
	free(e);
	}

INVALID_EXPRESS = 0;
}

/*****************************************************************************/
/***  FUNCTION walk_misc - This function executes all of the odd functions ***/
/***  that are in this structure.  This includes cls;, outon;, outoff;,    ***/
/***  prompt'';, prec'';, deg;, rad;, grad; .                              ***/
/*****************************************************************************/

void walk_misc(struct cdr *p)
{
double *fp;

switch(p->u.odd.operation)
	{
	case TK_CLS     : cls();
			  break;
	case TK_DEG     : fp = (double *)malloc(sizeof(double));
			  *fp = TRIG_CONV;
			  push_file(13, fp);
			  TRIG_CONV = 180/M_PI;
			  break;
	case TK_RAD     : fp = (double *)malloc(sizeof(double));
			  *fp = TRIG_CONV;
			  push_file(13, fp);
			  TRIG_CONV = 1;
			  break;
	case TK_GRAD    : fp = (double *)malloc(sizeof(double));
			  *fp = TRIG_CONV;
			  push_file(13, fp);
			  TRIG_CONV = 200/M_PI;
			  break;
	case TK_PREC    : push_file( 12, PRT_PREC);      /* save last string */
			  PRT_PREC = p->u.odd.str;
			  break;
	case TK_PROMPT  : if(p->u.odd.str == NULL)
				printf("\n");
			    else
				printf("\n%s", p->u.odd.str);
			  break;
	case TK_RPREC   : /* free(PRT_PREC);  free here will blow away last  */
			  PRT_PREC = pop_file(12);   /* restore last setting */
			  break;
	case TK_RTRIG   : /* free(fp);  free here will blow away last entry  */
			  fp = pop_file(13);         /* restore last setting */
			  TRIG_CONV = *fp;
			  break;
	default         : break;
	};

}

/*****************************************************************************/
/***  FUNCTION walk_tree - This function walks the AST and invokes         ***/
/***  the functions that are listed by every walked production (token).    ***/
/*****************************************************************************/

void walk_tree(struct cdr *p)
{

if(p)
    {
    switch(p->prod)
	{
	case INTEGER 			:
		if(DEBUG)printf("\nINTEGER = %ld", p->u.n.i);
		walk_integer(p);
		break;
	case FLOAT			:
		if(DEBUG)printf("\nFLOAT = %f", p->u.n.f);
		walk_float(p);
		break;
	case MATH                       :
		if(DEBUG)printf("\nMATH");
		walk_math(p);
		break;
	case EXPRESSION                 :
		if(DEBUG)printf("\nEXPRESSION");
		if(p->u.e.operation == ADD)
			if(DEBUG)printf(" ADD");
		if(p->u.e.operation == SUBTRACT)
			if(DEBUG)printf(" SUBTRACT");
		walk_expression(p);
		break;
	case TERM                       :
		if(DEBUG)printf("\nTERM");
		if(p->u.t.operation == MULTIPLY)
			if(DEBUG)printf(" MULTIPLY");
		if(p->u.t.operation == DIVIDE)
			if(DEBUG)printf(" DIVIDE");
		walk_term(p);
		break;
	case FACTOR                     :
		if(DEBUG)printf("\nFACTOR");
		walk_factor(p);                /* RECURSE DOWN EXPRESS NODE  */
		break;
	case OBJECT                     :
		if(DEBUG)printf("\nOBJECT");
		walk_object(p);
		break;
	case BIT                     :
		if(DEBUG)printf("\nBOOLEAN");
		walk_bit(p);
		break;
	case BYTE                    :
		if(DEBUG)printf("\nBOOLEAN");
		walk_tree(p->u.b.express1);    /* RECURSE DOWN EXPRESS1 NODE */
		walk_tree(p->u.b.express2);    /* RECURSE DOWN EXPRESS2 NODE */
		break;
	case MISC                       :
		if(DEBUG)printf("\nMISC");
		walk_misc(p);
		break;
	case EQUALS                     :
	case ASSIGN                     :
		if(DEBUG)printf("\nASSIGN");
		walk_tree(p->u.a.express);  /* RECURSE DOWN EXPRESS NODE     */
		walk_assign(p);
		break;
	case TK_MACRO_ID                :
		if(DEBUG)printf("\nMACRO");
		walk_macro(p);                 /* RECURSE DOWN EXPRESS NODE  */
		break;
	case COERCION                   :
		if(DEBUG)printf("\nCOERCION");
		walk_tree(p->u.c.express);  /* RECURSE DOWN EXPRESS NODE     */
		walk_coercion(p);
		break;
	case TK_GET                     :
		if(DEBUG)printf("\nTK_GET");
		walk_get(p);
		break;
	case STATEMENT                  :
		if(DEBUG)printf("\nSTATEMENT");
		while(pop());                  /* REWRITE TO FREE STACK MEM  */
		walk_tree(p->u.s.states);      /* RECURSE DOWN STATES NODE   */
		walk_tree(p->u.s.next);        /* RECURSE DOWN NEXT NODE     */
		break;
	case COMPILATION_UNIT		:
		if(DEBUG)printf("\nCOMPLITION_UNIT");
		walk_tree(p->u.cu.states);     /* RECURSE DOWN PROC NODE     */
		while(pop());                  /* MAKE SURE STACK IS CLEAR   */
		break;
	case TK_CORELEFT		  :
		if(DEBUG)printf("\nCORELEFT");
		walk_coreleft(p);
		break;
	default                         :
	       semantic_err(ERRFILE, p, 0); /* REALLY CONFUSED               */
	}                                   /* END case(p->prod)             */
   }                                        /* END if(p)                     */
}

/*****************************************************************************/
/***  FUNCTION delete_tree - This function walks the AST and deletes the   ***/
/***  nodes to free up the memory.  This function should not be invoked    ***/
/***  after macro definitions(they are reuseable) or loops.                ***/
/*****************************************************************************/

void delete_tree(struct cdr *p)
{

if(p)
    {
    switch(p->prod)
	{
	case INTEGER 			:
		delete_tree(p->u.n.exponent);
		free(p->symbol);
		free(p);
		break;
	case FLOAT			:
		delete_tree(p->u.n.exponent);
		free(p->symbol);
		free(p);
		break;
	case MATH                       :
		delete_tree(p->u.m.express);
		delete_tree(p->u.m.exponent);
		free(p->symbol);
		free(p);
		break;
	case EXPRESSION                 :
		delete_tree(p->u.e.term);
		delete_tree(p->u.e.express);
		free(p->symbol);
		free(p);
		break;
	case TERM                       :
		delete_tree(p->u.t.term);
		delete_tree(p->u.t.factor);
		free(p->symbol);
		free(p);
		break;
	case FACTOR                     :
		delete_tree(p->u.f.express);
		delete_tree(p->u.f.exponent);
		free(p->symbol);
		free(p);
		break;
	case OBJECT                     :
		delete_tree(p->u.o.exponent);
		free(p->u.o.symbol);
		free(p);
		break;
	case BIT                     :
		delete_tree(p->u.b.express1);
		delete_tree(p->u.b.express2);
		free(p->symbol);
		free(p);
		break;
	case BYTE                    :
		delete_tree(p->u.b.express1);    /* RECURSE DOWN EXPRESS1 NODE */
		delete_tree(p->u.b.express2);    /* RECURSE DOWN EXPRESS2 NODE */
		free(p->symbol);
		free(p);
		break;
	case MISC                       :
		delete_tree(p->u.odd.code);    /* RECURSE DOWN EXPRESS1 NODE */
		free(p->symbol);
		free(p);
		break;
	case EQUALS                     :
	case ASSIGN                     :
		delete_tree(p->u.a.express);  /* RECURSE DOWN EXPRESS NODE     */
		delete_tree(p->u.a.id);       /* RECURSE DOWN IDENTIFIER NODE  */
		free(p->symbol);
		free(p);
		break;
	case TK_MACRO_ID                :
		free(p->symbol);
		free(p);
		break;
	case COERCION                   :
		delete_tree(p->u.c.express);  /* RECURSE DOWN EXPRESS NODE     */
		free(p->symbol);
		free(p->u.c.literal);
		free(p);
		break;
	case TK_GET                     :
		delete_tree(p->u.o.exponent);
		free(p->symbol);
		free(p->u.o.symbol);
		free(p);
		break;
	case STATEMENT                  :
		delete_tree(p->u.s.states);      /* RECURSE DOWN STATES NODE   */
		delete_tree(p->u.s.next);        /* RECURSE DOWN NEXT NODE     */
		free(p->symbol);
		free(p);
		break;
	case COMPILATION_UNIT		:
		delete_tree(p->u.cu.states);     /* RECURSE DOWN PROC NODE     */
		free(p->symbol);
		free(p);
		break;
	case TK_CORELEFT		  :
		free(p->symbol);
		free(p);
		break;
	default                         :
	       semantic_err(ERRFILE, p, 0); /* REALLY CONFUSED               */
	}                                   /* END case(p->prod)             */
   }                                        /* END if(p)                     */
}



/*****************************************************************************/
/****************************          FINIS        **************************/
/*****************************************************************************/