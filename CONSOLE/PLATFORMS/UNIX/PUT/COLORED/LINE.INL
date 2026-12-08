#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

#define LOCALMACRO__CMT_CONSOLE__PUT_COLORED_LINE_CONTENT(\
	___CHARACTER___, \
	___COLOR_VALUE___, \
	___START_X___, \
	___START_Y___, \
	___END_X___, \
	___END_Y___\
) \
	do\
	{\
		long	__CMT_LINE_X0__ = (long)(___START_X___);\
		long	__CMT_LINE_Y0__ = (long)(___START_Y___);\
		long	__CMT_LINE_X1__ = (long)(___END_X___);\
		long	__CMT_LINE_Y1__ = (long)(___END_Y___);\
		\
		LOCALMACRO__CMT_CONSOLE__ENTER_AT();\
		LOCALMACRO__CMT_CONSOLE__BATCH_BEGIN();\
		\
		if (__CMT_LINE_Y0__ == __CMT_LINE_Y1__)\
		{\
			LOCALMACRO__CMT_CONSOLE__SWAP(__CMT_LINE_X0__, __CMT_LINE_X1__);\
			LOCALMACRO__CMT_CONSOLE__RUN(\
				(___CHARACTER___), \
				(___COLOR_VALUE___), \
				__CMT_LINE_X0__, \
				__CMT_LINE_Y0__, \
				(__CMT_LINE_X1__ - __CMT_LINE_X0__) + (long)1\
			);\
		}\
		else\
		{\
			REGISTER long	__CMT_LINE_DX__ = \
				__CMT_LINE_X1__ - __CMT_LINE_X0__;\
			REGISTER long	__CMT_LINE_DY__ = \
				__CMT_LINE_Y1__ - __CMT_LINE_Y0__;\
			REGISTER long	__CMT_LINE_SX__;\
			REGISTER long	__CMT_LINE_SY__;\
			long			__CMT_LINE_ERROR__;\
			long			__CMT_LINE_DOUBLE__;\
			\
			if (__CMT_LINE_DX__ < (long)0)\
				__CMT_LINE_SX__ = -(long)1;\
			else\
				__CMT_LINE_SX__ = (long)1;\
			\
			if (__CMT_LINE_DY__ < (long)0)\
				__CMT_LINE_SY__ = -(long)1;\
			else\
				__CMT_LINE_SY__ = (long)1;\
			\
			if (__CMT_LINE_DX__ < (long)0)\
				__CMT_LINE_DX__ = -__CMT_LINE_DX__;\
			\
			if (__CMT_LINE_DY__ > (long)0)\
				__CMT_LINE_DY__ = -__CMT_LINE_DY__;\
			\
			__CMT_LINE_ERROR__ = __CMT_LINE_DX__ + __CMT_LINE_DY__;\
			\
			while (1)\
			{\
				LOCALMACRO__CMT_CONSOLE__PLOT(\
					(___CHARACTER___), \
					(___COLOR_VALUE___), \
					__CMT_LINE_X0__, \
					__CMT_LINE_Y0__\
				);\
				\
				if (\
					(__CMT_LINE_X0__ == __CMT_LINE_X1__) && \
					(__CMT_LINE_Y0__ == __CMT_LINE_Y1__)\
				)\
					break ;\
				\
				__CMT_LINE_DOUBLE__ = __CMT_LINE_ERROR__ * (long)2;\
				\
				if (__CMT_LINE_DOUBLE__ >= __CMT_LINE_DY__)\
				{\
					if (__CMT_LINE_X0__ == __CMT_LINE_X1__)\
						break ;\
					\
					__CMT_LINE_ERROR__ += __CMT_LINE_DY__;\
					__CMT_LINE_X0__ += __CMT_LINE_SX__;\
				}\
				\
				if (__CMT_LINE_DOUBLE__ <= __CMT_LINE_DX__)\
				{\
					if (__CMT_LINE_Y0__ == __CMT_LINE_Y1__)\
						break ;\
					\
					__CMT_LINE_ERROR__ += __CMT_LINE_DX__;\
					__CMT_LINE_Y0__ += __CMT_LINE_SY__;\
				}\
			}\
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
