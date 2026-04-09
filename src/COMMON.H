/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY -  4/90 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/*****   COMMON.H CONTAINS VAR AND FUNCS COMMON TO THE REST OF THE       *****/
/*****   OF THE PROGRAM.                                                 *****/
/*****************************************************************************/

#define M_PI 3.14159265358979323846
extern int DEBUG;

		       /* DECLARATIONS FROM UTIL.C */

extern char *get_str(char *);

			/* DECLARATIONS FROM LEXICAL.C */

extern FILE *LEXOUT;                    /* OUTPUT OF LEXICAL ANALIZER ECHO   */
extern struct SYMTABLE **HASH[];        /* BOSTON HASH TABLE - STATIC MAIN   */
extern struct SYMTABLE TOKEN;           /* STRUCTURE OF LEXEME               */
extern char LEXEME[];                   /* GLOBAL THAT TK_STRUC.SVAL PNTS TO */
extern unsigned LINE;                   /* GLOBAL LINE NUMBER  IN PROCESS    */
extern unsigned COLUMN;                 /* GLOBAL COLUMN NUM. IN PROCESS     */
extern int EOF_FLAG;                    /* FLAG USED BY TOKEN RING BUFFER    */
extern int TAB;                         /* GLOBAL TAB - DEFINES TAB SPACING  */

extern void initialize_boston_hash(struct SYMTABLE **[], int);
extern struct SYMTABLE *get_struc(char *, unsigned);
extern unsigned boston_lock_smith( char *, unsigned *);
extern struct SYMTABLE *insert(struct SYMTABLE **[],struct SYMTABLE *, char *);
extern struct SYMTABLE *search(struct SYMTABLE **[], char *);
extern struct SYMTABLE *string_search_hash(struct SYMTABLE **[], char *);
extern void dump_table(struct SYMTABLE **[], int);
extern void boston_wipe_hash(struct SYMTABLE **[], int);
extern void load_reserved_words(void);
extern char look_ahead_2(FILE *strm);
extern int scanner(FILE *);
extern long atob(char []);
extern int digitizer(FILE *);
extern int literal(FILE *);
extern int lex_string(FILE *);
extern int help_mr_wizard(FILE *);
extern int lexical(FILE *);

		    /* DECLARATIONS FROM ERRORMSG.H     */

extern char SYSERR[7][55];
extern char SYNTAX_ERR[37][45];
extern char SEMANTIC_ERR[17][60];

		    /* DECLARATIONS FROM CONTROL.C FILE */

extern FILE *ERRFILE;                   /* STREAM WHERE ERROR MESSAGES GO    */
extern char REVISION[];                 /* REVISION NUMBER OF MACRO ASSEMBLR */
extern FILE *OUTFILE;                   /* MATH FILE BEING INTERPRETED       */
extern FILE *INFILE;                    /* SOURCE FILE  PROCESSED BY LEX     */
extern char ERROR_FILE[];               /* NAME OF OUTPUT ERROR FILE         */
extern char *IN_FILE;                   /* MATH FILE BEING INTERPRETED       */
extern char OUT_FILE[];                 /* OUTPUT OF INTERPRETED FILE        */
extern int COMMANDLINE;                 /* IF EQUATION FROM COMMANDLINE == 1 */
extern int ED;                          /* NON ZERO IF IN LINE EDITOR MODE   */

extern int copy_file(FILE *);           /* LOADS MATH FILE IN RAM FOR SPEED  */


		/* DECLARATIONS FROM ERROR.C */

extern int sys_err(FILE *, int);        /* SYSTEM ERROR FUNCITION            */
extern int syntax_err(FILE *, int);     /* SYNTAX  ERROR FUNCTION            */
extern int math_err(FILE *, int, int, int);
extern void regis1(void);
extern void registration(void);
extern void help1(void);
extern void help2(void);
extern void help3(void);
extern void help(void);


		/* DECLARATIONS FROM NON_ANSI.C FILE */

extern int PAGE;
extern char *search_path(char *file_name);
extern void cls(void);
extern void cursor(int);
extern int scrnscanf(int, const char *, ...  );
extern void fastprintf( const char *, ... );
extern void cursor(int);
extern unsigned long get_coreleft(void);
void get_pos(int *, int *);
extern void set_pos(int, int);


		/* DECLARATIONS FROM PARSER.C FILE */

extern double TRIG_CONV;           /* NUMBER USED FOR TRIG CONVERSIONS       */
extern char *PRT_PREC;             /* OUTPUT PRINTING FORMAT STRING          */
extern unsigned LAST_LINE;         /* USED TO DECTECT FATAL RECURSION ERRORS */
extern unsigned LAST_COLUMN;       /* USED TO DETECT FATAL RECURSION ERRORS  */
extern int DONE;                   /* EXIT PROG WHEN !0, SET BY QUIT & EXIT  */

		/* DECLARATIONS FROM STACK.C FILE */

extern void next_express(void);
extern void past_express(void);
extern void push(void *);
extern void *pop(void);
extern void *loop_stack(void *);
extern int clear_stack(void);
extern void push_file(unsigned, void *);
extern void *pop_file(unsigned);
extern void *token_stack(void *);
extern void *macro_stack(void *);

		/* DECLARATIONS FROM RINGBUFF.C FILE */

extern char *rotate_editor_ringbuff(int dir);
extern void ins_editor_ringbuff(char *str);

		/* DECLARATIONS FROM SEMANTIC.C FILE */



/*****************************************************************************/
/*****                           FINIS                                   *****/
/*****************************************************************************/