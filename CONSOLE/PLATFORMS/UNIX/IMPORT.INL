#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

/******************************************************************************\
|* PUT A SNAPSHOT BACK. A SNAPSHOT FROM A DIFFERENT SIZE IS COPIED ROW BY ROW *|
|* INTO THE TOP LEFT CORNER, CLIPPED; CELLS IT DOES NOT COVER STAY AS THEY    *|
|* ARE. THEN THE WHOLE SCREEN IS REPAINTED AND THE CURSOR RESTORED.           *|
\******************************************************************************/

#define LOCALMACRO__CMT_CONSOLE__IMPORT_CONTENT(___DATA___) \
	do\
	{\
		struct S_CONSOLE_SNAPSHOT	*SNAPSHOT = \
			(struct S_CONSOLE_SNAPSHOT *)(___DATA___);\
		const unsigned char			*GLYPHS;\
		const unsigned char			*ATTRIBUTES;\
		unsigned long				ROW;\
		unsigned long				COLUMN;\
		unsigned long				ROWS;\
		unsigned long				SPAN;\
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
		LOCALMACRO__CMT_CONSOLE__ENTER_AT();\
		GLYPHS = (const unsigned char *)(SNAPSHOT + 1);\
		ATTRIBUTES = \
			GLYPHS + ((SNAPSHOT->WIDTH * SNAPSHOT->HEIGHT) * (unsigned long)4);\
		\
		if (SNAPSHOT->HEIGHT < (unsigned long)THIS->_CELLS_H)\
			ROWS = SNAPSHOT->HEIGHT;\
		else\
			ROWS = (unsigned long)THIS->_CELLS_H;\
		\
		if (SNAPSHOT->WIDTH < (unsigned long)THIS->_CELLS_W)\
			SPAN = SNAPSHOT->WIDTH;\
		else\
			SPAN = (unsigned long)THIS->_CELLS_W;\
		\
		for (ROW = (unsigned long)0; THIS->_CELLS && (ROW < ROWS); ++ROW)\
		{\
			for (COLUMN = (unsigned long)0; COLUMN < SPAN; ++COLUMN)\
			{\
				const unsigned long	FROM = (ROW * SNAPSHOT->WIDTH) + COLUMN;\
				const unsigned long	TO = \
					(ROW * (unsigned long)THIS->_CELLS_W) + COLUMN;\
				\
				((unsigned long *)THIS->_CELLS)[TO] = (\
					(unsigned long)GLYPHS[(FROM * 4) + 0] | \
					((unsigned long)GLYPHS[(FROM * 4) + 1] << 8) | \
					((unsigned long)GLYPHS[(FROM * 4) + 2] << 16) | \
					((unsigned long)GLYPHS[(FROM * 4) + 3] << 24)\
				);\
				((unsigned char *)THIS->_ATTRS)[TO] = ATTRIBUTES[FROM];\
			}\
		}\
		\
		LOCALMACRO__CMT_CONSOLE__BATCH_BEGIN();\
		LOCALMACRO__CMT_CONSOLE__REDRAW();\
		OBJECT__INITIALIZE (THIS->GET.DEFAULT_COLOR, unsigned int) = \
			(unsigned int)SNAPSHOT->DEFAULT_COLOR;\
		\
		if (SNAPSHOT->CURSOR_SIZE)\
		{\
			CONSOLE_CURSOR_SIZE(\
				THIS, \
				SNAPSHOT->CURSOR_SIZE\
			);\
		}\
		else\
			CONSOLE_CURSOR_SIZE(THIS, (unsigned long)25);\
		\
		if (SNAPSHOT->CURSOR_VISIBLE)\
			CONSOLE_CURSOR_SHOW(THIS, TRUE);\
		else\
			CONSOLE_CURSOR_SHOW(THIS, FALSE);\
		\
		CONSOLE_CURSOR_XY(\
			THIS, \
			(unsigned int)SNAPSHOT->CURSOR_X, (unsigned int)SNAPSHOT->CURSOR_Y\
		);\
		CONSOLE_CURSOR_COLOR(\
			THIS, \
			(unsigned int)SNAPSHOT->COLOR\
		);\
		OBJECT__INITIALIZE (THIS->GET.COLOR, unsigned int) = \
			(unsigned int)SNAPSHOT->COLOR;\
		LOCALMACRO__CMT_CONSOLE__BATCH_END();\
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
