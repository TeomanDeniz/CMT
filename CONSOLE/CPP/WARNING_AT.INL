#ifndef CONSOLE_HPP
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_HPP */

#define LOCALFUNCTION__CMT_CONSOLE_CPP__WARNING_AT \
	LINK_FUNCTION(CMT_CONSOLE_CPP__WARNING_AT)\
	cmt::CONSOLE\
		*cmt::CONSOLE::WARNING_AT(\
			const char *STRING_VALUE, \
			const char *THE_FILE_VALUE, \
			unsigned int THE_LINE\
		)\
	{\
		cmt::CONSOLE	*const THIS = this;\
		\
		CONSOLE_WARNING_AT(\
			THIS->CMT__METHOD__STATE(), \
			const_cast<char *>(STRING_VALUE), \
			const_cast<char *>(THE_FILE_VALUE), \
			THE_LINE\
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
