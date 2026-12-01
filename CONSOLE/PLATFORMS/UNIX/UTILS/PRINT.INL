#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

/******************************************************************************\
|* A SELF CONTAINED FORMATTER. IT DOES NOT CALL THE C RUNTIME: EVERYTHING IS  *|
|* ASSEMBLED INTO A LOCAL BUFFER AND HANDED TO LOG() IN CHUNKS, SO PRINT()    *|
|* HONOURS PUSH/POP AND THE CURSOR BOOKKEEPING LIKE ANY OTHER LOG OUTPUT.     *|
|*                                                                            *|
|* SUPPORTED: %d %i %u %o %x %X %b %c %s %p %f %F %%                          *|
|* FLAGS:     - 0 + space      WIDTH AND PRECISION: DIGITS OR *               *|
|* LENGTH:    l ll h hh z j t  (ONLY L IS MEANINGFUL HERE)                    *|
|*                                                                            *|
|* THE HELPERS BELOW READ PRINT_WIDTH, PRINT_PRECISION, PRINT_LEFT,           *|
|* PRINT_ZERO, PRINT_SIGN AND PRINT_SPACE OUT OF THE ENCLOSING SCOPE.         *|
\******************************************************************************/

#define LOCALMACRO__CMT_CONSOLE__PRINT_EMIT(CHARACTER) \
	do\
	{\
		PRINT_BUFFER[PRINT_FILL++] = (char)(CHARACTER);\
		\
		if (PRINT_FILL >= 960)\
		{\
			PRINT_BUFFER[PRINT_FILL] = (char)0;\
			\
			{\
				const unsigned char	*__CMT_LOG__ = \
					(const unsigned char *)(PRINT_BUFFER);\
				\
				if (__CMT_LOG__)\
				{\
					LOCALMACRO__CMT_CONSOLE__ENTER();\
					LOCALMACRO__CMT_CONSOLE__BATCH_BEGIN();\
					\
					if (!THIS->_ACTIVE)\
					{\
						const unsigned char	*__CMT_LOG_RAW__ = __CMT_LOG__;\
						\
						while (*__CMT_LOG_RAW__)\
						{\
							LOCALMACRO__CMT_CONSOLE__OUT_BYTE(*__CMT_LOG_RAW__);\
							++__CMT_LOG_RAW__;\
						}\
					}\
					\
					while (*__CMT_LOG__)\
					{\
						LOCALMACRO__CMT_CONSOLE__FEED(*__CMT_LOG__);\
						++__CMT_LOG__;\
					}\
					\
					LOCALMACRO__CMT_CONSOLE__BATCH_END();\
				}\
			}\
			\
			PRINT_FILL = 0;\
		}\
	}\
	while (0)

#define LOCALMACRO__CMT_CONSOLE__PRINT_PAD(CHARACTER, COUNT) \
	do\
	{\
		REGISTER long	__CMT_PAD_LEFT__ = (long)(COUNT);\
		\
		while (__CMT_PAD_LEFT__-- > (long)0)\
			LOCALMACRO__CMT_CONSOLE__PRINT_EMIT(CHARACTER);\
	}\
	while (0)

#define LOCALMACRO__CMT_CONSOLE__PRINT_NUMBER(VALUE, NEGATIVE, BASE, UPPER) \
	do\
	{\
		unsigned long	__CMT_NUM_LEFT__ = (unsigned long)(VALUE);\
		const int		__CMT_NUM_ZERO__ = \
			(__CMT_NUM_LEFT__ == (unsigned long)0);\
		const unsigned long	__CMT_NUM_BASE__ = (unsigned long)(BASE);\
		char			__CMT_NUM_DIGITS__[72];\
		int				__CMT_NUM_COUNT__ = 0;\
		char			__CMT_NUM_SIGN__ = (char)0;\
		char			__CMT_NUM_PREFIX__[2];\
		int				__CMT_NUM_PRELEN__ = 0;\
		long			__CMT_NUM_PAD__;\
		\
		if (!__CMT_NUM_LEFT__)\
			__CMT_NUM_DIGITS__[__CMT_NUM_COUNT__++] = '0';\
		\
		while (__CMT_NUM_LEFT__)\
		{\
			const int	__CMT_NUM_DIGIT__ =\
				(int)(__CMT_NUM_LEFT__ % __CMT_NUM_BASE__);\
			\
			if (__CMT_NUM_DIGIT__ < 10)\
				__CMT_NUM_DIGITS__[__CMT_NUM_COUNT__++] = \
					(char)('0' + __CMT_NUM_DIGIT__);\
			else\
			{\
				if (UPPER)\
					__CMT_NUM_DIGITS__[__CMT_NUM_COUNT__++] = \
						(char)('A' + (__CMT_NUM_DIGIT__ - 10));\
				else\
					__CMT_NUM_DIGITS__[__CMT_NUM_COUNT__++] = \
						(char)('a' + (__CMT_NUM_DIGIT__ - 10));\
			}\
			\
			__CMT_NUM_LEFT__ = __CMT_NUM_LEFT__ / __CMT_NUM_BASE__;\
		}\
		\
		while (\
			((long)__CMT_NUM_COUNT__ < PRINT_PRECISION) && \
			(__CMT_NUM_COUNT__ < (int)(sizeof(__CMT_NUM_DIGITS__) - 1))\
		)\
			__CMT_NUM_DIGITS__[__CMT_NUM_COUNT__++] = '0';\
		\
		if (NEGATIVE)\
			__CMT_NUM_SIGN__ = '-';\
		else if (PRINT_SIGN)\
			__CMT_NUM_SIGN__ = '+';\
		else if (PRINT_SPACE)\
			__CMT_NUM_SIGN__ = ' ';\
		\
		__CMT_NUM_PREFIX__[0] = (char)0;\
		__CMT_NUM_PREFIX__[1] = (char)0;\
		\
		if (PRINT_ALT)\
		{\
			if ((__CMT_NUM_BASE__ == (unsigned long)16) && (!__CMT_NUM_ZERO__))\
			{\
				__CMT_NUM_PREFIX__[0] = '0';\
				\
				if (UPPER)\
					__CMT_NUM_PREFIX__[1] = 'X';\
				else\
					__CMT_NUM_PREFIX__[1] = 'x';\
				\
				__CMT_NUM_PRELEN__ = 2;\
			}\
			else if (\
				(__CMT_NUM_BASE__ == (unsigned long)2) && (!__CMT_NUM_ZERO__)\
			)\
			{\
				__CMT_NUM_PREFIX__[0] = '0';\
				\
				if (UPPER)\
					__CMT_NUM_PREFIX__[1] = 'B';\
				else\
					__CMT_NUM_PREFIX__[1] = 'b';\
				\
				__CMT_NUM_PRELEN__ = 2;\
			}\
			else if ((__CMT_NUM_BASE__ == (unsigned long)8) && \
				(__CMT_NUM_DIGITS__[__CMT_NUM_COUNT__ - 1] != '0'))\
			{\
				__CMT_NUM_PREFIX__[0] = '0';\
				__CMT_NUM_PRELEN__ = 1;\
			}\
		}\
		\
		if (__CMT_NUM_SIGN__)\
			__CMT_NUM_PAD__ = \
				PRINT_WIDTH - (long)__CMT_NUM_COUNT__ - (long)1 - \
				(long)__CMT_NUM_PRELEN__;\
		else\
			__CMT_NUM_PAD__ = \
				PRINT_WIDTH - (long)__CMT_NUM_COUNT__ - \
				(long)__CMT_NUM_PRELEN__;\
		\
		if ((!PRINT_LEFT) && ((!PRINT_ZERO) || (PRINT_PRECISION >= (long)0)))\
			LOCALMACRO__CMT_CONSOLE__PRINT_PAD(' ', __CMT_NUM_PAD__);\
		\
		if (__CMT_NUM_SIGN__)\
			LOCALMACRO__CMT_CONSOLE__PRINT_EMIT(__CMT_NUM_SIGN__);\
		\
		if (__CMT_NUM_PRELEN__ > 0)\
			LOCALMACRO__CMT_CONSOLE__PRINT_EMIT(__CMT_NUM_PREFIX__[0]);\
		\
		if (__CMT_NUM_PRELEN__ > 1)\
			LOCALMACRO__CMT_CONSOLE__PRINT_EMIT(__CMT_NUM_PREFIX__[1]);\
		\
		if ((!PRINT_LEFT) && PRINT_ZERO && (PRINT_PRECISION < (long)0))\
			LOCALMACRO__CMT_CONSOLE__PRINT_PAD('0', __CMT_NUM_PAD__);\
		\
		while (__CMT_NUM_COUNT__ > 0)\
		{\
			LOCALMACRO__CMT_CONSOLE__PRINT_EMIT(\
				__CMT_NUM_DIGITS__[--__CMT_NUM_COUNT__]\
			);\
		}\
		\
		if (PRINT_LEFT)\
			LOCALMACRO__CMT_CONSOLE__PRINT_PAD(' ', __CMT_NUM_PAD__);\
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
