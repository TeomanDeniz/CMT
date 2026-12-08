/******************************************************************************\
# __SETDOWN__                                    #       Maximum Tension       #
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

#ifndef __SETDOWN___INC
#define __SETDOWN___INC 202612 /* VERSION */

/*
 * THE SETDOWN OF EVERY MODULE, IN ORDER (GLOBALSETDOWN__NAME). THE DEFAULT
 * ASKS THE LINKER (THE FILE WITH main NEVER INCLUDED THE MODULE). A MODULE
 * REPLACES IT WITH CMT_CALL_SETDOWN WHEN IT IS INCLUDED (#undef, #define).
 */

/* **************************** [v] DEFAULTS [v] **************************** */
#ifndef GLOBALSETDOWN__TRY_CATCH
#define GLOBALSETDOWN__TRY_CATCH CMT_RUN_SETDOWN(TRY_CATCH)
#endif /* !GLOBALSETDOWN__TRY_CATCH */

#ifndef GLOBALSETDOWN__CONSOLE
#define GLOBALSETDOWN__CONSOLE CMT_RUN_SETDOWN(CONSOLE)
#endif /* !GLOBALSETDOWN__CONSOLE */

#ifndef GLOBALSETDOWN__MEMORY
#define GLOBALSETDOWN__MEMORY CMT_RUN_SETDOWN(MEMORY)
#endif /* !GLOBALSETDOWN__MEMORY */
/* **************************** [^] DEFAULTS [^] **************************** */

/* ************************** [v] MISSING ONES [v] ************************** */
#ifdef CMT_LINK_ALIAS
#ifdef _M_IX86 /* 32-BIT NAMES START WITH "_" */
#pragma comment(\
	linker, "/alternatename:_CMT_SETDOWN__TRY_CATCH=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETDOWN__CONSOLE=_CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:_CMT_SETDOWN__MEMORY=_CMT_LINK_NOTHING"\
)
#else /* !_M_IX86 */
#pragma comment(\
	linker, "/alternatename:CMT_SETDOWN__TRY_CATCH=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETDOWN__CONSOLE=CMT_LINK_NOTHING"\
)
#pragma comment(\
	linker, "/alternatename:CMT_SETDOWN__MEMORY=CMT_LINK_NOTHING"\
)
#endif /* _M_IX86 */
#endif /* CMT_LINK_ALIAS */

#ifdef CMT_LINK_POINTER
void	(*CMT_P_SETDOWN__TRY_CATCH)(void);
void	(*CMT_P_SETDOWN__CONSOLE)(void);
void	(*CMT_P_SETDOWN__MEMORY)(void);
#endif /* CMT_LINK_POINTER */

#ifdef CMT_LINK_WEAK
#ifdef __cplusplus /* C++: THE MODULES DEFINE THEM IN extern "C" */
extern "C"
{
extern LOCALMACRO__WEAK void	CMT_SETDOWN__TRY_CATCH(void);
extern LOCALMACRO__WEAK void	CMT_SETDOWN__CONSOLE(void);
extern LOCALMACRO__WEAK void	CMT_SETDOWN__MEMORY(void);
}
#endif /* __cplusplus */
#endif /* CMT_LINK_WEAK */
/* ************************** [^] MISSING ONES [^] ************************** */

/* **************************** [v] THE LIST [v] **************************** */
#define EXPORT_CMT_SETDOWNS \
	GLOBALSETDOWN__TRY_CATCH \
	GLOBALSETDOWN__CONSOLE \
	GLOBALSETDOWN__MEMORY
/* **************************** [^] THE LIST [^] **************************** */
#endif /* !__SETDOWN___INC */

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
