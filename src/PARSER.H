/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY -  4/90 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/***    PARSER.H - THIS FILE CONTAINS ALL THE STRUCTURES THAT NEED TO BE   ***/
/***    PUT INTO THE PARSING TREE.                                         ***/
/*****************************************************************************/

extern struct cdr;

struct comp_unit                          /* COMPILATION UNIT PRODUCTION     */
	{
	struct cdr *states;               /* POINTER TO PROCEDURE STRUC      */
	};

struct states                             /* STATEMENT STRUCTURE             */
	{
	struct cdr *states;               /* POINTER TO STATEMENT            */
	struct cdr *next;                 /* POINTER TO NEXT STATEMENT       */
	};

struct  assignment                        /* ASSIGNMENT STRUCTURE            */
	{
	struct cdr *express;              /* POINTER TO EXPRESSION           */
	unsigned coercion;
	struct cdr *id;                   /* POINTER TO DESTINATION OBJECT   */
	};

struct  coercion                          /* COERSION   STRUCTURE            */
	{
	struct cdr *express;              /* POINTER TO EXPRESSION           */
	unsigned coercion;
	unsigned base;
	char *literal;
	};

struct math                               /* STRUCT OF MATH FUNCTION         */
	{
	unsigned operation;               /* WHAT TYPE OF MATH FUNCTION      */
	struct cdr *express;              /* WHAT TO DO IT TO                */
	unsigned op2;                     /* SECONDARY EXPONENT OPERATION    */
	struct cdr *exponent;             /* FOR TRIG FUNCTIONS i.e. sin^2   */
	};

struct express                            /* EXPRESSION STRUCTURE            */
	{
	unsigned operation;               /* TOKEN OF OPERATION              */
	struct cdr *term;                 /* POINTER TO TERM STRUCT          */
	struct cdr *express;              /* POINTER TO OTHER EXPRESSION     */
	};

struct bool                               /* STRUC FOR BOOLEAN BYTEWISE OP   */
	{
	unsigned operation;
	struct cdr *express1;
	struct cdr *express2;
	};

struct xterm                              /* TERM STRUCT                     */
	{
	unsigned operation;               /* OPERATION TO BE PERFORMED       */
	struct cdr *term;                 /* PNTR TO TERM STRUCT             */
	struct cdr *factor;               /* PNTR TO FACTOR STRUCT           */
	};

struct xfactor                            /* FACTOR STRUCT ALSO FOR MACROS   */
	{
	unsigned operation;               /* OPERATION TO BE PERFORMED       */
	struct cdr *express;              /* POINTER TO OTHER NODES          */
	unsigned op2;                     /* SECONDARY EXPONENT OPERATION    */
	struct cdr *exponent;             /* POINTER TO SECONDARY OPERATION  */
	};

struct xobject                            /* OBJECT STRUCTURE                */
	{
	char *symbol;                     /* OBJECT IDENTIFIER               */
	unsigned id_number;               /* VARIABLE TOKEN NUMBER           */
	unsigned op2;                     /* SECONDARY EXPONENT OPERATION    */
	struct cdr *exponent;             /* EXPONENT OF OBJECT              */
	};


struct number                             /* STRUCT OF INTEGER OR FLOAT      */
	{
	long i;                           /* INTEGER VALUE OF NUMBER         */
	double f;			  /* FLOATING POINT VALUE OF NUMBER  */
	unsigned op2;                     /* SECONDARY EXPONENT OPERATION    */
	struct cdr *exponent;		  /* EXPONENT OF NUMBER              */
	};

struct odd_funcs                          /* STRUCT OF MISC FUNCTIONS        */
	{
	unsigned operation;               /* OPERATION TO BE PERFORMED       */
	char *str;                        /* STRING FOR PREC, PROMPT, ETC.   */
	struct cdr *code;                 /* EXPONENT OF NUMBER              */
	};


struct cdr
	{
	unsigned line;                   /* LINE NUMBER                      */
	unsigned column;                 /* COLUMN NUMBER                    */
	unsigned prod;                   /* PRODUCTION TYPE                  */
	unsigned attrib;                 /* ATTRIBUTES OF STRUCTURE          */
	char *symbol;                    /* USED FOR PARSER DEBUG            */
	union
	    {
	    struct math m;
	    struct number n;
	    struct xobject o;
	    struct xfactor f;
	    struct xterm t;
	    struct express e;
	    struct assignment a;
	    struct coercion c;
	    struct states s;
	    struct bool b;
	    struct comp_unit cu;
	    struct odd_funcs odd;
	    }u;
	};

extern struct cdr *CU;           /* POINTER TO TOP OF ABSTRACT SYNTACTS TREE */

/*****************************************************************************/
/*****                            FINIS                                  *****/
/*****************************************************************************/