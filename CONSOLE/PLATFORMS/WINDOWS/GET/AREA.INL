#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

#define LOCALMACRO__CMT_CONSOLE__GET_AREA_CONTENT(\
	___START_X___, ___START_Y___, ___END_X___, ___END_Y___, ___RESULT___\
) \
	do\
	{\
		long			LEFT = (long)(___START_X___);\
		long			RIGHT = (long)(___END_X___);\
		long			TOP = (long)(___START_Y___);\
		long			BOTTOM = (long)(___END_Y___);\
		long			ROW;\
		unsigned long	COLUMNS;\
		unsigned long	ROWS;\
		unsigned long	STRIDE;\
		char			**TABLE;\
		char			*TEXT;\
		PTR				BLOCK;\
		\
		(___RESULT___) = (char **)0;\
		LOCALMACRO__CMT_CONSOLE__SWAP(LEFT, RIGHT);\
		LOCALMACRO__CMT_CONSOLE__SWAP(TOP, BOTTOM);\
		\
		if (RIGHT >= (long)THIS->GET.WIDTH)\
			RIGHT = (long)THIS->GET.WIDTH - (long)1;\
		\
		if (BOTTOM >= (long)THIS->GET.HEIGHT)\
			BOTTOM = (long)THIS->GET.HEIGHT - (long)1;\
		\
		if ((LEFT > RIGHT) || (TOP > BOTTOM))\
			break ;\
		\
		COLUMNS = (unsigned long)((RIGHT - LEFT) + (long)1);\
		ROWS = (unsigned long)((BOTTOM - TOP) + (long)1);\
		STRIDE = COLUMNS + (unsigned long)1;\
		LOCALMACRO__CMT_CONSOLE__SCRATCH(\
			BLOCK, \
			((ROWS + (unsigned long)1) * sizeof(char *)) + (ROWS * STRIDE)\
		);\
		\
		if (!BLOCK)\
			break ;\
		\
		TABLE = (char **)BLOCK;\
		TEXT = (char *)(TABLE + (ROWS + (unsigned long)1));\
		\
		for (ROW = (long)0; ROW < (long)ROWS; ++ROW)\
		{\
			struct S_COORD	ORIGIN;\
			unsigned long	READ = (unsigned long)0;\
			\
			ORIGIN.X = (short)LEFT;\
			ORIGIN.Y = (short)(TOP + ROW);\
			KERNEL32.ReadConsoleOutputCharacterA(\
				THIS->_OUT_HANDLE, \
				TEXT + ((unsigned long)ROW * STRIDE), \
				COLUMNS, \
				ORIGIN, \
				&READ\
			);\
			TEXT[((unsigned long)ROW * STRIDE) + READ] = (char)0;\
			TABLE[ROW] = TEXT + ((unsigned long)ROW * STRIDE);\
		}\
		\
		TABLE[ROWS] = (char *)0;\
		(___RESULT___) = TABLE;\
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
