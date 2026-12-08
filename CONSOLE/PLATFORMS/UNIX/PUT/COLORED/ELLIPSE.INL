#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

#define LOCALMACRO__CMT_CONSOLE__PUT_COLORED_ELLIPSE_CONTENT(\
	___CHARACTER___, \
	___COLOR_VALUE___, \
	___START_X___, \
	___START_Y___, \
	___END_X___, \
	___END_Y___\
) \
	do\
	{\
		long	__CMT_OVAL_LEFT__ = (long)(___START_X___);\
		long	__CMT_OVAL_RIGHT__ = (long)(___END_X___);\
		long	__CMT_OVAL_TOP__ = (long)(___START_Y___);\
		long	__CMT_OVAL_BOTTOM__ = (long)(___END_Y___);\
		long	__CMT_OVAL_ROW__;\
		long	__CMT_OVAL_FROM__ = (long)0;\
		long	__CMT_OVAL_TO__ = (long)0;\
		int		__CMT_OVAL_VALID__;\
		\
		LOCALMACRO__CMT_CONSOLE__ENTER_AT();\
		LOCALMACRO__CMT_CONSOLE__BATCH_BEGIN();\
		\
		LOCALMACRO__CMT_CONSOLE__SWAP(__CMT_OVAL_LEFT__, __CMT_OVAL_RIGHT__);\
		LOCALMACRO__CMT_CONSOLE__SWAP(__CMT_OVAL_TOP__, __CMT_OVAL_BOTTOM__);\
		\
		for (\
			__CMT_OVAL_ROW__ = __CMT_OVAL_TOP__;\
			__CMT_OVAL_ROW__ <= __CMT_OVAL_BOTTOM__;\
			++__CMT_OVAL_ROW__\
		)\
		{\
			LOCALMACRO__CMT_CONSOLE__ELLIPSE_SPAN(\
				__CMT_OVAL_FROM__, __CMT_OVAL_TO__, __CMT_OVAL_VALID__, \
				__CMT_OVAL_ROW__, __CMT_OVAL_LEFT__, __CMT_OVAL_TOP__, \
				__CMT_OVAL_RIGHT__, __CMT_OVAL_BOTTOM__\
			);\
			\
			if (__CMT_OVAL_VALID__)\
				LOCALMACRO__CMT_CONSOLE__RUN(\
					(___CHARACTER___), (___COLOR_VALUE___), __CMT_OVAL_FROM__, \
					__CMT_OVAL_ROW__, \
					(__CMT_OVAL_TO__ - __CMT_OVAL_FROM__) + (long)1\
				);\
		}\
		\
		LOCALMACRO__CMT_CONSOLE__BATCH_END();\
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
