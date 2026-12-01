#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

#define LOCALMACRO__CMT_CONSOLE__WARNING_CONTENT(___STRING___) \
	do\
	{\
		if (THIS->HIGHLIGHTER)\
		{\
			const unsigned short	DEFAULT_COLOR = (unsigned short)(\
				((unsigned short)(\
						(THIS->GET.CURSOR.DEFAULT_COLOR >> 4) & 0X0F\
				) << 4) | \
				(unsigned short)(THIS->GET.CURSOR.DEFAULT_COLOR & 0X0F)\
			);\
			\
			KERNEL32.SetConsoleTextAttribute(THIS->_OUT_HANDLE, 13);\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT(" WARNING");\
			KERNEL32.SetConsoleTextAttribute(THIS->_OUT_HANDLE, DEFAULT_COLOR);\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT(": ");\
			KERNEL32.SetConsoleTextAttribute(THIS->_OUT_HANDLE, 15);\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT(___STRING___);\
			KERNEL32.SetConsoleTextAttribute(THIS->_OUT_HANDLE, DEFAULT_COLOR);\
		}\
		else\
		{\
			LOCALMACRO__CMT_CONSOLE__LOG_CONTENT(" WARNING: ");\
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
