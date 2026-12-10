/******************************************************************************\
# H - UNUSED                                     #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2023/07/09 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - Apache2.0 :: Update - 2026/12/10 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                  UNUSED                                  |*|
|*|__________________________________________________________________________|*|
|*|                                                                          |*|
|*| THIS MACRO TELLS THE COMPILER THAT THE FUNCTION MAY NOT BE USED IN THE   |*|
|*| PROGRAM.                                                                 |*|
|*|                                                                          |*|
|*| IF UNUSED, THE COMPILER IGNORES THIS FUNCTION AND CONTINUES COMPILING    |*|
|*| THE PROGRAM WITHOUT GIVING ANY WARNINGS.                                 |*|
|*|__________________________________________________________________________|*|
|*'..........................................................................'*|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define UNUSED                                                      : *|
|* : 3|                                                                     : *|
|* :                                                                        : *|
|* : JUST PUT THIS TAG AT THE BEGINNING OF THE FUNCTION.                    : *|
|* :                                                                        : *|
|* : EXAMPLES:                                                              : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| UNUSED void function(void)                                          : *|
|* : 3| {                                                                   : *|
|* : 4|     . . .                                                           : *|
|* : 5| }                                                                   : *|
|* : 6|                                                                     : *|
|* '........................................................................' *|
\******************************************************************************/

#ifndef UNUSED_H
#define UNUSED_H 202612 /* VERSION */

#ifdef __WATCOMC__ /* WATCOM C++ */
#ifndef _ENABLE_AUTODEPEND /* IF AUTO DEPENDENCY TRACKING IS OFF */
#pragma read_only_file; /* THIS FILE WON'T CHANGE DURING COMPILE TIME */
#endif /* !_ENABLE_AUTODEPEND */
#endif /* __WATCOMC__ */

/* *********************** [v] TI CGT CCS (PUSH) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_push
#pragma CHECK_MISRA("-1.1")
/****** """"""""""""""^^^""
 * THIS FILE USES COMPILER EXTENSIONS: __has_cpp_attribute, __has_include,
 * [[...]]
 */
#pragma CHECK_MISRA("-2.2")
/****** """"""""""""""^^^""
 * THE END OF FILE TREATMENT USES "//"
 */
#pragma CHECK_MISRA("-19.4")
/****** """"""""""""""^^^^""
 * SOME MACROS EXPAND TO KEYWORDS, NAMES OR STATEMENTS
 */
#pragma CHECK_MISRA("-19.6")
/****** """"""""""""""^^^^""
 * THIS FILE USES #undef
 */
#pragma CHECK_MISRA("-19.11")
/****** """"""""""""""^^^^^""
 * SOME #if LINES TEST MACROS THAT MAY NOT BE DEFINED
 */
#pragma CHECK_MISRA("-20.1")
/****** """"""""""""""^^^^""
 * THIS FILE DEFINES NAMES THAT START WITH "_": __CMT__END_OF_FILE__
 */
#endif /* __TI_COMPILER_VERSION__ */
/* *********************** [^] TI CGT CCS (PUSH) [^] ************************ */

/*
 * GCC/CLANG DEFINE __has_cpp_attribute EVEN IN C++98/C++11 MODE AND REPORT
 * maybe_unused AS AVAILABLE, BUT THE [[...]] SYNTAX ITSELF IS AN ERROR BEFORE
 * C++11 (AND maybe_unused IS ONLY STANDARD SINCE C++17). SO WE ALSO CHECK THE
 * LANGUAGE VERSION. SAME IDEA FOR C: [[...]] NEEDS C23.
 */
#ifdef __cplusplus
#ifdef __has_cpp_attribute
#if (\
	(__cplusplus >= 201703L) || \
	(defined(_MSVC_LANG) && (_MSVC_LANG >= 201703L))\
)
#if (__has_cpp_attribute(maybe_unused))
#define UNUSED [[maybe_unused]]
#endif /* __has_cpp_attribute(maybe_unused) */
#endif /* __cplusplus >= 201703L */
#endif /* __has_cpp_attribute */
#else /* !__cplusplus */
#ifdef __has_c_attribute
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ > 201710L) /* C23 */
#if (__has_c_attribute(maybe_unused))
#define UNUSED [[maybe_unused]]
#endif /* __has_c_attribute(maybe_unused) */
#endif /* __STDC_VERSION__ > 201710L */
#endif /* __STDC_VERSION__ */
#endif /* __has_c_attribute */
#endif /* __cplusplus */

#ifndef UNUSED
#ifdef __has_attribute
#if (__has_attribute(unused))
#define UNUSED __attribute__((unused))
#endif /* __has_attribute(unused) */
#endif /* __has_attribute */
#endif /* !UNUSED */

#ifndef UNUSED
#ifdef __cplusplus
#if (__cplusplus >= 201703L) /* C++17+ */
#define UNUSED [[maybe_unused]]
#endif /* __cplusplus >= 201703L */
#endif /* __cplusplus */
#endif /* !UNUSED */

#ifndef UNUSED
#ifdef __clang__
#define UNUSED __attribute__((unused))
#else /* !__clang__ */
#ifdef __GNUC__
#if ((__GNUC__ > 4) || (__GNUC__ == 4 && __GNUC_MINOR__ >= 2)) /* GCC 4.2+ */
#define UNUSED __attribute__((unused))
#endif /* (__GNUC__ > 4) || (__GNUC__ == 4 && __GNUC_MINOR__ >= 2) */
#endif /* __GNUC__ */
#endif /* __clang__ */
#endif /* !UNUSED */

#ifndef UNUSED
#ifdef __CC_ARM
#ifdef __ARMCC_VERSION
#if (__ARMCC_VERSION < 6000000)
#define UNUSED __attribute__((unused))
#endif /* __ARMCC_VERSION < 6000000 */
#endif /* __ARMCC_VERSION */
#endif /* __CC_ARM */
#endif /* !UNUSED */

#ifndef UNUSED
#define UNUSED /* EMPTY */
#endif /* !UNUSED */

/* ************************ [v] TI CGT CCS (POP) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_pop
#endif /* __TI_COMPILER_VERSION__ */
/* ************************ [^] TI CGT CCS (POP) [^] ************************ */
#endif /* !UNUSED_H */

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
