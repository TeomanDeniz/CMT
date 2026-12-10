/******************************************************************************\
# H - NEAR                                       #       Maximum Tension       #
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
|*|                                   NEAR                                   |*|
|*|__________________________________________________________________________|*|
|*|                                                                          |*|
|*| THIS HEADER PROVIDES A MINIMAL, PORTABLE ABSTRACTION FOR NEAR-POINTER    |*|
|*| SUPPORT ACROSS COMPILERS AND PLATFORMS WITH SEGMENTED MEMORY, MOSTLY     |*|
|*| 16-BIT ARCHITECTURES.                                                    |*|
|*| ^^^^^^^^^^^^^^^^^^^^                                                     |*|
|*| O - A NEAR POINTER IS ONLY A 16-BIT OFFSET INSIDE THE CURRENT SEGMENT:   |*|
|*| :    _________                                   __                      |*|
|*| :.., NEAR DATA: INSIDE THE DEFAULT DATA SEGMENT (DS)                     |*|
|*| :                                                                        |*|
|*| :.., <NEAR FUNCTION>: INSIDE THE CURRENT CODE SEGMENT (CS), CALLED       |*|
|*|    : WITH A SHORT CALL                                                   |*|
|*|                                                                          |*|
|*| IN THE SMALL MEMORY MODELS, POINTERS ARE ALREADY NEAR. IN THE COMPACT,   |*|
|*| LARGE AND HUGE MODELS, DATA POINTERS ARE FAR BY DEFAULT, SO <NEAR> IS    |*|
|*| HOW YOU GET A 2 BYTE POINTER BACK FOR DATA YOU KNOW IS IN THE DEFAULT    |*|
|*| DATA SEGMENT.                                                            |*|
|*|                ____                                                      |*|
|*| IT DEFINES THE NEAR MACRO TO ANNOTATE NEAR MEMORY QUALIFIERS WHERE       |*|
|*| SUPPORTED, AND THE <IS__NEAR__SUPPORTED> MACRO TO ALLOW COMPILE-TIME     |*|
|*| DETECTION OF NEAR-POINTER AVAILABILITY.                                  |*|
|*|                                                                          |*|
|*| WHEN NEAR POINTERS ARE NOT SUPPORTED, THE MACROS SAFELY DEGRADE TO       |*|
|*| NO-OPS, PRESERVING SOURCE COMPATIBILITY WITHOUT IMPACTING BEHAVIOR.      |*|
|*|                                                                          |*|
|*| O - PRO-TIP:                                                             |*|
|*| :   ^^^^^^^                                                              |*|
|*| :.., NEAR POINTERS ARE SMALLER (2 BYTES) AND FASTER THAN FAR POINTERS.   |*|
|*| :                                                                        |*|
|*| :.., A NEAR POINTER CAN ONLY REACH ITS OWN SEGMENT. POINTING IT AT FAR   |*|
|*| :  : DATA GIVES YOU THE WRONG MEMORY, NOT AN ERROR.                      |*|
|*| :                                                                        |*|
|*| :.., ON <MODERN SYSTEMS> (32/64-BIT), NEAR POINTERS ARE OBSOLETE AND     |*|
|*| :  : MOSTLY IGNORED.                                                     |*|
|*| :                                                                        |*|
|*| :.., USE NEAR ONLY IF YOU'RE PLANNING TO COMPILE YOUR CODE ON 16-BIT     |*|
|*|    : ENVIRONMENTS.                                                       |*|
|*|__________________________________________________________________________|*|
|*                                                                            *|
\******************************************************************************/

/*############################################################################*\
|*#                                 CONTENTS                                 #*|
|*############################################################################*|
|* __________________________________________________________________________ *|
|*| CONTENT                                                       | DOC LINE |*|
|*|===============================================================|==========|*|
|*| #define NEAR                                                  | 71       |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define IS__NEAR__SUPPORTED                                   | 134      |*|
|*|_______________________________________________________________|__________|*|
|*                                                                            *|
|*                                  ........                                  *|
|* .................................: NEAR :................................. *|
|* :                                ''''''''                                : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define NEAR                                                        : *|
|* : 3|                                                                     : *|
|* :                                                                        : *|
|* : THE MEMORY ACCESS TYPE DEPENDING ON THE COMPILER AND PLATFORM.         : *|
|* :  ___________________________________________                           : *|
|* : | COMPILER                   | NEAR BECOMES |                          : *|
|* : |                            | ^^^^         |                          : *|
|* : |============================|==============|                          : *|
|* : | MICROSOFT C                | _near        |                          : *|
|* : |                            | ^^^^^        |                          : *|
|* : |----------------------------|--------------|                          : *|
|* : | TURBO C, BORLAND C         | _near        |                          : *|
|* : |                            | ^^^^^        |                          : *|
|* : |----------------------------|--------------|                          : *|
|* : | OPEN WATCOM (16-BIT)       | __near       |                          : *|
|* : |                            | ^^^^^^       |                          : *|
|* : |----------------------------|--------------|                          : *|
|* : | DIGITAL MARS               | __near       |                          : *|
|* : |                            | ^^^^^^       |                          : *|
|* : |----------------------------|--------------|                          : *|
|* : | VBCC                       | __near       |                          : *|
|* : |                            | ^^^^^^       |                          : *|
|* : |----------------------------|--------------|                          : *|
|* : | GNU                        | EMPTY        |                          : *|
|* : |----------------------------|--------------|                          : *|
|* : | OTHER 16-BIT / 8-BIT       | near         |                          : *|
|* : |                            | ^^^^         |                          : *|
|* : |----------------------------|--------------|                          : *|
|* : | 32/64-BIT, OPEN WATCOM 386 | EMPTY        |                          : *|
|* : |____________________________|______________|                          : *|
|* :                                                                        : *|
|* : SINCE GNU DOES NOT SUPPORT THE <near> KEYWORD, THIS KEYWORD IS DEFINED : *|
|* : AS EMPTY IN GNU.                                                       : *|
|* :                                                                        : *|
|* : EXAMPLES:                                                              : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| static char G_NAME[] = "CMT";                                       : *|
|* : 3| char NEAR *name = G_NAME; // 2 BYTES, EVEN IN THE LARGE MODEL       : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* : FOR FUNCTIONS:                                                         : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| static int NEAR helper(int value); // ONLY CALLED FROM THIS CODE    : *|
|* : 3|                                    // SEGMENT                       : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* : FOR FUNCTION POINTERS:                                                 : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| int (NEAR *near_function)(int);                                     : *|
|* : 3|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
|*                          .......................                           *|
|* .........................: IS__NEAR__SUPPORTED :.......................... *|
|* :                        '''''''''''''''''''''''                         : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define IS__NEAR__SUPPORTED                                         : *|
|* : 3|                                                                     : *|
|* :                    ____                                                : *|
|* : CHECKS WHETHER THE NEAR MACRO IS DEFINED AS NON-EMPTY. THIS            : *|
|* : INDICATES THAT THE COMPILER TRULY SUPPORTS THE near KEYWORD.           : *|
|* :                                                ^^^^                    : *|
|* : EXAMPLE:                                                               : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #ifdef IS__NEAR__SUPPORTED                                          : *|
|* : 3| char NEAR *name = G_NAME;                                           : *|
|* : 4| #else                                                               : *|
|* : 5| char *name = G_NAME;                                                : *|
|* : 6| #endif                                                              : *|
|* : 7|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
\******************************************************************************/

#ifndef NEAR_H
#define NEAR_H 202612 /* VERSION */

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
 * #define __SYSTEM_8_BIT__
 * #define __SYSTEM_16_BIT__
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ************************* [v] SEALING SYSTEM [v] ************************* *\
|* *   SEALING SYSTEM IS FOR AVOID USING "#IF" PRE-PROCESSING COMMANDS TO   * *|
|* * MAKE THE LIBRARY CAN ABLE TO WORK AND COMPILE WITHOUT ANY WARNINGS AND * *|
|* *         ERRORS IN EVERY C COMPILER AND C COMPILER VERSIONS!!!          * *|
\* ************************************************************************** */
#ifndef __386__ /* WATCOM, 32-BIT */
#ifdef M_I86 /* MICROSOFT C AND WATCOM, 16-BIT */
#define LOCALMACRO__NEAR_MODE_IS_TRUE
#else /* !M_I86 */
#ifdef _M_I86
#define LOCALMACRO__NEAR_MODE_IS_TRUE
#else /* !_M_I86 */
#ifdef __TINY__ /* TURBO C AND BORLAND C MEMORY MODELS */
#define LOCALMACRO__NEAR_MODE_IS_TRUE
#else /* !__TINY__ */
#ifdef __SMALL__
#define LOCALMACRO__NEAR_MODE_IS_TRUE
#else /* !__SMALL__ */
#ifdef __MEDIUM__
#define LOCALMACRO__NEAR_MODE_IS_TRUE
#else /* !__MEDIUM__ */
#ifdef __COMPACT__
#define LOCALMACRO__NEAR_MODE_IS_TRUE
#else /* !__COMPACT__ */
#ifdef __LARGE__
#define LOCALMACRO__NEAR_MODE_IS_TRUE
#else /* !__LARGE__ */
#ifdef __HUGE__
#define LOCALMACRO__NEAR_MODE_IS_TRUE
#else /* !__HUGE__ */
#ifdef __SYSTEM_16_BIT__
#define LOCALMACRO__NEAR_MODE_IS_TRUE
#else /* !__SYSTEM_16_BIT__ */
#ifdef __SYSTEM_8_BIT__
#define LOCALMACRO__NEAR_MODE_IS_TRUE
#endif /* __SYSTEM_8_BIT__ */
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

#define IS__NEAR__SUPPORTED

/* ************************** [v] DEFINE NEAR [v] *************************** */
#ifdef LOCALMACRO__NEAR_MODE_IS_TRUE
#undef LOCALMACRO__NEAR_MODE_IS_TRUE
#ifndef NEAR
#ifdef _MSC_VER
#define NEAR _near
#endif /* _MSC_VER */
#endif /* !NEAR */

#ifndef NEAR
#ifdef __TURBOC__
#define NEAR _near
#endif /* __TURBOC__ */
#endif /* !NEAR */

#ifndef NEAR
#ifdef __BORLANDC__
#define NEAR _near
#endif /* __BORLANDC__ */
#endif /* !NEAR */

#ifndef NEAR
#ifdef __WATCOMC__
#define NEAR __near
#endif /* __WATCOMC__ */
#endif /* !NEAR */

#ifndef NEAR
#ifdef __DMC__ /* DIGITAL MARS */
#define NEAR __near
#endif /* __DMC__ */
#endif /* !NEAR */

#ifndef NEAR
#ifdef __VBCC__ /* VBCC */
#define NEAR __near
#endif /* __VBCC__ */
#endif /* !NEAR */

#ifndef NEAR
#ifdef __GNUC__
#undef IS__NEAR__SUPPORTED
#define NEAR /* GNU HAS NO near KEYWORD */
#endif /* __GNUC__ */
#endif /* !NEAR */

#ifndef NEAR
#define NEAR near
#endif /* !NEAR */
#else /* !LOCALMACRO__NEAR_MODE_IS_TRUE */
#undef IS__NEAR__SUPPORTED
#define NEAR
#endif /* LOCALMACRO__NEAR_MODE_IS_TRUE */
/* ************************** [^] DEFINE NEAR [^] *************************** */
#endif /* !__cplusplus */

/* ************************ [v] TI CGT CCS (POP) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_pop
#endif /* __TI_COMPILER_VERSION__ */
/* ************************ [^] TI CGT CCS (POP) [^] ************************ */
#endif /* !NEAR_H */

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
