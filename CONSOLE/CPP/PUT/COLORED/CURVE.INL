#ifndef CONSOLE_HPP
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_HPP */

#define LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_COLORED_CURVE \
	cmt::CONSOLE\
		*cmt::CONSOLE::PUT::COLORED::CURVE(\
			char CHARACTER,\
			unsigned int COLOR_VALUE,\
			unsigned int START_X,\
			unsigned int START_Y,\
			unsigned int END_X,\
			unsigned int END_Y,\
			float CURVE_START,\
			float CURVE_END\
		)\
	{\
		cmt::CONSOLE	*THIS = LOCALMACRO__CMT_CONSOLE_CPP__OWNER(this);\
		\
		LOCALMACRO__CMT_CONSOLE__PUT_COLORED_CURVE_CONTENT(\
			CHARACTER, \
			COLOR_VALUE, \
			START_X, \
			START_Y, \
			END_X, \
			END_Y, \
			CURVE_START, \
			CURVE_END\
		);\
		\
		return (THIS);\
	}\
	\
	cmt::console\
		*cmt::console::put::colored::curve(\
			char CHARACTER,\
			unsigned int COLOR_VALUE,\
			unsigned int START_X,\
			unsigned int START_Y,\
			unsigned int END_X,\
			unsigned int END_Y,\
			float CURVE_START,\
			float CURVE_END\
		)\
	{\
		cmt::console	*SELF = LOCALMACRO__CMT_CONSOLE_CPP__OWNER(this);\
		\
		LOCALMACRO__CMT_CONSOLE_CPP__UPPER(SELF)->PUT.COLORED.CURVE(\
			CHARACTER,\
			COLOR_VALUE,\
			START_X,\
			START_Y,\
			END_X,\
			END_Y,\
			CURVE_START,\
			CURVE_END\
		);\
		\
		return (SELF);\
	}

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
