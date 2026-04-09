/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY -  3/90 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/******       FILE HELP.H - OUTPUT FOR HELP SWITCH.                     ******/
/*****************************************************************************/

char PAGE_1 [25] [75] = {
"ีอออออออออออออออออออ>>> A MATHEMATICS INTERPRETER <<<อออออออออออออออออออธ",
"รฤฤฤฤฤ   CalcElate 1.1     (C) Copyright 1990    Brian R. Findlay  ฤฤฤฤฤด",
"รฤฤฤฤฤ     All Rights Reserved  -  Precedence: Highest To Lowest   ฤฤฤฤฤด",
"รฤฤฤฤฤ       Operations At Same Level Solved Left To Right.        ฤฤฤฤฤด",
"รฤฤฤฤฤ   All Functions And Expressions Can Be Nested Infinitely.   ฤฤฤฤฤด",
"ฦอออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออต",
"ณ [()]                  =  Any express between parens i.e. 2 /( 3 * 2). ณ",
"ณ [ **,!, get(), MACRO] =  exponent, factoral, keyboard read, or macro. ณ",
"ณ [ MATH FUNCTIONS ]    =  math functions are all trig, INC, DEC, RND,  ณ",
"ณ                          CEIL, FLOOR, ABS, Ln, Ex, LOG, EXP, and NOT. ณ",
"ณ [BITWISE OPERATORS ]  =  Including AND, OR, XOR, NOR, NAND, XNOR.     ณ",
"ณ [\\]                   =  Any root function i.e. 3\\8 (cube root of 8). ณ",
"ณ [/]                   =  Any division, i.e. 1/2.                      ณ",
"ณ [*]                   =  Any multiplication, i.e. 2 * 2.              ณ",
"ณ [-]                   =  Any subtraction, I.E. 2 - 2.                 ณ",
"ณ [+]                   =  Any addition, I.E. 2 + 2.                    ณ",
"ฦออออออออออออออออออออออออออออ>>  EXAMPLES <<ออออออออออออออออออออออออออออต",
"ณ  4-2+10/5*3 = 8  ->  Order = 1ST(10/5), 2nd(2*3), 3rd(4-2), 4th(2+6)  ณ",
"ณ  Nested Expressions: SIN(LN(ABS(RND((33/2)\\(4.32e15/0XF3H))))) =<ans> ณ",
"ณ  SIN**2 (45) = <SIN OF 45 THEN SQRD>    SIN(10)**2 = <SIN OF 100>     ณ",
"ณ        2   5                                                          ณ",
"ณ     -(4 /3)     2      3                                              ณ",
"ณ SIN         ( 10  + 3!)   = SIN**-(4**2/3)**5 (10**2 + 3!)**2         ณ",
"ณ 31 = 31, 31.0, 3.1E1, 01FH (HEX), 37o (OCT), 11111B (BIN), or 10:31.0 ณ",
"ิอออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออพ"};


char PAGE_2 [25] [75] = {
"ีอออออออออออออออออออ>>> A MATHEMATICS INTERPRETER <<<อออออออออออออออออออธ",
"รฤฤฤฤฤ   CalcElate 1.1     (C) Copyright 1990    Brian R. Findlay  ฤฤฤฤฤด",
"รฤฤฤฤฤ      All Rights Reserved  -  # Commands,  And Coercions.    ฤฤฤฤฤด",
"ฦอออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออต",
"ณ                                                                       ณ",
"ณ COMMENTS: Anything between   /* THESE  BRACKETS */   is ignored.      ณ",
"ณ #INCLUDE 'FILENAME.TXT'; =  Processes file from path with no echo.    ณ",
"ณ  PREC '%3.2f'; = Output precision (default '%6.6f'), uses C lang std. ณ",
"ณ #CONST pi 3.14; = Defines a constant who's value cannot be altered.   ณ",
"ณ #MACRO DOG(CAT,HOG) CAT**2 + 2\\HOG; So that:  DOG(5,4) = 27.00        ณ",
"ณ  CLS;    = Clear screen.                                              ณ",
"ณ  OUTON;  = Output echoed to output file or screen (default).          ณ",
"ณ  OUTOFF; = Output not echoed to output file or screen.                ณ",
"ณ  PROMPT 'ENTER VALUE: '; = Prints ' ' even when #OUTOFF; is enabled.  ณ",
"ณ  RAD; or DEG; (dflt) or GRAD; = All trig funcs based in these units.  ณ",
"ณ Output Coercions: Make the output print in a different format.        ณ",
"ณ =[HEX]  = Print output in HEXadecimal i.e. \"1111B + 0F0H =[HEX]= FF\". ณ",
"ณ =[BIN]  = Print output in BINary I.E. \"1010B OR 0101B =[BIN]= 1111\".  ณ",
"ณ =[OCT]  = Print output in OCTal I.E. \"345o + 456o =[OCT]= 1023\".      ณ",
"ณ =[UN]   = Print in UNsigned dec I.E. \"0FFFFFFFFH =[UNS]= 4294967295\". ณ",
"ณ =[<2..36>] = Prints Float pt in any base (2..36). \"3.2 =[10]= 3.2\".   ณ",
"ณ =['%3.2f'] = Prints formated output (C lang). \"3.2 =['%3.2f']= 3.20\". ณ",
"ณ :=<var> = Assignment to variable i.e. \"3.1415 := PI\" Defines var \"PI\".ณ",
"ณ =       = Prints answer to equation i.e. \"2 + 2 =\" Yields \"2 + 2 = 4\".ณ",
"ิอออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออพ"};


char PAGE_3 [25] [75] = {
"ีอออออออออออออออออออ>>> A MATHEMATICS INTERPRETER <<<อออออออออออออออออออธ",
"รฤฤฤฤฤ   CalcElate 1.1     (C) Copyright 1990    Brian R. Findlay  ฤฤฤฤฤด",
"รฤฤฤฤฤ     All Rights Reserved - Math Functions And Config File    ฤฤฤฤฤด",
"ฦอออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออต",
"ณ                                                                       ณ",
"ณ LN <expression> = Natural log (base 2) of number or () expression.    ณ",
"ณ EX <expression> = Inverse natural log  of number of () expression.    ณ",
"ณ LOG <expression> = Log (base 10) of number or () expression.          ณ",
"ณ EXP <expression> = Inverse log (base 10) of number or () expression.  ณ",
"ณ SIN, COS, TAN, CSC, SEC, COT, <expression> = Trig func of num or exp. ณ",
"ณ ASIN, ACOS, ATAN, ACSC, ASEC, ACOT <expression> = Arc trig func.      ณ",
"ณ SINH, COSH, TANH, CSCH, SECH, COTH <expression> = Hyperbolic func.    ณ",
"ณ ABS <expression> = Absolute value of number or expression.            ณ",
"ณ RND <expression> = Round to the closest integer of num or expression. ณ",
"ณ CEIL <expression> = Round up to the nearest int of num or expression. ณ",
"ณ FLOOR <expression> = Round down to the nearest int of num or express. ณ",
"ณ MOD <expression> = Return fractional part of floating pnt num or exp. ณ",
"ณ SQRT <expression> = Square root of num or exp (also 2\\<exp>).         ณ",
"ณ GET('LITERAL') = Prints 'LITERAL' to crt, prompts user for keyboard   ณ",
"ณ    entry of number (any supported format) or expression until <crlf>. ณ",
"ณ CONFIGURATION FILE: Upon being invoked,  MATH.EXE searches the        ณ",
"ณ working directory, then the path,  for a file named \"MATH.SET\", if    ณ",
"ณ found the file is executed without echoing the output. This file is   ณ",
"ณ useful for defining CONSTs, MACROs, print PRECision, and trig units.  ณ",
"ิอออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออพ"};


char PAGE_4 [25] [75] = {
"ีอออออออออออออออออออ>>> A MATHEMATICS INTERPRETER <<<อออออออออออออออออออธ",
"รฤฤฤฤฤ   CalcElate 1.1     (C) Copyright 1990    Brian R. Findlay  ฤฤฤฤฤด",
"รฤฤฤฤฤ     All Rights Reserved -  User Registration Information    ฤฤฤฤฤด",
"ฦอออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออต",
"ณ ฏฏฏฏฏฏฏฏฏฏฏฏฏฏฏฏฏฏฏฏ FOR HELP TYPE: C:>MATH -H ฎฎฎฎฎฎฎฎฎฎฎฎฎฎฎฎฎฎฎฎฎฎ ณ",
"ณ CalcElate 1.1 is not public domain software, nor is it free.  Non-    ณ",
"ณ registered users are granted a limited license to use CalcElate 1.1   ณ",
"ณ on a trial basis for determining if CalcElate 1.1 meets their needs.  ณ",
"ณ Use of CalcElate 1.1 except for this purpose, requires registration.  ณ",
"ณ CalcElate 1.1 may be copied only in unmodified form, complete with    ณ",
"ณ all files and documentation.  For more information contact:           ณ",
"ณ                                                                       ณ",
"ณ                           Brian R. Findlay                            ณ",
"ณ                           4 Barnesdale Rd.                            ณ",
"ณ                           Nashua, NH 03062                            ณ",
"ณ                           1 (603) 882-9812                            ณ",
"ณ As a shareware product maker, I am open to suggested improvements,    ณ",
"ณ enhancements, and bug reports by registered and unregistered users.   ณ",
"ณ Possible enhancements include: Support of matrices, statistical and   ณ",
"ณ business functions, graphical interface, and calculus functions.      ณ",
"ณ For a copy of the latest version on a DSDD floppy:            $15.00  ณ",
"ณ To become a registered user (assumes you have a copy):        $25.00  ณ",
"ณ To become a registered user and receive the latest version            ณ",
"ณ of CalcElate  (also see file 'license.txt') :                 $35.00  ณ",
"ิอออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออออพ"};

/*****************************************************************************/
/*****                              FINIS                                *****/
/*****************************************************************************/