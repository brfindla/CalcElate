/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY -  4/90 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/******       STACK FUNCTIONS - THESE FUNCTIONS ARE USED TO RESOLVE     ******/
/******       THE STACK REQUIREMENTS OF THE PROGRAM.                    ******/
/*****************************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

struct stack                            /* DECLARE STACK STRUCTURE           */
	{
	void *object;
	struct stack *next;
	};

struct stack *LOCAL_TOP = NULL;         /* TOP OF CURRENT EXPRESSION STACK   */
struct stack *STACK_STACK = NULL;       /* TOP OF STACK OF EXPRESSION STACKS */

		      /* FP array is used by function push_file and pop_file */
struct stack *FP[30] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL,
			 NULL, NULL, NULL, NULL, NULL, NULL, NULL,
                         NULL, NULL, NULL, NULL, NULL, NULL, NULL,
                         NULL, NULL, NULL, NULL, NULL, NULL, NULL,
			 NULL, NULL };

void *DUMMY_NULL = (void *)&DUMMY_NULL;  /* Used by func push_file, pop_file */

/*****************************************************************************/
/******  Function push_pop - This func maintains a stack  of pointers   ******/
/******  to void types (Your choice). What is pointed to structs,       ******/
/******  strings, etc. must be created/destroyed outside of this func.  ******/
/******  Placing a pointer into the object argument PUSHes that pointer ******/
/******  value onto the stack. That same pointer is returned if all     ******/
/******  goes well, if an allocation problem occurs, a NULL is retned.  ******/
/******  A POP function is performed by placing a NULL into the object. ******/
/******  PTNR is retned. On stack underflow, the funct returns a NULL.  ******/
/******  A pntr to the top of the stack is mantained by the arg **top,  ******/
/******  which is passed by &external_struct_pntr.  This is done so     ******/
/******  that several stacks can be maintained by this one function.    ******/
/*****************************************************************************/

void *push_pop( struct stack **top, void *object)
{
struct stack *temp;	          	    /* AND TEMP PTR FOR MANIPULATION */
void *ret_object;


if(object)                                  /* IF PUSHING A STRUCT           */
   {
   if(*top == NULL)                         /* FIRST CALL TO push IS NULL    */
	{
	*top = (struct stack *) malloc(sizeof(struct stack));
	if(!(*top))
	  return(NULL);           /* TEST FOR GOOD ALLOC AND RETURN IF BOGUS */
	(*top)->object = object;  /* SET TO PNT TO FUNCTION AND NULL BOTTOM  */
	(*top)->next = NULL;
	}
    else
	{
	temp = *top;
	*top = (struct stack *)malloc(sizeof(struct stack));
	if(!(*top))
	  return(NULL);           /* TEST FOR GOOD ALLOC AND RETURN IF BOGUS */
	(*top)->object = object;  /* SET TO PNT TO FUNCTION AND NULL BOTTOM  */
	(*top)->next = temp;
	}
   }                           /* END PUSH */
else
   {                           /* START POP */
   if(!(*top))
	return(0);             /* TEST FOR BOTTOM OF STACK, RETURN IF BOTTOM */
   ret_object = (*top)->object;/* QUE UP POINTER FOR RETURN                  */
   temp = (*top);              /* SHUFFLE OUT STRUCT TO BE DISCARDED         */
   (*top) = (*top)->next;      /* ADJUST THE TOP OF THE STACK                */
   free(temp);                 /* CHUCK EMPTY HUSK ONTO COMPOST HEAP         */
   }

return(ret_object);
}

/*****************************************************************************/
/******  Function next_express - This func sets up a fresh stack        ******/
/******  for the contents of a new expression to be pushed onto.        ******/
/******  This is a push onto the stack of stacks, creating a new stack  ******/
/******  for the push() and pop() functions. This is a stack of stacks. ******/
/*****************************************************************************/

void next_express(void)
{
push_pop(&STACK_STACK, LOCAL_TOP);          /* PUSH FOR NEW EXPRESSION STACK */
LOCAL_TOP = NULL;
}

/*****************************************************************************/
/******  Function past_express - This func pops back to the old express ******/
/******  stack.  This is a pop of the stack of stacks.  It returns to   ******/
/******  the previous stack that the push() and pop() functions used.   ******/
/*****************************************************************************/

void past_express(void)
{
LOCAL_TOP = push_pop(&STACK_STACK, NULL);   /* POP FOR PAST EXPRESSION STACK */
}

/*****************************************************************************/
/***  FUNCTION  clear_stack - This function  insure the stack              ***/
/***  is cleared before use, It returns a nonzero if anything was on the   ***/
/***  stack (INDICATING ALL IS NOT RIGHT), else a zero if empty.           ***/
/*****************************************************************************/

int clear_stack(void)
{
void *test;
int bogus = 0;

test = push_pop(&LOCAL_TOP, NULL);          /* POP STACK                     */

while(test)
	{
	bogus = 1;                          /* IF ! NULL, SET FLAG FOR RETN  */
	test = push_pop(&LOCAL_TOP, NULL);  /* REPEAT UNTIL STACK IS EMPTY   */
	}

return(bogus);
}

/*****************************************************************************/
/****  Functions push_file and pop_file stacks are assigned to each of    ****/
/****  the following functions, and should not be reused for any other    ****/
/****  purpose.                                                           ****/
/****    STACK#           FUNCTION USED          PURPOSE                  ****/
/****    --------------------------------------------------------------   ****/
/****    1                x_include (parser.c)   maintain filename.ext    ****/
/****    2                x_include (parser.c)   maintain input *FP       ****/
/****    3                x_include (parser.c)   maintain output *FP      ****/
/****    4                preprocessor(parser.c) maintain output *FP      ****/
/****    5                get (parser.c)         maintain output *FP      ****/
/****    6                get (parser.c)         maintain input *FP       ****/
/****    7                get (parser.c)         maintain get *FP stack   ****/
/****    8                walk_get (semantic.c)  maintain get *FP stack   ****/
/****    9                walk_get (semantic.c)  maintain ouput *FP       ****/
/****    10               walk_get (semantic.c)  maintain input *FP       ****/
/****    11               main (control.c)       maintain filename.ext    ****/
/****    12               walk_misc (semantic.c) maintain RPREC;          ****/
/****    13               walk_misc (semantic.c) maintain RTRIG;          ****/
/*****************************************************************************/
/******  Function push_file - This function  has two input arguments,    *****/
/******  the first defines what stack in the array of stacks is to be    *****/
/******  used, the second is the file pointer to be pushed.  If the      *****/
/******  file pointer is null, this function pushes a dummy file pntr    *****/
/******  that the sister function "pop_file" knows is to be a null.      *****/
/*****************************************************************************/

void push_file(unsigned offset, void *fp)
{
if(!fp)
	push_pop(&FP[offset], DUMMY_NULL);
     else
	push_pop(&FP[offset], fp);
}

/*****************************************************************************/
/******  Function pop_file - This function  has one input argument,      *****/
/******  the defines what stack in the array of stacks is to be          *****/
/******  used. If the pointer poped is global DUMMY_NULL, the func       *****/
/******  returns a null. The first arg pushed on any stack can never     *****/
/******  be popped off. It is used as the default in the event that      *****/
/******  there are more pops than pushes.                                *****/
/*****************************************************************************/

void *pop_file(unsigned offset)
{
void *retn, *test;

retn = push_pop(&FP[offset], NULL);        /* POP probable ret val off stack */


if(retn)                                   /* POP off next for NULL test     */
	test = push_pop(&FP[offset], NULL);

if(test)                                   /* If not null stuff it back on   */
	push_pop(&FP[offset], test);
     else
	push_pop(&FP[offset], retn);       /* If null, stuff last value on   */

if (retn == DUMMY_NULL)                    /* If dummy null then return NULL */
	retn = NULL;

return(retn);
}

/*****************************************************************************/
/******  Function macro_stack - This func maintains the stack of pntrs  ******/
/******  to void types (Your choice). What is pointed to structs,       ******/
/******  strings, etc. must be created/destroyed outside of this func.  ******/
/******  Placing a pointer into the input argument PUSHes that pointer  ******/
/******  value onto the stack. That same pointer is returned if all     ******/
/******  goes well, if an allocation problem occurs, a NULL is retned.  ******/
/******  A POP function is performed by placing a NULL into the input,  ******/
/******  PTNR is retned. On stack underflow, the funct returns a NULL.  ******/
/*****************************************************************************/
/*****   pointers to vars needed for macro are pushed and popped.       ******/
/*****************************************************************************/

void *macro_stack( void *p)
{
static struct stack *top =  NULL;

return(push_pop(&top, p));
}

/*****************************************************************************/
/******  Function token_stack - This func maintains the stack of pntrs  ******/
/******  to void types (Your choice). What is pointed to structs,       ******/
/******  strings, etc. must be created/destroyed outside of this func.  ******/
/******  Placing a pointer into the input argument PUSHes that pointer  ******/
/******  value onto the stack. That same pointer is returned if all     ******/
/******  goes well, if an allocation problem occurs, a NULL is retned.  ******/
/******  A POP function is performed by placing a NULL into the input,  ******/
/******  PTNR is retned. On stack underflow, the funct returns a NULL.  ******/
/*****************************************************************************/
/*****   This function is used to save the contents of struct cdr CUR.  ******/
/*****************************************************************************/

void *token_stack( void *p)
{
static struct stack *top =  NULL;

return(push_pop(&top, p));
}

/*****************************************************************************/
/******  Function macro_stack - This func maintains the stack of pntrs  ******/
/******  to void types (Your choice).  What is pointed to struct cdr    ******/
/******  expression that each macro arg has its own stack to.           ******/
/******  A POP function is performed by placing a NULL into the input,  ******/
/******  PTNR is retned. On stack underflow, the funct returns a NULL.  ******/
/*****************************************************************************/
/*****   This function is used to save the contents of struct cdr CUR.  ******/
/*****************************************************************************/

void *macro_arg_stack( void *stack_top, void *p)
{
void *ret;
ret = push_pop(stack_top, p);
return(ret);
}

/*****************************************************************************/
/*****    FUNCTION push - This Function is used to push expression       *****/
/*****    arguments onto for later evaluation.  Returns Nothing.         *****/
/*****    A NULL pointer passed as an argument is not pushed onto the    *****/
/*****    stack.                                                         *****/
/*****************************************************************************/

void push(void *object)
{
if(object)
	push_pop(&LOCAL_TOP, object);
}

/*****************************************************************************/
/*****    FUNCTION pop -  Pops next argument off stack and returns it.   *****/
/*****    If top of the stack is reached, a NULL pointer is returned.    *****/
/*****************************************************************************/

void *pop(void)
{
return(push_pop(&LOCAL_TOP, NULL));
}

/*****************************************************************************/
/******                                                                 ******/
/******                            - FINIS -                            ******/
/******                                                                 ******/
/*****************************************************************************/
