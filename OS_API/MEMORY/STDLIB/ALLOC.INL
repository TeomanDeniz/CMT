#ifndef MEMORY_H
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !MEMORY_H */

#ifndef KNR_STYLE /* ANSI C */
#define FUNCTION_HEADER__ALLOC \
	PTR	ALLOC(REGISTER LET SIZE)
#else /* K&R */
#define FUNCTION_HEADER__ALLOC \
	PTR	ALLOC(SIZE) \
	REGISTER LET	SIZE;
#endif /* !KNR_STYLE */

#define LOCALFUNCTION__ALLOC \
	FUNCTION_HEADER__ALLOC \
	{\
		const PTR	RESULT = malloc(SIZE + ALIGN_UP(sizeof(LET)));\
		PTR			USER_PTR;\
		\
		if (!RESULT)\
			return ((PTR)0);\
		\
		(*((LET *)RESULT)) = SIZE;\
		USER_PTR = (PTR)(((BYTE *)RESULT) + ALIGN_UP(sizeof(LET)));\
		\
		if (G_HEAP_COUNT >= G_HEAP_CAPACITY)\
		{\
			LET	NEW_CAP;\
			PTR	*NEW_PTRS;\
			\
			if (G_HEAP_CAPACITY == (LET)0)\
				NEW_CAP = (LET)64;\
			else\
				NEW_CAP = (G_HEAP_CAPACITY * (LET)2);\
			\
			NEW_PTRS = (PTR *)realloc(\
				(PTR)G_HEAP_PTRS,\
				(size_t)(NEW_CAP * sizeof(PTR))\
			);\
			\
			if (NEW_PTRS)\
			{\
				G_HEAP_PTRS = NEW_PTRS;\
				G_HEAP_CAPACITY = NEW_CAP;\
			}\
		}\
		\
		if (G_HEAP_COUNT < G_HEAP_CAPACITY)\
		{\
			G_HEAP_PTRS[G_HEAP_COUNT] = USER_PTR;\
			G_HEAP_COUNT += 1;\
		}\
		\
		return (USER_PTR);\
	}

#define LOCALDESTRUCTOR__MEMORY_GARBAGE_COLLECTOR \
	do\
	{\
		REGISTER LET	INDEX;\
		\
		for (INDEX = 0; INDEX < G_HEAP_COUNT; INDEX++)\
		{\
			if (G_HEAP_PTRS[INDEX])\
			{\
				free(\
					(PTR)(\
						((BYTE *)G_HEAP_PTRS[INDEX]) - ALIGN_UP(sizeof(LET))\
					)\
				);\
			}\
		}\
		\
		free((PTR)G_HEAP_PTRS);\
		G_HEAP_PTRS = (PTR *)0;\
		G_HEAP_COUNT = (LET)0;\
		G_HEAP_CAPACITY = (LET)0;\
	}\
	while (0);

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
