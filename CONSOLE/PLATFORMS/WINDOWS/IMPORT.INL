#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

#define LOCALMACRO__CMT_CONSOLE__IMPORT_CONTENT(___DATA___) \
	do\
	{\
		struct S_CONSOLE_SNAPSHOT		*SNAPSHOT = \
			(struct S_CONSOLE_SNAPSHOT *)(___DATA___);\
		struct S_CONSOLE_CURSOR_INFO	CURSOR_INFO;\
		struct S_COORD					ORIGIN;\
		unsigned long					WRITTEN;\
		unsigned long					CELLS;\
		unsigned long					TEXT_BYTES;\
		unsigned long					ROOM;\
		char							*TEXT;\
		unsigned short					*ATTRIBUTES;\
		\
		if (!SNAPSHOT)\
			break ;\
		\
		if (SNAPSHOT->MAGIC != LOCALMACRO__CMT_CONSOLE__SNAPSHOT_MAGIC)\
			break ;\
		\
		if (SNAPSHOT->VERSION != LOCALMACRO__CMT_CONSOLE__SNAPSHOT_VERSION)\
			break ;\
		\
		CELLS = SNAPSHOT->WIDTH * SNAPSHOT->HEIGHT;\
		TEXT_BYTES = (CELLS + (unsigned long)1) & ~(unsigned long)1;\
		TEXT = (char *)(SNAPSHOT + 1);\
		ATTRIBUTES = (unsigned short *)(TEXT + TEXT_BYTES);\
		ROOM = \
			(unsigned long)THIS->GET.WIDTH * (unsigned long)THIS->GET.HEIGHT;\
		\
		if (SNAPSHOT->WIDTH == (unsigned long)THIS->GET.WIDTH)\
		{\
			if (CELLS > ROOM)\
				CELLS = ROOM;\
			\
			ORIGIN.X = 0;\
			ORIGIN.Y = 0;\
			KERNEL32.WriteConsoleOutputCharacterA(\
				THIS->_OUT_HANDLE, TEXT, CELLS, ORIGIN, &WRITTEN\
			);\
			KERNEL32.WriteConsoleOutputAttribute(\
				THIS->_OUT_HANDLE, ATTRIBUTES, CELLS, ORIGIN, &WRITTEN\
			);\
		}\
		else\
		{\
			unsigned long		ROW;\
			unsigned long		SPAN = SNAPSHOT->WIDTH;\
			const unsigned long	ROWS = (SNAPSHOT->HEIGHT > THIS->GET.HEIGHT)\
				? (unsigned long)THIS->GET.HEIGHT\
				: SNAPSHOT->HEIGHT;\
			\
			if (SPAN > (unsigned long)THIS->GET.WIDTH)\
				SPAN = (unsigned long)THIS->GET.WIDTH;\
			\
			for (ROW = (unsigned long)0; ROW < ROWS; ++ROW)\
			{\
				ORIGIN.X = 0;\
				ORIGIN.Y = (short)ROW;\
				KERNEL32.WriteConsoleOutputCharacterA(\
					THIS->_OUT_HANDLE, \
					TEXT + (ROW * SNAPSHOT->WIDTH), \
					SPAN,\
					ORIGIN, \
					&WRITTEN\
				);\
				KERNEL32.WriteConsoleOutputAttribute(\
					THIS->_OUT_HANDLE, \
					ATTRIBUTES + (ROW * SNAPSHOT->WIDTH), \
					SPAN,\
					ORIGIN, \
					&WRITTEN\
				);\
			}\
		}\
		\
		if (SNAPSHOT->CURSOR_SIZE)\
			CURSOR_INFO.SIZE = SNAPSHOT->CURSOR_SIZE;\
		else\
			CURSOR_INFO.SIZE = (unsigned long)25;\
		\
		if (SNAPSHOT->CURSOR_VISIBLE)\
			CURSOR_INFO.VISIBLE = TRUE;\
		else\
			CURSOR_INFO.VISIBLE = FALSE;\
		\
		KERNEL32.SetConsoleCursorInfo(THIS->_OUT_HANDLE, &CURSOR_INFO);\
		OBJECT__INITIALIZE (THIS->GET.CURSOR.SIZE, unsigned long) = \
			CURSOR_INFO.SIZE;\
		OBJECT__INITIALIZE (THIS->GET.CURSOR.VISIBLE, BOOLEAN) = \
			(BOOLEAN)CURSOR_INFO.VISIBLE;\
		OBJECT__INITIALIZE (THIS->GET.DEFAULT_COLOR, unsigned int) = \
			(unsigned int)SNAPSHOT->DEFAULT_COLOR;\
		LOCALMACRO__CMT_CONSOLE__PLACE(\
			"xy", \
			(int)SNAPSHOT->CURSOR_X, \
			(int)SNAPSHOT->CURSOR_Y\
		);\
		OBJECT__INITIALIZE (THIS->GET.CURSOR.COLOR, unsigned int) = \
			SNAPSHOT->COLOR;\
		\
		KERNEL32.SetConsoleTextAttribute(\
			THIS->_OUT_HANDLE,\
			(unsigned short)(\
				((unsigned short)(\
					((unsigned int)SNAPSHOT->COLOR >> 4) & 0X0F\
				) << 4) | \
				(unsigned short)((unsigned int)SNAPSHOT->COLOR & 0X0F)\
			)\
		);\
		OBJECT__INITIALIZE (THIS->GET.COLOR, unsigned int) = \
			(unsigned int)SNAPSHOT->COLOR;\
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
