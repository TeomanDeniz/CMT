/******************************************************************************\
# H - TRY_CATCH                                  #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2025/04/25 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - Apache2.0 :: Update - 2026/12/10 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                TRY_CATCH                                 |*|
|*|__________________________________________________________________________|*|
|*|                                                                          |*|
|*| PROVIDES A LIGHTWEIGHT EXCEPTION-STYLE CONTROL FLOW INTERFACE FOR C      |*|
|*| BASED ON setjmp/longjmp.                                                 |*|
|*|          ^^^^^^ ^^^^^^^                                                  |*|
|*| RATHER THAN REQUIRING COMPILER-SPECIFIC LANGUAGE EXTENSIONS,             |*|
|*| <TRY_CATCH.H> IMPLEMENTS PORTABLE <TRY>, <CATCH>, AND <THROW> CONSTRUCTS |*|
|*| USING THE STANDARD C RUNTIME.                                            |*|
|*|        ___                                                               |*|
|*| NESTED TRY BLOCKS ARE FULLY SUPPORTED, ALLOWING EXCEPTIONS TO            |*|
|*| PROPAGATE TO THE MOST RECENTLY ACTIVE HANDLER.                           |*|
|*|                                                                          |*|
|*| WHEN AN EXCEPTION IS THROWN, EXECUTION IMMEDIATELY TRANSFERS TO THE      |*|
|*| MATCHING <CATCH> BLOCK, CARRYING A USER-DEFINED VALUE THAT REPRESENTS    |*|
|*| THE EXCEPTION.                                                           |*|
|*|                                                                          |*|
|*| THE RESULT IS A SIMPLE, COMPILER-INDEPENDENT EXCEPTION MECHANISM THAT    |*|
|*| CLOSELY RESEMBLES HIGHER-LEVEL LANGUAGE EXCEPTION HANDLING WHILE         |*|
|*| REMAINING ENTIRELY COMPATIBLE WITH STANDARD C.                           |*|
|*|__________________________________________________________________________|*|
|*                                                                            *|
\******************************************************************************/

/*############################################################################*\
|*#                                 CONTENTS                                 #*|
|*############################################################################*|
|* __________________________________________________________________________ *|
|*| CONTENT                                                       | DOC LINE |*|
|*|===============================================================|==========|*|
|*| #define TRY                                                   | 64       |*|
|*| #define try                                                   |          |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define CATCH(ERROR_VARIABLE)                                 | 96       |*|
|*| #define catch(error_variable)                                 |          |*|
|*|---------------------------------------------------------------|----------|*|
|*| static int THROW(VAR);                                        | 127      |*|
|*| static int throw(var);                                        |          |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define CANCEL                                                | 155      |*|
|*| #define cancel                                                |          |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define IS_IN_TRY                                             | 188      |*|
|*| #define is_in_try                                             |          |*|
|*|_______________________________________________________________|__________|*|
|*                                                                            *|
|*                                  .......                                   *|
|* .................................: TRY :.................................. *|
|* :                                '''''''                                 : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define TRY                                                         : *|
|* : 3| #define try                                                         : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* : BEGINS A PROTECTED EXECUTION BLOCK.                                    : *|
|* :                                                                        : *|
|* : IF NO EXCEPTION IS THROWN, EXECUTION CONTINUES NORMALLY THROUGH THE    : *|
|* : BLOCK. EXCEPTIONS RAISED WITH <THROW> IMMEDIATELY TRANSFER EXECUTION   : *|
|* : TO THE MATCHING CATCH BLOCK.                                           : *|
|* :                 ^^^^^                                                  : *|
|* : EXAMPLE                                                                : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| TRY                                                                : *|
|* :  3| {                                                                  : *|
|* :  4|     printf("Before exception.\n");                                 : *|
|* :  5|     THROW("Something went wrong.");                                : *|
|* :  6|     printf("This line is never reached.\n");                       : *|
|* :  7| }                                                                  : *|
|* :  8| CATCH(var error)                                                   : *|
|* :  9| {                                                                  : *|
|* : 10|     printf("%s\n", error);                                         : *|
|* : 11| }                                                                  : *|
|* : 12|                                                                    : *|
|* :........................................................................: *|
|*                                                                            *|
|*                                 .........                                  *|
|* ................................: CATCH :................................. *|
|* :                               '''''''''                                : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define CATCH(ERROR_VARIABLE)                                       : *|
|* : 3| #define catch(error_variable)                                       : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* : HANDLES AN EXCEPTION RAISED BY A MATCHING TRY BLOCK.                   : *|
|* :                                           ^^^                          : *|
|* : THE SPECIFIED VARIABLE RECEIVES THE VALUE SUPPLIED TO <THROW>. IF NO   : *|
|* : EXCEPTION WAS THROWN, THE CATCH BLOCK IS SKIPPED.                      : *|
|* :                           ^^^^^                                        : *|
|* : EXAMPLE                                                                : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| PTR error;                                                         : *|
|* :  3|                                                                    : *|
|* :  4| TRY                                                                : *|
|* :  5| {                                                                  : *|
|* :  6|     THROW("File not found.");                                      : *|
|* :  7| }                                                                  : *|
|* :  8| CATCH(error)                                                       : *|
|* :  9| {                                                                  : *|
|* : 10|     printf("Error: %s\n", (char *)error);                          : *|
|* : 11| }                                                                  : *|
|* : 12|                                                                    : *|
|* :........................................................................: *|
|*                                                                            *|
|*                                 .........                                  *|
|* ................................: THROW :................................. *|
|* :                               '''''''''                                : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| static int    THROW(VAR);                                           : *|
|* : 3| static int    throw(var);                                           : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* : RAISES AN EXCEPTION FROM WITHIN AN ACTIVE TRY BLOCK.                   : *|
|* :                                           ^^^                          : *|
|* : EXECUTION IMMEDIATELY LEAVES THE CURRENT PROTECTED BLOCK AND RESUMES   : *|
|* : IN ITS MATCHING <CATCH> BLOCK, PASSING THE SUPPLIED VALUE AS THE       : *|
|* : EXCEPTION.                                                             : *|
|* :                                                                        : *|
|* : IF NO TRY BLOCK IS CURRENTLY ACTIVE, THE MACRO HAS NO EFFECT.          : *|
|* :       ^^^                                                              : *|
|* : EXAMPLE                                                                : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| if (file == NULL)                                                   : *|
|* : 3| {                                                                   : *|
|* : 4|     throw("Unable to open file.");                                  : *|
|* : 5| }                                                                   : *|
|* : 6|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
|*                                 ..........                                 *|
|* ................................: CANCEL :................................ *|
|* :                               ''''''''''                               : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define CANCEL                                                      : *|
|* : 3| #define cancel                                                      : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* : CANCELS THE LAST TRY BLOCK.                                            : *|
|* :            _____ ^^^       ______                                      : *|
|* : IF YOU USE THROW AFTER THE CANCEL KEYWORD, EXECUTION WILL JUMP BACK TO : *|
|* : THE TRY BLOCK PRECEDING YOUR MOST RECENT TRY BLOCK.                    : *|
|* :     ^^^                                  ^^^                           : *|
|* :                                                                        : *|
|* : EXAMPLE                                                                : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| try                                                                : *|
|* :  3| {                                                                  : *|
|* :  4|     if (is_in_try)                                                 : *|
|* :  5|     {                                                              : *|
|* :  6|         cancel ;                                                   : *|
|* :  7|         return ; // Without cancel, throw will back to this place  : *|
|* :  8|     }                                                              : *|
|* :  9| } catch (. . .)                                                    : *|
|* : 10| {                                                                  : *|
|* : 11|     . . .                                                          : *|
|* : 12| }                                                                  : *|
|* : 13|                                                                    : *|
|* :........................................................................: *|
|*                                                                            *|
|*                               .............                                *|
|* ..............................: IS_IN_TRY :............................... *|
|* :                             '''''''''''''                              : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define IS_IN_TRY                                                   : *|
|* : 3| #define is_in_try                                                   : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* : EVALUATES TO A NON-ZERO VALUE WHEN EXECUTION IS CURRENTLY INSIDE ONE   : *|
|* : OR MORE ACTIVE TRY BLOCKS.                                             : *|
|* :                ^^^                                                     : *|
|* : THIS CAN BE USED TO DETERMINE WHETHER CALLING <THROW> WOULD TRANSFER   : *|
|* : CONTROL TO AN EXCEPTION HANDLER.                                       : *|
|* :                                                                        : *|
|* : EXAMPLE                                                                : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| if (IS_IN_TRY)                                                      : *|
|* : 3| {                                                                   : *|
|* : 4|     THROW("Unexpected error.");                                     : *|
|* : 5| }                                                                   : *|
|* : 6|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
|*                                ............                                *|
|* ...............................: EXAMPLES :............................... *|
|* :                              ''''''''''''                              : *|
|* : BASIC TRY/CATCH                                                        : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| try                                                                : *|
|* :  3| {                                                                  : *|
|* :  4|     if (1)                                                         : *|
|* :  5|         throw (99);                                                : *|
|* :  6| }                                                                  : *|
|* :  7| catch (var err)                                                    : *|
|* :  8| {                                                                  : *|
|* :  9|     printf("ERROR: %d\n", err);                                    : *|
|* : 10| }                                                                  : *|
|* : 11|                                                                    : *|
|* :                                                                        : *|
|* : TCC (TINY C COMPILER) COMPATIBILITY                                    : *|
|* :                                                                        : *|
|* : COMPILERS LIKE TCC DO NOT ALLOW VARIABLE DECLARATIONS INSIDE CONTROL   : *|
|* : CLAUSES (E.G. for (int a;...)).                                        : *|
|* :               ^^^^^^^^^^^^^^^                                          : *|
|* : SO, DECLARE var err; OUTSIDE THE catch() SCOPE:                        : *|
|* :             ^^^^^^^^             ^^^^^^^                               : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| var    err;                                                        : *|
|* :  3|                                                                    : *|
|* :  4| try                                                                : *|
|* :  5| {                                                                  : *|
|* :  6|     if (1)                                                         : *|
|* :  7|         throw (99);                                                : *|
|* :  8| }                                                                  : *|
|* :  9| catch (err)                                                        : *|
|* : 10| {                                                                  : *|
|* : 11|     printf("ERROR: %d\n", err);                                    : *|
|* : 12| }                                                                  : *|
|* : 13|                                                                    : *|
|* :                                                                        : *|
|* : TRY/CATCH INSIDE A CALLED FUNCTION                                     : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| #include <stdio.h>                                                 : *|
|* :  3| #include "CMT/KEYWORDS/TRY_CATCH.H"                                : *|
|* :  4|                                                                    : *|
|* :  5| int test(void)                                                     : *|
|* :  6| {                                                                  : *|
|* :  7|     if (is_in_try)                                                 : *|
|* :  8|         throw ("test runned in TRY block");                        : *|
|* :  9|     else                                                           : *|
|* : 10|         return (-1);                                               : *|
|* : 11|                                                                    : *|
|* : 12|     return (0);                                                    : *|
|* : 13| }                                                                  : *|
|* : 14|                                                                    : *|
|* : 15| int main(void)                                                     : *|
|* : 16| {                                                                  : *|
|* : 17|     try                                                            : *|
|* : 18|     {                                                              : *|
|* : 19|         test();                                                    : *|
|* : 20|     }                                                              : *|
|* : 21|     catch (char *err)                                              : *|
|* : 22|     {                                                              : *|
|* : 23|         printf("ERROR: %s\n", err);                                : *|
|* : 24|     }                                                              : *|
|* : 25|                                                                    : *|
|* : 26|     return (0);                                                    : *|
|* : 27| }                                                                  : *|
|* : 28|                                                                    : *|
|* :                                                                        : *|
|* : NESTED TRY/CATCH                                                       : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| try                                                                : *|
|* :  3| {                                                                  : *|
|* :  4|     try {                                                          : *|
|* :  5|         throw (42);                                                : *|
|* :  6|     }                                                              : *|
|* :  7|     catch (var error) {                                            : *|
|* :  8|         printf("err_1: %d\n", error);                              : *|
|* :  9|         throw (32);                                                : *|
|* : 10|     }                                                              : *|
|* : 11| }                                                                  : *|
|* : 12| catch (var error)                                                  : *|
|* : 13| {                                                                  : *|
|* : 14|     printf("err_2: %d\n", error);                                  : *|
|* : 15| }                                                                  : *|
|* : 16|                                                                    : *|
|* :         ___     _____                                                  : *|
|* : BETWEEN try AND catch                                                  : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| void test()                                                        : *|
|* :  3| {                                                                  : *|
|* :  4|     throw (0);                                                     : *|
|* :  5| }                                                                  : *|
|* :  6|                                                                    : *|
|* :  7| int main(void)                                                     : *|
|* :  8| {                                                                  : *|
|* :  9|     try                                                            : *|
|* : 10|     {                                                              : *|
|* : 11|         try                                                        : *|
|* : 12|         {                                                          : *|
|* : 13|             test();                                                : *|
|* : 14|         }                                                          : *|
|* : 15|         catch (ptr error_message)                                  : *|
|* : 16|         {                                                          : *|
|* : 17|             printf("[%s]\n", error_message);                       : *|
|* : 18|         }                                                          : *|
|* : 19|                                                                    : *|
|* : 20|         throw ("2");                                               : *|
|* : 21|     }                                                              : *|
|* : 22|                                                                    : *|
|* : 23|     printf("Test\n"); // Yeah, you can also do that,               : *|
|* : 24|                       // it always prints "Test"                   : *|
|* : 25|                                                                    : *|
|* : 26|     catch (ptr error_message)                                      : *|
|* : 27|     {                                                              : *|
|* : 28|         printf("[%s]\n", error_message);                           : *|
|* : 29|     }                                                              : *|
|* : 30|                                                                    : *|
|* : 31|     return (0);                                                    : *|
|* : 32| }                                                                  : *|
|* : 33|                                                                    : *|
|* :........................................................................: *|
|*                                                                            *|
\******************************************************************************/

#ifndef TRY_CATCH_H
#define TRY_CATCH_H 202612 /* VERSION */

#define CMT_TRY_CATCH_MEMORY_PAGE_SIZE 32 /* CHANGE IF YOU WANT */

/* *********************** [v] TI CGT CCS (PUSH) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_push
#pragma CHECK_MISRA("-2.2")
/****** """"""""""""""^^^""
 * THE END OF FILE TREATMENT USES "//"
 */
#pragma CHECK_MISRA("-8.5")
/****** """"""""""""""^^^""
 * THIS HEADER-ONLY MODULE DEFINES ITS OBJECTS HERE
 */
#pragma CHECK_MISRA("-19.4")
/****** """"""""""""""^^^^""
 * SOME MACROS EXPAND TO KEYWORDS, NAMES OR STATEMENTS
 */
#pragma CHECK_MISRA("-19.6")
/****** """"""""""""""^^^^""
 * THIS FILE USES #undef
 */
#pragma CHECK_MISRA("-19.7")
/****** """"""""""""""^^^^""
 * THIS FILE HAS FUNCTION-LIKE MACROS
 */
#pragma CHECK_MISRA("-19.10")
/****** """"""""""""""^^^^^""
 * SOME MACRO PARAMETERS ARE NOT IN PARENTHESES
 */
#pragma CHECK_MISRA("-20.1")
/****** """"""""""""""^^^^""
 * THIS FILE DEFINES NAMES THAT START WITH "_": __TRY_CATCH_SHRINK__,
 * __CMT__END_OF_FILE__
 */
#endif /* __TI_COMPILER_VERSION__ */
/* *********************** [^] TI CGT CCS (PUSH) [^] ************************ */

/* **************************** [v] INCLUDES [v] **************************** */
#include "../ENVIRONMENTS/KNR_STYLE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define KNR_STYLE
 * #define unsigned
 */
#include "../ATTRIBUTES/EXTERN_C.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define EXTERN_C_START
 * #define EXTERN_C_END
 */
#include "../LIB/SETJMP.H"
/******* "^^^^^^^^^^^^^^^"
 * #define JMP_BUF
 * #define SETJMP(ENV)
 * #define LONGJMP(ENV, VAL)
 */
#include "../ATTRIBUTES/LOCAL.H"
/******* "^^^^^^^^^^^^^^^^^^^^^"
 * #define LOCAL
 */
#include "../ATTRIBUTES/UNUSED.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^"
 * #define UNUSED
 */
#include "../OS_API/MEMORY.H"
/******* "^^^^^^^^^^^^^^^^^^"
 * PTR	ALLOC(LET);
 * void	FREE(PTR);
 * PTR	REALLOC(PTR, LET);
 */
#include "TYPES.H"
/******* "^^^^^^^"
 * typedef	PTR;
 * typedef	BOOLEAN;
 * typedef	VAR;
 * typedef	var;
 */
#include "../LINKER.H"
/******* "^^^^^^^^^^^"
 * #define LINK_SETUP(NAME, CODE)
 * #define LINK_SETDOWN(NAME, CODE)
 * #define LINK_LOCAL(NAME)
 * #define CMT_LINK_LOCAL_NOW
 * #define CMT_LINK_LOCAL_AT_MAIN
 * #define CMT_CALL_SETUP(NAME)
 * #define CMT_CALL_SETDOWN(NAME)
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ***************************** [v] STRUCT [v] ***************************** */
struct S_TRY_CATCH_STATE
{
	VAR		VALUE;
	BOOLEAN	THROWN;
};
/* ***************************** [^] STRUCT [^] ***************************** */

#define __TRY_CATCH_SHRINK__() \
	do\
	{\
		if (\
			G__TRY_CATCH_INDEX_LIMIT__ > CMT_TRY_CATCH_MEMORY_PAGE_SIZE && \
			G__TRY_CATCH_INDEX__ <= \
			(G__TRY_CATCH_INDEX_LIMIT__ - CMT_TRY_CATCH_MEMORY_PAGE_SIZE) \
		)\
		{\
			LET __NEW_LIMIT__ = \
				G__TRY_CATCH_INDEX_LIMIT__ - CMT_TRY_CATCH_MEMORY_PAGE_SIZE;\
			\
			JMP_BUF	*__NEW_BUFFER__ = \
				(JMP_BUF *)REALLOC(\
					G__TRY_CATCH_BUFFER__, __NEW_LIMIT__ * sizeof(JMP_BUF)	\
				);\
			\
			if (__NEW_BUFFER__)\
			{\
				G__TRY_CATCH_BUFFER__ = __NEW_BUFFER__;\
				G__TRY_CATCH_INDEX_LIMIT__ = __NEW_LIMIT__;\
			}\
		}\
	}\
	while (0)

#define CANCEL --G__TRY_CATCH_INDEX__

#define TRY \
	if (!LOCALFUNCTION__TRY_CATCH_GROW__()) \
		; \
	else \
	{\
		G__TRY_CATCH_INDEX__++;\
		G__TRY_CATCH_STATE__.THROWN = (BOOLEAN)0;\
		\
		if (SETJMP(G__TRY_CATCH_BUFFER__[G__TRY_CATCH_INDEX__ - 1]) == 0)

#define CATCH(ERROR_VARIABLE) \
	}\
	\
	if (!G__TRY_CATCH_STATE__.THROWN)\
	{\
		if (G__TRY_CATCH_INDEX__)\
		{\
			--G__TRY_CATCH_INDEX__;\
			__TRY_CATCH_SHRINK__();\
		}\
	}\
	else\
		for (\
			ERROR_VARIABLE = G__TRY_CATCH_STATE__.VALUE;\
			G__TRY_CATCH_STATE__.THROWN;\
			G__TRY_CATCH_STATE__.THROWN = (BOOLEAN)0\
		)

#define LOCALMACRO__THROW_CONTENT(__THROW_VALUE__) \
	if (G__TRY_CATCH_INDEX__ != 0)\
	{\
		G__TRY_CATCH_STATE__.VALUE = (VAR)(__THROW_VALUE__);\
		G__TRY_CATCH_STATE__.THROWN = (BOOLEAN)1;\
		\
		--G__TRY_CATCH_INDEX__;\
		__TRY_CATCH_SHRINK__();\
		\
		LONGJMP(\
			G__TRY_CATCH_BUFFER__[G__TRY_CATCH_INDEX__], \
			(int)(!!(__THROW_VALUE__))\
		);\
	}\
	\
	return (1)

#define IS_IN_TRY (!!G__TRY_CATCH_INDEX__)

/* *************************** [v] MVS LINKER [v] *************************** */
/* **** MVS LINKER DOES NOT SUPPORT EXTERNAL NAMES LARGER THAN 8 BYTES!! **** */
#ifdef __MVS__ /* IBM Z/OS XL C/C++ */
#define G__TRY_CATCH_BUFFER__ G_TRYBFR
#define G__TRY_CATCH_INDEX__ G_TRYIND
#define G__TRY_CATCH_STATE__ G_TRYSTA
#define G__TRY_CATCH_INDEX_LIMIT__ G_TRYILM;
#endif /* __MVS__ */
/* *************************** [^] MVS LINKER [^] *************************** */

/* **************************** [v] EXTERNS [v] ***************************** */
EXTERN_C_START
extern LOCAL JMP_BUF					*G__TRY_CATCH_BUFFER__;
extern LOCAL LET						G__TRY_CATCH_INDEX__;
extern LOCAL LET						G__TRY_CATCH_INDEX_LIMIT__;
extern LOCAL struct S_TRY_CATCH_STATE	G__TRY_CATCH_STATE__;
EXTERN_C_END
/* **************************** [^] EXTERNS [^] ***************************** */

/**@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@**\
|**@                                                                        @**|
|**@            @@@@@@@@@   @@@@@  @@@@@ @@@@@@@@@@@    @@@@@@@             @**|
|**@           @@@:::::@@@ ::@@@  ::@@@ :@:::@@@:::@  @@@:::::@@@           @**|
|**@          :@@@    :@@@  :@@@   :@@@ :   :@@@  :  @@@     ::@@@          @**|
|**@          :@@@@@@@@@@@  :@@@   :@@@     :@@@    :@@@      :@@@          @**|
|**@          :@@@:::::@@@  :@@@   :@@@     :@@@    :@@@      :@@@          @**|
|**@          :@@@    :@@@  :@@@   :@@@     :@@@    ::@@@     @@@           @**|
|**@          @@@@@   @@@@@ ::@@@@@@@@      @@@@@    :::@@@@@@@:            @**|
|**@         :::::   :::::   ::::::::      :::::       :::::::              @**|
|**@                                                                        @**|
|**@ @@@@@       @@@@@ @@@@@@   @@@@@ @@@@@   @@@@ @@@@@@@@@@ @@@@@@@@@@@   @**|
|**@::@@@       ::@@@ ::@@@@@@ ::@@@ ::@@@   @@@: ::@@@:::::@::@@@:::::@@@  @**|
|**@ :@@@        :@@@  :@@@:@@@ :@@@  :@@@  @@@    :@@@  @ :  :@@@    :@@@  @**|
|**@ :@@@        :@@@  :@@@::@@@:@@@  :@@@@@@@     :@@@@@@    :@@@@@@@@@@   @**|
|**@ :@@@        :@@@  :@@@ ::@@@@@@  :@@@::@@@    :@@@::@    :@@@:::::@@@  @**|
|**@ :@@@      @ :@@@  :@@@  ::@@@@@  :@@@ ::@@@   :@@@ :   @ :@@@    :@@@  @**|
|**@ @@@@@@@@@@@ @@@@@ @@@@@  ::@@@@@ @@@@@ ::@@@@ @@@@@@@@@@ @@@@@   @@@@@ @**|
|**@::::::::::: ::::: :::::    ::::: :::::   :::: :::::::::: :::::   :::::  @**|
|**@                                                                        @**|
\**@@[v]*[v]*[v]*[v]*[v]*[v]*[v]*[v]*[v][v]*[v]*[v]*[v]*[v]*[v]*[v]*[v]*[v]@@**/

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                  SETUP MEMBER CREATION                   |  \\//  */
/*   \/   #==========================================================#   \/   */


#define LOCALSETUP__TRY_CATCH \
	do\
	{\
		G__TRY_CATCH_BUFFER__ = \
			(JMP_BUF *)ALLOC(CMT_TRY_CATCH_MEMORY_PAGE_SIZE * sizeof(JMP_BUF));\
		G__TRY_CATCH_STATE__.VALUE = (VAR)0;\
		G__TRY_CATCH_STATE__.THROWN = (BOOLEAN)0;\
	}\
	while (0);

#define LOCALSETDOWN__TRY_CATCH \
	do\
	{\
		if (G__TRY_CATCH_BUFFER__)\
			FREE(G__TRY_CATCH_BUFFER__);\
	}\
	while (0);

/*   /\   #==========================================================#   /\   */
/*  //\\  |                  SETUP MEMBER CREATION                   |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                 LINKABLE MEMBER CREATION                 |  \\//  */
/*   \/   #==========================================================#   \/   */

#define LOCALLINKER__TRY_CATCH \
	LINK_LOCAL(G__TRY_CATCH_BUFFER__)\
	LOCAL JMP_BUF					*G__TRY_CATCH_BUFFER__ = (JMP_BUF *)0;\
	LINK_LOCAL(G__TRY_CATCH_INDEX__)\
	LOCAL LET						G__TRY_CATCH_INDEX__ = 0;\
	LINK_LOCAL(G__TRY_CATCH_INDEX_LIMIT__)\
	LOCAL LET						G__TRY_CATCH_INDEX_LIMIT__ = \
		CMT_TRY_CATCH_MEMORY_PAGE_SIZE;\
	LINK_LOCAL(G__TRY_CATCH_STATE__)\
	LOCAL struct S_TRY_CATCH_STATE	G__TRY_CATCH_STATE__ = {0};

/*   /\   #==========================================================#   /\   */
/*  //\\  |                 LINKABLE MEMBER CREATION                 |  //\\  */
/* '""""' #==========================================================# '""""' */

#define LOCALLINKER__TRY_CATCH_SETUP \
	LINK_SETUP(TRY_CATCH, LOCALSETUP__TRY_CATCH)

#define LOCALLINKER__TRY_CATCH_SETDOWN \
	LINK_SETDOWN(TRY_CATCH, LOCALSETDOWN__TRY_CATCH)

#ifdef CMT_LINK_LOCAL_NOW /* COMPILE THEM HERE */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
EXTERN_C_START
LOCALLINKER__TRY_CATCH
LOCALLINKER__TRY_CATCH_SETUP
LOCALLINKER__TRY_CATCH_SETDOWN
EXTERN_C_END
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* CMT_LINK_LOCAL_NOW */

#ifdef CMT_LINK_LOCAL_AT_MAIN /* LEAVE THEM TO THE FILE WITH main */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#undef GLOBALLINKER__TRY_CATCH
#define GLOBALLINKER__TRY_CATCH \
	LOCALLINKER__TRY_CATCH \
	LOCALLINKER__TRY_CATCH_SETUP \
	LOCALLINKER__TRY_CATCH_SETDOWN
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* CMT_LINK_LOCAL_AT_MAIN */

/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#undef GLOBALSETUP__TRY_CATCH
#define GLOBALSETUP__TRY_CATCH CMT_CALL_SETUP(TRY_CATCH)
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */

/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#undef GLOBALSETDOWN__TRY_CATCH
#define GLOBALSETDOWN__TRY_CATCH CMT_CALL_SETDOWN(TRY_CATCH)
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */

/**@@[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^][^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]@@**\
|**@          _    _ _______ ____    _      _____ _   _ _  ________ _____   @**|
|**@     /\  | |  | |__   __/ __ \  | |    |_   _| \ | | |/ /  ____|  __ \  @**|
|**@    /  \ | |  | |  | | | |  | |_| |      | | |  \| | ' /| |__  | |__) | @**|
|**@   / /\ \| |  | |  | | | |  | |_| |      | | | . ` |  < |  __| |  _  /  @**|
|**@  / ____ \ |__| |  | | | |__| | | |____ _| |_| |\  | . \| |____| | \ \  @**|
|**@ /_/    \_\____/   |_|  \____/  |______|_____|_| \_|_|\_\______|_|  \_\ @**|
|**@                                                                        @**|
\**@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@**/

EXTERN_C_START
UNUSED static int
#ifndef KNR_STYLE /* STANDARD C */
	LOCALFUNCTION__TRY_CATCH_GROW__(void)
#else /* K&R */
	LOCALFUNCTION__TRY_CATCH_GROW__()
#endif /* !KNR_STYLE */
{
	if (G__TRY_CATCH_INDEX__ >= G__TRY_CATCH_INDEX_LIMIT__)
	{
		LET __NEW_LIMIT__ =
			G__TRY_CATCH_INDEX_LIMIT__ + CMT_TRY_CATCH_MEMORY_PAGE_SIZE;
		
		JMP_BUF	*__NEW_BUFFER__ =
			(JMP_BUF *)REALLOC(
				G__TRY_CATCH_BUFFER__,
				__NEW_LIMIT__ * sizeof(JMP_BUF)
			);

		if (__NEW_BUFFER__)
		{
			G__TRY_CATCH_BUFFER__ = __NEW_BUFFER__;
			G__TRY_CATCH_INDEX_LIMIT__ = __NEW_LIMIT__;
		}
	}

	return (1);
}

UNUSED static int
#ifndef KNR_STYLE /* STANDARD C */
	THROW(VAR THROW_VALUE)
#else /* K&R */
	THROW(THROW_VALUE)
	VAR	THROW_VALUE;
#endif /* !KNR_STYLE */
{
	LOCALMACRO__THROW_CONTENT(THROW_VALUE);
}
EXTERN_C_END

#ifndef __cplusplus /* C++ */
UNUSED static int
#ifndef KNR_STYLE /* STANDARD C */
	throw(var throw_value)
#else /* K&R */
	throw(throw_value)
	var	throw_value;
#endif /* !KNR_STYLE */
{
	LOCALMACRO__THROW_CONTENT(throw_value);
}
#endif /* __cplusplus */

/* **************************** [v] LOWERCASE [v] *************************** */
#ifndef __cplusplus /* C++ */
#define try TRY
#define catch(error_variable) CATCH(error_variable)
#define cancel CANCEL
#endif /* __cplusplus */

#define is_in_try IS_IN_TRY
/* **************************** [^] LOWERCASE [^] *************************** */

/* ************************ [v] TI CGT CCS (POP) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_pop
#endif /* __TI_COMPILER_VERSION__ */
/* ************************ [^] TI CGT CCS (POP) [^] ************************ */
#endif /* !TRY_CATCH_H */

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
