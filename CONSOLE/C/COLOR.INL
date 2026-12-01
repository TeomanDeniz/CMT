#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__CONSOLE_COLOR \
	void\
		CONSOLE_COLOR(struct S_CONSOLE *const THIS, unsigned int COLOR_VALUE)
#define FUNCTION_HEADER__console_color \
	void\
		console_color(\
			struct s_console *const __this__, unsigned int COLOR_VALUE\
		)
#else /* K&R */
#define FUNCTION_HEADER__CONSOLE_COLOR \
	CONSOLE_COLOR(THIS, COLOR_VALUE)\
	struct S_CONSOLE	*const THIS;\
	unsigned int		COLOR_VALUE;
#define FUNCTION_HEADER__console_color \
	console_color(__this__, COLOR_VALUE)\
	struct s_console	*const __this__;\
	unsigned int		COLOR_VALUE;
#endif /* !KNR_STYLE */

#define LOCALFUNCTION__CONSOLE_COLOR \
	FUNCTION_HEADER__CONSOLE_COLOR \
	{\
		LOCALMACRO__CMT_CONSOLE__COLOR_CONTENT(COLOR_VALUE);\
	}\
	\
	FUNCTION_HEADER__console_color \
	{\
		union U_CONSOLE_STORAGE	*const __THIS_CONVERTER__ = \
			(union U_CONSOLE_STORAGE *)(PTR)__this__;\
		struct S_CONSOLE		*const THIS = &__THIS_CONVERTER__->UPPER;\
		\
		LOCALMACRO__CMT_CONSOLE__COLOR_CONTENT(COLOR_VALUE);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
