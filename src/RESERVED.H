/*****************************************************************************/
/******       CalcElate 1.1    (C) COPYRIGHT 1990     BRIAN R. FINDLAY  ******/
/******       ALL RIGHTS RESERVED   DATE: JUL 1990  -  VERSION: 1.1     ******/
/******       WRITTEN BY: BRIAN ROBERT FINDLAY -  4/90 - OS: DOS 3.3    ******/
/******       COMPILER: BORLAND TURBO C - VER 2.0                       ******/
/*****************************************************************************/
/******   FILE "RESERVED.H" - THIS FILE CONTAINS ALL THE TOKENS THAT    ******/
/******   ARE BOUND WITH THE LEXEMES AND SYMBOLS BY THE LEXICAL         ******/
/******   ANALIZER.                                                     ******/
/*****************************************************************************/

		/* DEFINE BITWISE OPERATORS FOR POSTFIX OPERATIONS */

#define _FACT  0x01            /*  BITWISE OP FOR FACTORAL                  */
#define _EXP   0X02            /*  BITWISE OP FOR EXPONENT                  */

		/* DEFINE TYPES OF TOKENS TO BE TESTED FOR */

#define  ERROR       0X0000   /* INITIALIZED STATE:   SOMETHING WENT WRONG   */
#define  INTEGER     0X0001   /* TOKEN FOR INTEGER    LEXEME                 */
#define  FLOAT       0X0002   /* TOKEN FOR FLOAT      LEXEME                 */
#define  LITERAL     0X0003   /* TOKEN FOR "LITERAL"  LEXEME                 */
#define  IDENTIFIER  0X0004   /* TOKEN FOR IDENTIFIER LEXEME                 */
#define  TK_CONST    0X0005   /* TOKEN FOR CONSTANT   LEXEME                 */

		/* DEFINE PRODUCTIONS  USED IN PARSE TREE */

#define MATH                     0X4105     /* DEFINE PRODUCTION OF MATH     */
#define COMPILATION_UNIT         0X4100     /* DEFINE PRODUCTION COMP UNIT   */
#define STATEMENT                0X4107     /* DEFINE PRODUCTION STATEMENT   */
#define EXPRESSION               0X410A     /* DEFINE PRODUCTION EXPRESSION  */
#define TERM                     0X410B     /* DEFINE PRODUCTION TERM        */
#define FACTOR                   0X410C     /* DEFINE PRODUCTION FACTOR      */
#define OBJECT                   0X410D     /* DEFINE PRODUCTION OBJECT      */
#define BYTE                     0X4111     /* DEFINE BYTEWISE BOOLEAN PROD  */
#define BIT                      0X4112     /* DEFINE BITEWISE BOOLEAN PROD  */
#define NEGATE                   0X4113     /* DEFINE NEGATE PRODUCTION      */
#define NOP                      0X4114     /* NO OPERATION                  */
#define MISC                     0X4115     /* MISC OP,CLS,OUTON,OUTOFF,ETC. */
#define REQ                           1     /* USED WITH FUNCTION MATCH      */
#define OPT                           0     /* USED WITH FUNCTION MATCH      */


	/* DEFINE MULTI-CHARACTER LEXEMES AND ASSOCIATED TOKENS */

#define  TK_MACRO     0X4000  /* TOKEN FOR #MACRO   LEXEME                   */
#define  TK_MACRO_ID  0X4001  /* TOKEN FOR MACRO IDENTIFIERS                 */
#define  TK_MACRO_ARG 0X4002  /* TOKEN FOR MACRO ARGUMENTS                   */
#define  TK_INCLUDE   0X4008  /* TOKEN FOR #INCLUDE LEXEME                   */
#define  TK_PREC      0X4009  /* TOKEN FOR #PREC    LEXEME                   */
#define  TK_BIN       0X400A  /* TOKEN FOR =[BIN]   LEXEME                   */
#define  TK_OCT       0X400B  /* TOKEN FOR =[OCT]   LEXEME                   */
#define  TK_HEX       0X400C  /* TOKEN FOR =[HEX]   LEXEME                   */
#define  TK_UNS       0X400D  /* TOKEN FOR =[UNS]   LEXEME                   */
#define  TK_OUTOFF    0X400E  /* TOKEN FOR OUTOFF   LEXEME                   */
#define  TK_OUTON     0X400F  /* TOKEN FOR OUTON    LEXEME                   */
#define  TK_PROMPT    0X4010  /* TOKEN FOR PROMPT"" LEXEME                   */
#define  TK_CLS       0X4011  /* TOKEN FOR CLS      LEXEME                   */
#define  TK_RAD       0X4012  /* TOKEN FOR RADIAN   LEXEME                   */
#define  TK_GRAD      0X4013  /* TOKEN FOR GRADIENT LEXEME                   */
#define  TK_DEG       0X4014  /* TOKEN FOR DEGREE   LEXEME                   */
#define  TK_GET       0X4015  /* TOKEN FOR GET      LEXEME                   */
#define  TK_RTRIG     0X4016  /* TOKEN FOR RTRIG    LEXEME                   */
#define  TK_RPREC     0X4017  /* TOKEN FOR RTRIG    LEXEME                   */
#define  TK_CORELEFT  0X4018  /* TOKEN FOR CORELEFT LEXEME                   */
#define  TK_EXIT      0X4019  /* TOKEN FOR EXIT     LEXEME                   */
#define  TK_QUIT      0X401A  /* TOKEN FOR QUIT     LEXEME                   */


	/* BITWISE AND BOOLEAN OPERATORS */

#define  TK_AND      0X2000   /* TOKEN FOR                  LEXEME           */
#define  TK_OR       0X2001   /* TOKEN FOR                  LEXEME           */
#define  TK_XOR      0X2002   /* TOKEN FOR                  LEXEME           */
#define  TK_NOR      0X2003   /* TOKEN FOR  BITWISE NOR     LEXEME           */
#define  TK_XNOR     0X2004   /* TOKEN FOR  BITWISE XNOR    LEXEME           */
#define  TK_NAND     0X2005   /* TOKEN FOR  BITWISE NAND    LEXEME           */

	/* DEFINE MATHAMATICAL LEXEME AND ASSOCIATED TOKENS */
	/* BE SURE THAT ANY 0X8000 TOKENS ARE MATH FUNCS !  */

#define  TK_LN       0X8000   /* TOKEN FOR   Ln (BASE 2)    LEXEME           */
#define  TK_LOG      0X8001   /* TOKEN FOR  Log (BASE 10)   LEXEME           */
#define  TK_EX       0X8002   /* TOKEN FOR   eX (BASE 2)    LEXEME           */
#define  TK_EXP      0X8003   /* TOKEN FOR  EXP (BASE 10)   LEXEME           */
#define  TK_SIN      0X8004   /* TOKEN FOR  SINE            LEXEME           */
#define  TK_COS      0X8005   /* TOKEN FOR  COSINE          LEXEME           */
#define  TK_TAN      0X8006   /* TOKEN FOR  TANGENT         LEXEME           */
#define  TK_CSC      0X8007   /* TOKEN FOR  SINE            LEXEME           */
#define  TK_SEC      0X8008   /* TOKEN FOR  COSINE          LEXEME           */
#define  TK_COT      0X8009   /* TOKEN FOR  TANGENT         LEXEME           */
#define  TK_ASIN     0X800A   /* TOKEN FOR  ARC SINE        LEXEME           */
#define  TK_ACOS     0X800B   /* TOKEN FOR  ARC COSINE      LEXEME           */
#define  TK_ATAN     0X800C   /* TOKEN FOR  ARC TANGENT     LEXEME           */
#define  TK_ACOT     0X800D   /* TOKEN FOR  ARC COTANGENT   LEXEME           */
#define  TK_ASEC     0X800E   /* TOKEN FOR  ARC COSECANT    LEXEME           */
#define  TK_ACSC     0X800F   /* TOKEN FOR  ARC SECANT      LEXEME           */
#define  TK_SINH     0X8010   /* TOKEN FOR  HYPERBOLIC SIN  LEXEME           */
#define  TK_COSH     0X8011   /* TOKEN FOR  HYPERBOLIC COS  LEXEME           */
#define  TK_TANH     0X8012   /* TOKEN FOR  HYPERBOLIC TAN  LEXEME           */
#define  TK_COTH     0X8013   /* TOKEN FOR  HYPERBOLIC COT  LEXEME           */
#define  TK_SECH     0X8014   /* TOKEN FOR  HYPERBOLIC SEC  LEXEME           */
#define  TK_CSCH     0X8015   /* TOKEN FOR  HYPERBOLIC CSC  LEXEME           */
#define  TK_ABS      0X8016   /* TOKEN FOR  ABSOLUTE VALUE  LEXEME           */
#define  TK_SQRT     0X8017   /* TOKEN FOR  SQRT            LEXEME           */
#define  TK_INC      0X8018   /* TOKEN FOR  INCREMENT       LEXEME           */
#define  TK_DEC      0X8019   /* TOKEN FOR  DECREMENT       LEXEME           */
#define  TK_FACT     0X801A   /* TOKEN FOR  FACTORAL !      LEXEME           */
#define  TK_FLOOR    0X801B   /* TOKEN FOR  MODULO          LEXEME           */
#define  TK_CEIL     0X801C   /* TOKEN FOR  RADIAN          LEXEME           */
#define  TK_RND      0X801D   /* TOKEN FOR  GRADIENT        LEXEME           */
#define  TK_MOD      0X801E   /* TOKEN FOR  MODULO          LEXEME           */
#define  TK_NOT      0X801F   /* TOKEN FOR                  LEXEME           */

			/* SINGLE CHAR LEXEMES */

#define  TK_EOF      0X1000      /* TOKEN FOR   EOF  LEXEME                  */
#define  COLON       0X1001      /* TOKEN FOR    :   LEXEME                  */
#define  SEMICOLON   0X1002      /* TOKEN FOR    ;   LEXEME                  */
#define  RIGHT_PAREN 0X1003      /* TOKEN FOR    )   LEXEME                  */
#define  LEFT_PAREN  0X1004      /* TOKEN FOR    (   LEXEME                  */
#define  QUOTATION   0X1005      /* TOKEN FOR    "   LEXEME                  */
#define  LEFT_BRKT   0X1006      /* TOKEN FOR    [   LEXEME                  */
#define  RIGHT_BRKT  0X1007      /* TOKEN FOR    ]   LEXEME                  */
#define  ADD         0X1008      /* TOKEN FOR    +   LEXEME                  */
#define  SUBTRACT    0X1009      /* TOKEN FOR    -   LEXEME                  */
#define  MULTIPLY    0X100A      /* TOKEN FOR    *   LEXEME                  */
#define  DIVIDE      0X100B      /* TOKEN FOR    /   LEXEME                  */
#define  TK_ROOT     0X100C      /* TOKEN FOR   \/---- ROOT   LEXEME         */
#define  GREATER_TH  0X100D      /* TOKEN FOR    >   LEXEME                  */
#define  LESS_TH     0X100E      /* TOKEN FOR    <   LEXEME                  */
#define  EQUALS      0X100F      /* TOKEN FOR    =   LEXEME                  */
#define  APOSTROPHE  0X1010      /* TOKEN FOR    '   LEXEME                  */
#define  COMMA       0X1011      /* TOKEN FOR    ,   LEXEME                  */
#define  POUND       0x1012      /* TOKEN FOR    #   LEXEME                  */
#define  AT          0x1013      /* TOKEN FOR    @   LEXEME                  */
#define  DOLLAR      0X1014      /* TOKEN FOR    $   LEXEME                  */
#define  QUESTION    0x1015      /* TOKEN FOR    ?   LEXEME                  */
#define  PERCENT     0x1016      /* TOKEN FOR    %   LEXEME                  */
#define  POINT       0x1017      /* TOKEN FOR    .   LEXEME                  */
#define  LEFT_CURL   0X1018      /* TOKEN FOR    {   LEXEME                  */
#define  RIGHT_CURL  0X1019      /* TOKEN FOR    }   LEXEME                  */
#define  EXCLAMATION 0x101A      /* TOKEN FOR    !   LEXEME                  */
#define  LEFT_TICK   0x101B      /* TOKEN FOR    `   LEXEME                  */
#define  EXPONENT    0X101C      /* TOKEN FOR **     LEXEME                  */

			/* TWO CHAR LEXEMES */

#define  GRTR_THN_EQ 0X1030      /* TOKEN FOR >=     LEXEME                  */
#define  LESS_THN_EQ 0X1031      /* TOKEN FOR <=     LEXEME                  */
#define  NOT_EQUALS  0X1032      /* TOKEN FOR /=     LEXEME                  */
#define  ARRAY_SCALR 0X1033      /* TOKEN FOR ..     LEXEME                  */
#define  UNDEFINED   0X1034      /* TOKEN FOR <>     LEXEME                  */
#define  ASSIGN      0X1035      /* TOKEN FOR :=     LEXEME                  */
#define  COERCION    0X1037      /* TOKEN FOR =[     LEXEME                  */

/*****************************************************************************/
/***                              FINIS                                    ***/
/*****************************************************************************/
