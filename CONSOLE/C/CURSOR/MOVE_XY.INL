#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__CONSOLE_CURSOR_MOVE_XY \
	void\
		CONSOLE_CURSOR_MOVE_XY(\
			struct S_CONSOLE *const THIS, int X_VALUE, int Y_VALUE\
		)
#define FUNCTION_HEADER__console_cursor_move_xy \
	void\
		console_cursor_move_xy(\
			struct s_console *const __this__, int X_VALUE, int Y_VALUE\
		)
#else /* K&R */
#define FUNCTION_HEADER__CONSOLE_CURSOR_MOVE_XY \
	CONSOLE_CURSOR_MOVE_XY(THIS, X_VALUE, Y_VALUE)\
	struct S_CONSOLE	*const THIS;\
	int					X_VALUE;\
	int					Y_VALUE;
#define FUNCTION_HEADER__console_cursor_move_xy \
	console_cursor_move_xy(__this__, X_VALUE, Y_VALUE)\
	struct s_console	*const __this__;\
	int					X_VALUE;\
	int					Y_VALUE;
#endif /* !KNR_STYLE */

#define LOCALFUNCTION__CONSOLE_CURSOR_MOVE_XY \
	LINK_FUNCTION(CONSOLE_CURSOR_MOVE_XY)\
	FUNCTION_HEADER__CONSOLE_CURSOR_MOVE_XY \
	{\
		LOCALMACRO__CMT_CONSOLE__CURSOR_MOVE_XY_CONTENT(X_VALUE, Y_VALUE);\
	}\
	\
	LINK_FUNCTION(console_cursor_move_xy)\
	FUNCTION_HEADER__console_cursor_move_xy \
	{\
		CONSOLE_CURSOR_MOVE_XY(\
			(struct S_CONSOLE *)(PTR)__this__, \
			X_VALUE, \
			Y_VALUE\
		);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
