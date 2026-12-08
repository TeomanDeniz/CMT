#ifndef CONSOLE_HPP
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_HPP */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__CMT_CONSOLE_C_OOP__CURSOR_X \
	OBJECT CMT_CONSOLE\
		*CMT_CONSOLE_C_OOP__CURSOR_X(unsigned int X_VALUE)
#else /* K&R */
#define FUNCTION_HEADER__CMT_CONSOLE_C_OOP__CURSOR_X \
	OBJECT CMT_CONSOLE\
		*CMT_CONSOLE_C_OOP__CURSOR_X(X_VALUE)\
		unsigned int	X_VALUE;
#endif /* !KNR_STYLE */

#define LOCALFUNCTION__CMT_CONSOLE_C_OOP__CURSOR_X \
	LINK_FUNCTION(CMT_CONSOLE_C_OOP__CURSOR_X)\
	FUNCTION_HEADER__CMT_CONSOLE_C_OOP__CURSOR_X \
	{\
		OBJECT__CONNECT (CMT_CONSOLE);\
		\
		CONSOLE_CURSOR_X((struct S_CONSOLE *)(PTR)THIS, X_VALUE);\
		return (THIS);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
