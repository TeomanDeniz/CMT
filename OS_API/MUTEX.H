/******************************************************************************\
# H - MUTEX                                      #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2025/06/05 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - Apache2.0 :: Update - 2026/12/10 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                  MUTEX                                   |*|
|*|__________________________________________________________________________|*|
|*|                                                                          |*|
|*| MUTEX PROVIDES A LIGHTWEIGHT, CROSS-PLATFORM MUTUAL EXCLUSION PRIMITIVE  |*|
|*| FOR SYNCHRONIZING ACCESS TO SHARED RESOURCES BETWEEN MULTIPLE THREADS.   |*|
|*|                                            ________                      |*|
|*| IT IS PRIMARILY INTENDED FOR USE ALONGSIDE THREAD.H, ALLOWING THREADS TO |*|
|*| SAFELY COORDINATE ACCESS TO DATA AND PREVENT RACE CONDITIONS.            |*|
|*|                                                                          |*|
|*| A MUTEX CAN BE CREATED, LOCKED, UNLOCKED, AND DESTROYED THROUGH A        |*|
|*| UNIFIED API THAT MAPS TO THE NATIVE SYNCHRONIZATION MECHANISMS OF EACH   |*|
|*| SUPPORTED OPERATING SYSTEM.                                              |*|
|*|                                                                          |*|
|*| THIS ALLOWS THE SAME SOURCE CODE TO BE USED ACROSS A WIDE RANGE OF       |*|
|*| PLATFORMS WITHOUT MODIFICATION.                                          |*|
|*|                                                                          |*|
|*| O - TYPICAL USE CASES INCLUDE:                                           |*|
|*| :                                                                        |*|
|*| :.., PROTECTING SHARED VARIABLES AND DATA STRUCTURES.                    |*|
|*| :                                                                        |*|
|*| :.., SERIALIZING ACCESS TO FILES, DEVICES, OR OTHER RESOURCES.           |*|
|*| :                                                                        |*|
|*| :.., COORDINATING WORK BETWEEN THREADS CREATED WITH THREAD.H.            |*|
|*| :                                                                        |*|
|*| :.., PREVENTING RACE CONDITIONS IN MULTITHREADED APPLICATIONS.           |*|
|*|                                                                          |*|
|*| MUTEX IS DESIGNED TO BE SIMPLE, PORTABLE, AND SUITABLE FOR BOTH DESKTOP  |*|
|*| AND EMBEDDED ENVIRONMENTS.                                               |*|
|*|                                                                          |*|
|*| SUPPORTED PLATFORMS:                                                     |*|
|*|                    _________________                                     |*|
|*| * FreeRTOS (DEFINE CMT_TRY_FREE_RTOS)                                    |*|
|*|                                                                          |*|
|*| * Haiku                                                                  |*|
|*|                                                                          |*|
|*| * OS/2 (BOTH 32-BIT AND 16-BIT)                                          |*|
|*|                 _____________                                            |*|
|*| * Plan9 (DEFINE CMT_TRY_PLAN9)                                           |*|
|*|                   ______________                                         |*|
|*| * TI-RTOS (DEFINE CMT_TRY_TIRTOS)                                        |*|
|*|                                                                          |*|
|*| * Unix (MacOS INCLUDED)                                                  |*|
|*|                                                                          |*|
|*| * VxWorks                                                                |*|
|*|                                                                          |*|
|*| * Windows                                                                |*|
|*|                  ______________                                          |*|
|*| * Zephyr (DEFINE CMT_TRY_ZEPHYR)                                         |*|
|*|                    _________                                             |*|
|*| IF CMT INDICATES A CMT_TRY_* MACRO FOR YOUR PLATFORM, YOU MUST DEFINE IT |*|
|*| MANUALLY.                                                                |*|
|*|                                                                          |*|
|*| THE BUILD SYSTEM CANNOT RELIABLY AUTO-DETECT THESE PLATFORMS BECAUSE     |*|
|*| MOST COMPILERS DO NOT EXPOSE A CONSISTENT PLATFORM IDENTIFICATION MACRO. |*|
|*|                                                                          |*|
|*| I AM SO SORRY ABOUT THAT ;-;                                             |*|
|*|                                                                          |*|
|*| ALSO, AS AN EXTRA: IF YOU CAN'T FIND YOUR PLATFORM IN THE LIST, DON'T    |*|
|*| WORRY; CMT ALSO PROVIDES A GO-LIKE MULTITASKING SYSTEM, OR ITS OWN       |*|
|*| MULTITHREADING MANAGEMENT, FOR YOUR PLATFORM (FOR EXAMPLE, "MS-DOS"),    |*|
|*| ALLOWING IT TO WORK ON PLATFORMS THAT AREN'T OFFICIALLY SUPPORTED.       |*|
|*|__________________________________________________________________________|*|
|*                                                                            *|
\******************************************************************************/

/*############################################################################*\
|*#                                 CONTENTS                                 #*|
|*############################################################################*|
|* __________________________________________________________________________ *|
|*| CONTENT                                                       | DOC LINE |*|
|*|===============================================================|==========|*|
|*| int MUTEX_CREATE(T_MUTEX *);                                  | 105      |*|
|*| int mutex_create(t_mutex *);                                  |          |*|
|*|---------------------------------------------------------------|----------|*|
|*| int MUTEX_DESTROY(T_MUTEX *);                                 | 136      |*|
|*| int mutex_destroy(t_mutex *);                                 |          |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define MUTEX_LOCK(MUTEX)                                     | 159      |*|
|*| #define mutex_lock(MUTEX)                                     |          |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define MUTEX_UNLOCK(MUTEX)                                   | 178      |*|
|*| #define mutex_unlock(MUTEX)                                   |          |*|
|*|---------------------------------------------------------------|----------|*|
|*| typedef T_MUTEX;                                              | N/A      |*|
|*| typedef t_mutex;                                              |          |*|
|*|_______________________________________________________________|__________|*|
|*                                                                            *|
|*                              ................                              *|
|* .............................: MUTEX_CREATE :............................. *|
|* :                            ''''''''''''''''                            : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| int MUTEX_CREATE(T_MUTEX *);                                        : *|
|* : 3| int mutex_create(t_mutex *);                                        : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* : INITIALIZES A MUTEX OBJECT.                                            : *|
|* :                                                                        : *|
|* : THE ARGUMENT IS A POINTER TO A MUTEX HANDLE THAT WILL BE INITIALIZED   : *|
|* : BY THE FUNCTION.                                                       : *|
|* :         _                                                              : *|
|* : RETURNS 0 ON SUCCESS, OR A NON-ZERO VALUE ON FAILURE.                  : *|
|* :                                                                        : *|
|* : EXAMPLE:                                                               : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| t_mutex mutex;                                                     : *|
|* :  3|                                                                    : *|
|* :  4| mutex_create(&mutex);                                              : *|
|* :  5|                                                                    : *|
|* :  6| if (!mutex)                                                        : *|
|* :  7| {                                                                  : *|
|* :  8|     // HANDLE ERROR                                                : *|
|* :  9| }                                                                  : *|
|* : 10|                                                                    : *|
|* :........................................................................: *|
|*                                                                            *|
|*                             .................                              *|
|* ............................: MUTEX_DESTROY :............................. *|
|* :                           '''''''''''''''''                            : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| int MUTEX_DESTROY(T_MUTEX *);                                       : *|
|* : 3| int mutex_destroy(t_mutex *);                                       : *|
|* : 4|                                                                     : *|
|* :                               ____________                             : *|
|* : DESTROYS A MUTEX CREATED WITH mutex_create.                            : *|
|* :                                                                        : *|
|* : THE MUTEX BECOMES INVALID AFTER THIS CALL.                             : *|
|* :         _                                                              : *|
|* : RETURNS 0 ON SUCCESS, OR A NON-ZERO VALUE ON FAILURE.                  : *|
|* :                                                                        : *|
|* : EXAMPLE:                                                               : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| mutex_destroy(&mutex);                                              : *|
|* : 3|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
|*                               ..............                               *|
|* ..............................: MUTEX_LOCK :.............................. *|
|* :                             ''''''''''''''                             : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define MUTEX_LOCK(MUTEX)                                           : *|
|* : 3| #define mutex_lock(MUTEX)                                           : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* : BLOCKS UNTIL THE MUTEX IS ACQUIRED.                                    : *|
|* :                                                                        : *|
|* : EXAMPLE:                                                               : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| mutex_lock(mutex);                                                  : *|
|* : 3|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
|*                              ................                              *|
|* .............................: MUTEX_UNLOCK :............................. *|
|* :                            ''''''''''''''''                            : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define MUTEX_UNLOCK(MUTEX)                                         : *|
|* : 3| #define mutex_unlock(MUTEX)                                         : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* : RELEASES A PREVIOUSLY ACQUIRED MUTEX.                                  : *|
|* :                                                                        : *|
|* : EXAMPLE:                                                               : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| mutex_unlock(mutex);                                                : *|
|* : 3|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
\******************************************************************************/

/**
 * TODO:
 * Implement AmigaOS 3 & 4
 */

#ifndef MUTEX_H
#define MUTEX_H 202612 /* VERSION */

/* *********************** [v] TI CGT CCS (PUSH) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_push
#pragma CHECK_MISRA("-2.2")
/****** """"""""""""""^^^""
 * THE END OF FILE TREATMENT USES "//"
 */
#pragma CHECK_MISRA("-5.1")
/****** """"""""""""""^^^""
 * SOME NAMES ARE LONGER THAN 31 CHARACTERS: CONFIG_KERNEL_INIT_PRIORITY_DEFAULT
 */
#pragma CHECK_MISRA("-8.5")
/****** """"""""""""""^^^""
 * THIS HEADER-ONLY MODULE DEFINES ITS OBJECTS HERE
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
#include "../ENVIRONMENTS/KNR_STYLE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define KNR_STYLE
 * #define void
 * #define unsigned
 */
#include "../ATTRIBUTES/EXTERN_C.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define EXTERN_C_START
 * #define EXTERN_C_END
 */
#include "../LINKER.H"
/******* "^^^^^^^^^^^"
 * #define LINK_FUNCTION(NAME)
 * #define CMT_LINK_NOW
 * #define CMT_LINK_AT_MAIN
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ****************** [v] LOCALMACRO_MUTEX_FOR_WINDOWS [v] ****************** */
#ifdef _WIN32
#define LOCALMACRO_MUTEX_FOR_WINDOWS
#define LOCALMACRO_MUTEX_FOUND
#endif /* _WIN32 */
/* ****************** [^] LOCALMACRO_MUTEX_FOR_WINDOWS [^] ****************** */

/* ******************* [v] LOCALMACRO_MUTEX_FOR_UNIX [v] ******************** */
#ifndef LOCALMACRO_MUTEX_FOUND
#ifdef __linux__
#define LOCALMACRO_MUTEX_FOR_UNIX
#define LOCALMACRO_MUTEX_FOUND
#else /* !__linux__ */
#ifdef __APPLE__
#define LOCALMACRO_MUTEX_FOR_UNIX
#endif /* __APPLE__ */
#endif /* __linux__ */
#endif /* !LOCALMACRO_MUTEX_FOUND */
/* ******************* [^] LOCALMACRO_MUTEX_FOR_UNIX [^] ******************** */

/* ******************** [v] LOCALMACRO_MUTEX_FOR_OS2 [v] ******************** */
#ifndef LOCALMACRO_MUTEX_FOUND
#ifdef __OS2__
#define LOCALMACRO_MUTEX_FOR_OS2
#define LOCALMACRO_MUTEX_FOUND
#else /* !__OS2__ */
#ifdef __EMX__
#define LOCALMACRO_MUTEX_FOR_OS2
#endif /* __EMX__ */
#endif /* __OS2__ */
#endif /* !LOCALMACRO_MUTEX_FOUND */
/* ******************** [^] LOCALMACRO_MUTEX_FOR_OS2 [^] ******************** */

/* ********************* [v] LOCALMACRO_MUTEX_HAIKU [v] ********************* */
#ifndef LOCALMACRO_MUTEX_FOUND
#ifdef __HAIKU__
#define LOCALMACRO_MUTEX_HAIKU
#define LOCALMACRO_MUTEX_FOUND
#endif /* __HAIKU__ */
#endif /* !LOCALMACRO_MUTEX_FOUND */
/* ********************* [^] LOCALMACRO_MUTEX_HAIKU [^] ********************* */

/* ********************* [v] LOCALMACRO_MUTEX_PLAN9 [v] ********************* */
#ifndef LOCALMACRO_MUTEX_FOUND
#ifdef CMT_TRY_PLAN9
#define LOCALMACRO_MUTEX_PLAN9
#define LOCALMACRO_MUTEX_FOUND
#endif /* CMT_TRY_PLAN9 */
#endif /* !LOCALMACRO_MUTEX_FOUND */
/* ********************* [^] LOCALMACRO_MUTEX_PLAN9 [^] ********************* */

/* ******************** [v] LOCALMACRO_MUTEX_VXWORKS [v] ******************** */
#ifndef LOCALMACRO_MUTEX_FOUND
#ifdef __VXWORKS__
#define LOCALMACRO_MUTEX_VXWORKS
#define LOCALMACRO_MUTEX_FOUND
#else /* !__VXWORKS__ */
#ifdef __vxworks
#define LOCALMACRO_MUTEX_VXWORKS
#define LOCALMACRO_MUTEX_FOUND
#endif /* __vxworks */
#endif /* __VXWORKS__ */
#endif /* !LOCALMACRO_MUTEX_FOUND */
/* ******************** [^] LOCALMACRO_MUTEX_VXWORKS [^] ******************** */

/* ******************* [v] LOCALMACRO_MUTEX_FREERTOS [v] ******************** */
#ifndef LOCALMACRO_MUTEX_FOUND
#ifdef freertos
#define LOCALMACRO_MUTEX_FREERTOS
#define LOCALMACRO_MUTEX_FOUND
#else /* !freertos */
#ifdef FREERTOS_CONFIG_H
#define LOCALMACRO_MUTEX_FREERTOS
#define LOCALMACRO_MUTEX_FOUND
#else /* !FREERTOS_CONFIG_H */
#ifdef __FREERTOS__
#define LOCALMACRO_MUTEX_FREERTOS
#define LOCALMACRO_MUTEX_FOUND
#else /* !__FREERTOS__ */
#ifdef CMT_TRY_FREE_RTOS
#define LOCALMACRO_MUTEX_FREERTOS
#define LOCALMACRO_MUTEX_FOUND
#endif /* CMT_TRY_FREE_RTOS */
#endif /* __FREERTOS__ */
#endif /* FREERTOS_CONFIG_H */
#endif /* freertos */
#endif /* !LOCALMACRO_MUTEX_FOUND */
/* ******************* [^] LOCALMACRO_MUTEX_FREERTOS [^] ******************** */

/* ******************** [v] LOCALMACRO_MUTEX_ZEPHYR [v] ********************* */
#ifndef LOCALMACRO_MUTEX_FOUND
#ifdef CONFIG_ZEPHYR
#define LOCALMACRO_MUTEX_ZEPHYR
#define LOCALMACRO_MUTEX_FOUND
#else /* !CONFIG_ZEPHYR */
#ifdef CONFIG_KERNEL_INIT_PRIORITY_DEFAULT
#define LOCALMACRO_MUTEX_ZEPHYR
#define LOCALMACRO_MUTEX_FOUND
#else /* !CONFIG_KERNEL_INIT_PRIORITY_DEFAULT */
#ifdef ZEPHYR_VERSION_CODE
#define LOCALMACRO_MUTEX_ZEPHYR
#define LOCALMACRO_MUTEX_FOUND
#else /* !ZEPHYR_VERSION_CODE */
#ifdef __ZEPHYR__
#define LOCALMACRO_MUTEX_ZEPHYR
#define LOCALMACRO_MUTEX_FOUND
#else /* !__ZEPHYR__ */
#ifdef CMT_TRY_ZEPHYR
#define LOCALMACRO_MUTEX_ZEPHYR
#define LOCALMACRO_MUTEX_FOUND
#endif /* CMT_TRY_ZEPHYR */
#endif /* __ZEPHYR__ */
#endif /* ZEPHYR_VERSION_CODE */
#endif /* CONFIG_KERNEL_INIT_PRIORITY_DEFAULT */
#endif /* CONFIG_ZEPHYR */
#endif /* !LOCALMACRO_MUTEX_FOUND */
/* ******************* [^] LOCALMACRO_MUTEX_ZEPHYR [^] ********************** */

/* ******************** [v] LOCALMACRO_MUTEX_TI_RTOS [v] ******************** */
#ifndef LOCALMACRO_MUTEX_FOUND
#ifdef __TI_COMPILER_VERSION__
#ifdef CMT_TRY_TIRTOS
#define LOCALMACRO_MUTEX_TI_RTOS
#define LOCALMACRO_MUTEX_FOUND
#endif /* CMT_TRY_TIRTOS */
#endif /* __TI_COMPILER_VERSION__ */
#endif /* !LOCALMACRO_MUTEX_FOUND */
/* ******************** [^] LOCALMACRO_MUTEX_TI_RTOS [^] ******************** */

#ifdef LOCALMACRO_MUTEX_FOUND
#undef LOCALMACRO_MUTEX_FOUND

#ifdef LOCALMACRO_MUTEX_FOR_WINDOWS
#include "MUTEX/WINDOWS.INL"
#undef LOCALMACRO_MUTEX_FOR_WINDOWS
#endif /* LOCALMACRO_MUTEX_FOR_WINDOWS */

#ifdef LOCALMACRO_MUTEX_FOR_OS2
#include "MUTEX/OS2.INL"
#undef LOCALMACRO_MUTEX_FOR_OS2
#endif /* LOCALMACRO_MUTEX_FOR_OS2 */

#ifdef LOCALMACRO_MUTEX_FOR_UNIX
#include "MUTEX/UNIX.INL"
#undef LOCALMACRO_MUTEX_FOR_UNIX
#endif /* LOCALMACRO_MUTEX_FOR_UNIX */

#ifdef LOCALMACRO_MUTEX_HAIKU
#include "MUTEX/HAIKU.INL"
#undef LOCALMACRO_MUTEX_HAIKU
#endif /* LOCALMACRO_MUTEX_HAIKU */

#ifdef LOCALMACRO_MUTEX_PLAN9
#include "MUTEX/PLAN9.INL"
#undef LOCALMACRO_MUTEX_PLAN9
#endif /* LOCALMACRO_MUTEX_PLAN9 */

#ifdef LOCALMACRO_MUTEX_VXWORKS
#include "MUTEX/VXWORKS.INL"
#undef LOCALMACRO_MUTEX_VXWORKS
#endif /* LOCALMACRO_MUTEX_VXWORKS */

#ifdef LOCALMACRO_MUTEX_FREERTOS
#include "MUTEX/FREERTOS.INL"
#undef LOCALMACRO_MUTEX_FREERTOS
#endif /* LOCALMACRO_MUTEX_FREERTOS */

#ifdef LOCALMACRO_MUTEX_ZEPHYR
#include "MUTEX/ZEPHYR.INL"
#undef LOCALMACRO_MUTEX_ZEPHYR
#endif /* LOCALMACRO_MUTEX_ZEPHYR */

#ifdef LOCALMACRO_MUTEX_TI_RTOS
#include "MUTEX/TI_RTOS.INL"
#undef LOCALMACRO_MUTEX_TI_RTOS
#endif /* LOCALMACRO_MUTEX_TI_RTOS */

/* *************************** [v] MVS LINKER [v] *************************** */
/* **** MVS LINKER DOES NOT SUPPORT EXTERNAL NAMES LARGER THAN 8 BYTES!! **** */
#ifdef __MVS__ /* IBM Z/OS XL C/C++ */
#define MUTEX_CREATE CMTMTXCE
#define MUTEX_DESTROY CMTMTXDY
#endif /* __MVS__ */
/* *************************** [^] MVS LINKER [^] *************************** */

/* **************************** [v] EXTERNS [v] ***************************** */
EXTERN_C_START /* SAME LINKAGE AS THE DEFINITIONS (C++) */
#ifndef KNR_STYLE /* STANDARD C */
extern int	MUTEX_CREATE(T_MUTEX *);
extern int	MUTEX_DESTROY(T_MUTEX *);
#else /* K&R */
extern int	MUTEX_CREATE();
extern int	MUTEX_DESTROY();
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
/*  \\//  |                 LINKABLE MEMBER CREATION                 |  \\//  */
/*   \/   #==========================================================#   \/   */

#define LOCALLINKER__MUTEX \
    LINK_FUNCTION(MUTEX_CREATE)\
    LOCALFUNCTION__MUTEX_CREATE\
    LINK_FUNCTION(MUTEX_DESTROY)\
    LOCALFUNCTION__MUTEX_DESTROY

/*   /\   #==========================================================#   /\   */
/*  //\\  |                 LINKABLE MEMBER CREATION                 |  //\\  */
/* '""""' #==========================================================# '""""' */

#ifdef CMT_LINK_NOW /* COMPILE THEM HERE */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
EXTERN_C_START
LOCALLINKER__MUTEX
EXTERN_C_END
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* CMT_LINK_NOW */

#ifdef CMT_LINK_AT_MAIN /* LEAVE THEM TO THE FILE WITH main */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#undef GLOBALLINKER__MUTEX
#define GLOBALLINKER__MUTEX LOCALLINKER__MUTEX
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* CMT_LINK_AT_MAIN */

/**@@[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^][^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]@@**\
|**@          _    _ _______ ____    _      _____ _   _ _  ________ _____   @**|
|**@     /\  | |  | |__   __/ __ \  | |    |_   _| \ | | |/ /  ____|  __ \  @**|
|**@    /  \ | |  | |  | | | |  | |_| |      | | |  \| | ' /| |__  | |__) | @**|
|**@   / /\ \| |  | |  | | | |  | |_| |      | | | . ` |  < |  __| |  _  /  @**|
|**@  / ____ \ |__| |  | | | |__| | | |____ _| |_| |\  | . \| |____| | \ \  @**|
|**@ /_/    \_\____/   |_|  \____/  |______|_____|_| \_|_|\_\______|_|  \_\ @**|
|**@                                                                        @**|
\**@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@**/
#else /* !LOCALMACRO_MUTEX_FOUND */
/* **************************** [v] INCLUDES [v] **************************** */
#include "../KEYWORDS/TYPES.H"
/******* "^^^^^^^^^^^^^^^^^^^"
 * typedef	VAR;
 */
/* **************************** [^] INCLUDES [^] **************************** */

typedef VAR	T_MUTEX;

#define MUTEX_CREATE(A)\
	"CMT - THREAD: OPERATING SYSTEM OR COMPILER DOESN'T SUPPORT MUTEXES!!!"
#define MUTEX_DESTROY(A)\
	"CMT - THREAD: OPERATING SYSTEM OR COMPILER DOESN'T SUPPORT MUTEXES!!!"
#define MUTEX_LOCK(A)\
	"CMT - THREAD: OPERATING SYSTEM OR COMPILER DOESN'T SUPPORT MUTEXES!!!"
#define MUTEX_UNLOCK(A)\
	"CMT - THREAD: OPERATING SYSTEM OR COMPILER DOESN'T SUPPORT MUTEXES!!!"
#endif /* LOCALMACRO_MUTEX_FOUND */

/*
 * THE FIRST VALUE OF A GLOBAL T_MUTEX, BEFORE MUTEX_CREATE. {0} FITS EVERY
 * T_MUTEX, BUT CLANG++ WANTS THE INNER BRACES OF "pthread_mutex_t", SO THE
 * PLATFORM CAN GIVE ITS OWN.
 */
#ifndef LOCALMACRO__MUTEX_FIRST_VALUE
#define LOCALMACRO__MUTEX_FIRST_VALUE {0}
#endif /* !LOCALMACRO__MUTEX_FIRST_VALUE */

/* *************************** [v] LOWERCASE [v] **************************** */
typedef T_MUTEX	t_mutex;

#define mutex_create MUTEX_CREATE
#define mutex_destroy MUTEX_DESTROY
#define mutex_lock MUTEX_LOCK
#define mutex_unlock MUTEX_UNLOCK
/* *************************** [^] LOWERCASE [^] **************************** */

#ifdef LATELINKER__MEMORY /* MEMORY.H LEFT ITS OBJECTS HERE, THEY USE MUTEXES */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
EXTERN_C_START
LATELINKER__MEMORY
EXTERN_C_END
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* LATELINKER__MEMORY */

/* ************************ [v] TI CGT CCS (POP) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_pop
#endif /* __TI_COMPILER_VERSION__ */
/* ************************ [^] TI CGT CCS (POP) [^] ************************ */
#endif /* !MUTEX_H */

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
