/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY -  4/90 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/******       RING BUFFER FUNCTIONS - THESE FUNCS ARE USED TO ROTATE    ******/
/******       THE LINE EDITOR BACK THROUGH PREVIOUSLY ENTERED LINES.    ******/
/*****************************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

struct RING                             /* DECLARE RING BUFFER STRUCTURE     */
	{
	void *object;
	struct RING *next;
	struct RING *past;
	};

struct  RING *BUFF[10] = { NULL, NULL, NULL, NULL, NULL,
			   NULL, NULL, NULL, NULL, NULL};


/*****************************************************************************/
/***  Function insert_ring - This function creates (if notexistant) a      ***/
/***  ring buffer, and places the object into it.  The pntr (*head) is     ***/
/***  is always updated to point to the last insertion.                    ***/
/*****************************************************************************/

void insert_ring(struct RING **head, void *obj)
{

struct RING *slice;

if(obj)
	{
	slice = (struct RING *)malloc(sizeof(struct RING));
	if(!slice){ printf("\nSYSTEM ERROR: OUT OF MEMORY."); exit(0);}
	slice->object = obj;
	if(*head)
		{
		slice->next = (*head)->next;
		(*head)->next->past = slice;
		(*head)->next = slice;
		slice->past = *head;
		}
	    else
		{
		*head = slice;
		slice->next = slice;
		slice->past = slice;
		}
	}

return;
}

/*****************************************************************************/
/***  Func rotate_ring - This function must be passed two arguments, one   ***/
/***  is a pointer to any node in the ring buffer, the 2nd must be an int. ***/
/***  If the integer is a negative number, the ring is rotated back count  ***/
/***  nodes, and a pointer to (*head)->object is retnd. If the number is   ***/
/***  positive, the ring is rotated count places and (*head)->object ret.  ***/
/***  If 0 is passed, the current node is delt'd and a pntr to the delt'd  ***/
/***  (*head)->object is ret. If no prev node is available the first arg   ***/
/***  (the pointer) is nulled, and the pointer to (*head)->object is ret.  ***/
/***  The pntr (*head) is allways updated with every rotation and delt'n.  ***/
/*****************************************************************************/

void *rotate_ring(struct RING **head, int direction)
{
struct RING *p;
void *last;
int inc;

if(*head == NULL) return(NULL);                             /* TEST FOR RING */

p = *head;

if(direction < 0)                                             /* ROTATE BACK */
	{
	for(inc = 0; inc > direction; inc--)
	       p = p->past;
	*head = p;
	}
     else if(direction > 0)                                /* ROTATE FORWARD */
		{
		for(inc = 0; inc < direction; inc++)
		       p = p->next;
		*head = p;
		}
	     else if(direction == 0)                          /* DELETE NODE */
		{
		if((*head)->past != (*head))    /* IF > 1 NODE IN RINGBUFFER */
			{
			*head = (*head)->past;
			(*head)->next = p->next;
			p->next->past = *head;
			last = p->object;
			free(p);
			return(last);
			}
		    else
			{
			last = (*head)->object;
			free(*head);
			*head = NULL;
			return(last);
			}
		}

return(p->object);
}
/*****************************************************************************/
/****  Function ins_editor_ringbuff - This function inserts a string into ****/
/****  the line editor ring buffer. If a null pointer is passed, nothing  ****/
/****  is inserted. If a string is passed, a new string is allocated,     ****/
/****  and the contents of what is pointed to a copied into the new str.  ****/
/****  That new string is then placed into the ring buffer.               ****/
/*****************************************************************************/

void ins_editor_ringbuff(char *str)
{
char *buff;
extern char *get_str(char *);

buff = get_str(str);
insert_ring(&BUFF[0], buff);
}

/*****************************************************************************/
/**** Function rotate_editor_ringbuff - This function rotates the ring    ****/
/**** buffer foward by arg counts if positive, back by arg counts if      ****/
/**** negative, or deletes it if arg counts is 0. If deleted all memory   ****/
/**** is freed by this function.  A char pointer to the line is retd if   ****/
/**** buffer is rotated.  If node is deleted, then a pointer to the prev  ****/
/**** string is returned, if no previous string, than null is returned.   ****/
/*****************************************************************************/

char *rotate_editor_ringbuff(int dir)
{
char *local;
if(!dir)
	{
	local = rotate_ring(&BUFF[0], dir);
	free(local);
	return((char*)BUFF[0]->object);
	}
     else
	return((char*)rotate_ring(&BUFF[0], dir));

}

/*****************************************************************************/
/**********************************  finis  **********************************/
/*****************************************************************************/