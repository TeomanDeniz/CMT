#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

#define LOCALMACRO__CMT_CONSOLE__GET_LINE_CONTENT(\
	___START_X___, ___START_Y___, ___END_X___, ___END_Y___, ___RESULT___\
) \
	do\
	{\
		unsigned long		COUNT;\
		unsigned long		READ;\
		struct S_COORD		ORIGIN;\
		PTR					BLOCK;\
		const unsigned long	SPAN = (unsigned long)THIS->GET.WIDTH;\
		const unsigned long	ROOM = SPAN * (unsigned long)THIS->GET.HEIGHT;\
		unsigned long		FROM = (\
			((unsigned long)(___START_Y___) * SPAN) + \
			(unsigned long)(___START_X___)\
		);\
		unsigned long		TO = (\
			((unsigned long)(___END_Y___) * SPAN) + \
			(unsigned long)(___END_X___)\
		);\
		\
		(___RESULT___) = (char *)0;\
		\
		if (TO < FROM)\
		{\
			const unsigned long	SWAP = FROM;\
			\
			FROM = TO;\
			TO = SWAP;\
		}\
		\
		if (FROM >= ROOM)\
			break ;\
		\
		if (TO >= ROOM)\
			TO = ROOM - (unsigned long)1;\
		\
		COUNT = (TO - FROM) + (unsigned long)1;\
		LOCALMACRO__CMT_CONSOLE__SCRATCH(BLOCK, COUNT + (unsigned long)1);\
		\
		if (!BLOCK)\
			break ;\
		\
		ORIGIN.X = (short)(FROM % SPAN);\
		ORIGIN.Y = (short)(FROM / SPAN);\
		READ = (unsigned long)0;\
		KERNEL32.ReadConsoleOutputCharacterA(\
			THIS->_OUT_HANDLE, (char *)BLOCK, COUNT, ORIGIN, &READ\
		);\
		((char *)BLOCK)[READ] = (char)0;\
		(___RESULT___) = (char *)BLOCK;\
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
