/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY -  4/90 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/******       ERRORMSG.H FILE  - THIS FILE CONTAINS ALL ERROR MESSAGES  ******/
/******       USED BY THE PROGRAM.                                      ******/
/*****************************************************************************/


char SYSERR[7][55] =
{"SYS ERR 1: UNABLE TO ALLOCATE MEMORY.                ",
 "SYS ERR 2: UNABLE TO ALLOCATE MEMORY FOR HASH TABLE. ",
 "SYS ERR 3: UNABLE TO ALLOCATE MEMORY FOR TOKEN.      ",
 "SYS ERR 4: UNABLE TO OPEN INPUT FILE.                ",
 "SYS ERR 5: UNABLE TO ALLOCATE MEMORY FOR STACK.      ",
 "SYS ERR 6: UNABLE TO OPEN INCLUDE FILE.              ",
 "SYS ERR 7: UNABLE TO ALLOC MEM FOR MACRO DEFINITION. "};


char SYNTAX_ERR[37][45] =
{"ERR 1: [-] SIGN NOT ALLOWED HERE.        ",
 "ERR 2: [+] SIGN NOT ALLOWED HERE.        ",
 "ERR 3: [.] SIGN NOT ALLOWED HERE.        ",
 "ERR 4: NOT A VALID NUMBER.               ",
 "ERR 5: INDETERMINATE TOKEN.              ",
 "ERR 6: HEX # NOT POSTFIXED WITH [H].     ",
 "ERR 7: TOO MANY BINARY NUMBERS.          ",
 "ERR 8: MISPLACED [+] OR [-] SIGN.        ",
 "ERR 9: EXPECTED IDENTIFIER.              ",
 "ERR 10: NUMBER > OR < CONVENTION ALLOWS. ",
 "ERR 11: IMPROPER CLOSURE - EXPECTED [)]. ",
 "ERR 12: UNEXPECTED END OF FILE.          ",
 "ERR 13: EXPECTED [(] RIGHT PARENTHESIS.  ",
 "ERR 14: EXPECTED [)] LEFT PARENTHISIS.   ",
 "ERR 15: EXPECTED INTEGER VALUE.          ",
 "ERR 16: EXPECTED FLOAT VALUE.            ",
 "ERR 17: EXPECTED [!] FACTORIAL.          ",
 "ERR 18: EXPECTED BOOLEAN EXPRESSION.     ",
 "ERR 19: EXPECTED [,] COMMA.              ",
 "ERR 20: CAN'T USE MACRO IN MACRO DEF.    ",
 "ERR 21: UNDEFINED SYMBOL IN EXPRESSION.  ",
 "ERR 22: EXPECTED [()] EXPRESSION.        ",
 "ERR 23: [! or **]  NOT ALLOWED HERE.     ",
 "ERR 24: EXPECTED [:=], [=], OR [=[]].    ",
 "ERR 25: INCLUDE FILE NOT ALLOWED HERE.   ",
 "ERR 26: EXPECTED MATH OPERATOR.          ",
 "ERR 27: UNIDENTIFIED TYPE IN EXPRESS.    ",
 "ERR 28: EMPTY EXPRESS HAS UNDEFINED VAL. ",
 "ERR 29: EXPECTED [;] SEMICOLON.          ",
 "ERR 30: EXPECTED [""] LITERAL EXPRESSION.",
 "ERR 31: EXPECTED COERSION TYPE.          ",
 "ERR 32: EXPECTED RIGHT BRACKET ']'.      ",
 "ERR 33: FACTORIAL [!] NOT ALLOWED HERE.  ",
 "ERR 34: ROOT FUNC [\\] NOT ALLOWED HERE. ",
 "ERR 35: EXPONENT [**] NOT ALLOWED HERE.  ",
 "ERR 36: EXPECTED [:] COLON.              ",
 "ERR 37: NOT A VALID BASE (BASE 2-36 ONLY)"};


char SEMANTIC_ERR[17][60] =
{"RUNTIME ERR 0: CONFUSED INTERPRETER, YOU FOUND A BUG.  ",
 "RUNTIME ERR 1: UNDECLARED VARAIBLE.                    ",
 "RUNTIME ERR 2: CODE HAS NO EFFECT.                     ",
 "RUNTIME ERR 3: TYPE MISMATCH.                          ",
 "RUNTIME ERR 4: CANNOT READ VALUE.                      ",
 "RUNTIME ERR 5: FLOAT CAN'T BE TO THE RIGHT OF ':='.    ",
 "RUNTIME ERR 6: INTEGER CAN'T BE TO THE RIGHT OR ':='.  ",
 "RUNTIME ERR 7: EXPECTED MATH OPERATOR.                 ",
 "RUNTIME ERR 8: REDECLARATION OF VARIABLE.              ",
 "RUNTIME ERR 9:                                         ",
 "RUNTIME ERR 10:                                        ",
 "RUNTIME ERR 11: ILLEGAL ASSIGN TO CONST, MACRO, OR FUNC",
 "RUNTIME ERR 12:                                        ",
 "RUNTIME ERR 13: VARIABLE USED BEFORE VALUE ASSIGNED.   ",
 "RUNTIME ERR 14:                                        ",
 "RUNTIME ERR 15: UNDEFINED - RUNTIME ERROR              ",
 "RUNTIME ERR 16: SUM TOO LARGE OR SMALL FOR COERCION.   "};

 char MATH_ERROR[10][75] =
 {"MATH ERR 0:                                           ",
  "MATH ERR 1: DIVIDE BY ZERO ERROR.                     ",
  "MATH ERR 2: CANNOT TAKE ROOT OF NEGATIVE NUMBER.      ",
  "MATH ERR 3: FACTORAL TOO LARGE, OVERFLOW              ",
  "MATH ERR 4: LN() OF NEGATIVE NUMBER UNDEFINED.        ",
  "MATH ERR 5: LOG() OF NEGATIVE NUMBER UNDEFINED.       ",
  "MATH ERR 6: FACTORAL OF NEGATIVE NUMBER UNDEFINED.    ",
  "MATH ERR 7: DOMAIN ERROR.                             ",
  "MATH ERR 8: RANGE ERROR.                              ",
  "MATH ERR 9: NOT A VALID BASE (BASE 2-36 ONLY)         "};

/*****************************************************************************/
/******                             FINIS                               ******/
/*****************************************************************************/