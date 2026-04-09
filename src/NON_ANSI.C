/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY -  4/90 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/******       NON_ANSI.C - THIS SECTION CONTAINS ALL THE CODE THAT IS   ******/
/******       SYSTEM SPECIFIC. SOME OF THIS CODE MAY HAVE TO BE         ******/
/******       ALTERED IN ORDER TO MAKE THE PROGRAM OPERATE CORRECTLY    ******/
/******       ON OTHER O.S. (OTHER THAN DOS), AND WITH OTHER HARDWARE   ******/
/******       (OTHER THAN AN IBM PC OR COMPATIBLE).                     ******/
/*****************************************************************************/

			    /*             ANSI .H FILES REQUIRED            */
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <alloc.h>
#include <stdarg.h>
			  /*         !!!!  NON ANSI .H FILE  !!!!           */
#include <conio.h>        /* BORLAND .h FILE  needed for func clrscr()      */
#include <dos.h>
#include <mem.h>
#include <graphics.h>

int PAGE = 0;       /* ASSUME PAGE 0 */

/****************************************************************************/
/**** FUNCTION keypressed - This function returns a non zero number if   ****/
/**** a key has been pressed, else returns a 0. Borland conio.h func.    ****/
/****************************************************************************/

int keypressed(void)
{
return(kbhit());
}

/****************************************************************************/
/**** FUNCTION get_coreleft  - This function returns the amount of mem   ****/
/**** (ram) still unused.                                                ****/
/****************************************************************************/

unsigned long get_coreleft(void)
{
unsigned long mem;
mem = coreleft();
return(mem);
}

/****************************************************************************/
/**** FUNCTION RETURNS X Y POSITION OF CHAR VIA BIOS INT 10              ****/
/**** NON_ANSI - USES BIOS CALLS                                         ****/
/****************************************************************************/

void get_pos(int *xpos, int *ypos)
{
union REGS regs;

regs.h.ah = 3; /* GET CURSOR POSITION */
regs.h.bh = PAGE; /* assume active display page is 0 */
int86(0x10, &regs, &regs);
*ypos = regs.h.dh;
*xpos = regs.h.dl;


}

/****************************************************************************/
/****   SETS THE POSITION OF THE CURSOR ON PAGE ZERO                    *****/
/****   NON_ANSI - USES BIOS CALLS                                       ****/
/****************************************************************************/

void set_pos(int xpos, int ypos)
{
union REGS regs;

	  regs.h.ah = 2; /* set cursor function */
	  regs.h.bh = PAGE; /* assume active display page is 0 */
	  regs.h.dh = ypos; /* row */
	  regs.h.dl = xpos; /* column */
	  int86(0x10, &regs, &regs);

}

/****************************************************************************/
/****   FUNCTION GETS CHAR AT GIVEN X Y POSITION  VIA BIOS INT 10        ****/
/****   NON_ANSI - USES BIOS CALLS                                       ****/
/****************************************************************************/

char get_char(int xpos, int ypos)
{
union REGS regs;
extern void set_pos(int, int);


set_pos(xpos, ypos);         /* SET THE CURSOR POSITION         */
regs.h.ah = 8;               /* GET CHAR AT CURSOR POSITION     */
regs.h.bh = PAGE;            /* assume active display page is 0 */
int86(0x10, &regs, &regs);   /* CALL BIOS VIDEO INTR 10HEX      */
return(regs.h.al);           /* RETURN THE CHAR AT CURSOR       */

}
/****************************************************************************/
/****   SETS CURSOR TYPE, 0 == NORMAL CURSOR, 1 == BLOCK CURSOR          ****/
/****   NON_ANSI - USES BIOS CALLS                                       ****/
/****************************************************************************/

void cursor(int style)
{
union REGS regs;

switch (style)
   {
   case 0 : regs.h.ch = 0x07;                              /* NORMAL CURSOR  */
	    regs.h.cl = 0x08;
	    break;
   case 1 : regs.h.ch = 0x01;                              /* BLOCK CURSOR   */
	    regs.h.cl = 0x0A;
	    break;
   case -1: regs.h.ch = 0x0F;                              /* NO CURSOR      */
	    regs.h.cl = 0x00;
	    break;
   default: regs.h.ch = 0x07;                              /* NORMAL CURSOR  */
	    regs.h.cl = 0x08;
	    break;
   }

regs.h.ah = 1; /* set cursor function */
int86(0x10, &regs, &regs);

}

/****************************************************************************/
/**** SCRNSCANF GETS ITS DEFAULT RETURN STRING FROM THE VIDEO MEMORY.    ****/
/**** WHERE EVER THE CURSOR WAS WHEN THIS FUNCTION WAS CALLED, IT WILL   ****/
/**** WHAT WAS ON THE DISPLAY AT THAT LOCATION AND USE AS DEFAULT INPUT. ****/
/**** THIS FUNCTION WORKS THE SAME AS  SCANF EXCEPT THAT IT HANDLES ITS  ****/
/**** OWN SCREEN WRITES AND BACKSPACES, NOT PUTTING BACKSPACES INTO THE  ****/
/**** ARRAY. IT ALSO RETURNS A NULL IF ESCAPE HAS BEEN PRESSES, ELSE     ****/
/**** RETURNS A NON ZERO NUMBER. field INDICATES THE NUMBER OF CHARS     ****/
/**** TO BE READ FROM THE KEYBOARD BEFORE THE FUNCTION PROCESSES ITS     ****/
/**** INPUT FROM STDIN. IF field == 0, THE FULL LINE IS USED FOR INPUT   ****/
/**** UP TO 80 COLUMNS, IT WILL NOT ALLOW INPUT TO OVERFLOW ONTO NEXT    ****/
/**** LINE. IT ALSO ALLOWS A <CR> ON FIRST CHAR, RETURNING A NULL AND    ****/
/**** LEAVING ALL  ARGUMENT UNFILLED.                                    ****/
/**** NON_ANSI - USES BORLAND FUNCTION "VSSCANF"                         ****/
/****************************************************************************/

int scrnscanf(int field, const char *format, ...  )
{
va_list argptr;         /* REQUIRED FOR VSSCANF ARGUMENT */
char str[81];           /* TEMPORARY STRING FROM KEYBOARD */
char temp[81];          /* TEMPORARY STRING USED IN INSERT MODE */
char *string = str;     /* POINTER TO ABOVE */
char letter;            /* CHAR BUFFER FROM KEYBOARD */
int maxchars = 77;      /* MAXIMUM CHARS ON LINE */
int no_print = 0;       /* DON'T PRINT IF = 1 */
int control = 0;        /* control == 1 IF CNTL KEY PRESSED */
int obreak = 0;         /* CONTINUE LOOP UNTIL != 0 */
int inc = 0;            /* CURRENT POSITION IN THE ARRAY */
int end = 0;            /* CURRENT POS OF LAST CHAR IN STRING */
int insert = 0;         /* INSERT MODE OFF insert == 0 */
int entry = 0;          /* IF ANY ENTRY IS MADE, SET FLAG */
int gohome = 1;         /* VALUE RETURNED TO FUNCTION */
int xinit;              /* INITIAL X LOCATION */
int xpos;               /* CURRENT X POSITION */
int ypos;               /* CURRENT Y POSITION */
int cnt, cntr;          /* GENERAL PURPOSE VARS */
int offset;             /* USED IN CHAR INSERT AND DELETE */
int last_cursor;        /* LAST STYLE OF CURSOR USED      */


cursor(-1);             /* TURN CURSOR OFF */

for(cnt = 0; cnt <= 80; cnt++)
     {
     str[cnt] = '\0';
     temp[cnt] = '\0';
     }
get_pos( &xpos, &ypos);   /* GET THE CURSOR POSITION */
xinit = xpos;            /* KEEP INITIAL POSITIONS OF X AND Y */

if(!field);
  else
  {
  str[field] = '\0';
  if((field + xpos) < maxchars)
	{
	maxchars = field + xpos - 1;
	}
  }



for(cnt = 0; cnt < (maxchars - xinit); cnt++)
    {
    str[cnt] =  get_char( cnt + xinit, ypos);
    }

while(((str[cnt] == ' ')||(str[cnt] == '\0'))&&(cnt >= 0))
      {
      str[cnt] = '\0';
      end = cnt;
      --cnt;
      }

inc = end;                          /* Hack ADDED 6/90 - moves cursor to EOL */
xpos = xinit + end;                                            /* added 6/90 */
last_cursor = 0;

while(!obreak)
	{

	set_pos(70,0);
	cursor(-1);                          /* TURN CURSOR OFF */
	printf("   %d    ",xpos - 2);
	cursor(last_cursor);                 /* TURN CURSOR BACK ON */
	set_pos(xpos,ypos);   /* SET CURSOR POSITION FOR NEXT INPUT */
	letter = getch();

	if(letter == '\x00')       /* CHECK FOR CONTROL CHAR AND GET NEXT */
	   {
	   control = 1;
	   no_print = 1;
	   letter = getch();
	   }
	switch (letter)
		{
		case ';'   : if(control)               /* F1 HELP  */
			       {
			       no_print = 1;
			       obreak = 1;
			       cnt = inc;
					      /* QUE UP TO BEGINNING OF WORD */

			       if(((str[cnt] == '\0')||(str[cnt] == ' '))&&
				   ((str[cnt-1] == ' ')||(cnt-1 < 0)))
					{
					str[0] = '\0';
					gohome = 0xF1;             /* HELP KEY F1    */
					break;
					}

			       while((cnt > 0)	&& ( (str[cnt] != ' ') &&
			       ( isalnum(str[cnt]) || str[cnt] == '_' ||
				str[cnt] == '\0') && ((str[cnt-1] != ' ') &&
			       (isalnum(str[cnt-1]) || str[cnt-1] == '_'))))
					cnt--;
						     /* CLEAR SCRATCH STRING */
			       for(cntr = 0; cntr < 80; cntr++)
				    temp[cntr] = '\0';

			       cntr = 0;	 /* COPY INTO SCRATCH STRING */
			       while(((str[cnt] != ' ')&&(isalnum(str[cnt])||
				      (str[cnt] == '_')))&&(str[cnt] != '\0'))
				      temp[cntr++] = str[cnt++];
						      /* CLEAR RETURN STRING */
			       for(cnt = 0; cnt < 80; cnt++)
				    str[cnt] = '\0';
							  /* COPY AND RETURN */
			       for(cnt = 0; temp[cnt]; cnt++)
				    str[cnt] = temp[cnt];
			       if(cntr == 0)
				    str[0] = '\0';
			       gohome = 0xF1;             /* HELP KEY F1    */
			       }
			       break;
		case '\x48': if(control)               /* UP ARROW */
			       {
			       if(!entry)
				  return(0x48);
			       else
				 {
				 no_print = 1;
				 gohome = 0x48;
				 obreak = 1;
				 }
			       }
			       break;

		case '\x50': if(control)               /* DOWN ARROW */
			       {
			       if(!entry)
				  return(0x50);
			       else
				  {
				  no_print = 1;
				  gohome = 0x50;
				  obreak = 1;
				  }
			       }
			       break;

		case '\x09': if(!control)		/* FORWARD TAB */
			       {
			       if(!entry)
				  return(0x09);           /* RETURN TAB */
			       else
				  {
				  no_print = 1;
				  gohome = 0x09;
				  obreak = 1;
				  }
			       }
			       break;

		case '\x0F': if(control)         /* REVERSE TAB (shift tab) */
			       {
			       if(!entry)
				  return(0x0F);
			       else
				  {
				  no_print = 1;
				  gohome = 0x0F;
				  obreak = 1;
				  }
			       }
			      break;

		case '\x4d': if(control)               /* RIGHT ARROW */
			       {
				    /* IF EO FIELD INHIB END INC */
			       if((end > inc)&&(inc < (maxchars - xinit)))
				  {
				  ++inc;
				  ++xpos;
				  set_pos(xpos, ypos);
				  }
			       }
			       break;

		case '\x4b': if(control)               /* LEFT ARROW */
				{
				if(xpos > xinit)
				   {
				    --inc;
				    --xpos;
				    set_pos(xpos,ypos);
				   }
				 }
			       break;

		case '\x47': if(control)               /* HOME KEY */
			       {
			       inc = 0;
			       xpos = xinit;
			       }
			       break;

		case '\x4F': if(control)               /* END KEY  */
			       {
				 inc = end;
				 xpos = xinit + end;
			       }
			       break;

		case '\x52': if(control)               /* INSERT */
			       {
			       if(insert == 0)
				  {
				  insert = 1;
				  cursor(last_cursor = 1);
				  }
			       else
				  {
				  insert = 0;
				  cursor(last_cursor = 0);
				  }
			       }
			       break;

		case '\x19': if(!control) /* CNTRL Y - WORD STAR ERASE LINE */
			       {
			       cursor(-1);     /* TURN OFF CURSOR */
			       entry = 1;
			       no_print = 1;
			       for(inc = 0; inc <= end; inc++)
				   {
				   str[inc] = '\0';
				   set_pos(xinit + inc, ypos);
				   printf(" ");
				   }
			       inc = 0;
			       end = 0;
			       xpos = xinit;
			       str[inc] = ' ';
			       cursor(last_cursor);     /* TURN CURSOR ON */
			       }
			     break;

		case '\x1b':  cursor(0);
			      return(NULL);   /*  ESCAPE IS PRESSED */
		case '\x21':  if(!obreak)    /* DEBUG KEY, REMOVE */
				{
				obreak += obreak;
				}
			      break;
		case '\x53': if(control)               /* DELETE */
				   {
				   entry = 1;         /* ADDED 5/89 */
				   if(end >= inc)
				       --end;
				   offset = inc;
				   while(str[offset] != '\0')
					  {
					  str[offset] = str[offset + 1];
					  set_pos(xpos + (offset - inc), ypos);
					  printf("%c", str[offset++]);
					  }
				   str[end + 1] = '\0';
				   set_pos(xpos + (offset - inc), ypos);
				   printf(" ");
				    }
			     break;

		case '\x08': no_print = 1;      /* BACKSPACE IS PRESSED */
			     entry = 1;              /* ADDED 5/89 */
			     if (xpos > xinit)
				{
				--inc;
				--end;
				--xpos;
				offset = inc;
				while(str[offset] != '\0')
				  {
				  str[offset] = str[offset + 1];
				  set_pos(xpos + (offset - inc), ypos);
				  printf("%c", str[offset]);
				  offset++;
				  }
				str[end + 1] = '\0';
				set_pos(xpos + (offset - inc), ypos);
				printf(" ");
				}
			     break;

		case '\x0d': /* if(inc == 0) return(NULL); */
			     no_print = 1;
			     obreak = 1;
			     str[end + 1] = '\0';
			     if(!entry) gohome = 256; /* If no changes made */
			     break;
		}     /* END SWITCH STATEMENT */


		    /* ALWAYS DO THIS - KEEPS TRACK OF THE END OF STRING */

	if(inc >= end)
	   end = inc;


	      /* IF YOUR IN INSERT MODE DO THIS */

	if((insert)&&(!no_print)&&(end < (maxchars - xinit)))
	  {
	  cursor(-1);
	  entry = 1;
	  cnt = inc;
	  while( str[cnt])
	      temp[cnt] = str[cnt++];
	  cnt = inc;
	  str[inc] = letter;
	  while(temp[cnt])
	      str[cnt + 1] = temp[cnt++];
	  for(cnt = 0; cnt < 80; cnt++)
	      temp[cnt] = '\0';
	  set_pos(xinit, ypos);
	  printf("%s",string);
	  cursor(1);
	  if(inc >= end)
	     {
	     inc = end;
	     }
	  end++;
	  inc++;
	  xpos++;
	  }

		   /* FOR NORMAL ASCII CHARS IN NON INSERT MODE */

	if((!no_print)&&(!insert))
		{
		entry = 1;
		str[inc] = letter;
		printf("%c",str[inc]);
		if( inc < (maxchars - xinit))
		    {
		    ++inc;
		    ++xpos;
		    }
		}

		    /* ALWAYS DO THIS - KEEPS TRACK OF THE END OF STRING */

	if(inc >= end)
	   end = inc;

	set_pos(xpos,ypos);   /* SET CURSOR POSITION FOR NEXT INPUT */
	control = 0;
	no_print = 0;
	}


va_start(argptr, format);
vsscanf(string, format, argptr);
va_end(argptr);
cursor(0);
set_pos(end + xinit, ypos);
return(gohome);

}

/*****************************************************************************/
/*****  Function search_path - searches the system "PATH" for a file     *****/
/*****  named by arg "file_name".  It returns a pointer to a static char *****/
/*****  string that is the path with the filename or a NULL if ! found.  *****/
/*****  This function must  be modified for either the DOS or UNIX       *****/
/*****  O.S.                  (see note below)                           *****/
/*****************************************************************************/

char *search_path(char *file_name)
{
FILE *f_name = NULL;
static char dir[80];
char *en, *p;
int inc;
		      /* CHECK LOCALLY FOR FILE BEFORE LOOKING ELSEWHERE */

f_name = fopen(file_name, "r");

if(f_name)           /* RETURN THE FILENAME WITHOUT DIRECTORY IF LOCAL   */
	{
	fclose(f_name);
	strcpy(dir, file_name);
	return(dir);
	}
	      /* IF FILE NOT FOUND LOCALLY, GET THE PATH AND SEARCH EACH DIR */

en = getenv("PATH");                         /* RETURN THE PATH STRING TO en */
if(en[0] == '0')                             /* IF NO PATH IS SET, RETURN    */
	return(NULL);
					     /* INSURE STRNG LONG ENUF       */
p = dir;
inc = 0;

	/* THIS SEARCHES FOR DOS CONVENTION ";", FOR UNIX CONVENTIONS */
	/* CHANGE THE ";" TO A ":" AND IT WILL SEARCH THE UNIX PATH.  */
while(1)
	{
	for(; ((en[inc] != ';')&&(en[inc] != '\0')); inc++)
		*p++ = en[inc];

	*p = '\0';
	strcat(dir, "\\");
	strcat(dir, file_name);
	f_name = fopen(dir, "r");   /* TRY TO OPEN THE FILE IN THE GIVEN DIR */
	if(f_name)                  /* IF IT OPENS, IT EXISTS                */
		{
		fclose(f_name);     /* CLOSE IT, COPY PATH TO STATIC STRING  */
		return(dir);        /* RETURN POINTER TO STATIC STRING       */
		}
	    else
		{
		if(en[inc] == NULL)   /* IF AT THE OF THE PATH AND !FOUND    */
			return(NULL); /* RETURN NULL                         */
		p = dir;              /* SET UP TO TEST NEXT DIRECTORY       */
		inc++;                /* SKIP ";" OR ":"                     */
		}
	}                             /* END OF WHILE(1) LOOP                */


}

/*****************************************************************************/
/*****  Function cls - this function clears the screen of the stdout     *****/
/*****  and places the cursor in the upper right hand corner.            *****/
/*****  NON_ANSI - USES BORLAND FUNCTION "CLRSCR"                        *****/
/*****************************************************************************/

void cls(void)
{
clrscr();                /* BORLAND TURBO C CLEAR SCREEN FUNCTION - NON ANSI */
}

/*****************************************************************************/
/*****                             FINIS                                 *****/
/*****************************************************************************/
