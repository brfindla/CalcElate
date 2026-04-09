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
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <io.h>
#include "RESERVED.H"            /* CONTAINS RESERVED WORDS AND TOKENS       */
#include "STRUCT.H"              /* CONTAINS SYMBOL STRUCTS AND ALL OTHERS   */
#include "PARSER.H"              /* CONTAINS PARSING TREE STRUCTURE          */
#include "COMMON.H"              /* CONTAINS ALL OF THE COMMON VARS          */

		/* ALL GLOBAL DECLARATIONS ARE UPPERCASE */

FILE *INFILE = stdin;                   /* SOURCE FILE  PROCESSED BY LEX     */
FILE *ERRFILE = stdout;                 /* STREAM WHERE ERROR MESSAGES GO    */
FILE *OUTFILE = stdout;                 /* OUTPUT OF RESOLVED EQUATIONS      */
FILE *CONFIG;                           /* CONFIGURATION FILE "MATH.SET"     */
char REVISION[]={"1.1 "};                /* REVISION NUM OF MATH INTERPRETER  */
char DEFLT[] = {"CMD_LINE"};            /* FILE NAME IF EQUATION ON CMD LINE */
char *IN_FILE  = DEFLT;                 /* MATH FILE BEING INTERPRETED       */
char OUT_FILE[] = {"EQUATION.OUT"};     /* OUTPUT OF INTERPRETED FILE        */
char ERROR_FILE[] = {"MATHERRS.TXT"};   /* ERROR FILE OUTPUT, IF SPECIFIED   */
int COMMANDLINE = 0;                    /* IF EQUATION FROM COMMAND LINE = 1 */
int DEFAULT = 0;                        /* SWITCH DISABLES "MATH.SET" READ   */
int DEBUG = 0;                          /* IF NONZERO PRINTS DEBUG INFO      */
int ED = 1;                             /* SWITCH USED TO ENABLE LINE EDITOR */


extern void parse( FILE *strm);
void lineditor(void);

/*****************************************************************************/
/*** Function copy_file - This function determines the size of the file to ***/
/*** be compiled,   allocates memory,  and then copies it into the buffer. ***/
/*** USES GLOBAL INFILE.  PURPOSE - cut down on the dreaded disk access.   ***/
/*****************************************************************************/

int copy_file(FILE  *strm)
{
int handle;
unsigned length;
char let;

handle = fileno(strm);         /* FUNCTION RETURNS A HANDLE FOR FILE STREAM  */
length = (unsigned int)filelength(handle);   /* THE LENGTH OF THE FILE       */

if (length < 512)              /* STANDARD STREAM IS 512, YER WASTING TIME   */
	return(handle);

if (length > 32000)            /* SETVBUFF CHOKES ON MORE THAN 32000 BYTES   */
	length = 32000;        /* SO MAKE MAX LENGTH 32000 BYTES.            */


		    /* THIS FUNCTION ALLOCATES A BUFFER THE SIZE OF THE FILE */

 handle = setvbuf(strm, NULL, _IOFBF, length);

  /* READING THE FIRST CHARACTER CAUSES THE ENTIRE FILE TO BE READ FROM DISK */
  /* OR AT LEAST 32k BYTES OF IT */

let = fgetc(strm);                 /* LOAD THE FILE INTO THE BUFFER          */
ungetc(let, strm);                 /* PUT CHAR IT BACK, WE DON'T WANT IT     */

return(handle);
}

/*****************************************************************************/
/*** Function control - This function opens the input file, allocates a    ***/
/*** buffer for it, then invokes the parser.                               ***/
/*****************************************************************************/

int control(char *filename)
{


INFILE = fopen(filename, "rb"); /* OPEN FILE AND PREPARE TO READ             */
copy_file(INFILE);              /* COPIES ENTIRE FILE INTO BUFFER            */

			  /* TEST TO SEE IF ALL IS WELL WITH THE FILE BUFFER */
if(INFILE)
  {
  if(!COMMANDLINE)
   {
   cls();
   printf("\n        -------------------------------------------------------");
   printf("\n        CalcElate %s   (C) Copyright 1990   Brian R. Findlay",
			REVISION);
   printf("\n            A Mathematics Interpreter  -  1990 - Rev %s\n",
			REVISION);
   printf("\n                   Processing File \"%s\"\n", filename);
   }
 }
else
 {
    sys_err(ERRFILE, 3);
    return(-1);
 }

parse(INFILE);
fclose(INFILE);
return(0);

}

/*****************************************************************************/
/*** Function initialize - This function initializes all the variables     ***/
/*** and routines that must be performed prior to running the interpreter. ***/
/*****************************************************************************/

void initialize(void)
{
double *fp;

initialize_boston_hash(HASH, TABLE);/* INSURE THAT TABLE IS NULLED           */
load_reserved_words();              /* LOAD RESERVED WORD BOSTON HASH TABLE  */
PRT_PREC = get_str("%f");           /* GLOBAL CHAR PNTR USED FOR PRINTING    */
push_file(12, PRT_PREC);            /* SAVE DEFAULT PRINTING PREC ON STACK   */
fp = (double *)malloc(sizeof(double));   /* SAVE DEFAULT TRIG "DEG" ON STACK */
TRIG_CONV = 180/3.14159265358979323846;  /* SET DEFAULT VALUE TO DEGREES     */
*fp = TRIG_CONV;
push_file(13, fp);
LEXOUT = tmpfile();                 /* OPEN TEMPORARY FILE TO DUMP LEXOUTPUT */
putw(0X1A, LEXOUT);
}

/*****************************************************************************/
/*** Function command_line - This function reads the command line and      ***/
/*** seperates the command line arguments filenames and switches from each ***/
/*** other.  It also takes any equation on the command line and copies it  ***/
/*** into a file called "CMD_LINE" which is later passed to the parser as  ***/
/*** the input file. "CMD_LINE" is erased before program termination.      ***/
/*****************************************************************************/

void cmd_line(int argc, char *argv[])
{
char str[160] = {'\0'};



while( --argc > 0)
    {
    strcpy(str, *++argv);
    strupr(str);         /* COPIES TO UPPER CASE                         */

			     /* TEST SWITCHES TO UNIX AND DOS CONVENTIONS    */
    if((str[0] == '-')||(str[0] == '/'))
	{
	switch(str[1])
	    {         /* HELP */
	    case '?':
	    case 'H':
cls();
printf("\n        -------------------------------------------------------");
printf("\n        CalcElate %s   (C) Copyright 1990   Brian R. Findlay",
				REVISION);
printf("\n            A Mathematics Interpreter  -  1990 - Rev %s\n",
				REVISION);
printf("\n Useage:\n ");
printf("MATH [-e <file.ext>|-i <file.ext>|-o <file.ext>|-h|-c|-d|-r|-l] EQUATION");
printf("\n -e <filename.txt> = output errors to file (default stdout).");
printf("\n -i <filename.txt> = input of equations (default stdin).");
printf("\n -o <filename.txt> = output of resolved equations (default stdout).");
printf("\n -d = DEFAULT settings - file \"MATH.SET\" not loaded.");
printf("\n -h = HELP - This menu.");
printf("\n -c = math symbols command summary.");
printf("\n -r = registration information.");
printf("\n EQUATION = math expression to be solved i.e. C:>MATH 2 + 2 =");
exit(0);
	    case 'C': help();
		      exit(0);
	    case 'R': registration();
		      exit(0);
	    case 'D': DEFAULT = 1;
		      break;
	    case 'E': /* GET FILE NAME AND REDIRECT ERROR STREAM TO FILE */
		      --argc;
		      strcpy(ERROR_FILE, *++argv);
		      ERRFILE = fopen(ERROR_FILE,"wt");
		      break;
	    case 'I': /* GET FILE NAME AND REDIRECT LEXICAL STREAM TO FILE */
		      ED = 0;
		      --argc;
		      strcpy(IN_FILE, *++argv);
		      break;
	    case 'O': /* OPEN OUTPUT FILE FOR RESOLVED EQUATIONS     */
                       --argc;
		      strcpy(OUT_FILE, *++argv);
		      OUTFILE = fopen(OUT_FILE,"wt");
		      break;
	    default : /* TEST - IS IT AN EQUATION STARTING WITH MINUS SIGN?  */
		       if((str[0] == '-')&&((isdigit(str[1]))||
			 (str[1] =='.')||(str[1] == '(')))
			{
			COMMANDLINE = 1;
			INFILE = fopen(IN_FILE, "wb");
			while(argc-- > 0)
				{
				fprintf(INFILE," %s", *argv++);
				}
			fclose(INFILE);
			break;
			}
		      else
			{
			printf("\n\n UNKNOWN OPTION -%c", str[1]);
			exit(0);
			}
	     }
	}
     else                             /* IT MUST BE AN EQUATION */
	{
	COMMANDLINE = 1;
	ED = 0;
	INFILE = fopen(IN_FILE, "wb");
	while(argc-- > 0)
		{
		fprintf(INFILE," %s", *argv++);
		}
	fclose(INFILE);
	}
    }
}

/*****************************************************************************/
/*** Function main - This function initializes the symbol table and        ***/
/*** initiates the lex analizer to turn the file into a INFILE of tokens.  ***/
/*****************************************************************************/

void main (int argc, char* argv[])
{
FILE *temp;
char *path;

initialize();                       /* INITIALIZE HASH AND VARS              */
cmd_line(argc, argv);               /* GET CMD LINE FILE ARGS, SET SWITCHES  */
path =search_path("MATH.SET");             /* LOOK FOR USER CONFIG  FILE  */
if((path)&&(!DEFAULT))                     /* IF FOUND, AND !DEFAULT      */
	{
	push_file(11, get_str(IN_FILE));     /* PUSH FILE NAME ONTO STACK 11 */
	IN_FILE = path;
	temp = OUTFILE;                       /* DON'T ECHO FILE PROCESSING  */
	OUTFILE = NULL;
	control(path);                        /* PROCESS FILE MATH.SET       */
	OUTFILE = temp;                       /* RESTORE OUTFILE POINTER     */
	IN_FILE = pop_file(11);               /* POP FILE NAME OFF STACK #11 */
	}
LINE = 1; COLUMN = 1;                /* RESET COLUMN AND LINE COUNTERS    */

if(ED == 0)
      control(IN_FILE);                /* SENT IT TO THE INPUT INTERPRETER  */
   else
      {
      lineditor();                     /* USE THE LINE INTERPRETER.         */
      cls();
      printf("           CalcElate %s   (C) Copyright 1990   Brian R. Findlay",
								REVISION);
      set_pos(1,23);
      }

if(COMMANDLINE)
	remove("CMD_LINE"); /* REMOVE FILE THAT CMD LINE EQUAION COPIED INTO */
fcloseall();
exit(0);
}

/*****************************************************************************/
/***                              FINIS                                    ***/
/*****************************************************************************/
