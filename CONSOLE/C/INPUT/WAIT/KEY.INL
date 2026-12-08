#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__CONSOLE_INPUT_WAIT_KEY \
	void\
		CONSOLE_INPUT_WAIT_KEY(struct S_CONSOLE *const THIS)
#define FUNCTION_HEADER__console_input_wait_key \
	void\
		console_input_wait_key(struct s_console *const __this__)
#else /* K&R */
#define FUNCTION_HEADER__CONSOLE_INPUT_WAIT_KEY \
	CONSOLE_INPUT_WAIT_KEY(THIS)\
	struct S_CONSOLE	*const THIS;
#define FUNCTION_HEADER__console_input_wait_key \
	console_input_wait_key(__this__)\
	struct s_console	*const __this__;
#endif /* !KNR_STYLE */

#define LOCALFUNCTION__CONSOLE_INPUT_WAIT_KEY \
	LINK_FUNCTION(CONSOLE_INPUT_WAIT_KEY)\
	FUNCTION_HEADER__CONSOLE_INPUT_WAIT_KEY \
	{\
		LOCALMACRO__CMT_CONSOLE__INPUT_WAIT_KEY_CONTENT();\
	}\
	\
	LINK_FUNCTION(console_input_wait_key)\
	FUNCTION_HEADER__console_input_wait_key \
	{\
		CONSOLE_INPUT_WAIT_KEY((struct S_CONSOLE *)(PTR)__this__);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
