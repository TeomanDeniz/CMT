#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__CONSOLE_X \
	void\
		CONSOLE_X(struct S_CONSOLE *const THIS, int X_VALUE)
#define FUNCTION_HEADER__console_x \
	void\
		console_x(struct s_console *const __this__, int X_VALUE)
#else /* K&R */
#define FUNCTION_HEADER__CONSOLE_X \
	CONSOLE_X(THIS, X_VALUE)\
	struct S_CONSOLE	*const THIS;\
	int					X_VALUE;
#define FUNCTION_HEADER__console_x \
	console_x(__this__, X_VALUE)\
	struct s_console	*const __this__;\
	int					X_VALUE;
#endif /* !KNR_STYLE */

#define LOCALFUNCTION__CONSOLE_X \
	LINK_FUNCTION(CONSOLE_X)\
	FUNCTION_HEADER__CONSOLE_X \
	{\
		LOCALMACRO__CMT_CONSOLE__X_CONTENT(X_VALUE);\
	}\
	\
	LINK_FUNCTION(console_x)\
	FUNCTION_HEADER__console_x \
	{\
		CONSOLE_X((struct S_CONSOLE *)(PTR)__this__, X_VALUE);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
