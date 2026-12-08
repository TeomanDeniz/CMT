#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

/******************************************************************************\
|* THE BIG HELPERS ABOVE AS REAL FUNCTIONS. EVERY PUBLIC MEMBER USES THEM     *|
|* MANY TIMES, AND AS MACROS EACH USE WOULD BE A FULL COPY OF THE CODE. THE   *|
|* ORIGINAL BODIES ARE THE "_BODY" MACROS; THE OLD NAMES NOW CALL THESE.      *|
|*                                                                            *|
|* THEY ARE CREATED WITH THE CONSOLE FUNCTIONS (LOCALLINKER__CONSOLE IN       *|
|* "C.INL"), IN THE ORDER THEY USE EACH OTHER.                                *|
\******************************************************************************/

/* *************************** [v] MVS LINKER [v] *************************** */
/* **** MVS LINKER DOES NOT SUPPORT EXTERNAL NAMES LARGER THAN 8 BYTES!! **** */
#ifdef __MVS__ /* IBM Z/OS XL C/C++ */
#define CMT_CONSOLE__PLOT CMTHPLOT
#define CMT_CONSOLE__RUN CMTHRUN
#endif /* __MVS__ */
/* *************************** [^] MVS LINKER [^] *************************** */

/* **************************** [v] EXTERNS [v] ***************************** */
struct S_CONSOLE; /* THE PROTOTYPES MUST NOT CREATE IT */

EXTERN_C_START
#ifndef KNR_STYLE /* STANDARD C */
extern void	CMT_CONSOLE__PLOT(
	struct S_CONSOLE *const, int, unsigned int, long, long
);
extern void	CMT_CONSOLE__RUN(
	struct S_CONSOLE *const, int, unsigned int, long, long, long
);
#else /* K&R */
extern	CMT_CONSOLE__PLOT();
extern	CMT_CONSOLE__RUN();
#endif /* !KNR_STYLE */
EXTERN_C_END
/* **************************** [^] EXTERNS [^] ***************************** */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__CMT_CONSOLE__PLOT \
	void\
		CMT_CONSOLE__PLOT(\
			struct S_CONSOLE *const THIS, \
			int CHARACTER, \
			unsigned int COLOR_VALUE, \
			long AT_X, \
			long AT_Y\
		)
#define FUNCTION_HEADER__CMT_CONSOLE__RUN \
	void\
		CMT_CONSOLE__RUN(\
			struct S_CONSOLE *const THIS, \
			int CHARACTER, \
			unsigned int COLOR_VALUE, \
			long AT_X, \
			long AT_Y, \
			long LENGTH\
		)
#else /* K&R */
#define FUNCTION_HEADER__CMT_CONSOLE__PLOT \
	CMT_CONSOLE__PLOT(THIS, CHARACTER, COLOR_VALUE, AT_X, AT_Y)\
		struct S_CONSOLE	*const THIS;\
		int					CHARACTER;\
		unsigned int		COLOR_VALUE;\
		long				AT_X;\
		long				AT_Y;
#define FUNCTION_HEADER__CMT_CONSOLE__RUN \
	CMT_CONSOLE__RUN(THIS, CHARACTER, COLOR_VALUE, AT_X, AT_Y, LENGTH)\
		struct S_CONSOLE	*const THIS;\
		int					CHARACTER;\
		unsigned int		COLOR_VALUE;\
		long				AT_X;\
		long				AT_Y;\
		long				LENGTH;
#endif /* !KNR_STYLE */

#define LOCALFUNCTION__CMT_CONSOLE__PLOT \
	LINK_FUNCTION(CMT_CONSOLE__PLOT)\
	FUNCTION_HEADER__CMT_CONSOLE__PLOT \
	{\
		LOCALMACRO__CMT_CONSOLE__PLOT_BODY(CHARACTER, COLOR_VALUE, AT_X, AT_Y);\
	}

#define LOCALFUNCTION__CMT_CONSOLE__RUN \
	LINK_FUNCTION(CMT_CONSOLE__RUN)\
	FUNCTION_HEADER__CMT_CONSOLE__RUN \
	{\
		LOCALMACRO__CMT_CONSOLE__RUN_BODY(\
			CHARACTER, COLOR_VALUE, AT_X, AT_Y, LENGTH\
		);\
	}

/* ***************************** [v] CALLS [v] ****************************** */
#undef LOCALMACRO__CMT_CONSOLE__PLOT
#define LOCALMACRO__CMT_CONSOLE__PLOT(CHARACTER, COLOR_VALUE, AT_X, AT_Y) \
	CMT_CONSOLE__PLOT(\
		THIS, \
		(int)(CHARACTER), \
		(unsigned int)(COLOR_VALUE), \
		(long)(AT_X), \
		(long)(AT_Y)\
	)

#undef LOCALMACRO__CMT_CONSOLE__RUN
#define LOCALMACRO__CMT_CONSOLE__RUN(\
	CHARACTER, COLOR_VALUE, AT_X, AT_Y, LENGTH\
) \
	CMT_CONSOLE__RUN(\
		THIS, \
		(int)(CHARACTER), \
		(unsigned int)(COLOR_VALUE), \
		(long)(AT_X), \
		(long)(AT_Y), \
		(long)(LENGTH)\
	)
/* ***************************** [^] CALLS [^] ****************************** */

#define LOCALLINKER__CMT_CONSOLE_HELPERS \
	LOCALFUNCTION__CMT_CONSOLE__PLOT \
	LOCALFUNCTION__CMT_CONSOLE__RUN
/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
