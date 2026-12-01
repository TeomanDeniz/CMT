#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__CONSOLE_GET_AREA \
	char\
		**CONSOLE_GET_AREA(\
			struct S_CONSOLE *const THIS, \
			unsigned int START_X, \
			unsigned int START_Y, \
			unsigned int END_X, \
			unsigned int END_Y\
		)
#define FUNCTION_HEADER__console_get_area \
	char\
		**console_get_area(\
			struct s_console *const __this__, \
			unsigned int START_X, \
			unsigned int START_Y, \
			unsigned int END_X, \
			unsigned int END_Y\
		)
#else /* K&R */
#define FUNCTION_HEADER__CONSOLE_GET_AREA \
	char\
		**CONSOLE_GET_AREA(THIS, START_X, START_Y, END_X, END_Y)\
		struct S_CONSOLE	*const THIS;\
		unsigned int		START_X;\
		unsigned int		START_Y;\
		unsigned int		END_X;\
		unsigned int		END_Y;
#define FUNCTION_HEADER__console_get_area \
	char\
		**console_get_area(__this__, START_X, START_Y, END_X, END_Y)\
		struct s_console	*const __this__;\
		unsigned int		START_X;\
		unsigned int		START_Y;\
		unsigned int		END_X;\
		unsigned int		END_Y;
#endif /* !KNR_STYLE */

#define LOCALFUNCTION__CONSOLE_GET_AREA \
	FUNCTION_HEADER__CONSOLE_GET_AREA \
	{\
		char	**RESULT;\
		\
		LOCALMACRO__CMT_CONSOLE__GET_AREA_CONTENT(\
			START_X, START_Y, END_X, END_Y, RESULT\
		);\
		\
		return (RESULT);\
	}\
	\
	FUNCTION_HEADER__console_get_area \
	{\
		union U_CONSOLE_STORAGE	*const __THIS_CONVERTER__ = \
			(union U_CONSOLE_STORAGE *)(PTR)__this__;\
		struct S_CONSOLE		*const THIS = &__THIS_CONVERTER__->UPPER;\
		\
		char	**RESULT;\
		\
		LOCALMACRO__CMT_CONSOLE__GET_AREA_CONTENT(\
			START_X, START_Y, END_X, END_Y, RESULT\
		);\
		\
		return (RESULT);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
