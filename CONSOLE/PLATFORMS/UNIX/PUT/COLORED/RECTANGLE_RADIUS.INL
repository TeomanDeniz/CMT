#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

#define LOCALMACRO__CMT_CONSOLE__PUT_COLORED_RECTANGLE_RADIUS_CONTENT(\
	___CHARACTER___, \
	___COLOR_VALUE___, \
	___START_X___, \
	___START_Y___, \
	___END_X___, \
	___END_Y___, \
	___RADIUS___\
) \
	do\
	{\
		LOCALMACRO__CMT_CONSOLE__ENTER_AT();\
		LOCALMACRO__CMT_CONSOLE__BATCH_BEGIN();\
		\
		long	__CMT_SOFT_LEFT__ = (long)(___START_X___);\
		long	__CMT_SOFT_RIGHT__ = (long)(___END_X___);\
		long	__CMT_SOFT_TOP__ = (long)(___START_Y___);\
		long	__CMT_SOFT_BOTTOM__ = (long)(___END_Y___);\
		long	__CMT_SOFT_RADIUS__ = (long)(___RADIUS___);\
		long	__CMT_SOFT_ROW__;\
		long	__CMT_SOFT_WIDE__;\
		long	__CMT_SOFT_HIGH__;\
		\
		LOCALMACRO__CMT_CONSOLE__SWAP(__CMT_SOFT_LEFT__, __CMT_SOFT_RIGHT__);\
		LOCALMACRO__CMT_CONSOLE__SWAP(__CMT_SOFT_TOP__, __CMT_SOFT_BOTTOM__);\
		__CMT_SOFT_WIDE__ = __CMT_SOFT_RIGHT__ - __CMT_SOFT_LEFT__;\
		__CMT_SOFT_HIGH__ = __CMT_SOFT_BOTTOM__ - __CMT_SOFT_TOP__;\
		\
		if (__CMT_SOFT_RADIUS__ > (__CMT_SOFT_WIDE__ / (long)2))\
			__CMT_SOFT_RADIUS__ = __CMT_SOFT_WIDE__ / (long)2;\
		\
		if (__CMT_SOFT_RADIUS__ > (__CMT_SOFT_HIGH__ / (long)2))\
			__CMT_SOFT_RADIUS__ = __CMT_SOFT_HIGH__ / (long)2;\
		\
		if (__CMT_SOFT_RADIUS__ < (long)0)\
			__CMT_SOFT_RADIUS__ = (long)0;\
		\
		for (\
			__CMT_SOFT_ROW__ = (long)0;\
			__CMT_SOFT_ROW__ <= __CMT_SOFT_HIGH__;\
			++__CMT_SOFT_ROW__\
		)\
		{\
			long	__CMT_SOFT_INSET__ = (long)0;\
			\
			if (__CMT_SOFT_ROW__ < __CMT_SOFT_RADIUS__)\
			{\
				LOCALMACRO__CMT_CONSOLE__ARC_INSET(\
					__CMT_SOFT_INSET__, \
					__CMT_SOFT_RADIUS__, \
					__CMT_SOFT_RADIUS__ - __CMT_SOFT_ROW__\
				);\
			}\
			else if (\
				__CMT_SOFT_ROW__ > (__CMT_SOFT_HIGH__ - __CMT_SOFT_RADIUS__)\
			)\
			{\
				LOCALMACRO__CMT_CONSOLE__ARC_INSET(\
					__CMT_SOFT_INSET__, \
					__CMT_SOFT_RADIUS__, \
					__CMT_SOFT_RADIUS__ - (\
						__CMT_SOFT_HIGH__ - __CMT_SOFT_ROW__\
					)\
				);\
			}\
			\
			LOCALMACRO__CMT_CONSOLE__RUN(\
				(___CHARACTER___), \
				(___COLOR_VALUE___), \
				__CMT_SOFT_LEFT__ + __CMT_SOFT_INSET__, \
				__CMT_SOFT_TOP__ + __CMT_SOFT_ROW__, \
				(__CMT_SOFT_WIDE__ - (__CMT_SOFT_INSET__ * (long)2)) + (long)1\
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
