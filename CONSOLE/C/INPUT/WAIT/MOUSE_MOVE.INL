#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__CONSOLE_INPUT_WAIT_MOUSE_MOVE \
	void\
		CONSOLE_INPUT_WAIT_MOUSE_MOVE(struct S_CONSOLE *const THIS)
#define FUNCTION_HEADER__console_input_wait_mouse_move \
	void\
		console_input_wait_mouse_move(struct s_console *const __this__)
#else /* K&R */
#define FUNCTION_HEADER__CONSOLE_INPUT_WAIT_MOUSE_MOVE \
	CONSOLE_INPUT_WAIT_MOUSE_MOVE(THIS)\
	struct S_CONSOLE	*const THIS;
#define FUNCTION_HEADER__console_input_wait_mouse_move \
	console_input_wait_mouse_move(__this__)\
	struct s_console	*const __this__;
#endif /* !KNR_STYLE */

#define LOCALFUNCTION__CONSOLE_INPUT_WAIT_MOUSE_MOVE \
	LINK_FUNCTION(CONSOLE_INPUT_WAIT_MOUSE_MOVE)\
	FUNCTION_HEADER__CONSOLE_INPUT_WAIT_MOUSE_MOVE \
	{\
		LOCALMACRO__CMT_CONSOLE__INPUT_WAIT_MOUSE_MOVE_CONTENT();\
	}\
	\
	LINK_FUNCTION(console_input_wait_mouse_move)\
	FUNCTION_HEADER__console_input_wait_mouse_move \
	{\
		CONSOLE_INPUT_WAIT_MOUSE_MOVE((struct S_CONSOLE *)(PTR)__this__);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
