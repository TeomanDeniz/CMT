/******************************************************************************\
# H - __PEB_LOADER__                             #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/05/19 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - Apache2.0 :: Update - 2026/12/10 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                PEB_LOADER                                |*|
|*|__________________________________________________________________________|*|
|*| ______________                                                           |*|
|*| PEB_LOADER PROVIDES LIGHTWEIGHT ROUTINES FOR LOCATING LOADED MODULES AND |*|
|*| EXPORTED FUNCTIONS WITHOUT RELYING ON THE WINDOWS LOADER APIS.           |*|
|*|                                      __________________                  |*|
|*| INSTEAD OF CALLING FUNCTIONS SUCH AS GetModuleHandleW() OR               |*|
|*| GetProcAddress(), THE MODULE WALKS THE PROCESS ENVIRONMENT BLOCK (PEB)   |*|
|*| AND PARSES PE EXPORT TABLES MANUALLY.                                    |*|
|*|                                                                          |*|
|*| THIS IS USEFUL FOR LOW-LEVEL RUNTIME ENVIRONMENTS, SHELLCODE, CUSTOM     |*|
|*| LOADERS, DEPENDENCY-FREE APPLICATIONS, AND SITUATIONS WHERE DIRECT       |*|
|*| INTERACTION WITH THE WINDOWS API IS UNDESIRABLE.                         |*|
|*|__________________________________________________________________________|*|
|*                                                                            *|
\******************************************************************************/

/*############################################################################*\
|*#                                 CONTENTS                                 #*|
|*############################################################################*|
|* __________________________________________________________________________ *|
|*| CONTENT                                                       | DOC LINE |*|
|*|===============================================================|==========|*|
|*| void *PEB_GET_MODULE_BASE(unsigned char *);                   | 50       |*|
|*|_______________________________________________________________|__________|*|
|*| void *peb_get_module_base(unsigned char *);                   | 50       |*|
|*|_______________________________________________________________|__________|*|
|*| void *PEB_GET_EXPORT(const unsigned char *, const char *);    | 90       |*|
|*|_______________________________________________________________|__________|*|
|*| void *peb_get_export(const unsigned char *, const char *);    | 90       |*|
|*|_______________________________________________________________|__________|*|
|*                                                                            *|
|*                          .......................                           *|
|* .........................: PEB_GET_MODULE_BASE :.......................... *|
|* :                        '''''''''''''''''''''''                         : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| void    *PEB_GET_MODULE_BASE(unsigned char *);                      : *|
|* : 3| void    *peb_get_module_base(unsigned char *);                      : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* : SEARCHES THE PROCESS LOADER'S MODULE LIST THROUGH THE PEB AND RETURNS  : *|
|* : THE BASE ADDRESS OF A LOADED MODULE WHOSE UNICODE FILENAME MATCHES     : *|
|* : THE TARGET ARGUMENT.                                                   : *|
|* :                                     _____________________              : *|
|* : THE FUNCTION TRAVERSES THE LOADER'S InLoadOrderModuleList, COMPARES    : *|
|* : EACH MODULE'S BaseDllName, AND RETURNS THE CORRESPONDING DllBase WHEN  : *|
|* : A MATCH IS FOUND. ^^^^^^^                                ^^^^^^^       : *|
|* :                                                                        : *|
|* : RETURNS:                                                               : *|
|* :                                                                        : *|
|* : * MODULE BASE ADDRESS ON SUCCESS.                                      : *|
|* : * 0 IF THE MODULE IS NOT LOADED.                                       : *|
|* : * 0 IF THE PEB OR LOADER STRUCTURES ARE UNAVAILABLE.                   : *|
|* :                                                                        : *|
|* : EXAMPLE:                                                               : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| void    *KERNEL32 = PEB_GET_MODULE_BASE("KERNEL32.DLL");           : *|
|* :  3|                                                                    : *|
|* :  4| if (!KERNEL32)                                                     : *|
|* :  5| {                                                                  : *|
|* :  6|     // MODULE SOMEHOW NOT FOUND                                    : *|
|* :  7| }                                                                  : *|
|* :  8| else                                                               : *|
|* :  9| {                                                                  : *|
|* : 10|     // KERNEL32.DeleteFileA("KERNEL32.DLL")                        : *|
|* : 11| }                                                                  : *|
|* : 12|                                                                    : *|
|* :........................................................................: *|
|*                                                                            *|
|*                             ..................                             *|
|* ............................: PEB_GET_EXPORT :............................ *|
|* :                           ''''''''''''''''''                           : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| void    *PEB_GET_EXPORT(const unsigned char *, const char *);       : *|
|* : 3| void    *peb_get_export(const unsigned char *, const char *);       : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* : RETRIEVES THE ADDRESS OF AN EXPORTED FUNCTION BY MANUALLY PARSING A    : *|
|* : MODULE'S PE EXPORT DIRECTORY.                                          : *|
|* :                                                                        : *|
|* : THE FUNCTION VALIDATES THE DOS HEADER, LOCATES THE PE HEADER, RESOLVES : *|
|* : THE EXPORT TABLE, AND PERFORMS A STRING COMPARISON AGAINST EXPORTED    : *|
|* : NAMES UNTIL THE REQUESTED SYMBOL IS FOUND.                             : *|
|* :                                                                        : *|
|* : UNLIKE GetProcAddress(), NO WINDOWS API CALLS ARE USED.                : *|
|* :        ^^^^^^^^^^^^^^^^                                                : *|
|* : RETURNS:                                                               : *|
|* :                                                                        : *|
|* : * EXPORTED FUNCTION ADDRESS ON SUCCESS.                                : *|
|* : * 0 IF THE EXPORT DOES NOT EXIST.                                      : *|
|* : * 0 IF THE MODULE IS INVALID OR LACKS AN EXPORT TABLE.                 : *|
|* :                                                                        : *|
|* : EXAMPLE:                                                               : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| #define INCL_CMT_STDCALL                                           : *|
|* :  3| #include <CMT.H> // STDCALL                                        : *|
|* :  4|                                                                    : *|
|* :  5| void    *KERNEL32 = PEB_GET_MODULE_BASE("KERNEL32.DLL");           : *|
|* :  6|                                                                    : *|
|* :  7| typedef void    *(                                                 : *|
|* :  8|     STDCALL *FN_GETPROCADDRESS                                     : *|
|* :  9| )(void *, const char *);                                           : *|
|* : 10|                                                                    : *|
|* : 11| FN_GETPROCADDRESS    GET_PROC_ADDRESS =                            : *|
|* : 12|     (FN_GETPROCADDRESS)PEB_GET_EXPORT(KERNEL32, "GetProcAddress"); : *|
|* : 13|                                                                    : *|
|* : 14| if (GET_PROC_ADDRESS)                                              : *|
|* : 15| {                                                                  : *|
|* : 16|     // EXPORT RESOLVED                                             : *|
|* : 17|     // YOU CAN NOW USE GetProcAddress FUNCTION AS GET_PROC_ADDRESS : *|
|* : 18| }                                                                  : *|
|* : 19|                                                                    : *|
|* :........................................................................: *|
|*                                                                            *|
\******************************************************************************/

#ifndef PEB_LOADER_H
#define PEB_LOADER_H 202612 /* VERSION */
#define LOCALMACRO__MAX_FORWARD_DEPTH 4

/* *********************** [v] TI CGT CCS (PUSH) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_push
#pragma CHECK_MISRA("-1.1")
/****** """"""""""""""^^^""
 * THIS FILE USES COMPILER EXTENSIONS: long long, __int64, __asm__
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
 * IN_INITIALIZATION_ORDER_MODULE_LIST, CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS,
 * FUNCTION_HEADER__PEB_GET_MODULE_BASE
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
#pragma CHECK_MISRA("-19.10")
/****** """"""""""""""^^^^^""
 * SOME MACRO PARAMETERS ARE NOT IN PARENTHESES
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

/* **************************** [v] INCLUDES [v] **************************** */
#include "../ENVIRONMENTS/KNR_STYLE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define unsigned
 * #define const
 * #define void
 * #define KNR_STYLE
 */
#include "../ASM/CAN_CMT_USE_INLINE_ASM_FOR_SECTIONS.INL"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS
 */
#include "../ENVIRONMENTS/ARCHITECTURE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define __SYSTEM_32_BIT__
 * #define __SYSTEM_64_BIT__
 */
#include "../ATTRIBUTES/EXTERN_C.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define EXTERN_C_START
 * #define EXTERN_C_END
 */
#include "../ATTRIBUTES/REGISTER.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define REGISTER
 */
#include "../LINKER.H"
/******* "^^^^^^^^^^^"
 * #define LINK_FUNCTION(NAME)
 * #define LINK_SETUP(NAME, CODE)
 * #define CMT_LINK_NOW
 * #define CMT_LINK_AT_MAIN
 * #define CMT_LINK_SOLO_NOW
 * #define CMT_LINK_SOLO_AT_MAIN
 * #define CMT_CALL_SETUP(NAME)
 */
/* **************************** [^] INCLUDES [^] **************************** */

#ifdef __SYSTEM_32_BIT__
#define LOCALMACRO__PEB_RESERVED_SIZE 0XC
#else /* !__SYSTEM_32_BIT__ */
#ifdef __SYSTEM_64_BIT__
#define LOCALMACRO__PEB_RESERVED_SIZE 0X18
#endif /* __SYSTEM_64_BIT__ */
#endif /* __SYSTEM_32_BIT__ */

/* **************************** [v] STRUCTS [v] ***************************** */
EXTERN_C_START
struct S_LIST_ENTRY
{
	struct S_LIST_ENTRY	*FLINK;
	struct S_LIST_ENTRY	*BLINK;
};

struct S_UNICODE_STRING
{
	unsigned short	LENGTH;
	unsigned short	MAXIMUM_LENGTH;
	unsigned short	*BUFFER;
};

struct S_PEB_LDR_DATA
{
	unsigned long		LENGTH;
	unsigned char		INITIALIZED;
	void				*SESSION_SERVER_HANDLE;
	struct S_LIST_ENTRY	IN_LOAD_ORDER_MODULE_LIST;
	struct S_LIST_ENTRY	IN_MEMORY_ORDER_MODULE_LIST;
	struct S_LIST_ENTRY	IN_INITIALIZATION_ORDER_MODULE_LIST;
	void				*ENTRY_IN_PROGRESS;
	unsigned char		SHUTDOWN_IN_PROGRESS;
	void				*SHUTDOWN_THREAD_ID;
};

struct S_LDR_DATA_TABLE_ENTRY
{
	struct S_LIST_ENTRY		IN_LOAD_ORDER_LINKS;
	struct S_LIST_ENTRY		IN_MEMORY_ORDER_LINKS;
	struct S_LIST_ENTRY		IN_INITIALIZATION_ORDER_LINKS;
	void					*DLL_BASE;
	void					*ENTRY_POINT;
	void					*SIZE_OF_IMAGE;
	struct S_UNICODE_STRING	FULL_DLL_NAME;
	struct S_UNICODE_STRING	BASE_DLL_NAME;
};

struct S_PEB
{
	unsigned char			RESERVED[LOCALMACRO__PEB_RESERVED_SIZE];
	struct S_PEB_LDR_DATA	*LDR;
};
EXTERN_C_END
/* **************************** [^] STRUCTS [^] ***************************** */

/* *************************** [v] MVS LINKER [v] *************************** */
/* **** MVS LINKER DOES NOT SUPPORT EXTERNAL NAMES LARGER THAN 8 BYTES!! **** */
#ifdef __MVS__ /* IBM Z/OS XL C/C++ */
#define PEB_GET_EXPORT PEBGETEX
#define PEB_GET_MODULE_BASE PEBGETMB
#define READ_FS_DWORD RDFSQWRD
#define READ_GS_QWORD RDGSDWRD
#endif /* __MVS__ */
/* *************************** [^] MVS LINKER [^] *************************** */

/* **************************** [v] EXTERNS [v] ***************************** */
EXTERN_C_START
#ifndef KNR_STYLE /* STANDARD C */
extern void	*PEB_GET_EXPORT(const unsigned char *, const char *);
extern void	*PEB_GET_MODULE_BASE(const char *);

#ifdef __SYSTEM_32_BIT__
extern unsigned int			READ_FS_DWORD(unsigned int);
#else /* !__SYSTEM_32_BIT__ */
#ifdef __SYSTEM_64_BIT__
extern unsigned long long	READ_GS_QWORD(unsigned long long);
#endif /* __SYSTEM_64_BIT__ */
#endif /* __SYSTEM_32_BIT__ */
#else /* K&R */
extern char	*PEB_GET_EXPORT();
extern char	*PEB_GET_MODULE_BASE();

#ifdef __SYSTEM_32_BIT__
extern unsigned int		READ_FS_DWORD();
#else /* !__SYSTEM_32_BIT__ */
#ifdef __SYSTEM_64_BIT__
extern unsigned long	READ_GS_QWORD();
#endif /* __SYSTEM_64_BIT__ */
#endif /* __SYSTEM_32_BIT__ */
#endif /* !KNR_STYLE */
EXTERN_C_END
/* **************************** [^] EXTERNS [^] ***************************** */

/* *************************** [v] READ IN C [v] **************************** *\
 * READ_FS_DWORD AND READ_GS_QWORD ARE PLAIN C FUNCTIONS WHERE THE COMPILER
 * CAN READ FS/GS ITSELF (GNU INLINE ASSEMBLY, VISUAL C++ 2005+ INTRINSICS),
 * SO THE LINKER CAN KEEP ONE COPY OF THE WHOLE MODULE. ELSEWHERE THEY ARE
 * SECTIONS, AND THE MODULE IS COMPILED ONCE (THE FILE WITH main).
\* *************************** [v] READ IN C [v] **************************** */
#ifdef __GNUC__ /* GCC, CLANG */
#define LOCALMACRO__PEB_READ_GNU
#endif /* __GNUC__ */

#ifdef __TINYC__ /* TCC */
#ifndef LOCALMACRO__PEB_READ_GNU
#define LOCALMACRO__PEB_READ_GNU
#endif /* !LOCALMACRO__PEB_READ_GNU */
#endif /* __TINYC__ */

#ifndef LOCALMACRO__PEB_READ_GNU
#ifdef _MSC_VER
#if (_MSC_VER >= 1400) /* 8.0+ (VISUAL STUDIO 2005), CLANG-CL */
#define LOCALMACRO__PEB_READ_INTRINSIC
#endif /* _MSC_VER >= 1400 */
#endif /* _MSC_VER */
#endif /* !LOCALMACRO__PEB_READ_GNU */

#ifdef LOCALMACRO__PEB_READ_GNU
#define LOCALMACRO__PEB_READ_IN_C
#endif /* LOCALMACRO__PEB_READ_GNU */

#ifdef LOCALMACRO__PEB_READ_INTRINSIC
#define LOCALMACRO__PEB_READ_IN_C

EXTERN_C_START
#ifdef __SYSTEM_32_BIT__
unsigned long	__readfsdword(unsigned long);
#pragma intrinsic(__readfsdword)
#else /* !__SYSTEM_32_BIT__ */
#ifdef __SYSTEM_64_BIT__
unsigned __int64	__readgsqword(unsigned long);
#pragma intrinsic(__readgsqword)
#endif /* __SYSTEM_64_BIT__ */
#endif /* __SYSTEM_32_BIT__ */
EXTERN_C_END
#endif /* LOCALMACRO__PEB_READ_INTRINSIC */

#ifdef LOCALMACRO__PEB_READ_IN_C /* ALL C: KEEP ONE COPY */
#ifdef CMT_LINK_NOW
#define LOCALMACRO__PEB_LOADER_NOW
#endif /* CMT_LINK_NOW */

#ifdef CMT_LINK_AT_MAIN
#define LOCALMACRO__PEB_LOADER_AT_MAIN
#endif /* CMT_LINK_AT_MAIN */
#else /* !LOCALMACRO__PEB_READ_IN_C */
#ifdef CMT_LINK_SOLO_NOW
#define LOCALMACRO__PEB_LOADER_NOW
#endif /* CMT_LINK_SOLO_NOW */

#ifdef CMT_LINK_SOLO_AT_MAIN
#define LOCALMACRO__PEB_LOADER_AT_MAIN
#endif /* CMT_LINK_SOLO_AT_MAIN */
#endif /* LOCALMACRO__PEB_READ_IN_C */
/* *************************** [^] READ IN C [^] **************************** */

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
#ifndef LOCALMACRO__PEB_READ_IN_C
#ifdef __SYSTEM_32_BIT__
#define LOCALSETUP__PEB_LOADER ((int (*)())READ_FS_DWORD)();
#else /* !__SYSTEM_32_BIT__ */
#ifdef __SYSTEM_64_BIT__
#define LOCALSETUP__PEB_LOADER ((int (*)())READ_GS_QWORD)();
#endif /* __SYSTEM_64_BIT__ */
#endif /* __SYSTEM_32_BIT__ */
#endif /* !LOCALMACRO__PEB_READ_IN_C */
#endif /* CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS */

/*   /\   #==========================================================#   /\   */
/*  //\\  |                  SETUP MEMBER CREATION                   |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                 LINKABLE MEMBER CREATION                 |  \\//  */
/*   \/   #==========================================================#   \/   */

/* **************************** [v] INCLUDES [v] **************************** */
#define INCL_CMT_ASM_INLINE
#define INCL_CMT_ASM_MOV
#define INCL_CMT_ASM_OTHERS
#define INCL_CMT_ASM_MOV_ABI
#define INCL_CMT_ASM_MOV_PTR_SEGMENT
#include "../ASM.H"
/******* "^^^^^^^^"
 * #define SECTION(RETURN_TYPE, NAME, ARGUMENTS)
 * #define SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)
 * #define MOV_EAX_ARG1
 * #define MOV_EAX_FROM_PTR_FS_EAX
 * #define MOV_RAX_FROM_PTR_GS_RCX
 * #define RET
 * #define END
 */
/* **************************** [^] INCLUDES [^] **************************** */

#ifdef __SYSTEM_32_BIT__
#ifndef LOCALMACRO__PEB_READ_IN_C
#define LOCALLINKER__READ_GS_QWORD
#define LOCALLINKER__READ_FS_DWORD \
	SECTION (unsigned int, READ_FS_DWORD, (unsigned int OFFSET))\
	SECTION_KNR (unsigned int, READ_FS_DWORD, (unsigned int OFFSET))\
		MOV_EAX_ARG1\
		MOV_EAX_FROM_PTR_FS_EAX\
		RET\
	END
#else /* LOCALMACRO__PEB_READ_IN_C */
#define LOCALLINKER__READ_GS_QWORD
#ifdef LOCALMACRO__PEB_READ_INTRINSIC
#define LOCALLINKER__READ_FS_DWORD \
	LINK_FUNCTION(READ_FS_DWORD) unsigned int\
		READ_FS_DWORD(unsigned int OFFSET)\
	{\
		return ((unsigned int)__readfsdword(OFFSET));\
	}
#else /* LOCALMACRO__PEB_READ_GNU */
#define LOCALLINKER__READ_FS_DWORD \
	LINK_FUNCTION(READ_FS_DWORD) unsigned int\
		READ_FS_DWORD(unsigned int OFFSET)\
		{\
			unsigned int	RETURN;\
			\
			__asm__ __volatile__ (\
				"movl %%fs:(%1), %0"\
				: "=r"(RETURN)\
				: "r"(OFFSET)\
			);\
			return (RETURN);\
		}
#endif /* LOCALMACRO__PEB_READ_INTRINSIC */
#endif /* !LOCALMACRO__PEB_READ_IN_C */

#define LOCALMACRO__CONTAINING_RECORD(ADDRESS, TYPE, FIELD) \
	(\
		(TYPE *)((unsigned char *)(ADDRESS) - \
		(unsigned long)(&((TYPE *)0)->FIELD))\
	)
#define LOCALMACRO__GET_PEB_PTR() ((struct S_PEB *)READ_FS_DWORD(0X30))
#else /* !__SYSTEM_32_BIT__ */
#ifdef __SYSTEM_64_BIT__
#ifndef LOCALMACRO__PEB_READ_IN_C
#define LOCALLINKER__READ_FS_DWORD
#define LOCALLINKER__READ_GS_QWORD \
	SECTION (\
		unsigned long long, \
		READ_GS_QWORD, \
		(REGISTER unsigned long long OFFSET)\
	)\
	SECTION_KNR (\
		unsigned long long, \
		READ_GS_QWORD, \
		(OFFSET)\
		REGISTER unsigned long long	OFFSET;\
	)\
		MOV_RAX_FROM_PTR_GS_RCX /* ALWAYS RCX, IT'S FOR WIN64 ANYWAY */\
		RET\
	END
#else /* LOCALMACRO__PEB_READ_IN_C */
#define LOCALLINKER__READ_FS_DWORD
#ifdef LOCALMACRO__PEB_READ_INTRINSIC
#define LOCALLINKER__READ_GS_QWORD \
	LINK_FUNCTION(READ_GS_QWORD) unsigned long long\
		READ_GS_QWORD(unsigned long long OFFSET)\
	{\
		return ((unsigned long long)__readgsqword((unsigned long)OFFSET));\
	}
#else /* LOCALMACRO__PEB_READ_GNU */
#define LOCALLINKER__READ_GS_QWORD \
	LINK_FUNCTION(READ_GS_QWORD) unsigned long long\
		READ_GS_QWORD(unsigned long long OFFSET)\
		{\
			unsigned long long	RETURN;\
			\
			__asm__ __volatile__ (\
				"movq %%gs:(%1), %0"\
				: "=r"(RETURN)\
				: "r"(OFFSET)\
			);\
			return (RETURN);\
		}
#endif /* LOCALMACRO__PEB_READ_INTRINSIC */
#endif /* !LOCALMACRO__PEB_READ_IN_C */

#define LOCALMACRO__CONTAINING_RECORD(ADDRESS, TYPE, FIELD) \
	(\
		(TYPE *)((unsigned char *)(ADDRESS) - \
		(unsigned long long)(&((TYPE *)0)->FIELD))\
	)
#define LOCALMACRO__GET_PEB_PTR() ((struct S_PEB *)READ_GS_QWORD(0X60))
#endif /* __SYSTEM_64_BIT__ */
#endif /* __SYSTEM_32_BIT__ */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__PEB_GET_MODULE_BASE \
	void\
		*PEB_GET_MODULE_BASE(const char *TARGET)
#define FUNCTION_HEADER__PEB_GET_EXPORT \
	void\
		*PEB_GET_EXPORT(const unsigned char *MODULE, const char *FUNCTION_NAME)
#else /* K&R */
#define FUNCTION_HEADER__PEB_GET_MODULE_BASE \
	char\
		*PEB_GET_MODULE_BASE(TARGET)\
		char	*TARGET;
#define FUNCTION_HEADER__PEB_GET_EXPORT \
	char\
		*PEB_GET_EXPORT(MODULE, FUNCTION_NAME)\
		unsigned char	*MODULE;\
		char			*FUNCTION_NAME;
#endif /* !KNR_STYLE */

#define LOCALLINKER__PEB_GET_MODULE_BASE \
	FUNCTION_HEADER__PEB_GET_MODULE_BASE\
	{\
		struct S_PEB				*THE_PEB = LOCALMACRO__GET_PEB_PTR();\
		const struct S_LIST_ENTRY	*HEAD;\
		struct S_LIST_ENTRY			*CURSOR;\
		\
		if (!THE_PEB || !THE_PEB->LDR)\
			return (0);\
		\
		HEAD = &THE_PEB->LDR->IN_LOAD_ORDER_MODULE_LIST;\
		CURSOR = HEAD->FLINK;\
		\
		while (CURSOR != HEAD)\
		{\
			struct S_LDR_DATA_TABLE_ENTRY	*ENTRY = (\
				LOCALMACRO__CONTAINING_RECORD(\
					CURSOR, struct S_LDR_DATA_TABLE_ENTRY, IN_LOAD_ORDER_LINKS\
				)\
			);\
			\
			if (ENTRY->BASE_DLL_NAME.BUFFER)\
			{\
				const struct S_UNICODE_STRING	*UNICODE_ARGIMENT = \
					(struct S_UNICODE_STRING *)&ENTRY->BASE_DLL_NAME;\
				REGISTER unsigned short			INDEX;\
				const unsigned short			SIZE = \
					UNICODE_ARGIMENT->LENGTH / sizeof(unsigned short);\
				\
				if (SIZE <= 256)\
				{\
					REGISTER int	SKIP = 0;\
					\
					for (INDEX = 0; INDEX < SIZE; INDEX++)\
					{\
						REGISTER unsigned short	CHARACTER_1 = \
							UNICODE_ARGIMENT->BUFFER[INDEX];\
						REGISTER char			CHARACTER_2 = TARGET[INDEX];\
						\
						if (!CHARACTER_2)\
						{\
							SKIP = 1;\
							break ;\
						}\
						\
						if (CHARACTER_1 >= 'A' && CHARACTER_1 <= 'Z')\
							CHARACTER_1 += 32;\
						\
						if (CHARACTER_2 >= 'A' && CHARACTER_2 <= 'Z')\
							CHARACTER_2 += 32;\
						\
						if ((char)CHARACTER_1 != CHARACTER_2)\
						{\
							SKIP = 1;\
							break ;\
						}\
					}\
					\
					if (!SKIP && TARGET[SIZE] == 0)\
						return (ENTRY->DLL_BASE);\
				}\
			}\
			\
			CURSOR = CURSOR->FLINK;\
		}\
		\
		return (0);\
	}

#define LOCALLINKER__PEB_GET_EXPORT \
	FUNCTION_HEADER__PEB_GET_EXPORT\
	{\
		unsigned char	*CURRENT_MODULE;\
		const char		*CURRENT_NAME;\
		char			FORWARD_MODULE[64];\
		long			ORDINAL;\
		int				DEPTH;\
		\
		CURRENT_MODULE = (unsigned char *)MODULE;\
		CURRENT_NAME = (const char *)FUNCTION_NAME;\
		ORDINAL = -1;\
		\
		for (DEPTH = 0; DEPTH < LOCALMACRO__MAX_FORWARD_DEPTH; DEPTH++)\
		{\
			unsigned long	EXPORT_RVA;\
			unsigned long	EXPORT_SIZE;\
			unsigned long	FUNCTION_RVA;\
			\
			if (!CURRENT_MODULE)\
				return (0);\
			\
			if (*(unsigned short *)CURRENT_MODULE != 0X5A4D)\
				return (0);\
			\
			EXPORT_RVA = (unsigned long)0;\
			EXPORT_SIZE = (unsigned long)0;\
			\
			{\
				const unsigned char		*const NT = \
					CURRENT_MODULE +\
					*((unsigned long *)(CURRENT_MODULE + 0X3C));\
				const unsigned short	MAGIC =\
					*(unsigned short *)(NT + 0X18);\
				\
				if (MAGIC == 0X10B) /* PE32 */\
				{\
					EXPORT_RVA = *(unsigned long *)(NT + 0X78);\
					EXPORT_SIZE = *(unsigned long *)(NT + 0X7C);\
				}\
				else if (MAGIC == 0X20B) /* PE32+ */\
				{\
					EXPORT_RVA = *(unsigned long *)(NT + 0X88);\
					EXPORT_SIZE = *(unsigned long *)(NT + 0X8C);\
				}\
				else\
					return (0);\
			}\
			\
			if (!EXPORT_RVA || !EXPORT_SIZE)\
				return (0);\
			\
			FUNCTION_RVA = (unsigned long)0;\
			\
			{\
				const unsigned char		*const EXPORT = \
					CURRENT_MODULE + EXPORT_RVA;\
				const unsigned long		*const FUNCTIONS = (\
					(unsigned long *)(\
						CURRENT_MODULE + *(unsigned long *)(EXPORT + 0X1C)\
					)\
				);\
				\
				if (ORDINAL >= 0)\
				{\
					/*\
					 * "MODULE.#123" FORWARDS BY ORDINAL, SO THE NAME TABLE\
					 * IS USELESS HERE AND THE FUNCTION TABLE IS INDEXED\
					 * DIRECTLY AFTER SUBTRACTING "Base".\
					 */\
					const unsigned long	BASE_ORDINAL = \
						*(unsigned long *)(EXPORT + 0X10);\
					const unsigned long	COUNT_FUNCTIONS = \
						*(unsigned long *)(EXPORT + 0X14);\
					\
					if ((unsigned long)ORDINAL < BASE_ORDINAL)\
						return (0);\
					\
					if (\
						(unsigned long)ORDINAL - BASE_ORDINAL >= \
						COUNT_FUNCTIONS\
					)\
						return (0);\
					\
					FUNCTION_RVA = \
						FUNCTIONS[(unsigned long)ORDINAL - BASE_ORDINAL];\
				}\
				else\
				{\
					const unsigned long		*const NAMES = (\
						(unsigned long *)(\
							CURRENT_MODULE + *(unsigned long *)(EXPORT + 0X20)\
						)\
					);\
					const unsigned short	*const OLD = (\
						(unsigned short *)(\
							CURRENT_MODULE + *(unsigned long *)(EXPORT + 0X24)\
						)\
					);\
					const unsigned long		COUNT = \
						*(unsigned long *)(EXPORT + 0X18);\
					unsigned long			INDEX;\
					\
					if (!CURRENT_NAME)\
						return (0);\
					\
					for (INDEX = 0; INDEX < COUNT; INDEX++)\
					{\
						const char	*FUNCTION_ADDRESS = \
							(char *)(CURRENT_MODULE + NAMES[INDEX]);\
						const char	*FUNCTION_NAME_ITERATION = CURRENT_NAME;\
						\
						if (!FUNCTION_ADDRESS)\
							continue ;\
						\
						while (\
							*FUNCTION_ADDRESS && *FUNCTION_NAME_ITERATION && \
							*FUNCTION_ADDRESS == *FUNCTION_NAME_ITERATION\
						)\
						{\
							++FUNCTION_ADDRESS;\
							++FUNCTION_NAME_ITERATION;\
						}\
						\
						if (\
							*FUNCTION_ADDRESS == 0 && \
							*FUNCTION_NAME_ITERATION == 0\
						)\
						{\
							FUNCTION_RVA = FUNCTIONS[OLD[INDEX]];\
							break ;\
						}\
					}\
				}\
			}\
			\
			if (!FUNCTION_RVA)\
				return (0);\
			\
			/*\
			 * OUTSIDE THE EXPORT DIRECTORY - A NORMAL EXPORT POINTING AT\
			 * REAL CODE. THIS IS THE PATH EVERY NON FORWARDED SYMBOL TAKES,\
			 * AND IT BEHAVES EXACTLY LIKE THE OLD VERSION DID.\
			 */\
			if (\
				!(FUNCTION_RVA >= EXPORT_RVA &&\
				FUNCTION_RVA < EXPORT_RVA + EXPORT_SIZE)\
			)\
				return (CURRENT_MODULE + FUNCTION_RVA);\
			\
			/* INSIDE IT - A FORWARDER STRING, SO FOLLOW IT */\
			{\
				const char		*FORWARD = \
					(const char *)(CURRENT_MODULE + FUNCTION_RVA);\
				unsigned long	SPLIT;\
				unsigned long	COPY;\
				\
				SPLIT = 0;\
				\
				while (FORWARD[SPLIT] && FORWARD[SPLIT] != '.')\
					SPLIT++;\
				\
				/* NO DOT, OR A MODULE NAME TOO LONG TO BE REAL */\
				if (FORWARD[SPLIT] != '.')\
					return (0);\
				\
				if (SPLIT > (unsigned long)(sizeof(FORWARD_MODULE) - 5))\
					return (0);\
				\
				for (COPY = 0; COPY < SPLIT; COPY++)\
					FORWARD_MODULE[COPY] = FORWARD[COPY];\
				\
				/*\
				 * THE STRING CARRIES NO EXTENSION, AND THE LOADER LIST\
				 * STORES "ntdll.dll". "PEB_GET_MODULE_BASE" ALREADY\
				 * COMPARES CASE INSENSITIVELY, SO ONLY THE SUFFIX HAS TO\
				 * BE ADDED HERE.\
				 */\
				FORWARD_MODULE[SPLIT + 0] = '.';\
				FORWARD_MODULE[SPLIT + 1] = 'd';\
				FORWARD_MODULE[SPLIT + 2] = 'l';\
				FORWARD_MODULE[SPLIT + 3] = 'l';\
				FORWARD_MODULE[SPLIT + 4] = 0;\
				\
				if (FORWARD[SPLIT + 1] == '#')\
				{\
					unsigned long	DIGIT;\
					\
					ORDINAL = 0;\
					DIGIT = SPLIT + 2;\
					\
					while (FORWARD[DIGIT] >= '0' && FORWARD[DIGIT] <= '9')\
					{\
						ORDINAL = (ORDINAL * 10) + (FORWARD[DIGIT] - '0');\
						DIGIT++;\
					}\
					\
					CURRENT_NAME = (const char *)0;\
				}\
				else\
				{\
					ORDINAL = -1;\
					CURRENT_NAME = &FORWARD[SPLIT + 1];\
				}\
				\
				/*\
				 * THE OLD MODULE STAYS MAPPED, SO "CURRENT_NAME" MAY KEEP\
				 * POINTING INTO ITS EXPORT DIRECTORY ACROSS THE HOP.\
				 */\
				CURRENT_MODULE = (unsigned char *)PEB_GET_MODULE_BASE(\
					(char *)FORWARD_MODULE\
				);\
			}\
		}\
		\
		/* FORWARDER CHAIN TOO LONG - MALFORMED OR HOSTILE IMAGE */\
		return (0);\
	}

#define LOCALLINKER__PEB_LOADER \
	LOCALLINKER__READ_FS_DWORD \
	LOCALLINKER__READ_GS_QWORD \
	LINK_FUNCTION(PEB_GET_MODULE_BASE) LOCALLINKER__PEB_GET_MODULE_BASE \
	LINK_FUNCTION(PEB_GET_EXPORT) LOCALLINKER__PEB_GET_EXPORT

/*   /\   #==========================================================#   /\   */
/*  //\\  |                 LINKABLE MEMBER CREATION                 |  //\\  */
/* '""""' #==========================================================# '""""' */

#ifdef LOCALSETUP__PEB_LOADER
#define LOCALLINKER__PEB_LOADER_SETUP \
	LINK_SETUP(PEB_LOADER, LOCALSETUP__PEB_LOADER)
#else /* !LOCALSETUP__PEB_LOADER */
#define LOCALLINKER__PEB_LOADER_SETUP
#endif /* LOCALSETUP__PEB_LOADER */

#ifdef LOCALMACRO__PEB_LOADER_NOW /* COMPILE THEM HERE */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
EXTERN_C_START
LOCALLINKER__PEB_LOADER
LOCALLINKER__PEB_LOADER_SETUP
EXTERN_C_END
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* LOCALMACRO__PEB_LOADER_NOW */

#ifdef LOCALMACRO__PEB_LOADER_AT_MAIN /* LEAVE THEM TO THE FILE WITH main */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#undef GLOBALLINKER__PEB_LOADER
#define GLOBALLINKER__PEB_LOADER \
	LOCALLINKER__PEB_LOADER \
	LOCALLINKER__PEB_LOADER_SETUP
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* LOCALMACRO__PEB_LOADER_AT_MAIN */

#ifdef LOCALSETUP__PEB_LOADER /* main CALLS IT */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#undef GLOBALSETUP__PEB_LOADER
#define GLOBALSETUP__PEB_LOADER CMT_CALL_SETUP(PEB_LOADER)
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* LOCALSETUP__PEB_LOADER */

/**@@[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^][^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]@@**\
|**@          _    _ _______ ____    _      _____ _   _ _  ________ _____   @**|
|**@     /\  | |  | |__   __/ __ \  | |    |_   _| \ | | |/ /  ____|  __ \  @**|
|**@    /  \ | |  | |  | | | |  | |_| |      | | |  \| | ' /| |__  | |__) | @**|
|**@   / /\ \| |  | |  | | | |  | |_| |      | | | . ` |  < |  __| |  _  /  @**|
|**@  / ____ \ |__| |  | | | |__| | | |____ _| |_| |\  | . \| |____| | \ \  @**|
|**@ /_/    \_\____/   |_|  \____/  |______|_____|_| \_|_|\_\______|_|  \_\ @**|
|**@                                                                        @**|
\**@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@**/

/* *************************** [v] LOWERCASE [v] **************************** */
#define peb_get_module_base PEB_GET_MODULE_BASE
#define peb_get_export PEB_GET_EXPORT
/* *************************** [^] LOWERCASE [^] **************************** */

/* ************************ [v] TI CGT CCS (POP) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_pop
#endif /* __TI_COMPILER_VERSION__ */
/* ************************ [^] TI CGT CCS (POP) [^] ************************ */

#endif /* !PEB_LOADER_H */

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
