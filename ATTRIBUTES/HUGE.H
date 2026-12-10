/******************************************************************************\
# H - HUGE                                       #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/12/10 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - Apache2.0 :: Update - 2026/12/10 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                   HUGE                                   |*|
|*|__________________________________________________________________________|*|
|*|                                                                          |*|
|*| THIS HEADER PROVIDES A MINIMAL, PORTABLE ABSTRACTION FOR HUGE-POINTER    |*|
|*| SUPPORT ACROSS COMPILERS ON 16-BIT X86 ARCHITECTURES.                    |*|
|*|                             ^^^^^^^^^^^^^^^^^^^^^^^^                     |*|
|*| O - A HUGE POINTER IS A FAR POINTER (32-BIT, SEGMENT:OFFSET) THAT DOES   |*|
|*| :   NOT STOP AT THE END OF A SEGMENT:                                    |*|
|*| :    ___                                                                 |*|
|*| :.., FAR: ARITHMETIC ONLY CHANGES THE OFFSET, SO IT WRAPS AROUND AT      |*|
|*| :  : 64KB                                                                |*|
|*| :                                                                        |*|
|*| :.., <HUGE>: THE COMPILER FIXES THE SEGMENT TOO, SO ONE OBJECT CAN BE    |*|
|*|    : LARGER THAN 64KB                                                    |*|
|*|      ^^^^^^^^^^^^^^^^                                                    |*|
|*| IT DEFINES THE <HUGE> MACRO TO ANNOTATE HUGE MEMORY QUALIFIERS WHERE     |*|
|*| SUPPORTED, AND THE <IS__HUGE__SUPPORTED> MACRO TO ALLOW COMPILE-TIME     |*|
|*| DETECTION OF HUGE-POINTER AVAILABILITY.                                  |*|
|*|                                                                          |*|
|*| WHEN HUGE POINTERS ARE NOT SUPPORTED, THE MACROS SAFELY DEGRADE TO       |*|
|*| NO-OPS, PRESERVING SOURCE COMPATIBILITY WITHOUT IMPACTING BEHAVIOR.      |*|
|*|                                                                          |*|
|*| O - PRO-TIP:                                                             |*|
|*| :   ^^^^^^^                                                              |*|
|*| :.., USE HUGE ONLY FOR OBJECTS LARGER THAN 64KB. EVERYTHING ELSE IS      |*|
|*| :  : FASTER WITH FAR.                                                    |*|
|*| :                                                                        |*|
|*| :.., HUGE POINTERS ARE THE SLOWEST POINTERS, EVERY ARITHMETIC NEEDS      |*|
|*| :  : EXTRA CODE FOR THE SEGMENT.                                         |*|
|*| :                                                                        |*|
|*| :.., ON <MODERN SYSTEMS> (32/64-BIT), HUGE POINTERS ARE OBSOLETE AND     |*|
|*| :  : MOSTLY IGNORED.                                                     |*|
|*| :                                                                        |*|
|*| :.., USE HUGE ONLY IF YOU'RE PLANNING TO COMPILE YOUR CODE ON 16-BIT     |*|
|*|    : REAL MODE ENVIRONMENTS.                                             |*|
|*|__________________________________________________________________________|*|
|*                                                                            *|
\******************************************************************************/

/*############################################################################*\
|*#                                 CONTENTS                                 #*|
|*############################################################################*|
|* __________________________________________________________________________ *|
|*| CONTENT                                                       | DOC LINE |*|
|*|===============================================================|==========|*|
|*| #define HUGE                                                  | 68       |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define IS__HUGE__SUPPORTED                                   | 137      |*|
|*|_______________________________________________________________|__________|*|
|*                                                                            *|
|*                                  ........                                  *|
|* .................................: HUGE :................................. *|
|* :                                ''''''''                                : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define HUGE                                                        : *|
|* : 3|                                                                     : *|
|* :                                                                        : *|
|* : THE MEMORY ACCESS TYPE DEPENDING ON THE COMPILER AND PLATFORM.         : *|
|* :  ___________________________________________                           : *|
|* : | COMPILER                   | HUGE BECOMES |                          : *|
|* : |                            | ^^^^         |                          : *|
|* : |============================|==============|                          : *|
|* : | MICROSOFT C                | _huge        |                          : *|
|* : |                            | ^^^^^        |                          : *|
|* : |----------------------------|--------------|                          : *|
|* : | TURBO C, BORLAND C         | _huge        |                          : *|
|* : |                            | ^^^^^        |                          : *|
|* : |----------------------------|--------------|                          : *|
|* : | OPEN WATCOM (16-BIT)       | __huge       |                          : *|
|* : |                            | ^^^^^^       |                          : *|
|* : |----------------------------|--------------|                          : *|
|* : | DIGITAL MARS               | __huge       |                          : *|
|* : |                            | ^^^^^^       |                          : *|
|* : |----------------------------|--------------|                          : *|
|* : | VBCC, GNU                  | EMPTY        |                          : *|
|* : |----------------------------|--------------|                          : *|
|* : | OTHER 16-BIT               | huge         |                          : *|
|* : |                            | ^^^^         |                          : *|
|* : |----------------------------|--------------|                          : *|
|* : | 32/64-BIT, OPEN WATCOM 386 | EMPTY        |                          : *|
|* : |____________________________|______________|                          : *|
|* :                                                                        : *|
|* : SINCE GNU AND VBCC DO NOT SUPPORT THE <huge> KEYWORD, THIS KEYWORD IS  : *|
|* : DEFINED AS EMPTY IN THEM.                                              : *|
|* :                                                                        : *|
|* : EXAMPLES:                                                              : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| char HUGE big_table[100000L]; // DOES NOT FIT IN A FAR (64KB)       : *|
|* : 3|                               // OBJECT                             : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| char HUGE *p = big_table;                                           : *|
|* : 3|                                                                     : *|
|* : 4| p += 70000L; // MOVES TO THE NEXT SEGMENT, A FAR POINTER WOULD WRAP : *|
|* : 5| *p = 1;                                                             : *|
|* : 6|                                                                     : *|
|* :                                                                        : *|
|* : **<math.h> HAS AN OLD HUGE TOO**:                                      : *|
|* :   ^^^^^^^^            ^^^^                                             : *|
|* : SOME OLD <<math.h>> FILES NAME A NUMBER <HUGE> (IT IS <HUGE_VAL>       : *|
|* : TODAY): MSVC AND MINGW HAVE <#define HUGE _HUGE>, VISUAL C++ 6 HAS     : *|
|* : <extern double HUGE;>, MACOS AND THE BSDS HAVE <#define HUGE>          : *|
|* : MAXFLOAT.                                                              : *|
|* : ^^^^^^^^                                                               : *|
|* : ON THESE SYSTEMS <HUGE.H> INCLUDES <<math.h>> FIRST AND TAKES THE      : *|
|* : NAME, SO A LATER <#include <math.h>> CAN'T BREAK IT. **USE <HUGE_VAL>  : *|
|* : FOR THE NUMBER.**                                                      : *|
|* :                                                                        : *|
|* : NOTE:                                                                  : *|
|* :                                                                        : *|
|* : CHECK YOUR COMPILER'S RULES FOR HUGE OBJECTS. FOR EXAMPLE, OPEN WATCOM : *|
|* : ONLY ALLOWS <__huge> ON ARRAYS (AND ON POINTERS TO THEM).              : *|
|* :........................................................................: *|
|*                                                                            *|
|*                          .......................                           *|
|* .........................: IS__HUGE__SUPPORTED :.......................... *|
|* :                        '''''''''''''''''''''''                         : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define IS__HUGE__SUPPORTED                                         : *|
|* : 3|                                                                     : *|
|* :                    ____                                                : *|
|* : CHECKS WHETHER THE HUGE MACRO IS DEFINED AS NON-EMPTY. THIS            : *|
|* : INDICATES THAT THE COMPILER TRULY SUPPORTS THE huge KEYWORD.           : *|
|* :                                                ^^^^                    : *|
|* : NOTE:                                                                  : *|
|* :                                                                        : *|
|* : CHECKING IS__HUGE__SUPPORTED ALONE IS NOT SUFFICIENT.                  : *|
|* :          ^^^^^^^^^^^^^^^^^^^                                           : *|
|* : YOU MUST ALSO VERIFY THAT YOUR TARGET COMPILER RUNTIME CAN ALLOCATE    : *|
|* : HUGE MEMORY (LIKE halloc OR farmalloc).                                : *|
|* :                   ^^^^^^    ^^^^^^^^^                                  : *|
|* : EXAMPLE:                                                               : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| #ifdef IS__HUGE__SUPPORTED                                         : *|
|* :  3| char HUGE big_table[100000L];                                      : *|
|* :  4| ...                                                                : *|
|* :  5| #else                                                              : *|
|* :  6| #ifdef __SYSTEM_16_BIT__                                           : *|
|* :  7| // 16-BIT, BUT NO HUGE: SPLIT IT INTO SMALLER TABLES               : *|
|* :  8| ...                                                                : *|
|* :  9| #else // 32/64-BIT: ONE NORMAL ARRAY IS ENOUGH                     : *|
|* : 10| char big_table[100000L];                                           : *|
|* : 11| ...                                                                : *|
|* : 12| #endif                                                             : *|
|* : 13| #endif                                                             : *|
|* : 14|                                                                    : *|
|* :........................................................................: *|
|*                                                                            *|
\******************************************************************************/

#ifndef HUGE_H
#define HUGE_H 202612 /* VERSION */

/* *********************** [v] TI CGT CCS (PUSH) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_push
#pragma CHECK_MISRA("5.4")
/****** """""""""""""^^^""
 * TAG NAMES SHALL BE A UNIQUE IDENTIFIER
 */
#pragma CHECK_MISRA("19.3")
/****** """""""""""""^^^^""
 * THE <#include> DIRECTIVE SHALL BE FOLLOWED BY EITHER A <FILENAME> OR
 * "FILENAME" SEQUENCE
 */
#endif /* __TI_COMPILER_VERSION__ */
/* *********************** [^] TI CGT CCS (PUSH) [^] ************************ */

#ifndef __cplusplus /* C++ */
/* **************************** [v] INCLUDES [v] **************************** */
#include "../ENVIRONMENTS/ARCHITECTURE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define __SYSTEM_16_BIT__
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ************************** [v] MATH.H HUGE [v] *************************** *\
 * O - OLD <math.h> FILES HAVE A "HUGE" NUMBER (HUGE_VAL TODAY)
 * :.., MSVC AND MINGW: #define HUGE _HUGE
 * :
 * :.., VISUAL C++ 6: extern double HUGE;
 * :
 * :.., MACOS AND THE BSDS: #define HUGE MAXFLOAT
 * 
 * <math.h> IS INCLUDED FIRST HERE, SO A LATER #include <math.h> DOES NOTHING
 * AND CAN NOT BREAK THIS HUGE.
\* ************************** [v] MATH.H HUGE [v] *************************** */
#ifdef _MSC_VER
#define LOCALMACRO__HUGE_MATH_H
#endif /* _MSC_VER */

#ifdef _WIN32
#define LOCALMACRO__HUGE_MATH_H
#endif /* _WIN32 */

#ifdef __TURBOC__
#define LOCALMACRO__HUGE_MATH_H
#endif /* __TURBOC__ */

#ifdef __APPLE__
#define LOCALMACRO__HUGE_MATH_H
#endif /* __APPLE__ */

#ifdef __FreeBSD__
#define LOCALMACRO__HUGE_MATH_H
#endif /* __FreeBSD__ */

#ifdef __NetBSD__
#define LOCALMACRO__HUGE_MATH_H
#endif /* __NetBSD__ */

#ifdef __OpenBSD__
#define LOCALMACRO__HUGE_MATH_H
#endif /* __OpenBSD__ */

#ifdef __DragonFly__
#define LOCALMACRO__HUGE_MATH_H
#endif /* __DragonFly__ */

#ifdef LOCALMACRO__HUGE_MATH_H
#undef LOCALMACRO__HUGE_MATH_H
#include <math.h>
/******* "^^^^^^"
 * #define HUGE
 */
#endif /* LOCALMACRO__HUGE_MATH_H */

#ifdef HUGE
#undef HUGE /* THE OLD <math.h> NUMBER, USE HUGE_VAL FOR IT */
#endif /* HUGE */
/* ************************** [^] MATH.H HUGE [^] *************************** */

/* ************************* [v] SEALING SYSTEM [v] ************************* *\
|* *   SEALING SYSTEM IS FOR AVOID USING "#IF" PRE-PROCESSING COMMANDS TO   * *|
|* * MAKE THE LIBRARY CAN ABLE TO WORK AND COMPILE WITHOUT ANY WARNINGS AND * *|
|* *         ERRORS IN EVERY C COMPILER AND C COMPILER VERSIONS!!!          * *|
\* ************************************************************************** */
#ifndef __386__ /* WATCOM, 32-BIT */
#ifdef M_I86 /* MICROSOFT C AND WATCOM, 16-BIT */
#define LOCALMACRO__HUGE_MODE_IS_TRUE
#else /* !M_I86 */
#ifdef _M_I86
#define LOCALMACRO__HUGE_MODE_IS_TRUE
#else /* !_M_I86 */
#ifdef __TINY__ /* TURBO C AND BORLAND C MEMORY MODELS */
#define LOCALMACRO__HUGE_MODE_IS_TRUE
#else /* !__TINY__ */
#ifdef __SMALL__
#define LOCALMACRO__HUGE_MODE_IS_TRUE
#else /* !__SMALL__ */
#ifdef __MEDIUM__
#define LOCALMACRO__HUGE_MODE_IS_TRUE
#else /* !__MEDIUM__ */
#ifdef __COMPACT__
#define LOCALMACRO__HUGE_MODE_IS_TRUE
#else /* !__COMPACT__ */
#ifdef __LARGE__
#define LOCALMACRO__HUGE_MODE_IS_TRUE
#else /* !__LARGE__ */
#ifdef __HUGE__
#define LOCALMACRO__HUGE_MODE_IS_TRUE
#else /* !__HUGE__ */
#ifdef __SYSTEM_16_BIT__
#define LOCALMACRO__HUGE_MODE_IS_TRUE
#endif /* __SYSTEM_16_BIT__ */
#endif /* __HUGE__ */
#endif /* __LARGE__ */
#endif /* __COMPACT__ */
#endif /* __MEDIUM__ */
#endif /* __SMALL__ */
#endif /* __TINY__ */
#endif /* _M_I86 */
#endif /* M_I86 */
#endif /* !__386__ */
/* ************************* [^] SEALING SYSTEM [^] ************************* */

#define IS__HUGE__SUPPORTED

/* ************************** [v] DEFINE HUGE [v] *************************** */
#ifdef LOCALMACRO__HUGE_MODE_IS_TRUE
#undef LOCALMACRO__HUGE_MODE_IS_TRUE
#ifndef HUGE
#ifdef _MSC_VER
#define HUGE _huge
#endif /* _MSC_VER */
#endif /* !HUGE */

#ifndef HUGE
#ifdef __TURBOC__
#define HUGE _huge
#endif /* __TURBOC__ */
#endif /* !HUGE */

#ifndef HUGE
#ifdef __BORLANDC__
#define HUGE _huge
#endif /* __BORLANDC__ */
#endif /* !HUGE */

#ifndef HUGE
#ifdef __WATCOMC__
#define HUGE __huge
#endif /* __WATCOMC__ */
#endif /* !HUGE */

#ifndef HUGE
#ifdef __DMC__ /* DIGITAL MARS */
#define HUGE __huge
#endif /* __DMC__ */
#endif /* !HUGE */

#ifndef HUGE
#ifdef __VBCC__ /* VBCC */
#undef IS__HUGE__SUPPORTED
#define HUGE /* VBCC HAS NO huge KEYWORD */
#endif /* __VBCC__ */
#endif /* !HUGE */

#ifndef HUGE
#ifdef __GNUC__
#undef IS__HUGE__SUPPORTED
#define HUGE /* GNU HAS NO huge KEYWORD */
#endif /* __GNUC__ */
#endif /* !HUGE */

#ifndef HUGE
#define HUGE huge
#endif /* !HUGE */
#else /* !LOCALMACRO__HUGE_MODE_IS_TRUE */
#undef IS__HUGE__SUPPORTED
#define HUGE
#endif /* LOCALMACRO__HUGE_MODE_IS_TRUE */
/* ************************** [^] DEFINE HUGE [^] *************************** */
#endif /* !__cplusplus */

/* ************************ [v] TI CGT CCS (POP) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_pop
#endif /* __TI_COMPILER_VERSION__ */
/* ************************ [^] TI CGT CCS (POP) [^] ************************ */
#endif /* !HUGE_H */

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
