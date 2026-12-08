#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__CONSOLE_CURSOR_DEFAULT_COLOR \
	void\
		CONSOLE_CURSOR_DEFAULT_COLOR(struct S_CONSOLE *const THIS)
#define FUNCTION_HEADER__console_cursor_default_color \
	void\
		console_cursor_default_color(struct s_console *const __this__)
#else /* K&R */
#define FUNCTION_HEADER__CONSOLE_CURSOR_DEFAULT_COLOR \
	CONSOLE_CURSOR_DEFAULT_COLOR(THIS)\
	struct S_CONSOLE	*const THIS;
#define FUNCTION_HEADER__console_cursor_default_color \
	console_cursor_default_color(__this__)\
	struct s_console	*const __this__;
#endif /* !KNR_STYLE */

#define LOCALFUNCTION__CONSOLE_CURSOR_DEFAULT_COLOR \
	LINK_FUNCTION(CONSOLE_CURSOR_DEFAULT_COLOR)\
	FUNCTION_HEADER__CONSOLE_CURSOR_DEFAULT_COLOR \
	{\
		LOCALMACRO__CMT_CONSOLE__CURSOR_DEFAULT_COLOR_CONTENT();\
	}\
	\
	LINK_FUNCTION(console_cursor_default_color)\
	FUNCTION_HEADER__console_cursor_default_color \
	{\
		CONSOLE_CURSOR_DEFAULT_COLOR((struct S_CONSOLE *)(PTR)__this__);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
