/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY -  4/90 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/******       LEXICAL ANALIZER - THIS FILE CONTAINS THE LEX WHICH IS    ******/
/******       COMPOSED OF:                                              ******/
/******       ( 1 )  A HASH TABLE IMPLEMENTED BY THE BOSTON HASH        ******/
/******       ALGORITHM ( BASICALLY A HASH TABLE OF HASH TABLES).       ******/
/******       IT IS CAPABLE OF LOAD AND LOOKING UP MANY THOUSANDS OF    ******/
/******       SYMBOLS WITHOUT BOGGING DOWN, UNLIKE REGULAR HASHING      ******/
/******       ALGORITHMS, IT GROWS DYNAMICALLY WITH THE AMOUNT OF       ******/
/******       ELEMENTS IN THE TABLE.                                    ******/
/******       ( 2 ) A RESERVED WORD LOADING FUNCTION THAT LOAD ALL THE  ******/
/******       RESERVED SYMBOLS AND THEIR TOKENS INTO THE HASH TABLE.    ******/
/******       ( 3 ) THE LEX, WHICH CONSISTS OF:                         ******/
/******         (A) A SCANNER - WHICH BURNS THOUGH COMMENTS AND         ******/
/******             WHITESPACE.                                         ******/
/******         (B) A NUMBER CONVERSION ROUTINE WHICH CONVERTS          ******/
/******             INTEGERS, FLOATS, EXPONENTIAL, BINARY, OCTAL,       ******/
/******             AND HEXADECIMAL NOTATION TO REGULAR NUMBERS.        ******/
/******         (C) A LITERAL CONVERSION ROUTINE WHICH SAVES AS A       ******/
/******             STRING ANYTHING THAT IN BETWEEN <>, "", OR ''.      ******/
/******         (D) A IDENTIFIER ROUTINE THAT GETS ANY STRING, LOOKS    ******/
/******             IT UP IN THE HASH TABLE TO SEE IF IT'S A RESERVED   ******/
/******             WORD, OR A VARIABLE.                                ******/
/******                                                                 ******/
/******       ON INITIALIZATION : THE RESERVED WORDS ARE LOADED INTO    ******/
/******          THE HASH TABLE.                                        ******/
/******       USE : THE LEX IS CALLED BY THE PARSING SECTION, EACH TIME ******/
/******          IT IS CALLED IT RETURNS ONLY ONE TOKEN STRUCTURE. THE  ******/
/******          TOKEN STRUCTURE DEFINITION IS CONTAINED IN "STRUCT.H". ******/
/******          TOKENS ARE DEFINED IN "RESERVED.H". THE LEX PRINTS     ******/
/******          EVERY CHARACTER IT PROCESSES TO "FILE *LEXOUT" SO      ******/
/******          THE OUTPUT CAN BE EASILY TURNED OFF BY DEFINING        ******/
/******          "LEXOUT" AS A NULL POINTER, OR REDIRECTED TO A FILE,   ******/
/******          STANDARD OUT (YOUR CRT), OR TO A PRINTER, ETC.         ******/
/*****************************************************************************/

	/* THE ANSI STANDARD .H FILES ARE BETWEEN THE <> BRACKETS    */
	/* ALL CalcElate 1.0 ".H" FILES ARE BETWEEN THE "" BRACKETS  */

#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>              /* USED FOR RANGE CHECKING ON INT           */
#include "RESERVED.H"            /* CONTAINS RESERVED WORDS AND TOKENS       */
#include "STRUCT.H"              /* CONTAINS SYMBOL STRUCTS AND ALL OTHERS   */
#include "COMMON.H"              /* CONTAINS ALL GLOBAL DECLARATIONS         */

		/* ALL GLOBAL DECLARATIONS ARE UPPERCASE */

FILE *LEXOUT= NULL;                     /* OUTPUT ECHOED TO THIS OUTPUT      */
struct SYMTABLE **HASH[TABLE];          /* BOSTON HASH TABLE - STATIC MAIN   */
struct SYMTABLE TOKEN;                  /* STRUCTURE OF TOKEN IN PROCESS     */
char LEXEME[80] = {'\0'};               /* GLOBAL THAT TK_STRUC.SVAL PNTS TO */
unsigned LINE = 1;                      /* GLOBAL LINE NUMBER  IN PROCESS    */
unsigned COLUMN = 1;                    /* GLOBAL COLUMN NUM. IN PROCESS     */
int EOF_FLAG = 0;                       /* FLAG USED BY TOKEN RING BUFFER    */
int TAB = 8;                            /* GLOBAL TAB - DEFINES TAB SPACING  */

/*****************************************************************************/
/***  Function initialize_hash - This func initializes (NULLS) all the     ***/
/***  the pointers in the hash table. REQUIRES table pointer and count.    ***/
/*****************************************************************************/

void initialize_boston_hash(struct SYMTABLE **table_pointer[], int count)
{
int inc;
for(inc = 0; inc < count; inc++)
	*table_pointer[inc] = NULL;

}

/*****************************************************************************/
/***  Function get_SYMTABLE_struc - This func allocates a struct to be     ***/
/***  inserted into the hash table.  It also inits all the fields in the   ***/
/***  structure.   If all goes well, the function returns a pntr to the    ***/
/***  alloced and filled structure, if something goes arry, a null is ret. ***/
/*****************************************************************************/

struct SYMTABLE *get_struc(char *symbol, unsigned token)
{
struct SYMTABLE *p;

p = (struct SYMTABLE *)malloc(sizeof(struct SYMTABLE));  /* ALLOCATE STRUCT  */
if(p)
   {
   p->symbol = get_str(symbol);
   p->token = token;		       /* COPY TOKEN INTO STRUCTURE */
   p->line = 0;
   p->column = 0;
   p->id = 0;
   p->attrib = 0;
   p->ival = 0;
   p->fval = 0.0;
   p->macro_args = 0;
   p->mac_express = NULL;
   p->comment = NULL;
   p->macro = NULL;
   p->next = NULL;
   }
 else
   {
   sys_err(ERRFILE, 1);                             /* CALL ERROR MESSAGE #1 */
   exit(1);
   }

return(p);
}

/*****************************************************************************/
/***  Function boston_lock_smith - This func forges a pair of (hopefully)  ***/
/***  unique keys from the symbol pointer passed to it. The key returned   ***/
/***  has an eight bit bounds (255 MAX) and little_key has a four bit      ***/
/***  bounds (15 MAX).                                                     ***/
/*****************************************************************************/

unsigned boston_lock_smith( char *symbol, unsigned *little_key)
{
unsigned first, last, middle, key;
int length;

		/* MAKE MAIN KEY FOR 8 BIT HASH TABLE (256 BUCKETS) */

length = strlen(symbol);       		/* GET STRING LENGTH 		     */
middle = symbol[length/2];     		/* MIDDLE CHAR 			     */
first  = symbol[0];            		/* FIRST  CHAR                       */
last   = symbol[length - 1];  		/* LAST   CHAR                       */
last   <<= 4; 				/* FORM KEY BY SHIFTING AROUND BITS  */
middle <<= 4;                           /* INSURE THAT EVERY BIT CAN BE SET  */
key    = last |= first; 		/* OR RESET IN THE 8 BIT COMBO AND   */
key   ^= middle;			/* THAT MAXIMUM RANGE IS 0xFF HEX    */

	/* MAKE LITTLE KEY (4 BITS) FOR SECONDARY HASH - (16 BUCKETS) */

if(length > 1)           /* IF THERE'S ENOUGH, USE 2ND TO LAST AND 2ND CHARS */
	{
	*little_key = (symbol[length - 2] ^ symbol[1]) & 0x0F;
	}
     else                /* IF THERE'S ONLY ONE CHAR MAKE CRUDE KEY          */
	{
	*little_key = symbol[0] & 0x0F;
	}

return(key & 0xFF);                     /* THEN SEND KEY BACK TO CUSTOMER    */
}

/*****************************************************************************/
/***  Function insert - This func inserts a structure into a hash table    ***/
/***  using boston hash algorithm with chaining. Initialized (nulled)      ***/
/***  table of pointers to pointers to structures is required.             ***/
/***  Returns pntr to struct containing symbol in hash or NULL if a bad    ***/
/***  allocation occured.                                                  ***/
/*****************************************************************************/

struct SYMTABLE *insert( struct SYMTABLE **table[], struct SYMTABLE *p,
								 char *comment)
{
struct SYMTABLE **q;               /*  LOCAL POINTER FOR TABLE MANIPULATION  */
unsigned key, little_key;          /*  TWO KEYS FORGED BY boston_lock_smith  */
int inc;                           /*  GENERAL PURPOSE VAR                   */

key = boston_lock_smith(p->symbol, &little_key); /* GET KEYS FROM SYMBOL     */

if(p)                               /* CHECK FOR CORRECT MEMORY ALLOCATION   */
    {
    if(table[key] == NULL)          /* IF NO 2ND HASH TABLE EXISTS, MAKE ONE */
	{
	table[key] = (struct SYMTABLE *)calloc( 16, sizeof(struct SYMTABLE *));
	q = table[key];
	for(inc = 0; inc < 16; inc++)       /* NULL OUT SECOND HASH TABLE    */
		{
		q[inc] = NULL;
		}
	}
     else                                   /* ELSE SECOND HASH TABLE EXISTS */
	{
	q = table[key];
	}

    p->next = q[little_key];               /* INSERT IN FRONT OF THE LIST    */
    q[little_key] = p;                     /* CONNECT REST OF LIST TO END    */
    if(comment)
	p->comment = get_str(comment);     /* INSERT DESCRIPTIVE COMMMENT    */
     else
	p->comment = NULL;                 /* OR NULL IF NO COMMENT OFFERED  */
    }
 else                                      /* IMPROPER MEM ALLOC OCCURED     */
    {                                      /* FREE ALL WITH ERROR MESSAGE    */
    sys_err(ERRFILE, 1);                   /* CALL ERROR MESSAGE #1          */
    exit(1);
    }

return(p);                            /* RETURN NEWLY ENTERED STRUCT OR NULL */
}

/*****************************************************************************/
/***  Function boston_hash_search - This func searches the hash table for  ***/
/***  the symbol passed to it. This is for boston hash with chain. Returns ***/
/***  pointer to struct containing symbol or NULL if not found.            ***/
/*****************************************************************************/

struct SYMTABLE *search(struct SYMTABLE **table[], char *symbol)
{
struct SYMTABLE *p, **q;
unsigned key, little_key;

key = boston_lock_smith(symbol, &little_key);	/* GET KEYS OF THE SYMBOL    */

if(table[key])        			/* IF IT'S NOT A NULL ENTRY, SEARCH  */
	{
	q = table[key];
	p = q[little_key];
	while(1)                         	/* SEARCH DOWN LINK LIST     */
		{
		if(!strcmp(p->symbol, symbol))  /* IF FOUND RETURN THE PTR   */
			return(p);
		if((p->next)&&(p))
			p = p->next;             /* IF MORE, KEEP LOOKING    */
		    else
			return(NULL);            /* IF NO MORE, RETURN HOME  */
		}
	}
    else
	{
	return(NULL);                            /* IF NOT FOUND RETURN NULL */
	}

}

/*****************************************************************************/
/***  Function string_search_hash - This func searches the hash table for  ***/
/***  the symbol passed to it. This is for boston hash with chain. Returns ***/
/***  pointer to struct containing symbol or NULL if not found.            ***/
/*****************************************************************************/

struct SYMTABLE *string_search_hash(struct SYMTABLE **table[], char *str)
{
struct SYMTABLE *pp, **q;              /* LOCAL PNTRS FOR TABLE MANIPULATION */
static struct SYMTABLE *p = NULL;
char *temp_symbol, *temp_comment;
static int inc = 0;
static int cnt = 0;

if(!str)                        /* A NULL CHARACTER STRING RESETS THE SEARCH */
   {
   inc = 0;
   cnt = 0;
   p = NULL;
   return(NULL);
   }

while(p)                         /* IF A MATCH WAS PREVIOUS FOUND p IS VALID */
     {
     pp = p;
     p = p->next;
     temp_symbol = get_str(pp->symbol);
     temp_comment = get_str(pp->comment);
     strupr(temp_symbol);
     strupr(temp_comment);
     if( strstr(temp_symbol, str) || strstr(temp_comment, str))
	{
	free(temp_symbol);
	free(temp_comment);
	return(pp);
	}
     free(temp_symbol);
     free(temp_comment);
     }


while(inc < TABLE)                     /* REPEAT LOOP FOR ALL TABLE INDICES  */
	{
	if(inc == TABLE) return(NULL);
	q = table[inc];
	if(q)
	    {
	    while(cnt < 16)                 /* REPEAT FOR 2NDARY HASH TABLES */
		{
		p = q[cnt];
		cnt++;
		while(p)                    /* IF IT'S A LIST, FOLLOW TO END */
		    {
		    pp = p;
		    p = p->next;
		    temp_symbol = get_str(pp->symbol);
		    temp_comment = get_str(pp->comment);
		    strupr(temp_symbol);
		    strupr(temp_comment);
		    if( strstr(temp_symbol, str) || strstr(temp_comment, str))
				return(pp);
		    }
		}
	    cnt = 0;
	    }
	inc++;
	}

return(NULL);
}

/******************************************************************************/
/***   Function delete - This func looks up in the hash table the symbol   ***/
/***   passed to it, if found, it deletes it and returns a non zero.       ***/
/***   If not found, the function returns a zero.                          ***/
/*****************************************************************************/

int delete(struct SYMTABLE **table[], char *symbol)
{
struct SYMTABLE *p, *d, **q;
unsigned key, little_key;

key = boston_lock_smith(symbol, &little_key);	/* GET KEYS OF THE SYMBOL    */

if(table[key])        			/* IF IT'S NOT A NULL ENTRY, SEARCH  */
	{
	q = table[key];
	p = q[little_key];
	if(!stricmp(p->symbol, symbol))         /* IF FOUND RETURN THE PTR   */
		{
		q[little_key] = p->next;        /* added 6/90 */
		free(p->symbol);                /* FREE THE SYMBOL STRING    */
		free(p);                        /* FREE THE STRUCTURE        */
		return(1);
		}
	d = p;
	while(1)                         	/* SEARCH DOWN LINK LIST     */
		{
		if((p->next)&&(p))
			{
			d = p;
			p = p->next;             /* IF MORE, KEEP LOOKING    */
			}
		    else
			return(0);               /* IF NOT FOUND RETURN 0    */

		if(!stricmp(p->symbol, symbol)) /* IF FOUND RETURN THE PTR   */
			{     /* ??? WHERE IS THE PREVIOUS ??? */
			d->next = p->next;
			free(p->symbol);        /* FREE THE SYMBOL STRING    */
			free(p);                /* FREE THE STRUCTURE        */
			return(1);
			}

		}
	}
    else
	{
	return(0);                               /* IF NOT FOUND RETURN 0    */
	}

}

/*****************************************************************************/
/***   Function dump_table - This func dumps the contents of the hash      ***/
/***   table to stdout.  This is used for debugging purposes only.         ***/
/*****************************************************************************/

void dump_table(struct SYMTABLE **table[], int table_size)
{
struct SYMTABLE *p, **q;               /* LOCAL PNTRS FOR TABLE MANIPULATION */
int inc, cnt;                          /* LOOP COUNTING AUTOMATIC VARS       */

for(inc = 0; inc < table_size; inc++)  /* REPEAT LOOP FOR ALL TABLE INDICES  */
	{
	q = table[inc];
	if(q)
	    {
	    for(cnt = 0; cnt < 16; cnt++)   /* REPEAT FOR 2NDARY HASH TABLES */
		{
		p = q[cnt];
		while(p)                    /* IF IT'S A LIST, FOLLOW TO END */
		    {
		    printf("\n\n 1ST TABLE = %d,  2ND TABLE = %d", inc, cnt);
		    printf("\n SYMBOL = %s,  TOKEN = %u", p->symbol, p->token);
		    p = p->next;
		    }
		}
	    }
	}

}

/*****************************************************************************/
/***   Function wipe_hash - This func frees all the dynamic memory used by ***/
/***   the hash table and all it's elements.  The table is NULLED.         ***/
/***   Must be passed address of the hashtable and it's size.              ***/
/*****************************************************************************/

void boston_wipe_hash(struct SYMTABLE **table[], int table_size)
{
struct SYMTABLE *p, *d, **q;               /* LOCAL PNTRS FOR TABLE MANIPULATION */
int inc, cnt;                          /* LOOP COUNTING AUTOMATIC VARS       */

for(inc = 0; inc < table_size; inc++)  /* REPEAT LOOP FOR ALL TABLE INDICES  */
	{
	q = table[inc];
	if(q)
	    {
	    for(cnt = 0; cnt < 16; cnt ++)  /* REPEAT FOR 2NDARY HASH TABLES */
		{
		p = q[cnt];
		while(p)                    /* IF IT'S A LIST, FOLLOW TO END */
			{
			d = p->next;
			free(p->symbol);       /* FREE SYMBOL STRING & STRUCT   */
			free(p);
			p = d;
			}
		}
	    free(q);
	    }
	table[inc] = NULL;              /* NULL ALL IN MAIN HASH TABLE   */
	}
}

/*****************************************************************************/
/***   Function load_reserved_words - this function loads in all the       ***/
/***   reserved words and the tokens into the boston hash table, it all    ***/
/***   so does basic housekeeping of initializing the column and line nums ***/
/***   and allocating the token structure. Tokens defined in "RESERVED.H". ***/
/*****************************************************************************/

void load_reserved_words(void)
{
struct SYMTABLE *p;

LINE = 1;                 /* GLOBALS USED BY SCANNER MUST BE RESET           */
COLUMN = 1;               /* FOR PROPER SOURCE FILE TRACKING LATER           */
TOKEN.symbol = (char *)calloc(160, sizeof(char));  /* ALLOCATE STRING SPACE  */

	/* LOAD IN ALL THE RESERVED WORDS INTO THE TABLE */

p = get_struc("MACRO", TK_MACRO);
insert( HASH,p, "MACRO DECLARATION: #MACRO <macro_id>(arg1, arg2,..) <expr>;");
p = get_struc("CONST", TK_CONST);
p = insert(HASH, p, "CONSTANT DECLARATION: #CONST 'comment' <id> <expr>;");
p = get_struc("INCLUDE", TK_INCLUDE);
p = insert(HASH, p,"INCLUDE FILE DECLARATION: #INCLUDE '<dv>:\path\file.ext';");
p = get_struc("BIN", TK_BIN);
p = insert(HASH, p, "BINARY COERCION DESCRIPTOR: 15 =[BIN] (= 1111)");
p = get_struc("OCT", TK_OCT);
p = insert(HASH, p, "OCTAL COERCION DESCRIPTOR: 8 =[OCT] (= 10)");
p = get_struc("HEX",TK_HEX);
p = insert(HASH, p,"HEXADECIMAL COERCION DESCRIPTOR 15 =[HEX] (= F)");
p = get_struc("UN",TK_UNS);
p = insert(HASH, p,"UNSIGNED COERCION DESCRIPTOR -1 =[UN] (= 4294967295)");
p = get_struc("PROMPT", TK_PROMPT);
p = insert(HASH, p, "PRINT TO CRT: PROMPT 'comment';");
p = get_struc("OUTOFF", TK_OUTOFF);
p = insert(HASH, p, "OUTPUT TO FILE OFF: OUTOFF; (see OUTON)");
p = get_struc("OUTON", TK_OUTON);
p = insert(HASH, p, "OUTPUT TO FILE ON: OUTON; (see OUTOFF)");
p = get_struc("CLS", TK_CLS);
p = insert(HASH, p, "CLEAR SCREEN COMMAND: CLS;");
p = get_struc("GET", TK_GET);
p = insert(HASH, p, "PROMPT USER FOR INPUT: GET('ENTER A:') := A");
p = get_struc("CORELEFT", TK_CORELEFT);
p = insert(HASH, p, "RETURNS FREE SYSTEM MEMORY: coreleft = (######)");
p = get_struc("EXIT", TK_EXIT);
p = insert(HASH, p, "EXITs CalcElate, return to O.S.: EXIT (same as QUIT)");
p = get_struc("QUIT", TK_QUIT);
p = insert(HASH, p, "QUITs CalcElate, returns to O.S.: QUIT (same as EXIT)");

	/* LOAD MATHAMATICS RESERVED WORDS INTO TABLE */

p = get_struc("LN", TK_LN);
p = insert(HASH, p, "NATURAL LOGARITHM: LN # or LN (<expr>)");
p = get_struc("LOG", TK_LOG);
p = insert(HASH, p, "LOGARITHM BASE 10: LOG # or LOG (<expr>)");
p = get_struc("EX", TK_EX);
p = insert(HASH, p, "INVERSE NATURAL LOGARITHM: EX # or EX (<expr>)");
p = get_struc("EXP", TK_EXP);
p = insert(HASH, p, "INVERSE LOGARITHM BASE 10: EXP # or EXP (<expr>)");
p = get_struc("SIN", TK_SIN);
p = insert(HASH, p, "TRIGONOMETRIC SINE: SIN # or SIN (<expr>)");
p = get_struc("COS", TK_COS);
p = insert(HASH, p, "TRIGONOMETRIC COSINE: COS # or COS (<expr>)");
p = get_struc("TAN", TK_TAN);
p = insert(HASH, p, "TRIGONOMETRIC TANGENT: TAN # or TAN (<expr>)");
p = get_struc("CSC", TK_CSC);
p = insert(HASH, p, "TRIGONOMETRIC COSECANT: CSC # or CSC (<expr>)");
p = get_struc("SEC", TK_SEC);
p = insert(HASH, p, "TRIGONOMETRIC SECANT: SEC # or SEC (<expr>)");
p = get_struc("COT", TK_COT);
p = insert(HASH, p, "TRIGONOMETRIC COTANGENT: COT # or COT (<expr>)");
p = get_struc("ASIN", TK_ASIN);
p = insert(HASH, p, "TRIGONOMETRIC ARC SINE: ASIN # or ASIN (<expr>)");
p = get_struc("ACOS", TK_ACOS);
p = insert(HASH, p, "TRIGONOMETRIC ARC COSINE: ACOS # or ACOS (<expr>)");
p = get_struc("ATAN", TK_ATAN);
p = insert(HASH, p, "TRIGONOMETRIC ARC TANGENT: ATAN # or ATAN (<expr>)");
p = get_struc("ACOT", TK_ACOT);
p = insert(HASH, p, "TRIGONOMETRIC ARC COTANGENT: ACOT # or ACOT (<expr>)");
p = get_struc("ASEC", TK_ASEC);
p = insert(HASH, p, "TRIGONOMETRIC ARC SECANT: ASEC # or ASEC (<expr>)");
p = get_struc("ACSC", TK_ACSC);
p = insert(HASH, p, "TRIGONOMETRIC ARC COSECANT: ACSC # or ACSC (<expr>)");
p = get_struc("SINH", TK_SINH);
p = insert(HASH, p, "TRIGONOMETRIC HYPERBOLIC SINE: SINH# or SINH(<expr>)");
p = get_struc("COSH", TK_COSH);
p = insert(HASH, p, "TRIGONOMETRIC HYPERBOLIC COS: COSH# or COSH(<expr>)");
p = get_struc("TANH", TK_TANH);
p = insert(HASH, p, "TRIGONOMETRIC HYPERBOLIC TAN: TANH# or TANH(<expr>)");
p = get_struc("COTH", TK_COTH);
p = insert(HASH, p, "TRIGONOMETRIC HYPERBOLIC COTANGENT: COTH(<expr>)");
p = get_struc("SECH", TK_SECH);
p = insert(HASH, p, "TRIGONOMETRIC HYPERBOLIC SECANT: SECH(<expr>)");
p = get_struc("CSCH", TK_CSCH);
p = insert(HASH, p, "TRIGONOMETRIC HYPERBOLIC COSECANT: CSCH(<expr>)");
p = get_struc("ABS", TK_ABS);
p = insert(HASH, p, "ABSOLUTE VALUE: ABS(-1) = (1.000000)");
p = get_struc("SQRT", TK_SQRT);
p = insert(HASH, p, "SQUARE ROOT: SQRT(4) = (2.000000) ( SAME AS 2\4 = )");
p = get_struc("INC", TK_INC);
p = insert(HASH, p, "INCREMENT VARIABLE: INC(<var id>) =");
p = get_struc("DEC", TK_DEC);
p = insert(HASH, p, "DECREMENT VARIABLE: DEC(<var id>) =");

p = get_struc("FLOOR", TK_FLOOR);
p = insert(HASH, p, "ROUND NUMBER DOWN: FLOOR # or FLOOR (<expr>)");
p = get_struc("CEIL", TK_CEIL);
p = insert(HASH, p, "ROUND NUMBER UP: CEIL # or CEIL (<expr>)");
p = get_struc("RND", TK_RND);
p = insert(HASH, p, "ROUND NUMBER TO CLOSEST INT: RND# or RND(<expr>)");

p = get_struc("MOD", TK_MOD);
p = insert(HASH, p, "MODULUS - RETN FRACTIONAL PART: MOD# or MOD(<expr>)");
p = get_struc("DEG", TK_DEG);
p = insert(HASH, p, "TRIGONOMETRIC SET UNITS TO DEGREES: DEG;");
p = get_struc("RAD", TK_RAD);
p = insert(HASH, p, "TRIGONOMETRIC SET UNITS TO RADIANS: RAD;");
p = get_struc("GRAD", TK_GRAD);
p = insert(HASH, p, "TRIGONOMETRIC SET UNITS TO GRADIENTS: GRAD;");
p = get_struc("PREC", TK_PREC);
p = insert(HASH, p, "SET PRINTING PRECISION: PREC'%f'; or PREC'%e';");
p = get_struc("RTRIG", TK_RTRIG);
p = insert(HASH, p, "TRIGONOMETRIC RESTORE LAST USED TRIG UNITS: RTRIG;");
p = get_struc("RPREC", TK_RPREC);
p = insert(HASH, p, "RESTORE LAST USED PRINTING PRECISION: RPREC;");


		/* BITWISE AND BOOLEAN EXPRESSIONS */

p = get_struc("AND", TK_AND);
p = insert(HASH, p, "BITWISE AND: 01010B AND 01111B =[BIN] (= 1010)");
p = get_struc("OR", TK_OR);
p = insert(HASH, p, "BITWISE OR: 01010B OR 01111B =[BIN] (= 1111)");
p = get_struc("XOR", TK_XOR );
p = insert(HASH, p, "BITWISE XOR: 01010B XOR 01111B =[BIN] (= 0101)");
p = get_struc("NOT", TK_NOT);
p = insert(HASH, p, "BITWISE NOT: 01111B =[HEX] (= FFFFFFF0)");
p = get_struc("NOR", TK_NOR);
p = insert(HASH, p, "BITWISE NOR: 01000B NOR 01100B =[HEX] (= FFFFFFF3)");
p = get_struc("XNOR", TK_XNOR );
p = insert(HASH, p, "BITWISE XNOR: 01010B XNOR 01111B =[HEX] (= FFFFFFFA)");
p = get_struc("NAND", TK_NAND);
p = insert(HASH, p, "BITWISE NAND: 01010B NAND 01111B =[HEX] (= FFFFFFF5)");

}

/*****************************************************************************/
/***  Function look_ahead_2 - Is one way to look ahead two chars           ***/
/***  into the INFILE and still restore it (ungetc two chars).             ***/
/***  You cannot ungetc twice in a row from the same function and still    ***/
/***  restore the INFILE, so this function is necessary.                   ***/
/*****************************************************************************/

char look_ahead_2(FILE *strm)
{
char ahead;

ahead = fgetc(strm);
ungetc(ahead, strm);

return(ahead);
}

/*****************************************************************************/
/***  Function scanner - eats whitespace and comments until it gets to a   ***/
/***  Non whitespace charater (NOT a comment) it returns the next char to  ***/
/***  be read to the calling function and ques up on the next valid lexem. ***/
/***  It also places the LINE and COLUMN number into the structure token.  ***/
/*****************************************************************************/

int scanner(FILE *strm)
{
char ws;                            /* White Space test char                 */
int bail_out;                       /* Loop breaker variable                 */

do
  {
  bail_out = 1;                     /* Set valid lexeme flag true            */
  ws = fgetc(strm);                 /* Get the Char for test                 */

  switch (ws)
	{
	case ' ' : COLUMN++;
		   fputc(ws, LEXOUT);       /* OUTPUT FILE ECHO            */
		   bail_out = 0;
		   break;
	case '\t': COLUMN += TAB;            /* NEEDS GLOBAL TAB DEFINED     */
		   fputc(ws, LEXOUT);       /* OUTPUT FILE ECHO             */
		   bail_out = 0;
		   break;
	case '\n': fputc(ws, LEXOUT);       /* OUTPUT FILE ECHO             */
		   bail_out = 0;
		   COLUMN = 1;
		   break;
	case '\r': LINE++;
		   fputc(ws, LEXOUT);       /* OUTPUT FILE ECHO             */
		   bail_out = 0;
		   break;
	case '/' : if('*' == look_ahead_2(strm))    /* SEE IF IT'S A COMMENT */
		     {
		     fputc(ws, LEXOUT);            /* OUTPUT FILE ECHO      */
		     while((ws != 0x1A)&&(ws != EOF)&&(!((ws == '*')&&
			   ('/' == look_ahead_2(strm)))))
				{
				ws = fgetc(strm);
				fputc(ws, LEXOUT);    /* OUTPUT FILE ECHO  */
				if(ws == '\n')
					{
					LINE++;
					COLUMN = 1;
					}
				    else
					COLUMN++;
				}
			ws = fgetc(strm);    /* READ TRAILING "/" OF COMMENT */
			fputc(ws, LEXOUT);  /* OUTPUT FILE ECHO             */
			COLUMN++;            /* INCREMENT COLUMN             */

		     if ((ws != EOF)||(ws != 0x1A))     /* IF IT'S EOF, BAIL OUT */
			{
			bail_out = 0;
			}
		     }
		   break;
	}                                           /* END SWITCH STATEMENT  */
  }while (!bail_out);                               /* END OF WHILE DO       */
ungetc(ws,strm);                                    /* BACKUP ONE CHAR       */
return(ws);                                         /* AND PASS IT BACK      */
}

/*****************************************************************************/
/***  Function process_err - This function is a simple error clean up      ***/
/***  routine that needs the error number passed in as an argument.        ***/
/*****************************************************************************/

void process_err( FILE *strm, int error)
{
syntax_err(ERRFILE, error);        /* SHOULD NEVER MAKE IT HERE      */
TOKEN.token = ERROR;               /* RETURN ERROR TO STRUCT         */
help_mr_wizard(strm);              /* READ UNTIL WHITE SPACE         */
return;
}

/*****************************************************************************/
/***  Function base - returns the base of the floating point value of a    ***/
/***  base when in format :<base 2-36>:<whole nums>.<decimal part>         ***/
/***  >>>>>> THIS PROCEDURE SHOULD BE REWRITTEN, CAN BE MUCH SHORTER <<<<< ***/
/*****************************************************************************/

void base_num(FILE *strm, int base)
{
char number[160];                  /* STRING INTO WHICH NUMBER IS COPIED     */
char let;                          /* INDIVIDUAL LETTER OF STREAM TO BE READ */
double whole = 0;
double frac = 0;
int cnt, dec, inc;


TOKEN.token = FLOAT;

if((base < 2)||(base > 36))                /* TEST RANGE                     */
	{
	process_err(strm, 36);
	return;
	}

cnt = 0;
number[cnt] = toupper(fgetc(strm));

while(isalnum(number[cnt]))              /* GET STRING UNTIL DECIMAL OR END  */
	{
	COLUMN++;
        fputc(number[cnt], LEXOUT);
	number[++cnt] = toupper(fgetc(strm));
	}
let = number[cnt];
ungetc(number[cnt], strm);
number[cnt--] = '\0';
strcpy(TOKEN.symbol,number);
dec = cnt;
for(cnt = 0; dec >= 0; dec--, cnt++)   /* CONVERT ALL BEFORE "." TO BASE 10 */
	{
	if(number[dec] < 0x3A)          /* CONVERT ASCII 0 - 9 TO NUMBERS    */
	    inc = number[dec] - 0x30;
	else
	    inc = number[dec] - 0x37;   /* CONVERT A - Z TO 11 - 36          */
	if((inc < 0)||(inc >= base))
		{
		process_err(strm, 9);
		return;
		}
	whole = whole + (inc * pow((double)base, (double)(cnt)));
	}

if(let == '.')
	{
	COLUMN++;
	fputc(fgetc(strm), LEXOUT);
	cnt = 0;
        number[cnt] = toupper(fgetc(strm));
	while(isalnum(number[cnt]))      /* GET STRING UNTIL DECIMAL OR END  */
		{
		COLUMN++;
		fputc(number[cnt], LEXOUT);
		number[++cnt] = toupper(fgetc(strm));
		}
	ungetc(number[cnt], strm);
	number[cnt--] = '\0';
	dec = cnt;
	for(cnt = 0; dec >= 0; dec--, cnt++)  /* CNVRT AFTER "." TO BASE 10  */
		{
		if((int)number[cnt] < 0x3A)        /* CONVERT ASCII 0 - 9 TO NUM  */
		    inc = number[cnt] - 0x30;
		else
		    inc = number[cnt] - 0x37; /* CONVERT A - Z TO 11 - 36    */
		if((inc < 0)||(inc >= base))                   /* RANGE TEST */
			{
			process_err(strm, 9);
			return;
			}
		frac = frac + (inc * pow((double)base, (double)(-(cnt + 1))));
		}
	whole += frac;
	}

TOKEN.fval = whole;
}

/*****************************************************************************/
/***  Function atob - returns an long int derived from a null              ***/
/***  terminated string of ascii ones and zeros. The returned number can   ***/
/***  be used up to 0xFFFF and be sent a string as long as 16 chars        ***/
/***  long. atob - Ascii TO Binary. ANY VALUE PASSED NOT MADE UP OF ONES   ***/
/***  AND ZEROS (ascii) IS RETURNED AN INDETERMINATE VALUE.                ***/
/*****************************************************************************/

long atob(char binary[])
{
int cnt;
long  multiplier = 1;
long  total = 0;
			/* SLICK, EH? */

for( cnt = strlen(binary) - 1; cnt >= 0; multiplier *= 2)
	if(binary[cnt--] == '1') total += multiplier;

return (total);
}

/*****************************************************************************/
/***  Function digitizer - returns 2 numbers: a value (a long int), and a  ***/
/***  token to the structure TOKEN. This function will discriminate        ***/
/***  between a hexadecimal, decimal, exponential, octal, and binary. It   ***/
/***  performs 16 bit range checking, and makes sure that hex numbers      ***/
/***  always end with an h, decimal with nothing, octal with o or q, and   ***/
/***  binary with b. It also checks to make sure decimal numbers don't     ***/
/***  have any hex letters, octal number don't have any numbers greater    ***/
/***  than seven, and binary numbers have no number greater than 1. It EOF ***/
/***  is encountered, a one is returned, upon any error, a error message   ***/
/***  is issued and the function reads over (ignoring) all that is         ***/
/***  unexpected, and it returns a -1. If all goes well, a 0 is returned.  ***/
/*****************************************************************************/

int digitizer(FILE *strm)
{
char number[160];                /* STRING INTO WHICH NUMBER IS COPIED       */
register char let;               /* SINGLE CHAR READ FROM STRING             */
char twice;                      /* FOR DOUBLE LOOK AHEAD                    */
int is_decimal = 1;              /* IF THE NUMBERS NOT SIGNED, ITS DECIMAL   */
int is_binary = 0;               /* BINARY FLAG, IT'S BINARY IF == 1         */
int is_hex = 0;                  /* HEX FLAG, IF == 1, THE NUMBERS IN HEX    */
int is_octal = 0;                /* OCTAL FLAG, IF == 1, THE NUMBERS IN OCT  */
int is_float = 0;                /* IF THIS FLAG, YER READING A FLOAT        */
int read_hex = 0;                /* IF == 1, SOME LETTER A-F WAS READ        */
int read_octal = 0;              /* IF == 1, SOME LETTER 2 to 7 WAS READ     */
int read_decimal = 0;            /* IF == 1, SOME LETTER 8 or 9 WAS READ     */
int some_numbers = 0;            /* FLAG SOME NUMBERS WERE READ              */
int offset = 0;                  /* OFFSET INTO number[offset] array         */
int bail_out;                    /* LOOP VARIABLE                            */


do
  {
  bail_out = 1;                  /* SET TEST TO BAIL OUT */
  let = fgetc(strm);
  switch(toupper(let))
	{
	case ':': COLUMN++;
		  fputc(let, LEXOUT);             /* OUTPUT FILE ECHO */
		  number[offset] = '\0';
		  sscanf(number,"%d", &some_numbers);
		  base_num(strm, some_numbers);
		  return(0);
	case '.': if(!is_float)
			{
			twice = look_ahead_2(strm);
			if(twice == '.')
				{
				ungetc(let, strm);
				}
			    else
				{
				COLUMN++;
				bail_out = 0;
				fputc(let, LEXOUT);     /* OUTPUT FILE ECHO */
				number[offset++] = let;
				is_float = 1;
				}
			}
		     else
			{
			ungetc(let, strm);
			}
		  break;
	case 'Q':                          /* Q = MICROSOFT OCTAL CONVENTION */
	case 'O':                                              /* IT'S OCTAL */
		  fputc(let, LEXOUT);                   /* OUTPUT FILE ECHO */
		  COLUMN++;
		  is_octal = 1;
		  is_decimal = 0;
		  break;
	case 'H': COLUMN++;
                  fputc(let, LEXOUT);                   /* OUTPUT FILE ECHO */
		  is_hex = 1;
		  is_decimal = 0;
		  is_float = 0;
		  break;
	case 'B': if((!read_octal)&&(!read_decimal)&&(!read_hex))
		     is_binary = 1;
	case 'E': if(!read_hex)                   /* TEST TO SEE IF EXPONENT */
			{
			twice = look_ahead_2(strm);
			/* IT TWICE IS ONE OF THESE, IT'S PROBABLY AN EXP,  */
			/* BUT IT COULD STILL BE A HEXADECIMAL              */
			if((isdigit(twice))||(twice == '+')||(twice == '-'))
				{
				fputc(let, LEXOUT);     /* OUTPUT FILE ECHO */
				number[offset++] = let;
				let = fgetc(strm);       /* GET +, -, or dig */
				fputc(let, LEXOUT);     /* OUTPUT FILE ECHO */
				number[offset++] = let;
				bail_out = 0;
				is_float = 1;            /* WE THINK         */
				break;
				}
			}                    /* ELSE FALL THROUGH TO default */

	default : if(isxdigit(let))
			{
			fputc(let, LEXOUT);             /* OUTPUT FILE ECHO */
			if((let > 0x31)&&(let < 0x38))   /* > 1 and < 8      */
				read_octal = 1;
			if((let > 0x37)&&(let < 0x3A))   /* > 7 and < 10     */
				read_decimal = 1;
			if(((let > 0x40)&&( let < 0x47))||
			   ((let > 0x60)&&(let < 0x67)))
				read_hex = 1;
			COLUMN++;
			bail_out = 0;
			some_numbers = 1;
			number[offset++] = let;
			}
		    else
			{
			ungetc(let,strm);
			}
		  break;
	}                                         /* END OF SWITCH STATEMENT */

  } while(!bail_out);                             /* END OF WHILE LOOP       */

 number[offset] = '\0';                      /* NULL TERMINATE END OF STR    */
 strcpy(TOKEN.symbol, number);                 /* COPY THE STRING TO THE TOKEN */

if((is_binary)&&(!is_hex)&&(!read_octal)&&(!read_decimal))
	{
	is_decimal = 0;
	read_hex = 0;
	--offset;      /* IF IT'S BINARY, BACK UP ONE SPACE TO ERASE THE 'B' */
        number[offset] = '\0';
	}

if(some_numbers)                              /* BASIC ERROR CHECKING        */
  {
    if(is_float == 1)                           /* IT'S A FLOAT                */
	{
	TOKEN.token = FLOAT;
	TOKEN.fval = atof(number);
	return(0);
	}

  if(is_decimal == 1)                         /* IT'S AN INTEGER             */
	{
	if(!read_hex)
		{
		TOKEN.token = INTEGER;
		TOKEN.fval = atof(number);
		if((TOKEN.fval > LONG_MAX)||(TOKEN.fval < LONG_MIN))
			TOKEN.token = FLOAT;
		    else
			TOKEN.ival = atol(number);
		return(0);
		}
	    else
		{
		  /* WRITE LEXERROR -  WROTE HEX CHARS WITHOUT DECLARING HEX */
		syntax_err(ERRFILE, 5);
		TOKEN.token = ERROR;
		return(-1);
		}
	}

  if(is_hex == 1)                            /* IT'S AN HEX INTEGER          */
	{
	TOKEN.token = INTEGER;
	sscanf(number,"%lX", &TOKEN.ival);
	return(0);
	}

  if(is_octal == 1)                           /* IT'S AN OCTAL INTEGER       */
	{
	if((!read_hex)&&(!read_decimal))
		{
		TOKEN.token = INTEGER;
		sscanf(number,"%lo", &TOKEN.ival);
		return(0);
		}
	    else
		{
		/* WRITE LEXERROR -  WROTE HEX CHARS WITHOUT DECLARING HEX */
		syntax_err(ERRFILE, 9);
		TOKEN.token = ERROR;
		return(-1);
		}
	 }

   if(is_binary == 1)
	{
	if((!read_decimal)&&(!read_octal)&&(!read_hex))
		{
		TOKEN.token = INTEGER;
		TOKEN.ival = (long int)atob(number);
		return(0);
		}
	    else
		{
		syntax_err(ERRFILE, 9);    /* ERROR NUMBER TOO BIG */
		TOKEN.token = ERROR;
		}
	}   /* END IF BINARY */
  }    /* END  IF SUMNUM */

syntax_err(ERRFILE, 3);
TOKEN.token = ERROR;
TOKEN.ival = 0;
return(-1);                                  /* SOMETHING WENT VERY WRONG    */
}

/*****************************************************************************/
/***  Function literal - returns to   struct TOKEN.symbol                  ***/
/***  a pointer to the literal string, less the quotation marks.           ***/
/***  It tests for three conditions; the closing quotation (which  is the  ***/
/***  expected response), an '\n' (an error being unexpected), or an EOF   ***/
/***  (also an unexpected response). Also: TOKEN.token = LITERAL           ***/
/***  USES GLOBAL STRING lexeme.                                           ***/
/***  Return 0 for valid token in TOKEN, 1 for EOF, -1 for ERROR.          ***/
/*****************************************************************************/

int literal(FILE *strm)
{
char let;                          /* INDIVIDUAL LETTER OF STREAM TO BE READ */
char local;                        /* IS IT A LOCAL OR DISTANT LITERAL ",',< */
int bail_out;                      /* LOOP VARIABLE                          */
int end_test = 0;                  /* END TEST FOR LAST QUOTATION MARK       */
int inc = 0;                       /* OFFSET INTO GLOBAL STRING LEXEME[inc]  */

local = look_ahead_2(strm);        /* TEST FOR LOCAL OR DISTANT LITERAL      */
if(local == '"')
	TOKEN.attrib |= _LOCAL;

do
 {
  bail_out = 1;
  let = fgetc(strm);
  fputc(let, LEXOUT);                   /* OUTPUT FILE ECHO                 */
  switch(let)
	{
	case '\n' : COLUMN = 1;          /* ERROR CONDITION - LINE ENDED     */
		    LINE++;
		    return(-1);
	case 0x1A :
	case EOF  : return(1);           /* ERROR CONDITION - FILE ENDED     */
	case '<'  : if((local == '<')&&(!end_test))
			{
			end_test = 1;
			bail_out = 0;
			}
		    else
			{
			bail_out = 0;
			LEXEME[inc++] = let;
			}
		    break;
	case '>'  : if(local == '<')
			break;
		    else
			{
			bail_out = 0;
			LEXEME[inc++] = let;
			}
		    break;
	case '\'' : if((local == '\'')&&(!end_test)) /* FIRST QUOTE TEST     */
			{
			end_test = 1;
			bail_out = 0;
			}
		     else
			{
			if(local == '\'')
			  break;
			else
			  {
			  bail_out = 0;
			  LEXEME[inc++] = let;
			  }
			}
		    break;                           /* LITERAL END          */
	case '"'  : if((local == '"')&&(!end_test))  /* FIRST QUOTE TEST     */
			{
			end_test = 1;
			bail_out = 0;
			}
		     else
			{
			if(local == '"')
			  break;
			else
			  {
			  bail_out = 0;
			  LEXEME[inc++] = let;
			  }
			}
		    break;                           /* LITERAL END          */
	default   : bail_out = 0;
		    LEXEME[inc++] = let;
		    break;
	}
 COLUMN++;
 } while (!bail_out);

LEXEME[inc] = '\0';                    /* NULL TERMINATE THE STRING          */

strcpy(TOKEN.symbol, LEXEME);
TOKEN.token = LITERAL;


return(0);
}

/*****************************************************************************/
/***  Function lex_string - returns a token when it's called.  The token   ***/
/***  is returned to struct SYMTABLE TOKEN. This function must have        ***/
/***  the symbol table of reserved lexemes initialized before it's run.    ***/
/***  It also places the LINE and COLUMN number into the structure token.  ***/
/***  Return 0 for valid token in TOKEN, 1 for EOF, -1 for ERROR.          ***/
/*****************************************************************************/

int lex_string(FILE *strm)
{
struct SYMTABLE *p = NULL;         /* POINTER NEEDED FOR SYMBOL TABLE SEARCH */
char let;                          /* INDIVIDUAL LETTER OF STREAM TO BE READ */
int bail_out;                      /* LOOP VARIABLE                          */
int inc = 0;                       /* OFFSET INTO GLOBAL STRING LEXEME[inc]  */
int ret_val = 0;                   /* INITILAIZE VALUE TO BE RETURNED        */
static int id_number = 1;          /* UNIQUE ID NUMBER FOR NON RESERVED WORD */

let = toupper(fgetc(strm));        /* FILTER EVERYTHING TO UPPER CASE        */

do
  {
  bail_out = 1; 		   /* IF IT'S A LETTER, NUMBER OR UNDERSCORE */

  if(isalnum(let)||(let == '_'))
	{
	fputc(let, LEXOUT);             /* OUTPUT FILE ECHO                 */
        bail_out = 0;
	LEXEME[inc++] = let;
	let = toupper(fgetc(strm));
	}
     else
	{
	COLUMN--;                        /* READJUST COLUMN NUMBER           */
	ungetc(let, strm);               /* PUT IT BACK, WE DON'T WANT IT    */
	}

 COLUMN++;
 } while (!bail_out);

LEXEME[inc] = '\0';                    /* NULL TERMINATE THE STRING          */

p = search(HASH, LEXEME);              /* DOES THIS LEXEME EXIST IN TABLE?   */

if( p == NULL)                         /* IF NULL, IT DOESN'T EXIST IN TABLE */
	{
	 p = get_struc( LEXEME, IDENTIFIER);
	 p = insert(HASH, p, NULL);          /* PUT IT IN TABLE  AND               */
	 if ( p != NULL)               /* TEST THAT INSERT WENT AS EXPECTED  */
		{
		p->id = id_number++;   /* GIVE IT A UNIQUE ID                */
		TOKEN.id = p->id;
		strcpy(TOKEN.symbol, LEXEME);         /* IF YES, RET TK INFO */
		TOKEN.token = IDENTIFIER;
		}
	      else
		{                            /* IF NO, PASS BACK ERROR INFO  */
		sys_err(ERRFILE, 2);
		return(-1);                  /* BAD ALLOCATION INTO THE TREE */
		}
	}
     else                               /* LEXEME WAS FOUND IN SYMBOL TABLE, */
	{                      /* WAS IT OF TYPE IDENTIFIER OR RESERVED WORD */
	if(p->token != IDENTIFIER)
		{
		TOKEN.token = p->token;             /* IT'S A RESERVED WORD  */
		strcpy(TOKEN.symbol, LEXEME);       /* COPY FOR DEBUG INFO   */
		}
	     else                                    /* IT'S AN IDENTIFIER   */
		{
		strcpy(TOKEN.symbol, LEXEME);
		TOKEN.token = IDENTIFIER;
		TOKEN.id = p->id;
		}
	}

return(ret_val);                              /* RETURN FUNCTION STATUS INFO */
}

/*****************************************************************************/
/***  Function help_mr_wizard - is called when things are not going good.  ***/
/***  It's called when the function lexical is part way through decoding a ***/
/***  token and gets confused. Function help_mr_wizard reads until white   ***/
/***  and then returns control to lexical.                                 ***/
/***  Return 0 for valid whitespace, 1 for EOF, -1 something's wrong.      ***/
/*****************************************************************************/

int help_mr_wizard(FILE *strm)
{
char let;                          /* INDIVIDUAL LETTER OF STREAM TO BE READ */
int bail_out;                      /* LOOP VARIABLE                          */

do
 {
  bail_out = 1;
  let = fgetc(strm);

  switch(let)
	{
	case 0x1A :
	case EOF  : ungetc(let, INFILE);
		    return(1);
	case '\t' :
	case '\n' :
	case ' '  : ungetc(let, INFILE);
		    return(0);
	default   : fputc(let, LEXOUT);             /* OUTPUT FILE ECHO        */
		    bail_out = 0;
		    break;
	}
 COLUMN++;
 } while (!bail_out);

return(-1);
}

/*****************************************************************************/
/***  Function lex - returns a token every time it's called. The token     ***/
/***  is returned to the struct SYMTABLE TOKEN. This func must have        ***/
/***  a tree structure of reserved lexemes initialized before it's run.    ***/
/***  It also places the LINE and COLUMN number into the structure token.  ***/
/***  Return 0 for valid token in TOKEN, 1 for EOF, -1 for ERROR.          ***/
/*****************************************************************************/

int lex(FILE *strm)
{

char part;
char temp;
int ret_val;

part = scanner(strm);                      /* QUE UP TO LEXEME               */

TOKEN.line = LINE;                         /* SET UP LINE & COLUMN NUMBER    */
TOKEN.column = COLUMN;
TOKEN.attrib = 0;

if((part == EOF)||(part == 0x1A))          /* TEST FOR END OF FILE, IF TRUE  */
	{                                  /* 0x1A = CNTL Z also EOF MARKER  */
	TOKEN.token = TK_EOF;
	return(1);                         /* THEN RETURN A ONE              */
	}


switch (part)                   /* CASE STATEMENT TESTS TO SEE IF ITS A NUMBER */
	{
	case '0' :
	case '1' :
	case '2' :
	case '3' :
	case '4' :
	case '5' :
	case '6' :
	case '7' :
	case '8' :
	case '9' : return(digitizer(strm));
	case '.' : part = fgetc(strm);
		   temp = look_ahead_2(strm);
		   if((isdigit(temp))||((part != '.')&&(temp == '.')))
			{
			ungetc(part, strm);
			return(digitizer(strm));
			}
		     else
			ungetc(part, strm);
		   break;
	};

			 /* OR ELSE TEST FOR IDENTIFIER    */
			 /* COULD BE CMD OR VAR...         */

if((isalpha(part))||(part == '_'))
	{
	ret_val = lex_string(strm);
	return(ret_val);
	}
			 /* TEST FOR LITERAL (READS ", <, or ')      */

if((part == '"')||(part == '\'') ||(part == '<'))
	{
	ret_val = literal(strm);
	if(ret_val == 1)
	      {
	       TOKEN.token = TK_EOF;
	       strcpy(TOKEN.symbol,"EOF");
	       }
	return(ret_val);
	}


	/* TEST FOR OPERATORS AND OTHER SMALL 1 AND 2 CHAR LEXEMES */

part = fgetc(strm);      /* DO HERE ONCE, SO DON'T HAVE TO DO 10 TIMES BELOW */

COLUMN++;                /*  SAME AS PREVIOUS LINE                           */
ret_val = 0;
sprintf(TOKEN.symbol,"%c", part);

switch(part)
	{
	case '/' : TOKEN.token = DIVIDE;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '(' : TOKEN.token = LEFT_PAREN;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case ')' : TOKEN.token = RIGHT_PAREN;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '^' : TOKEN.token = TK_XOR;
        	   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '\\': TOKEN.token = TK_ROOT;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '|' : TOKEN.token = TK_OR;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '{' : TOKEN.token = LEFT_CURL;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '}' : TOKEN.token = RIGHT_CURL;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '!' : TOKEN.token = TK_FACT;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '`' : TOKEN.token = LEFT_TICK;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '~' : TOKEN.token = TK_NOT;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '$' : TOKEN.token = DOLLAR;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '.' : TOKEN.token = POINT;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '&' : TOKEN.token = TK_AND;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '?' : TOKEN.token = QUESTION;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '%' : TOKEN.token = PERCENT;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case ',' : TOKEN.token = COMMA;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '[' : TOKEN.token = LEFT_BRKT;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case ']' : TOKEN.token = RIGHT_BRKT;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case ';' : TOKEN.token = SEMICOLON;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '#' : TOKEN.token = POUND;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case '@' : TOKEN.token = AT;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case 0x27: TOKEN.token = APOSTROPHE;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   return(ret_val);
	case 0x1A:                                   /* 0x1A= CNT Z also EOF */
	case EOF : TOKEN.token = TK_EOF;
                   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   strcpy(TOKEN.symbol,"EOF");
		   return(1);
	case '=' : temp = look_ahead_2(strm);
		   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   if(temp == '[')
			{
			temp = fgetc(strm);
			fputc(temp, LEXOUT);
			strcpy(TOKEN.symbol,"=[");
			COLUMN++;
			TOKEN.token = COERCION;
			return(ret_val);
			}
                   TOKEN.token = EQUALS;
		   return(ret_val);
	case '+' : fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   TOKEN.token = ADD;
		   return(ret_val);
	case '-' : fputc(part, LEXOUT);
		   TOKEN.token = SUBTRACT;
		   return(ret_val);
	case '*' : temp = look_ahead_2(strm);
		   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   if(temp == '*')
			{
			temp = fgetc(strm);
			fputc(temp, LEXOUT);
			strcpy(TOKEN.symbol,"**");
			COLUMN++;
			TOKEN.token = EXPONENT;
			return(ret_val);
			}
		   TOKEN.token = MULTIPLY;
		   return(ret_val);
	case '>' : temp = look_ahead_2(strm);
		   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   if( temp == '=')
			{
			temp = fgetc(strm);
			fputc(temp, LEXOUT);
			strcpy(TOKEN.symbol,">=");
			COLUMN++;
			TOKEN.token = GRTR_THN_EQ;
			return(ret_val);
			}
		   TOKEN.token = GREATER_TH;
		   return(ret_val);
	case '<' : temp = look_ahead_2(strm);
		   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   if( temp == '=')
			{
			temp = fgetc(strm);
			fputc(temp, LEXOUT);
			strcpy(TOKEN.symbol,"<=");
			COLUMN++;
			TOKEN.token = LESS_THN_EQ;
			return(ret_val);
			}
		   if( temp == '>')
			{
			temp = fgetc(strm);
			fputc(temp, LEXOUT);
			strcpy(TOKEN.symbol,"<>");
			COLUMN++;
			TOKEN.token = UNDEFINED;
			return(ret_val);
			}
		   TOKEN.token = LESS_TH;
		   return(ret_val);
	case ':' : temp = look_ahead_2(strm);
		   fputc(part, LEXOUT);             /* OUTPUT FILE ECHO     */
		   if( temp == '=')
			{
			fputc(part, LEXOUT);        /* OUTPUT FILE ECHO     */
			temp = fgetc(strm);
			fputc(temp, LEXOUT);
			strcpy(TOKEN.symbol,":=");
			COLUMN++;
			TOKEN.token = ASSIGN;
			return(ret_val);
			}
		   TOKEN.token = COLON;
		   return(ret_val);
	default  : ungetc(part, strm);
		   break;
	}


/* MODIFY syntax_err TO DISPLAY THE HEX VALUE AND ASCII VALUE OF part        */

syntax_err(ERRFILE, 4);		           /* SHOULD NEVER MAKE IT HERE      */
TOKEN.token = ERROR;                       /* RETURN ERROR TO STRUCT         */
help_mr_wizard(strm);                      /* READ UNTIL WHITE SPACE         */
return(-1);                                /* THINGS SHOULDN'T GO THIS FAR!  */
}

/*****************************************************************************/
/***  Func lexical - This func invokes all of the workings for the lex     ***/
/***  it transfers the stream read on the past token (LEXOUT) to the       ***/
/***  to the output.  This is done so that the next token may be read      ***/
/***  without spitting it's output to the stream OUTFILE.                  ***/
/*****************************************************************************/

int lexical(FILE *strm)
{
int ret;
int test;

if(OUTFILE)
	{
	rewind(LEXOUT);
	test = fgetc(LEXOUT);
	while( 0x1A != test)
	     {
	     fputc(test, OUTFILE);
	     test = fgetc(LEXOUT);
	     }
	rewind(LEXOUT);
	}
    else
	{
	rewind(LEXOUT);
	}

ret = lex(strm);
fputc('\x1A', LEXOUT);
return(ret);
}

/*****************************************************************************/
/***                              FINIS                                    ***/
/*****************************************************************************/