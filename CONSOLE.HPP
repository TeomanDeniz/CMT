/******************************************************************************\
# HPP - CONSOLE                                  #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/08/10 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - Apache2.0 :: Update - 2026/12/10 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

#ifndef CONSOLE_HPP
#define CONSOLE_HPP 202612 /* VERSION */

/* *********************** [v] TI CGT CCS (PUSH) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_push
#pragma CHECK_MISRA("-2.2")
/****** """"""""""""""^^^""
 * THE END OF FILE TREATMENT USES "//"
 */
#pragma CHECK_MISRA("-5.1")
/****** """"""""""""""^^^""
 * SOME NAMES ARE LONGER THAN 31 CHARACTERS:
 * LOCALMACRO__CMT_CONSOLE__PRIVATE_VARIABLES,
 * CMT_CONSOLE_C_OOP__CURSOR_DEFAULT_COLOR, CMT_CONSOLE_C_OOP__DEFAULT_COLOR
 */
#pragma CHECK_MISRA("-8.5")
/****** """"""""""""""^^^""
 * THIS HEADER-ONLY MODULE DEFINES ITS OBJECTS HERE
 */
#pragma CHECK_MISRA("-18.4")
/****** """"""""""""""^^^^""
 * THIS FILE USES union
 */
#pragma CHECK_MISRA("-19.1")
/****** """"""""""""""^^^^""
 * SOME #include LINES COME AFTER CODE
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
#pragma CHECK_MISRA("-20.1")
/****** """"""""""""""^^^^""
 * THIS FILE DEFINES NAMES THAT START WITH "_": __CMT__END_OF_FILE__
 */
#endif /* __TI_COMPILER_VERSION__ */
/* *********************** [^] TI CGT CCS (PUSH) [^] ************************ */

/* **************************** [v] INCLUDES [v] **************************** */
#include "ENVIRONMENTS/KNR_STYLE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define KNR_STYLE
 * #define const
 * #define unsigned
 */
#include "ATTRIBUTES/EXTERN_C.H"
/******* "^^^^^^^^^^^^^^^^^^^^^"
 * #define EXTERN_C_START
 * #define EXTERN_C_END
 */
#include "KEYWORDS/BOOLEAN.H"
/******* "^^^^^^^^^^^^^^^^^^"
 * #define BOOLEAN
 * #define boolean
 * #define TRUE
 * #define FALSE
 */
#include "KEYWORDS/TYPES.H"
/******* "^^^^^^^^^^^^^^^^"
 * typedef	BIT32;
 * typedef	BYTE;
 * typedef	LET;
 * typedef	VAR;
 * typedef	PTR;
 * typedef	ptr;
 */
#include "KEYWORDS/VA_ARGS.H"
/******* "^^^^^^^^^^^^^^^^^^"
 * #define VA_ARG
 * #define VA_COPY
 * #define VA_BEGIN
 * #define VA_END
 * #define VA_ARGS
 * #define va_args
 * #define VA_DECLARE
 * #define va_declare
 * typedef	VA_LIST;
 */
#include "OS_API/MEMORY.H"
/******* "^^^^^^^^^^^^^^^"
 * PTR	ALLOC(LET);
 * void	FREE(PTR);
 * PTR	REALLOC(PTR, LET);
 */
#include "LINKER.H"
/******* "^^^^^^^^"
 * #define LINK_SETUP(NAME, CODE)
 * #define LINK_SETDOWN(NAME, CODE)
 * #define LINK_FUNCTION(NAME)
 * #define LINK_VARIABLE(NAME)
 * #define CMT_LINK_NOW
 * #define CMT_LINK_AT_MAIN
 * #define CMT_CALL_SETUP(NAME)
 * #define CMT_CALL_SETDOWN(NAME)
 */
#include "CONSOLE.H"
/******* "^^^^^^^^^"
 * struct S_CONSOLE;
 * void	CONSOLE_INIT(struct S_CONSOLE *const);
 * void	CONSOLE_DESTROY(struct S_CONSOLE *);
 * void	CONSOLE_VPRINT(struct S_CONSOLE *, const char *, VA_LIST);
 * void	CONSOLE_...(struct S_CONSOLE *, ...);
 */
/* **************************** [^] INCLUDES [^] **************************** */

#ifndef LOG_CURRENT
#define LOG_CURRENT __FILE__, __LINE__
#endif /* !LOG_CURRENT */

#define WARNING_HERE(STRING) warning_at((STRING), LOG_CURRENT)
#define ERROR_HERE(STRING) error_at((STRING), LOG_CURRENT)
#define warning_here(STRING) WARNING_HERE(STRING)
#define error_here(STRING) ERROR_HERE(STRING)

/* ********************* [v] METAWARE HIGH C LINKER [v] ********************* */
/* * METAWARE LINKER DOES NOT SUPPORT LOWER CASE NAMES ON FUNCTION NAMES!!! * */
#ifdef __HIGHC__ /* METAWARE HIGH C/C++ */
#define LOCALLINKER__CONSOLE_OOP_HIGHC pragma Alias(console, "L_CONSOLE");
#else /* !__HIGHC__ */
#define LOCALLINKER__CONSOLE_OOP_HIGHC
#endif /* __HIGHC__ */
/* ********************* [^] METAWARE HIGH C LINKER [^] ********************* */

#ifndef __cplusplus /* C++ */
#include "CONSOLE/C_OOP.INL"
#else /* __cplusplus */
#include "CONSOLE/CPP.INL"
#endif /* !__cplusplus */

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

#ifndef LOCALCONSTRUCTOR__CONSOLE
#define LOCALCONSTRUCTOR__CONSOLE
#endif /* !LOCALCONSTRUCTOR__CONSOLE */

#ifndef LOCALDESTRUCTOR__CONSOLE
#define LOCALDESTRUCTOR__CONSOLE
#endif /* !LOCALDESTRUCTOR__CONSOLE */

#define LOCALSETUP__CONSOLE \
	do\
	{\
		LOCALCONSTRUCTOR__CONSOLE\
	}\
	while (0);

#define LOCALSETDOWN__CONSOLE \
	do\
	{\
		LOCALDESTRUCTOR__CONSOLE\
	}\
	while (0);

/*   /\   #==========================================================#   /\   */
/*  //\\  |                  SETUP MEMBER CREATION                   |  //\\  */
/* '""""' #==========================================================# '""""' */

#define LOCALLINKER__CONSOLE_SETUP LINK_SETUP(CONSOLE, LOCALSETUP__CONSOLE)

#define LOCALLINKER__CONSOLE_SETDOWN \
	LINK_SETDOWN(CONSOLE, LOCALSETDOWN__CONSOLE)

#ifdef CMT_LINK_NOW /* COMPILE THEM HERE */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
LOCALLINKER__CONSOLE_OOP_HIGHC
LOCALLINKER__CONSOLE_OOP /* C++: ITS OWN NAMES, NOT C ONES */
EXTERN_C_START
LOCALLINKER__CONSOLE_SETUP
LOCALLINKER__CONSOLE_SETDOWN
EXTERN_C_END
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* CMT_LINK_NOW */

#ifdef CMT_LINK_AT_MAIN /* LEAVE THEM TO THE FILE WITH main */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#undef GLOBALLINKER__CONSOLE_OOP
#define GLOBALLINKER__CONSOLE_OOP \
	LOCALLINKER__CONSOLE_OOP_HIGHC \
	LOCALLINKER__CONSOLE_OOP \
	LOCALLINKER__CONSOLE_SETUP \
	LOCALLINKER__CONSOLE_SETDOWN
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* CMT_LINK_AT_MAIN */

/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#undef GLOBALSETUP__CONSOLE
#define GLOBALSETUP__CONSOLE CMT_CALL_SETUP(CONSOLE)
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */

/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#undef GLOBALSETDOWN__CONSOLE
#define GLOBALSETDOWN__CONSOLE CMT_CALL_SETDOWN(CONSOLE)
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

/* ************************ [v] TI CGT CCS (POP) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_pop
#endif /* __TI_COMPILER_VERSION__ */
/* ************************ [^] TI CGT CCS (POP) [^] ************************ */
#endif /* !CONSOLE_HPP */

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
