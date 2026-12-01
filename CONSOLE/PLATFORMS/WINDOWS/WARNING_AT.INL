#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

#define LOCALMACRO__CMT_CONSOLE__WARNING_AT_CONTENT(\
	___STRING___, ___THE_FILE___, ___THE_LINE___\
) \
	do\
	{\
		char	INT_STR[12];\
		\
		{\
			REGISTER int	INDEX_1 = 0;\
			REGISTER int	INDEX_2;\
			REGISTER int	INDEX_3;\
			REGISTER int	INDEX_FOR;\
			\
			INDEX_2 = INDEX_1;\
			\
			do\
			{\
				INT_STR[INDEX_2++] = 48 + ((___THE_LINE___) % 10);\
				(___THE_LINE___) /= 10;\
			}\
			while ((___THE_LINE___));\
			\
			INT_STR[INDEX_2] = (char)0;\
			INDEX_FOR = INDEX_1;\
			INDEX_3 = INDEX_2 - 1;\
			\
			while (INDEX_FOR < INDEX_3)\
			{\
				const char	CHARACTER = INT_STR[INDEX_FOR];\
				\
				INT_STR[INDEX_FOR] = INT_STR[INDEX_3];\
				INT_STR[INDEX_3] = CHARACTER;\
				++INDEX_FOR;\
				--INDEX_3;\
			}\
		}\
		\
		if (THIS->HIGHLIGHTER)\
		{\
			const unsigned short	DEFAULT_COLOR = (unsigned short)(\
				((unsigned short)(\
						(THIS->GET.CURSOR.DEFAULT_COLOR >> 4) & 0X0F\
				) << 4) | \
				(unsigned short)(THIS->GET.CURSOR.DEFAULT_COLOR & 0X0F)\
			);\
			\
			KERNEL32.SetConsoleTextAttribute(THIS->_OUT_HANDLE, 11);\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT("\n ");\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT(___THE_FILE___);\
			KERNEL32.SetConsoleTextAttribute(THIS->_OUT_HANDLE, DEFAULT_COLOR);\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT(" (");\
			KERNEL32.SetConsoleTextAttribute(THIS->_OUT_HANDLE, 11);\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT(INT_STR);\
			KERNEL32.SetConsoleTextAttribute(THIS->_OUT_HANDLE, DEFAULT_COLOR);\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT("): ");\
			KERNEL32.SetConsoleTextAttribute(THIS->_OUT_HANDLE, 13);\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT("WARNING");\
			KERNEL32.SetConsoleTextAttribute(THIS->_OUT_HANDLE, DEFAULT_COLOR);\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT(": ");\
			KERNEL32.SetConsoleTextAttribute(THIS->_OUT_HANDLE, 15);\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT(___STRING___);\
			KERNEL32.SetConsoleTextAttribute(THIS->_OUT_HANDLE, DEFAULT_COLOR);\
		}\
		else\
		{\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT("\n ");\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT(___THE_FILE___);\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT(":(");\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT(INT_STR);\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT("): WARNING: ");\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT(___STRING___);\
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
