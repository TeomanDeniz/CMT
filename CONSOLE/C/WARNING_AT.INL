#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__CONSOLE_WARNING_AT \
	void\
		CONSOLE_WARNING_AT(\
			struct S_CONSOLE *const THIS, \
			char *STRING, \
			char *THE_FILE, \
			unsigned int THE_LINE\
		)
#define FUNCTION_HEADER__console_warning_at \
	void\
		console_warning_at(\
			struct s_console *const __this__, \
			char *STRING, \
			char *THE_FILE, \
			unsigned int THE_LINE\
		)
#else /* K&R */
#define FUNCTION_HEADER__CONSOLE_WARNING_AT \
	CONSOLE_WARNING_AT(THIS, STRING, THE_FILE, THE_LINE)\
	struct S_CONSOLE	*const THIS;\
	char				*STRING;\
	char				*THE_FILE;\
	unsigned int		THE_LINE;
#define FUNCTION_HEADER__console_warning_at \
	console_warning_at(__this__, STRING, THE_FILE, THE_LINE)\
	struct s_console	*const __this__;\
	char				*STRING;\
	char				*THE_FILE;\
	unsigned int		THE_LINE;
#endif /* !KNR_STYLE */

#define LOCALFUNCTION__CONSOLE_WARNING_AT \
	FUNCTION_HEADER__CONSOLE_WARNING_AT \
	{\
		LOCALMACRO__CMT_CONSOLE__WARNING_AT_CONTENT(STRING, THE_FILE, THE_LINE);\
	}\
	\
	FUNCTION_HEADER__console_warning_at \
	{\
		union U_CONSOLE_STORAGE	*const __THIS_CONVERTER__ = \
			(union U_CONSOLE_STORAGE *)(PTR)__this__;\
		struct S_CONSOLE		*const THIS = &__THIS_CONVERTER__->UPPER;\
		\
		LOCALMACRO__CMT_CONSOLE__WARNING_AT_CONTENT(STRING, THE_FILE, THE_LINE);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
