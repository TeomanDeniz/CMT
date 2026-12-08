#ifndef CONSOLE_HPP
#ifndef CONSOLE_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_H */
#endif /* !CONSOLE_HPP */

#define LOCALMACRO__CMT_CONSOLE__WARNING_CONTENT(___STRING___) \
	do\
	{\
		LOCALMACRO__CMT_CONSOLE__ENTER();\
		LOCALMACRO__CMT_CONSOLE__BATCH_BEGIN();\
		\
		if (THIS->HIGHLIGHTER)\
		{\
			LOCALMACRO__CMT_CONSOLE__ENTER();\
			OBJECT__INITIALIZE (THIS->GET.CURSOR.COLOR, unsigned int) = 0XD;\
			LOCALMACRO__CMT_CONSOLE__SETTLE();\
			CONSOLE_LOG(THIS, (char *)" WARNING");\
			LOCALMACRO__CMT_CONSOLE__ENTER();\
			OBJECT__INITIALIZE (THIS->GET.CURSOR.COLOR, unsigned int) = \
				THIS->GET.CURSOR.DEFAULT_COLOR;\
			LOCALMACRO__CMT_CONSOLE__SETTLE();\
			CONSOLE_LOG(THIS, (char *)": ");\
			LOCALMACRO__CMT_CONSOLE__ENTER();\
			OBJECT__INITIALIZE (THIS->GET.CURSOR.COLOR, unsigned int) = 0XF;\
			LOCALMACRO__CMT_CONSOLE__SETTLE();\
			CONSOLE_LOG(THIS, (char *)(___STRING___));\
			LOCALMACRO__CMT_CONSOLE__ENTER();\
			OBJECT__INITIALIZE (THIS->GET.CURSOR.COLOR, unsigned int) = \
				THIS->GET.CURSOR.DEFAULT_COLOR;\
			LOCALMACRO__CMT_CONSOLE__SETTLE();\
		}\
		else\
		{\
			CONSOLE_LOG(THIS, (char *)" WARNING: ");\
			CONSOLE_LOG(THIS, (char *)(___STRING___));\
		}\
		\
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
