#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */

#ifndef KNR_STYLE /* STANDARD C */
#define FUNCTION_HEADER__CONSOLE_PRINT \
	void\
		CONSOLE_PRINT(\
			struct S_CONSOLE *const THIS, const char *FORMAT, VA_ARGS\
		)\
	VA_DECLARE
#define FUNCTION_HEADER__console_print \
	void\
		console_print(\
			struct s_console *const __this__, const char *FORMAT, va_args\
		)\
	va_declare
#define FUNCTION_HEADER__CONSOLE_VPRINT \
	void\
		CONSOLE_VPRINT(\
			struct S_CONSOLE *const THIS, \
			const char *FORMAT, \
			VA_LIST ARGUMENTS\
		)
#define FUNCTION_HEADER__console_vprint \
	void\
		console_vprint(\
			struct s_console *const __this__, \
			const char *FORMAT, \
			va_list ARGUMENTS\
		)
#else /* K&R */
#define FUNCTION_HEADER__CONSOLE_PRINT \
	CONSOLE_PRINT(THIS, FORMAT, VA_ARGS)\
	struct S_CONSOLE	*const THIS;\
	const char			*FORMAT;\
	VA_DECLARE
#define FUNCTION_HEADER__console_print \
	console_print(__this__, FORMAT, va_args)\
	struct s_console	*const __this__;\
	const char			*FORMAT;\
	va_declare
#define FUNCTION_HEADER__CONSOLE_VPRINT \
	CONSOLE_VPRINT(THIS, FORMAT, ARGUMENTS)\
	struct S_CONSOLE	*const THIS;\
	const char			*FORMAT;\
	VA_LIST				ARGUMENTS;
#define FUNCTION_HEADER__console_vprint \
	console_vprint(__this__, FORMAT, ARGUMENTS)\
	struct s_console	*const __this__;\
	const char			*FORMAT;\
	va_list				ARGUMENTS;
#endif /* !KNR_STYLE */

/*
 * THE CONTENT IS IN CONSOLE_VPRINT. THE OTHERS ONLY START THE ARGUMENT LIST
 * AND HAND IT OVER (A VARIADIC FUNCTION CAN NOT FORWARD ITS "...").
 */
#define LOCALFUNCTION__CONSOLE_PRINT \
	LINK_FUNCTION(CONSOLE_VPRINT)\
	FUNCTION_HEADER__CONSOLE_VPRINT \
	{\
		LOCALMACRO__CMT_CONSOLE__VPRINT_CONTENT(FORMAT);\
	}\
	\
	LINK_FUNCTION(console_vprint)\
	FUNCTION_HEADER__console_vprint \
	{\
		CONSOLE_VPRINT((struct S_CONSOLE *)(PTR)__this__, FORMAT, ARGUMENTS);\
	}\
	\
	LINK_FUNCTION(CONSOLE_PRINT)\
	FUNCTION_HEADER__CONSOLE_PRINT \
	{\
		VA_LIST	ARGUMENTS;\
		\
		VA_BEGIN(ARGUMENTS, FORMAT);\
		CONSOLE_VPRINT(THIS, FORMAT, ARGUMENTS);\
		VA_END(ARGUMENTS);\
	}\
	\
	LINK_FUNCTION(console_print)\
	FUNCTION_HEADER__console_print \
	{\
		VA_LIST	ARGUMENTS;\
		\
		VA_BEGIN(ARGUMENTS, FORMAT);\
		CONSOLE_VPRINT((struct S_CONSOLE *)(PTR)__this__, FORMAT, ARGUMENTS);\
		VA_END(ARGUMENTS);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
