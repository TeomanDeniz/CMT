#ifndef CONSOLE_HPP
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_HPP */

#define LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_COLORED_STRING \
	LINK_FUNCTION(CMT_CONSOLE_CPP__PUT_COLORED_STRING)\
	cmt::CONSOLE\
		*cmt::CONSOLE::T_PUT_COLORED::STRING(\
			const char *STRING_VALUE, \
			unsigned int COLOR_VALUE, \
			unsigned int X, \
			unsigned int Y\
		)\
	{\
		cmt::CONSOLE	*const THIS = CMT__VALUE__OWNER;\
		\
		CONSOLE_PUT_COLORED_STRING(\
			THIS->CMT__METHOD__STATE(), \
			const_cast<char *>(STRING_VALUE), \
			COLOR_VALUE, \
			X, \
			Y\
		);\
		return (THIS);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
