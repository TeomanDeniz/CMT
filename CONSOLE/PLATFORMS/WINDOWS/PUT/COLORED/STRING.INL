#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

#define LOCALMACRO__CMT_CONSOLE__PUT_COLORED_STRING_CONTENT(\
	___STRING___, ___COLOR_VALUE___, ___X___, ___Y___\
) \
	do\
	{\
		struct S_COORD			COORDINATES;\
		unsigned long			WRITTEN;\
		unsigned long			LENGTH;\
		const unsigned short	ATTRIBUTE = \
			LOCALMACRO__CMT_CONSOLE__ATTRIBUTE(___COLOR_VALUE___);\
		\
		LENGTH = (unsigned long)0;\
		\
		while ((___STRING___)[LENGTH] != 0)\
			++LENGTH;\
		\
		if (((___X___) < THIS->GET.WIDTH) && ((___Y___) < THIS->GET.HEIGHT))\
		{\
			if (((___X___) + LENGTH) > THIS->GET.WIDTH)\
				LENGTH = THIS->GET.WIDTH - (___X___);\
			\
			COORDINATES.X = (short)(___X___);\
			COORDINATES.Y = (short)(___Y___);\
			KERNEL32.WriteConsoleOutputCharacterA(\
				THIS->_OUT_HANDLE, \
				(___STRING___), \
				LENGTH, \
				COORDINATES, \
				&WRITTEN\
			);\
			KERNEL32.FillConsoleOutputAttribute(\
				THIS->_OUT_HANDLE, ATTRIBUTE, LENGTH, COORDINATES, &WRITTEN\
			);\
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
