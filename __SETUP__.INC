/******************************************************************************\
# __SETUP__                                      #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/11/30 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - Apache2.0 :: Update - 2026/12/02 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

#ifndef __SETUP___INC
#define __SETUP___INC 202612 /* VERSION */

/*
 * THE SETUP OF EVERY MODULE, IN ORDER (GLOBALSETUP__NAME). THE DEFAULT ASKS
 * THE LINKER (THE FILE WITH main NEVER INCLUDED THE MODULE). A MODULE REPLACES
 * IT WITH CMT_CALL_SETUP WHEN IT IS INCLUDED (#undef, #define).
 */

/* **************************** [v] DEFAULTS [v] **************************** */
#ifndef GLOBALSETUP__PEB_LOADER
#define GLOBALSETUP__PEB_LOADER CMT_RUN_SETUP(PEB_LOADER)
#endif /* !GLOBALSETUP__PEB_LOADER */

#ifndef GLOBALSETUP__KERNEL32
#define GLOBALSETUP__KERNEL32 CMT_RUN_SETUP(KERNEL32)
#endif /* !GLOBALSETUP__KERNEL32 */

#ifndef GLOBALSETUP__USER32
#define GLOBALSETUP__USER32 CMT_RUN_SETUP(USER32)
#endif /* !GLOBALSETUP__USER32 */

#ifndef GLOBALSETUP__MEMORY
#define GLOBALSETUP__MEMORY CMT_RUN_SETUP(MEMORY)
#endif /* !GLOBALSETUP__MEMORY */

#ifndef GLOBALSETUP__MIDR
#define GLOBALSETUP__MIDR CMT_RUN_SETUP(MIDR)
#endif /* !GLOBALSETUP__MIDR */

#ifndef GLOBALSETUP__X17
#define GLOBALSETUP__X17 CMT_RUN_SETUP(X17)
#endif /* !GLOBALSETUP__X17 */

#ifndef GLOBALSETUP__CPUID
#define GLOBALSETUP__CPUID CMT_RUN_SETUP(CPUID)
#endif /* !GLOBALSETUP__CPUID */

#ifndef GLOBALSETUP__RAX
#define GLOBALSETUP__RAX CMT_RUN_SETUP(RAX)
#endif /* !GLOBALSETUP__RAX */

#ifndef GLOBALSETUP__R10
#define GLOBALSETUP__R10 CMT_RUN_SETUP(R10)
#endif /* !GLOBALSETUP__R10 */

#ifndef GLOBALSETUP__MFSPR_287
#define GLOBALSETUP__MFSPR_287 CMT_RUN_SETUP(MFSPR_287)
#endif /* !GLOBALSETUP__MFSPR_287 */

#ifndef GLOBALSETUP__CPU
#define GLOBALSETUP__CPU CMT_RUN_SETUP(CPU)
#endif /* !GLOBALSETUP__CPU */

#ifndef GLOBALSETUP__THREAD
#define GLOBALSETUP__THREAD CMT_RUN_SETUP(THREAD)
#endif /* !GLOBALSETUP__THREAD */

#ifndef GLOBALSETUP__TRY_CATCH
#define GLOBALSETUP__TRY_CATCH CMT_RUN_SETUP(TRY_CATCH)
#endif /* !GLOBALSETUP__TRY_CATCH */

#ifndef GLOBALSETUP__CONSOLE
#define GLOBALSETUP__CONSOLE CMT_RUN_SETUP(CONSOLE)
#endif /* !GLOBALSETUP__CONSOLE */
/* **************************** [^] DEFAULTS [^] **************************** */

/* ************************** [v] MISSING ONES [v] ************************** */
#ifdef CMT_LINK_ALIAS
#ifdef _M_IX86 /* 32-BIT NAMES START WITH "_" */
#pragma comment(\
	linker, "/alternatename:_CMT_SETUP__PEB_LOADER=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETUP__KERNEL32=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETUP__USER32=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETUP__MEMORY=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETUP__MIDR=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETUP__X17=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETUP__CPUID=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETUP__RAX=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETUP__R10=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETUP__MFSPR_287=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETUP__CPU=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETUP__THREAD=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETUP__TRY_CATCH=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETUP__CONSOLE=_CMT_LINK_NOTHING"\
)
#else /* !_M_IX86 */
#pragma comment(\
	linker, "/alternatename:CMT_SETUP__PEB_LOADER=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETUP__KERNEL32=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETUP__USER32=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETUP__MEMORY=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETUP__MIDR=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETUP__X17=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETUP__CPUID=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETUP__RAX=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETUP__R10=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETUP__MFSPR_287=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETUP__CPU=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETUP__THREAD=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETUP__TRY_CATCH=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETUP__CONSOLE=CMT_LINK_NOTHING"\
)
#endif /* _M_IX86 */
#endif /* CMT_LINK_ALIAS */

#ifdef CMT_LINK_POINTER
void	(*CMT_P_SETUP__PEB_LOADER)(void);
void	(*CMT_P_SETUP__KERNEL32)(void);
void	(*CMT_P_SETUP__USER32)(void);
void	(*CMT_P_SETUP__MEMORY)(void);
void	(*CMT_P_SETUP__MIDR)(void);
void	(*CMT_P_SETUP__X17)(void);
void	(*CMT_P_SETUP__CPUID)(void);
void	(*CMT_P_SETUP__RAX)(void);
void	(*CMT_P_SETUP__R10)(void);
void	(*CMT_P_SETUP__MFSPR_287)(void);
void	(*CMT_P_SETUP__CPU)(void);
void	(*CMT_P_SETUP__THREAD)(void);
void	(*CMT_P_SETUP__TRY_CATCH)(void);
void	(*CMT_P_SETUP__CONSOLE)(void);
#endif /* CMT_LINK_POINTER */

#ifdef CMT_LINK_WEAK
#ifdef __cplusplus /* C++: THE MODULES DEFINE THEM IN extern "C" */
extern "C"
{
extern LOCALMACRO__WEAK void	CMT_SETUP__PEB_LOADER(void);
extern LOCALMACRO__WEAK void	CMT_SETUP__KERNEL32(void);
extern LOCALMACRO__WEAK void	CMT_SETUP__USER32(void);
extern LOCALMACRO__WEAK void	CMT_SETUP__MEMORY(void);
extern LOCALMACRO__WEAK void	CMT_SETUP__MIDR(void);
extern LOCALMACRO__WEAK void	CMT_SETUP__X17(void);
extern LOCALMACRO__WEAK void	CMT_SETUP__CPUID(void);
extern LOCALMACRO__WEAK void	CMT_SETUP__RAX(void);
extern LOCALMACRO__WEAK void	CMT_SETUP__R10(void);
extern LOCALMACRO__WEAK void	CMT_SETUP__MFSPR_287(void);
extern LOCALMACRO__WEAK void	CMT_SETUP__CPU(void);
extern LOCALMACRO__WEAK void	CMT_SETUP__THREAD(void);
extern LOCALMACRO__WEAK void	CMT_SETUP__TRY_CATCH(void);
extern LOCALMACRO__WEAK void	CMT_SETUP__CONSOLE(void);
}
#endif /* __cplusplus */
#endif /* CMT_LINK_WEAK */
/* ************************** [^] MISSING ONES [^] ************************** */

/* **************************** [v] THE LIST [v] **************************** */
#define EXPORT_CMT_SETUPS \
	GLOBALSETUP__PEB_LOADER \
	GLOBALSETUP__KERNEL32 \
	GLOBALSETUP__USER32 \
	GLOBALSETUP__MEMORY \
	GLOBALSETUP__MIDR \
	GLOBALSETUP__X17 \
	GLOBALSETUP__CPUID \
	GLOBALSETUP__RAX \
	GLOBALSETUP__R10 \
	GLOBALSETUP__MFSPR_287 \
	GLOBALSETUP__CPU \
	GLOBALSETUP__THREAD \
	GLOBALSETUP__TRY_CATCH \
	GLOBALSETUP__CONSOLE
/* **************************** [^] THE LIST [^] **************************** */
#endif /* !__SETUP___INC */

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
