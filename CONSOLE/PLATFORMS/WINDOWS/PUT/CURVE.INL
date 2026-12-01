#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

#define LOCALMACRO__CMT_CONSOLE__PUT_CURVE_CONTENT(\
	___CHARACTER___, \
	___START_X___, \
	___START_Y___, \
	___END_X___, \
	___END_Y___, \
	___CURVE_START___, \
	___CURVE_END___\
) \
	LOCALMACRO__CMT_CONSOLE__PUT_COLORED_CURVE_CONTENT(\
		___CHARACTER___, \
		(unsigned int)(THIS->GET.CURSOR.COLOR), \
		___START_X___, \
		___START_Y___, \
		___END_X___, \
		___END_Y___, \
		___CURVE_START___, \
		___CURVE_END___\
	)

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
