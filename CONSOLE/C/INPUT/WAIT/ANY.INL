#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__CONSOLE_INPUT_WAIT_ANY \
	void\
		CONSOLE_INPUT_WAIT_ANY(struct S_CONSOLE *const THIS)
#define FUNCTION_HEADER__console_input_wait_any \
	void\
		console_input_wait_any(struct s_console *const __this__)
#else /* K&R */
#define FUNCTION_HEADER__CONSOLE_INPUT_WAIT_ANY \
	CONSOLE_INPUT_WAIT_ANY(THIS)\
	struct S_CONSOLE	*const THIS;
#define FUNCTION_HEADER__console_input_wait_any \
	console_input_wait_any(__this__)\
	struct s_console	*const __this__;
#endif /* !KNR_STYLE */

#define LOCALFUNCTION__CONSOLE_INPUT_WAIT_ANY \
	FUNCTION_HEADER__CONSOLE_INPUT_WAIT_ANY \
	{\
		LOCALMACRO__CMT_CONSOLE__INPUT_WAIT_ANY_CONTENT();\
	}\
	\
	FUNCTION_HEADER__console_input_wait_any \
	{\
		union U_CONSOLE_STORAGE	*const __THIS_CONVERTER__ = \
			(union U_CONSOLE_STORAGE *)(PTR)__this__;\
		struct S_CONSOLE		*const THIS = &__THIS_CONVERTER__->UPPER;\
		\
		LOCALMACRO__CMT_CONSOLE__INPUT_WAIT_ANY_CONTENT();\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
