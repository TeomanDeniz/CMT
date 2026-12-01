#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

/******************************************************************************\
|* TEXT AT A POSITION IN A GIVEN COLOUR, CUT AT THE RIGHT EDGE. LIKE THE      *|
|* WINDOWS VERSION IT WRITES CELLS: NO WRAPPING, AND CONTROL CHARACTERS ARE   *|
|* JUST CELLS (SHOWN AS SPACES), NOT COMMANDS.                                *|
\******************************************************************************/

#define LOCALMACRO__CMT_CONSOLE__PUT_COLORED_STRING_CONTENT(\
	___STRING___, ___COLOR_VALUE___, ___X___, ___Y___\
) \
	do\
	{\
		const char	*__CMT_PAINT__ = (const char *)(___STRING___);\
		\
		LOCALMACRO__CMT_CONSOLE__ENTER_AT();\
		\
		if (\
			__CMT_PAINT__ && \
			((unsigned int)(___X___) < THIS->GET.WIDTH) && \
			((unsigned int)(___Y___) < THIS->GET.HEIGHT)\
		)\
		{\
			unsigned int	__CMT_PAINT_X__ = (unsigned int)(___X___);\
			unsigned long	__CMT_PAINT_GLYPH__;\
			\
			LOCALMACRO__CMT_CONSOLE__BATCH_BEGIN();\
			\
			while (*__CMT_PAINT__ && (__CMT_PAINT_X__ < THIS->GET.WIDTH))\
			{\
				LOCALMACRO__CMT_CONSOLE__NEXT_GLYPH(\
					__CMT_PAINT__, __CMT_PAINT_GLYPH__\
				);\
				LOCALMACRO__CMT_CONSOLE__CELL(\
					__CMT_PAINT_X__, \
					(___Y___), \
					__CMT_PAINT_GLYPH__, \
					(___COLOR_VALUE___)\
				);\
				++__CMT_PAINT_X__;\
			}\
			\
			LOCALMACRO__CMT_CONSOLE__BATCH_END();\
		}\
	}\
	while (0)

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
