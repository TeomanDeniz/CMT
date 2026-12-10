/******************************************************************************\
# H - MIDR                                       #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/03/10 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - Apache2.0 :: Update - 2026/12/10 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                   MIDR                                   |*|
|*|__________________________________________________________________________|*|
|*|                                                                          |*|
|*| WITH THIS FUNCTION, YOU'RE ABLE TO READ THE ARM CPU                      |*|
|*| MAIN ID REGISTER (MIDR).                                                 |*|
|*| ^^^^^^^^^^^^^^^^^^^^^^^                                                  |*|
|*| USING GET_MIDR ON A NON-ARM CPU WILL CAUSE AN ERROR ON COMPILING TIME.   |*|
|*|       ^^^^^^^^                                                           |*|
|*|__________________________________________________________________________|*|
|*                                                                            *|
\******************************************************************************/

/*############################################################################*\
|*#                                 CONTENTS                                 #*|
|*############################################################################*|
|* __________________________________________________________________________ *|
|*| CONTENT                                                       | DOC LINE |*|
|*|===============================================================|==========|*|
|*| #define GET_MIDR(VARIABLE)                                    | 40       |*|
|*| #define get_midr(variable)                                    |          |*|
|*|_______________________________________________________________|__________|*|
|*                                                                            *|
|*                                ............                                *|
|* ...............................: GET_MIDR :............................... *|
|* :                              ''''''''''''                              : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define GET_MIDR(VARIABLE)                                          : *|
|* : 3| #define get_midr(variable)                                          : *|
|* : 4|                                                                     : *|
|* :                       ____                                             : *|
|* : SETS THE VALUE OF THE MIDR REGISTER TO YOUR VARIABLE.                  : *|
|* :                                                                        : *|
|* : EXAMPLE:                                                               : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| unsigned int midr = 0;                                              : *|
|* : 3|                                                                     : *|
|* : 4| get_midr(midr);                                                     : *|
|* : 5|                                                                     : *|
|* : 6| printf("%x\n", midr); // CPU Main ID Register value                 : *|
|* : 7|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
\******************************************************************************/

#ifndef MIDR_H
#define MIDR_H 202612 /* VERSION */

/* *********************** [v] TI CGT CCS (PUSH) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_push
#pragma CHECK_MISRA("-1.1")
/****** """"""""""""""^^^""
 * THIS FILE USES COMPILER EXTENSIONS: __asm__, __volatile__, __asm
 */
#pragma CHECK_MISRA("-2.1")
/****** """"""""""""""^^^""
 * THIS FILE HAS INLINE ASSEMBLY
 */
#pragma CHECK_MISRA("-2.2")
/****** """"""""""""""^^^""
 * THE END OF FILE TREATMENT USES "//"
 */
#pragma CHECK_MISRA("-5.1")
/****** """"""""""""""^^^""
 * SOME NAMES ARE LONGER THAN 31 CHARACTERS:
 * CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS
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
#pragma CHECK_MISRA("-19.10")
/****** """"""""""""""^^^^^""
 * SOME MACRO PARAMETERS ARE NOT IN PARENTHESES
 */
#pragma CHECK_MISRA("-20.1")
/****** """"""""""""""^^^^""
 * THIS FILE DEFINES NAMES THAT START WITH "_": __CMT__END_OF_FILE__
 */
#endif /* __TI_COMPILER_VERSION__ */
/* *********************** [^] TI CGT CCS (PUSH) [^] ************************ */

/* **************************** [v] INCLUDES [v] **************************** */
#include "../../../ENVIRONMENTS/CPU.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define __CPU_ARM__
 */
#include "../../../LINKER.H"
/******* "^^^^^^^^^^^^^^^^^"
 * #define LINK_SETUP(NAME, CODE)
 * #define CMT_LINK_SOLO_NOW
 * #define CMT_LINK_SOLO_AT_MAIN
 * #define CMT_CALL_SETUP(NAME)
 */
/* **************************** [^] INCLUDES [^] **************************** */

#ifdef __CPU_ARM__
/* **************************** [v] INCLUDES [v] **************************** */
#include "../../../ENVIRONMENTS/ARCHITECTURE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define __SYSTEM_64_BIT__
 */
#include "../../../CHECK_FEATURE/INLINE_ASM.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define IS__INLINE_ASM__SUPPORTED
 * #define INLINE_ASM_TYPE__GNU_EXTENDED
 * #define INLINE_ASM_TYPE__MSVC
 */
#include "../../../KEYWORDS/TYPES.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^"
 * typedef PTR;
 */
#include "../../../ATTRIBUTES/EXTERN_C.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define EXTERN_C_START
 * #define EXTERN_C_END
 */
#include "../../../ATTRIBUTES/REGISTER.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define REGISTER
 */
/* **************************** [^] INCLUDES [^] **************************** */

#ifdef IS__INLINE_ASM__SUPPORTED
#ifdef INLINE_ASM_TYPE__GNU_EXTENDED
#ifdef __SYSTEM_64_BIT__
#define LOCALMACRO__MIDR_GET(__REGISTER__) \
	__asm__ __volatile__("mrs %0, midr_el1" : "=r"(__REGISTER__));
#else /* __SYSTEM_32_BIT__ */
#define LOCALMACRO__MIDR_GET(__REGISTER__) \
	__asm__ __volatile__("mrc p15, 0, %0, c0, c0, 0" : "=r"(__REGISTER__));
#endif /* __SYSTEM_64_BIT__ */
#endif /* INLINE_ASM_TYPE__GNU_EXTENDED */

#ifdef INLINE_ASM_TYPE__MSVC /* NOT FOR MSVC, IT IS FOR ACC AND OTHERS */
#ifdef __SYSTEM_64_BIT__
#define LOCALMACRO__MIDR_GET(__REGISTER__) \
	__asm\
	{\
		mrs __REGISTER__, midr_el1\
	}
#else /* __SYSTEM_32_BIT__ */
#define LOCALMACRO__MIDR_GET(__REGISTER__) \
	__asm\
	{\
		mrc p15, 0, __REGISTER__, c0, c0, 0\
	}
#endif /* __SYSTEM_64_BIT__ */
#endif /* INLINE_ASM_TYPE__MSVC */

/* TODO: ADD MORE ASSEMBLY VARIANTS */

#ifndef LOCALMACRO__MIDR_GET
#include "../../../CMT/WARNER.INL"

#define GET_MIDR(_) \
	CMT_WARN(\
		"ERROR - CMT (MIDR.H) IS NOT SUPPORTED IN YOUR COMPILER YET :l"\
	)
#else /* LOCALMACRO__MIDR_GET */
#define GET_MIDR(VARIABLE) \
	do\
	{\
		REGISTER PTR	__REGISTER__;\
		\
		LOCALMACRO__MIDR_GET(__REGISTER__);\
		(VARIABLE) = __REGISTER__;\
	}\
	while (0)
#endif /* !LOCALMACRO__MIDR_GET */

#else /* !IS__INLINE_ASM__SUPPORTED */

/* **************************** [v] INCLUDES [v] **************************** */
#include "../../../ENVIRONMENTS/KNR_STYLE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define KNR_STYLE
 */
#include "../../../ASM/CAN_CMT_USE_INLINE_ASM_FOR_SECTIONS.INL"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* *************************** [v] MVS LINKER [v] *************************** */
/* **** MVS LINKER DOES NOT SUPPORT EXTERNAL NAMES LARGER THAN 8 BYTES!! **** */
#ifdef __MVS__ /* IBM Z/OS XL C/C++ */
#define LOCALMACRO__MIDR_GET LMIDRGET
#endif /* __MVS__ */
/* *************************** [^] MVS LINKER [^] *************************** */

/* **************************** [v] EXTERNS [v] ***************************** */
EXTERN_C_START
#ifndef KNR_STYLE /* STANDARD C */
extern PTR	LOCALMACRO__MIDR_GET(void);
#else /* K&R */
extern PTR	LOCALMACRO__MIDR_GET();
#endif /* !KNR_STYLE */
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

#ifdef CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS
#define LOCALSETUP__MIDR ((int (*)())LOCALMACRO__MIDR_GET)();
#endif /* CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS */

/*   /\   #==========================================================#   /\   */
/*  //\\  |                  SETUP MEMBER CREATION                   |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                 LINKABLE MEMBER CREATION                 |  \\//  */
/*   \/   #==========================================================#   \/   */

/* **************************** [v] INCLUDES [v] **************************** */
#include "../../../ASM.H"
/******* "^^^^^^^^^^^^^^"
 * #define SECTION(RETURN_TYPE, NAME, ARGUMENTS)
 * #define SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)
 * #define END
 * #define MRS_X0_MIDR_EL1
 * #define MRC_R0_MIDR
 * #define RET
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ********************* [v] METAWARE HIGH C LINKER [v] ********************* */
/* * METAWARE LINKER DOES NOT SUPPORT LOWER CASE NAMES ON FUNCTION NAMES!!! * */
#ifdef __HIGHC__ /* METAWARE HIGH C/C++ */
#define LOCALLINKER__MIDR_HIGHC \
	pragma Alias(LOCALMACRO__MIDR_GET, "LOCALMACRO__MIDR_GET");
#else /* !__HIGHC__ */
#define LOCALLINKER__MIDR_HIGHC
#endif /* __HIGHC__ */
/* ********************* [^] METAWARE HIGH C LINKER [^] ********************* */

#ifdef __SYSTEM_64_BIT__
#define LOCALLINKER__MIDR_GET \
	SECTION(\
		PTR, LOCALMACRO__MIDR_GET, (void)\
	)\
	SECTION_KNR(\
		PTR, LOCALMACRO__MIDR_GET, ()\
	)\
		MRS_X0_MIDR_EL1\
		RET\
	END
#else /* __SYSTEM_32_BIT__ */
#define LOCALLINKER__MIDR_GET \
	SECTION(\
		PTR, LOCALMACRO__MIDR_GET, (void)\
	)\
	SECTION_KNR(\
		PTR, LOCALMACRO__MIDR_GET, ()\
	)\
		MRC_R0_MIDR\
		RET\
	END
#endif /* __SYSTEM_64_BIT__ */

#define LOCALLINKER__MIDR LOCALLINKER__MIDR_HIGHC LOCALLINKER__MIDR_GET

/*   /\   #==========================================================#   /\   */
/*  //\\  |                 LINKABLE MEMBER CREATION                 |  //\\  */
/* '""""' #==========================================================# '""""' */

#ifdef LOCALSETUP__MIDR
#define LOCALLINKER__MIDR_SETUP LINK_SETUP(MIDR, LOCALSETUP__MIDR)
#else /* !LOCALSETUP__MIDR */
#define LOCALLINKER__MIDR_SETUP
#endif /* LOCALSETUP__MIDR */

#ifdef CMT_LINK_SOLO_NOW /* COMPILE THEM HERE */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
EXTERN_C_START
LOCALLINKER__MIDR
LOCALLINKER__MIDR_SETUP
EXTERN_C_END
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* CMT_LINK_SOLO_NOW */

#ifdef CMT_LINK_SOLO_AT_MAIN /* LEAVE THEM TO THE FILE WITH main */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#undef GLOBALLINKER__MIDR
#define GLOBALLINKER__MIDR \
	LOCALLINKER__MIDR \
	LOCALLINKER__MIDR_SETUP
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* CMT_LINK_SOLO_AT_MAIN */

#ifdef LOCALSETUP__MIDR /* main CALLS IT */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#undef GLOBALSETUP__MIDR
#define GLOBALSETUP__MIDR CMT_CALL_SETUP(MIDR)
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* LOCALSETUP__MIDR */

/**@@[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^][^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]@@**\
|**@          _    _ _______ ____    _      _____ _   _ _  ________ _____   @**|
|**@     /\  | |  | |__   __/ __ \  | |    |_   _| \ | | |/ /  ____|  __ \  @**|
|**@    /  \ | |  | |  | | | |  | |_| |      | | |  \| | ' /| |__  | |__) | @**|
|**@   / /\ \| |  | |  | | | |  | |_| |      | | | . ` |  < |  __| |  _  /  @**|
|**@  / ____ \ |__| |  | | | |__| | | |____ _| |_| |\  | . \| |____| | \ \  @**|
|**@ /_/    \_\____/   |_|  \____/  |______|_____|_| \_|_|\_\______|_|  \_\ @**|
|**@                                                                        @**|
\**@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@**/

#define GET_MIDR(VARIABLE) \
	do\
	{\
		(VARIABLE) = LOCALMACRO__MIDR_GET();\
	}\
	while (0)

#endif /* IS__INLINE_ASM__SUPPORTED */
#else /* !__CPU_ARM__ */
#include "../../../CMT/WARNER.INL"

#define GET_MIDR(_) \
	CMT_WARN(\
		"ERROR - YOU'RE NOT USING AN ARM CPU TO USE THIS COMMAND >:("\
	)
#endif /* __CPU_ARM__ */

/* *************************** [v] LOWERCASE [v] **************************** */
#define get_midr(variable) GET_MIDR(variable)
/* *************************** [^] LOWERCASE [^] **************************** */

/* ************************ [v] TI CGT CCS (POP) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_pop
#endif /* __TI_COMPILER_VERSION__ */
/* ************************ [^] TI CGT CCS (POP) [^] ************************ */
#endif /* !MIDR_H */

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
