#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__CONSOLE_PUSH \
	void\
		CONSOLE_PUSH(struct S_CONSOLE *const THIS)
#define FUNCTION_HEADER__console_push \
	void\
		console_push(struct s_console *const __this__)
#else /* K&R */
#define FUNCTION_HEADER__CONSOLE_PUSH \
	CONSOLE_PUSH(THIS)\
	struct S_CONSOLE	*const THIS;
#define FUNCTION_HEADER__console_push \
	console_push(__this__)\
	struct s_console	*const __this__;
#endif /* !KNR_STYLE */

#define LOCALFUNCTION__CONSOLE_PUSH \
	LINK_FUNCTION(CONSOLE_PUSH)\
	FUNCTION_HEADER__CONSOLE_PUSH \
	{\
		LOCALMACRO__CMT_CONSOLE__PUSH_CONTENT();\
	}\
	\
	LINK_FUNCTION(console_push)\
	FUNCTION_HEADER__console_push \
	{\
		CONSOLE_PUSH((struct S_CONSOLE *)(PTR)__this__);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
