#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__CONSOLE_WARNING \
	void\
		CONSOLE_WARNING(struct S_CONSOLE *const THIS, char *STRING)
#define FUNCTION_HEADER__console_warning \
	void\
		console_warning(struct s_console *const __this__, char *STRING)
#else /* K&R */
#define FUNCTION_HEADER__CONSOLE_WARNING \
	CONSOLE_WARNING(THIS, STRING)\
	struct S_CONSOLE	*const THIS;\
	char				*STRING;
#define FUNCTION_HEADER__console_warning \
	console_warning(__this__, STRING)\
	struct s_console	*const __this__;\
	char				*STRING;
#endif /* !KNR_STYLE */

#define LOCALFUNCTION__CONSOLE_WARNING \
	LINK_FUNCTION(CONSOLE_WARNING)\
	FUNCTION_HEADER__CONSOLE_WARNING \
	{\
		LOCALMACRO__CMT_CONSOLE__WARNING_CONTENT(STRING);\
	}\
	\
	LINK_FUNCTION(console_warning)\
	FUNCTION_HEADER__console_warning \
	{\
		CONSOLE_WARNING((struct S_CONSOLE *)(PTR)__this__, STRING);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
