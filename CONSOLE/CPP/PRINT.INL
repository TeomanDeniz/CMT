#ifndef CONSOLE_HPP
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_HPP */

/* VARIADIC: BOTH SPELLINGS HAND THEIR LIST TO CONSOLE_VPRINT */
#define LOCALFUNCTION__CMT_CONSOLE_CPP__PRINT \
	LINK_FUNCTION(CMT_CONSOLE_CPP__PRINT)\
	cmt::CONSOLE\
		*cmt::CONSOLE::PRINT(const char *FORMAT, VA_ARGS)\
	VA_DECLARE\
	{\
		VA_LIST	ARGUMENTS;\
		\
		VA_BEGIN(ARGUMENTS, FORMAT);\
		CONSOLE_VPRINT(CMT__METHOD__STATE(), FORMAT, ARGUMENTS);\
		VA_END(ARGUMENTS);\
		return (this);\
	}\
	\
	LINK_FUNCTION(CMT_CONSOLE_CPP__print)\
	cmt::CONSOLE\
		*cmt::CONSOLE::print(const char *FORMAT, VA_ARGS)\
	VA_DECLARE\
	{\
		VA_LIST	ARGUMENTS;\
		\
		VA_BEGIN(ARGUMENTS, FORMAT);\
		CONSOLE_VPRINT(CMT__METHOD__STATE(), FORMAT, ARGUMENTS);\
		VA_END(ARGUMENTS);\
		return (this);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
