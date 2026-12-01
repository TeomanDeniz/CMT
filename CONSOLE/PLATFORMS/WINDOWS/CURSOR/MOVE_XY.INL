#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

#define LOCALMACRO__CMT_CONSOLE__CURSOR_MOVE_XY_CONTENT(\
	___X_VALUE___, ___Y_VALUE___\
) \
	do\
	{\
		struct S_COORD	COORDINATES;\
		long			TARGET_X = \
			(long)THIS->GET.CURSOR.X + (long)(___X_VALUE___);\
		long			TARGET_Y = \
			(long)THIS->GET.CURSOR.Y + (long)(___Y_VALUE___);\
		\
		if (TARGET_X < (long)0)\
			TARGET_X = (long)0;\
		\
		if (TARGET_Y < (long)0)\
			TARGET_Y = (long)0;\
		\
		if (TARGET_X >= (long)THIS->GET.WIDTH)\
			TARGET_X = (long)THIS->GET.WIDTH - (long)1;\
		\
		if (TARGET_Y >= (long)THIS->GET.HEIGHT)\
			TARGET_Y = (long)THIS->GET.HEIGHT - (long)1;\
		\
		COORDINATES.X = (short)TARGET_X;\
		COORDINATES.Y = (short)TARGET_Y;\
		\
		if (KERNEL32.SetConsoleCursorPosition(THIS->_OUT_HANDLE, COORDINATES))\
		{\
			OBJECT__INITIALIZE (THIS->GET.CURSOR.X, int) = (int)TARGET_X;\
			OBJECT__INITIALIZE (THIS->GET.CURSOR.Y, int) = (int)TARGET_Y;\
		}\
	}\
	while (0)

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
