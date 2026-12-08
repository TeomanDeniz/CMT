#ifndef CONSOLE_HPP
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_HPP */

#define LOCALFUNCTION__CMT_CONSOLE_CPP__CONSTRUCTOR \
	LINK_FUNCTION(CMT_CONSOLE_CPP__CONSTRUCTOR)\
	cmt::CONSOLE::CONSOLE(void) :\
		CMT__VALUE__STATE(), \
		PUT(this), \
		put(PUT), \
		CURSOR(this), \
		cursor(CURSOR), \
		EVENT(CMT__METHOD__STATE()), \
		event(EVENT), \
		INPUT(this), \
		input(INPUT), \
		GET(this), \
		get(GET), \
		HIGHLIGHTER(CMT__METHOD__STATE()->HIGHLIGHTER), \
		highlighter(CMT__METHOD__STATE()->HIGHLIGHTER)\
	{\
		CONSOLE_INIT(CMT__METHOD__STATE());\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
