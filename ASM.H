/******************************************************************************\
# H - ASM                                        #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2024/02/27 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - Apache2.0 :: Update - 2026/12/10 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                   ASM                                    |*|
|*|__________________________________________________________________________|*|
|*|                                                                          |*|
|*| THIS HEADER PROVIDES A UNIFIED MACRO LAYER THAT LETS YOU WRITE INLINE    |*|
|*| ASSEMBLY WITH MINIMAL COMPILER-SPECIFIC BOILERPLATE.                     |*|
|*|                                                                          |*|
|*| THE SYSTEM:                                                              |*|
|*| - DETECTS COMPILER ASM SUPPORT                                           |*|
|*| - DETECTS ARCHITECTURE: 16-BIT / 32-BIT / 64-BIT                         |*|
|*| - DETECTS BACKEND SYNTAX: AT&T, INTEL, OR MSVC INLINE ASM                |*|
|*| - DEFINES STABLE MACRO KEYWORDS SO YOUR ASM BLOCKS STAY PORTABLE         |*|
|*|                                                                          |*|
|*| THIS ALLOWS YOU TO CREATE SECTIONS (FUNCTIONS) THAT ARE ENTIRELY BUILT   |*|
|*| WITH ASSEMBLY CODE, USING A SINGLE STANDARD SYNTAX, ACROSS COMPILERS.    |*|
|*|                                                                          |*|
|*| IF INLINE ASSEMBLY DOESN'T SUPPORTED BY YOUR COMPILER, WORRY NOT.        |*|
|*| THIS SYSTEM WILL ENSURE YOUR PROGRAM SUPPORTS IT.                        |*|
|*|                                                                          |*|
|*| WHAT THIS SYSTEM DOES:                                                   |*|
|*| :.., ENSURES YOUR INLINE ASM CAN COMPILE ACROSS:                         |*|
|*| :  :                                                                     |*|
|*| :  :.., GCC / CLANG (AT&T SYNTAX)                                        |*|
|*| :  :                                                                     |*|
|*| :  :.., ICC (AT&T OR INTEL DEPENDING ON BUILD)                           |*|
|*| :  :                                                                     |*|
|*| :  :.., MSVC (__ASM{} INTEL SYNTAX)                                      |*|
|*| :                                                                        |*|
|*| :.., PROVIDES STABLE NAMES FOR REGISTERS THAT CHANGE SIZE ACROSS         |*|
|*| :    ARCHITECTURES                                                       |*|
|*| :                                                                        |*|
|*| :.., ALLOWS MACRO-STYLE 8/16/32/64-BIT OPS WITHOUT MANUAL SYNTAX         |*|
|*| :    BRANCHING                                                           |*|
|*| :                                                                        |*|
|*| :.., PROVIDES UNIFIED MEMORY ADDRESSING PATTERNS                         |*|
|*| :                                                                        |*|
|*| :.., ENABLES PLATFORM-INDEPENDENT SECTION CREATION FOR ASM ENTRY POINTS  |*|
|*|                                                                          |*|
|*| ######################################################################## |*|
|*| #           COMPILE-TIME MODULE SELECTION SYSTEM (IMPORTANT)           # |*|
|*| ######################################################################## |*|
|*| #                                                                      # |*|
|*| # THIS MODULE USES A COMPILE-TIME INCLUSION MODEL TO REDUCE BUILD COST # |*|
|*| # AND ALLOW SELECTIVE OPCODE FEATURE ACTIVATION.                       # |*|
|*| #                                                                      # |*|
|*| # INSTEAD OF COMPILING THE FULL INSTRUCTION SET, THE SYSTEM USES       # |*|
|*| # MACRO-GATED FEATURE FLAGS:                                           # |*|
|*| #                                                                      # |*|
|*| #   v [C LANGUAGE]                                                     # |*|
|*| #  1|                                                                  # |*|
|*| #  2| #define INCL_CMT_ASM_ADD                                         # |*|
|*| #  3|                                                                  # |*|
|*| #  4| #define INCL_CMT_ASM_OP                                          # |*|
|*| #  5| #define INCL_CMT_ASM_DISABLE_AUTO_DOWNGRADER                     # |*|
|*| #  6|                                                                  # |*|
|*| #  7| #include <CMT/ASM.H>                                             # |*|
|*| #  8|                                                                  # |*|
|*| #  9| ...                                                              # |*|
|*| # 10|                                                                  # |*|
|*| #                                                                      # |*|
|*| # OR                                                                   # |*|
|*| #                                                                      # |*|
|*| #   v [C LANGUAGE]                                                     # |*|
|*| #  1|                                                                  # |*|
|*| #  2| #define INCL_CMT_ASM_ADD                                         # |*|
|*| #  3| #define INCL_CMT_ASM_OTHERS                                      # |*|
|*| #  4|                                                                  # |*|
|*| #  5| #define INCL_CMT_ASM_INLINE                                      # |*|
|*| #  6| #define INCL_CMT_ASM_SIZEOF                                      # |*|
|*| #  7|                                                                  # |*|
|*| #  8| #include <CMT/ASM.H>                                             # |*|
|*| #  9|                                                                  # |*|
|*| # 10| ...                                                              # |*|
|*| # 11|                                                                  # |*|
|*| #                                                                      # |*|
|*| # EACH FEATURE GROUP IS GUARDED BY NESTED PREPROCESSOR SWITCHES:       # |*|
|*| #                                                                      # |*|
|*| #  v [C LANGUAGE]                                                      # |*|
|*| # 1|                                                                   # |*|
|*| # 2| #ifdef INCL_CMT_ASM_ADD                                           # |*|
|*| # 3| #include "INTEL/ADD.INL"                                          # |*|
|*| # 4| #endif                                                            # |*|
|*| # 5|                                                                   # |*|
|*| #                      _____                                           # |*|
|*| # IN DIRECT INCLUDE OF ASM.H, IT IS GOING TO INCLUDE EVERYTHING        # |*|
|*| # AUTOMATICALLY. WE ARE NOT SUGGESTING TO DIRECTLY INCLUDE ASM.H       # |*|
|*| # WITHOUT MACRO-GATED FEATURE FLAGS.                       ^^^^^       # |*|
|*| #                                                                      # |*|
|*| # O THE GOAL OF THIS PURPOSE IS:                                       # |*|
|*| # :                                                                    # |*|
|*| # :.., MINIMIZE COMPILE-TIME OVERHEAD BY EXCLUDING UNUSED INSTRUCTION  # |*|
|*| # :  : SETS                                                            # |*|
|*| # :                                                                    # |*|
|*| # :.., ALLOW PER-PROJECT OPCODE SURFACE SELECTION                      # |*|
|*| # :                                                                    # |*|
|*| # :.., PREVENT UNNECESSARY TEMPLATE / MACRO EXPANSION ACROSS FULL ISA  # |*|
|*| # :                                                                    # |*|
|*| # :.., ENABLE MODULAR ISA SLICING (ADD / JMP / MOV / ETC.)             # |*|
|*| #                                                                      # |*|
|*| # THE COMMAND-SPECIFIC FLAGS EXIST IN THE CPU DOCUMENTATIONS AT THE    # |*|
|*| # BOTTOM OF THIS MODULE'S DOCUMENTATION.                               # |*|
|*| #       _____                                                          # |*|
|*| # O FOR ASM.H-SPECIFIC FLAGS, THE AVAILABLE OPTIONS ARE:               # |*|
|*| # :   _______________                                                  # |*|
|*| # :.., INCL_CMT_ASM_OP: INCLUDES OPCODE DEFINITIONS FOR COMMANDS       # |*|
|*| # :  : (EXAMPLE: _MOV_RAX_RBX)                                         # |*|
|*| # :             ^^^^^^^^^^^^                                           # |*|
|*| # :    ___________________                                             # |*|
|*| # :.., INCL_CMT_ASM_SIZEOF: INCLUDES SIZEOF VALUES FOR OPCODE          # |*|
|*| # :  : SEQUENCES (EXAMPLE: SIZEOF_MOV_RAX_RBX)                         # |*|
|*| # :                        ^^^^^^^^^^^^^^^^^^                          # |*|
|*| # :    ___________________                                             # |*|
|*| # :.., INCL_CMT_ASM_INLINE: INCLUDES INLINE ASSEMBLY SYNTAX VERSIONS   # |*|
|*| # :  : OF COMMANDS (EXAMPLE: MOV_RAX_RBX)                              # |*|
|*| # :                          ^^^^^^^^^^^                               # |*|
|*| # :    ____________________________________                            # |*|
|*| # :.., INCL_CMT_ASM_DISABLE_AUTO_DOWNGRADER: DISABLES THE AUTOMATIC    # |*|
|*| #    : DOWNGRADING SYSTEM (E.G., RAX BECOMES EAX AUTOMATICALLY)        # |*|
|*| #                                ^^^         ^^^                       # |*|
|*| #            _______________  ___________________                      # |*|
|*| # IF NONE OF INCL_CMT_ASM_OP, INCL_CMT_ASM_SIZEOF, OR                  # |*|
|*| # INCL_CMT_ASM_INLINE ARE DEFINED, ALL THREE ARE ENABLED AUTOMATICALLY # |*|
|*| # ^^^^^^^^^^^^^^^^^^^                                                  # |*|
|*| ######################################################################## |*|
|*|__________________________________________________________________________|*|
|*                                                                            *|
\******************************************************************************/

/*############################################################################*\
|*#                                 CONTENTS                                 #*|
|*############################################################################*|
|* __________________________________________________________________________ *|
|*| CONTENT                                                       | DOC LINE |*|
|*|===============================================================|==========|*|
|*| #define SECTION(RETURN_TYPE, NAME, ARGUMENTS)                 | 166      |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define STATIC_SECTION(RETURN_TYPE, NAME, ARGUMENTS)          | 192      |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)             | 218      |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define STATIC_SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)      | 252      |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define END                                                   | 287      |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define SYMBOL(OBJECT)                                        | 307      |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS                  | 329      |*|
|*|_______________________________________________________________|__________|*|
|*                                                                            *|
|*                                ...........                                 *|
|* ...............................: SECTION :................................ *|
|* :                              '''''''''''                               : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define SECTION(RETURN_TYPE, NAME, ARGUMENTS)                       : *|
|* : 3|                                                                     : *|
|* :                                                                        : *|
|* : CREATE A LINKABLE SECTION (FUNCTION) IN ASSEMBLY CODE.                 : *|
|* :                                                                        : *|
|* : ONLY WORKS IN ASNI C AND DOES NOTHING IN K&R C.                        : *|
|* :   ___________                                                          : *|
|* : # RETURN_TYPE: THE RETURN TYPE OF YOUR FUNCTION                        : *|
|* :   ____                                                                 : *|
|* : # NAME: NAME OF YOUR FUNCTION                                          : *|
|* :   _________                                                            : *|
|* : # ARGUMENTS: ARGUMENTS TO YOUR FUNCTION.                               : *|
|* :                                                                        : *|
|* : EXAMPLE:                                                               : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| SECTION(void, test, (int a, char b))                                : *|
|* : 3|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
|*                             ..................                             *|
|* ............................: STATIC_SECTION :............................ *|
|* :                           ''''''''''''''''''                           : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define STATIC_SECTION(RETURN_TYPE, NAME, ARGUMENTS)                : *|
|* : 3|                                                                     : *|
|* :                                                                        : *|
|* : CREATE A UNLINKABLE STATIC SECTION (FUNCTION) IN ASSEMBLY CODE.        : *|
|* :                                                                        : *|
|* : ONLY WORKS IN ASNI C AND DOES NOTHING IN K&R C.                        : *|
|* :   ___________                                                          : *|
|* : # RETURN_TYPE: THE RETURN TYPE OF YOUR FUNCTION                        : *|
|* :   ____                                                                 : *|
|* : # NAME: NAME OF YOUR FUNCTION                                          : *|
|* :   _________                                                            : *|
|* : # ARGUMENTS: ARGUMENTS TO YOUR FUNCTION.                               : *|
|* :                                                                        : *|
|* : EXAMPLE:                                                               : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| STATIC_SECTION(void, test, (int a, char b))                         : *|
|* : 3|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
|*                              ...............                               *|
|* .............................: SECTION_KNR :.............................. *|
|* :                            '''''''''''''''                             : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)                   : *|
|* : 3|                                                                     : *|
|* :         _______                                                        : *|
|* : SAME AS SECTION BUT YOU HAVE TO WRITE YOUR ARGUMENTS IN K&R SYNTAX.    : *|
|* :                                                                        : *|
|* : ONLY WORKS IN K&R C AND DOES NOTHING IN ANSI C.                        : *|
|* :   ___________                                                          : *|
|* : # RETURN_TYPE: THE RETURN TYPE OF YOUR FUNCTION                        : *|
|* :   ____                                                                 : *|
|* : # NAME: NAME OF YOUR FUNCTION                                          : *|
|* :   _________                                                            : *|
|* : # ARGUMENTS: ARGUMENTS TO YOUR FUNCTION.                               : *|
|* :                                                                        : *|
|* : EXAMPLES:                                                              : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| SECTION_KNR(void, test, (a, b) int a; char b;)                      : *|
|* : 3|                                                                     : *|
|* :                                                                        : *|
|* : YOU CAN ALSO USE BOTH ANSI AND K&R SECTION CREATION AT THE SAME TIME:  : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| SECTION(void, test, (int a, char b))                                : *|
|* : 3| SECTION_KNR(void, test, (a, b) int a; char b;)                      : *|
|* : 4|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
|*                           ......................                           *|
|* ..........................: STATIC_SECTION_KNR :.......................... *|
|* :                         ''''''''''''''''''''''                         : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define STATIC_SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)            : *|
|* : 3|                                                                     : *|
|* :         ______________                                                 : *|
|* : SAME AS STATIC_SECTION BUT YOU HAVE TO WRITE YOUR ARGUMENTS IN K&R     : *|
|* : SYNTAX.                                                                : *|
|* :                                                                        : *|
|* : ONLY WORKS IN K&R C AND DOES NOTHING IN ANSI C.                        : *|
|* :   ___________                                                          : *|
|* : # RETURN_TYPE: THE RETURN TYPE OF YOUR FUNCTION                        : *|
|* :   ____                                                                 : *|
|* : # NAME: NAME OF YOUR FUNCTION                                          : *|
|* :   _________                                                            : *|
|* : # ARGUMENTS: ARGUMENTS TO YOUR FUNCTION.                               : *|
|* :                                                                        : *|
|* : EXAMPLES:                                                              : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| STATIC_SECTION_KNR(void, test, (a, b) int a; char b;)               : *|
|* : 3|                                                                     : *|
|* :                                                                        : *|
|* : YOU CAN ALSO USE BOTH ANSI AND K&R SECTION CREATION AT THE SAME TIME:  : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| STATIC_SECTION(void, test, (int a, char b))                         : *|
|* : 3| STATIC_SECTION_KNR(void, test, (a, b) int a; char b;)               : *|
|* : 4|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
|*                                  .......                                   *|
|* .................................: END :.................................. *|
|* :                                '''''''                                 : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define END                                                         : *|
|* : 3|                                                                     : *|
|* :                                                                        : *|
|* : END OF YOUR SECTION.                                                   : *|
|* :                                                                        : *|
|* : EXAMPLES:                                                              : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| SECTION(void, test, (int a, char b))                                : *|
|* : 3| . . .                                                               : *|
|* : 4| END                                                                 : *|
|* : 5|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
|*                                 .........                                  *|
|* ................................: SYBOL :................................. *|
|* :                               '''''''''                                : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define SYBOL(OBJECT)                                               : *|
|* : 3|                                                                     : *|
|* :     ________                                                           : *|
|* : USE SYMBOL() WHEN PASSING THE ADDRESS OF A LINKABLE OBJECT, SUCH AS A  : *|
|* : FUNCTION OR VARIABLE, TO ASSEMBLY CODE.                                : *|
|* :                                                                        : *|
|* : EXAMPLES:                                                              : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| SECTION(void, test, (int a, char b))                                : *|
|* : 3|     MOVABS_RAX_(SYBOL(test)) // RAX is now holding test's pointer   : *|
|* : 4|     . . .                                                           : *|
|* : 5| END                                                                 : *|
|* : 6|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
|*                  ........................................                  *|
|* .................: CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS :................. *|
|* :                ''''''''''''''''''''''''''''''''''''''''                : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS                        : *|
|* : 3|                                                                     : *|
|* :                                                                        : *|
|* : INDICATES THAT CMT'S SECTION SYSTEM CANNOT BE FULLY REALIZED USING     : *|
|* : INLINE ASSEMBLY IN THE CURRENT BUILD/CONFIGURATION.                    : *|
|* :                                                                        : *|
|* : SECTION SETUP MAY REQUIRE RUNTIME INITIALIZATION OR ALTERNATIVE CODE   : *|
|* : PATHS INSTEAD OF COMPILE-TIME PLACEMENT.                               : *|
|* :                                                                        : *|
|* : THIS IS A PURELY OPTIONAL SOLUTION FOR THE SECTION YOU CREATED IN YOUR : *|
|* : PROJECT.                                                               : *|
|* :                                                                        : *|
|* : IF YOU'RE ALREADY USING A MODERN COMPILER, YOU DON'T NEED TO TAKE ANY  : *|
|* : ADDITIONAL STEPS LIKE THIS.                                            : *|
|* :                                                                        : *|
|* : EXAMPLE:                                                               : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| #define INCL_CMT_ASM_INLINE                                        : *|
|* :  3| #define INCL_CMT_ASM_OTHERS                                        : *|
|* :  4| #define INCL_CMT_ASM_MOV                                           : *|
|* :  5| #include <CMT/ASM.H>                                               : *|
|* :  6|                                                                    : *|
|* :  7| SECTION (int, test, (void))                                        : *|
|* :  8|     MOV_EAX_(42)                                                   : *|
|* :  9|     RET                                                            : *|
|* : 10| END                                                                : *|
|* : 11|                                                                    : *|
|* : 12| int main()                                                         : *|
|* : 13| {                                                                  : *|
|* : 14| #ifdef CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS                        : *|
|* : 15|     ((void (*) (void))test)(); // RUN YOUR FUNCTION ONCE TO MAKE   : *|
|* : 16|                                // IT SET ITSELF UP                 : *|
|* : 17| #endif                                                             : *|
|* : 18|     printf("%d\n", test());                                        : *|
|* : 19|     return (0);                                                    : *|
|* : 20| }                                                                  : *|
|* : 21|                                                                    : *|
|* :........................................................................: *|
|*    __________                                                              *|
|*  _| EXAMPLES |___________________________________________________________  *|
|* | '""""""""""'                                                           | *|
|* |  v [C LANGUAGE]                                                        | *|
|* | 1|                                                                     | *|
|* | 2| SECTION(void *, random_example, ())                                 | *|
|* | 3|     MOV_RAX_RBX // mov rax, rbx                                     | *|
|* | 4|     ADD_RAX_(1) // add rax, 1                                       | *|
|* | 5|     RET         // ret                                              | *|
|* | 6| END                                                                 | *|
|* | 7|                                                                     | *|
|* |                                                                        | *|
|* | EXAMPLE - BYTE COPY ROUTINE                                            | *|
|* |                                                                        | *|
|* |  v [C LANGUAGE]                                                        | *|
|* | 1|                                                                     | *|
|* | 2| SECTION(int, is_zero, (int x))                                      | *|
|* | 3|     XOR_EAX_EAX  // xor eax, eax                                    | *|
|* | 4|     TEST_EDI_EDI // test edi, edi                                   | *|
|* | 5|     SETE_AL      // sete al                                         | *|
|* | 6|     RET          // ret                                             | *|
|* | 7| END                                                                 | *|
|* | 8|                                                                     | *|
|* |                                                                        | *|
|* |   v [C LANGUAGE]                                                       | *|
|* |  1|                                                                    | *|
|* |  2| SECTION(int, add_with_temp, (int a, int b))                        | *|
|* |  3| SECTION_KNR(int, add_with_temp, (a, b) int a; int b;)              | *|
|* |  4|     PUSH_RBX    // push rbx                                        | *|
|* |  5|     MOV_EBX_EDI // mov ebx, edi                                    | *|
|* |  6|     ADD_EBX_ESI // add ebx, esi                                    | *|
|* |  7|     MOV_EAX_EBX // mov eax, ebx                                    | *|
|* |  8|     POP_RBX     // pop ebx                                         | *|
|* |  9|     RET         // ret                                             | *|
|* | 10| END                                                                | *|
|* | 11|                                                                    | *|
|* |                                                                        | *|
|* |  v [C LANGUAGE]                                                        | *|
|* | 1|                                                                     | *|
|* | 2| SECTION (int, return_42, ())                                        | *|
|* | 3|     MOV_EAX_(42) // mov eax, 42                                     | *|
|* | 4|     RET          // ret                                             | *|
|* | 5| END                                                                 | *|
|* | 6|                                                                     | *|
|* |                                                                        | *|
|* |  v [C LANGUAGE]                                                        | *|
|* | 1|                                                                     | *|
|* | 2| SECTION (void, jump, (void *jump_address))                          | *|
|* | 3|     MOV_RAX_ARG1 // mov rax, (first_argument) (Cross OS & ABI)      | *|
|* | 4|     JMP_RAX      // jmp rax                                         | *|
|* | 5| END                                                                 | *|
|* | 6|                                                                     | *|
|* |                                                                        | *|
|* | OR IF YOU JUST NEED OP CODES:                                          | *|
|* |                                                                        | *|
|* |   v [C LANGUAGE]                                                       | *|
|* |  1|                                                                    | *|
|* |  2| register int INDEX = 0;                                            | *|
|* |  3| char         __OP__[                                               | *|
|* |  4|     SIZEOF_MOV_RAX_RBX + SIZEOF_ADD_RAX_ + SIZEOF_RET              | *|
|* |  5| ];                                                                 | *|
|* |  6|                                                                    | *|
|* |  7| _MOV_RAX_RBX                                                       | *|
|* |  8| _ADD_RAX_(1)                                                       | *|
|* |  9| _RET                                                               | *|
|* | 10|                                                                    | *|
|* | 11| void *(*func)() = MEM_EXECUTABLE_ALLOC(__OP__, INDEX);             | *|
|* | 12|                                                                    | *|
|* | 13| func();                                                            | *|
|* | 14|                                                                    | *|
|* | 15| MEM_EXECUTABLE_FREE(func);                                         | *|
|* | 16|                                                                    | *|
|* |                                                                        | *|
|* |   v [C LANGUAGE]                                                       | *|
|* |  1|                                                                    | *|
|* |  2| SECTION (void, test, (int input))                                  | *|
|* |  3|     CMP_ARG1_(1)                             // cmp (arg1), 1      | *|
|* |  4|     JE_SHORT_(SIZEOF_MOV_RAX_ + SIZEOF_JMP_) // je layer_50        | *|
|* |  5|     MOV_RAX_(42)                             // mov rax, 42        | *|
|* |  6|     JMP_SHORT_(SIZEOF_MOV_RAX_)              // jmp layer_end      | *|
|* |  7|     // layer_50:                             // layer_50:          | *|
|* |  8|     MOV_RAX_(50)                             // mov rax, 50        | *|
|* |  9|     // layer_end:                            // layer_end:         | *|
|* | 10|     RET                                      // ret                | *|
|* | 11| END                                                                | *|
|* | 12|                                                                    | *|
|* |________________________________________________________________________| *|
|*                                                                            *|
\******************************************************************************/

/* @@@@@@@@@@@@@@@@@@@@@ TODO | PLEASE IGNORE THIS PART @@@@@@@@@@@@@@@@@@@@@ *\

Since, creating the main syntax in MSVC (Intel) style, I don't have to do
anything much.

Example look:

MOV (RAX, RBX) // mov rax, rbx

||| OP CODE STYLE

#define RAX 0
#define RCX 1
#define RDX 2
#define RBX 3
#define RSP 4
#define RBP 5
#define RSI 6
#define RDI 7

#define MOV(_A_, _B_) (0XC0 | ((_B_) << 3) | (_A_))

||| GNU - AT&T STYLE

#define MOV_RAX_RBX "movq %rbx, %rax"

#define MOV(_A_, _B_) MOV_##_A_##_##_B_

|||

Still planning PTR

\* @@@@@@@@@@@@@@@@@@@@@ TODO | PLEASE IGNORE THIS PART @@@@@@@@@@@@@@@@@@@@@ */

#ifndef ASM_H
#define ASM_H 202612 /* VERSION */
#endif /* !ASM_H */

/* *********************** [v] TI CGT CCS (PUSH) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_push
#pragma CHECK_MISRA("-1.1")
/****** """"""""""""""^^^""
 * THIS FILE USES COMPILER EXTENSIONS: __has_attribute, __has_include, __asm__
 */
#pragma CHECK_MISRA("-2.1")
/****** """"""""""""""^^^""
 * THIS FILE HAS INLINE ASSEMBLY
 */
#pragma CHECK_MISRA("-2.2")
/****** """"""""""""""^^^""
 * THE END OF FILE TREATMENT USES "//"
 */
#pragma CHECK_MISRA("-5.1")
/****** """"""""""""""^^^""
 * SOME NAMES ARE LONGER THAN 31 CHARACTERS:
 * CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS, LOCALMACRO__ASM_FILLING_CONDITION,
 * INCL_CMT_ASM_DISABLE_AUTO_DOWNGRADER
 */
#pragma CHECK_MISRA("-8.5")
/****** """"""""""""""^^^""
 * THIS HEADER-ONLY MODULE DEFINES ITS OBJECTS HERE
 */
#pragma CHECK_MISRA("-14.4")
/****** """"""""""""""^^^^""
 * THIS FILE USES goto
 */
#pragma CHECK_MISRA("-19.1")
/****** """"""""""""""^^^^""
 * SOME #include LINES COME AFTER CODE
 */
#pragma CHECK_MISRA("-19.4")
/****** """"""""""""""^^^^""
 * SOME MACROS EXPAND TO KEYWORDS, NAMES OR STATEMENTS
 */
#pragma CHECK_MISRA("-19.6")
/****** """"""""""""""^^^^""
 * THIS FILE USES #undef
 */
#pragma CHECK_MISRA("-19.7")
/****** """"""""""""""^^^^""
 * THIS FILE HAS FUNCTION-LIKE MACROS
 */
#pragma CHECK_MISRA("-19.10")
/****** """"""""""""""^^^^^""
 * SOME MACRO PARAMETERS ARE NOT IN PARENTHESES
 */
#pragma CHECK_MISRA("-19.11")
/****** """"""""""""""^^^^^""
 * SOME #if LINES TEST MACROS THAT MAY NOT BE DEFINED
 */
#pragma CHECK_MISRA("-19.13")
/****** """"""""""""""^^^^^""
 * THIS FILE USES THE # / ## OPERATORS
 */
#pragma CHECK_MISRA("-19.15")
/****** """"""""""""""^^^^^""
 * THIS FILE IS MEANT TO BE INCLUDED MORE THAN ONCE
 */
#pragma CHECK_MISRA("-20.1")
/****** """"""""""""""^^^^""
 * THIS FILE DEFINES NAMES THAT START WITH "_": __ASM__OP__,
 * __CMT__END_OF_FILE__, __ASM__IMM8__
 */
#endif /* __TI_COMPILER_VERSION__ */
/* *********************** [^] TI CGT CCS (PUSH) [^] ************************ */

#ifndef INCL_CMT_ASM_MOV
#ifndef INCL_CMT_ASM_MOV_PTR
#ifndef INCL_CMT_ASM_MOV_PTR_SEGMENT
#ifndef INCL_CMT_ASM_ADD
#ifndef INCL_CMT_ASM_ADD_PTR
#ifndef INCL_CMT_ASM_ADC
#ifndef INCL_CMT_ASM_ADC_PTR
#ifndef INCL_CMT_ASM_SUB
#ifndef INCL_CMT_ASM_SUB_PTR
#ifndef INCL_CMT_ASM_SBB
#ifndef INCL_CMT_ASM_SBB_PTR
#ifndef INCL_CMT_ASM_AND
#ifndef INCL_CMT_ASM_AND_PTR
#ifndef INCL_CMT_ASM_OR
#ifndef INCL_CMT_ASM_OR_PTR
#ifndef INCL_CMT_ASM_XOR
#ifndef INCL_CMT_ASM_XOR_PTR
#ifndef INCL_CMT_ASM_CMP
#ifndef INCL_CMT_ASM_CMP_PTR
#ifndef INCL_CMT_ASM_TEST
#ifndef INCL_CMT_ASM_TEST_PTR
#ifndef INCL_CMT_ASM_XCHG
#ifndef INCL_CMT_ASM_XCHG_PTR
#ifndef INCL_CMT_ASM_JMP
#ifndef INCL_CMT_ASM_MOVABS
#ifndef INCL_CMT_ASM_OTHERS
#ifndef INCL_CMT_ASM_PUSH
#ifndef INCL_CMT_ASM_POP
#ifndef INCL_CMT_ASM_MOV_ABI
#define INCL_CMT_ASM_MOV
#define INCL_CMT_ASM_MOV_PTR
#define INCL_CMT_ASM_MOV_PTR_SEGMENT
#define INCL_CMT_ASM_ADD
#define INCL_CMT_ASM_ADD_PTR
#define INCL_CMT_ASM_ADC
#define INCL_CMT_ASM_ADC_PTR
#define INCL_CMT_ASM_SUB
#define INCL_CMT_ASM_SUB_PTR
#define INCL_CMT_ASM_SBB
#define INCL_CMT_ASM_SBB_PTR
#define INCL_CMT_ASM_AND
#define INCL_CMT_ASM_AND_PTR
#define INCL_CMT_ASM_OR
#define INCL_CMT_ASM_OR_PTR
#define INCL_CMT_ASM_XOR
#define INCL_CMT_ASM_XOR_PTR
#define INCL_CMT_ASM_CMP
#define INCL_CMT_ASM_CMP_PTR
#define INCL_CMT_ASM_TEST
#define INCL_CMT_ASM_TEST_PTR
#define INCL_CMT_ASM_XCHG
#define INCL_CMT_ASM_XCHG_PTR
#define INCL_CMT_ASM_JMP
#define INCL_CMT_ASM_MOVABS
#define INCL_CMT_ASM_OTHERS
#define INCL_CMT_ASM_PUSH
#define INCL_CMT_ASM_POP
#define INCL_CMT_ASM_MOV_ABI
#endif /* !INCL_CMT_ASM_MOV_ABI */
#endif /* !INCL_CMT_ASM_POP */
#endif /* !INCL_CMT_ASM_PUSH */
#endif /* !INCL_CMT_ASM_OTHERS */
#endif /* !INCL_CMT_ASM_MOVABS */
#endif /* !INCL_CMT_ASM_JMP */
#endif /* !INCL_CMT_ASM_XCHG_PTR */
#endif /* !INCL_CMT_ASM_XCHG */
#endif /* !INCL_CMT_ASM_TEST_PTR */
#endif /* !INCL_CMT_ASM_TEST */
#endif /* !INCL_CMT_ASM_CMP_PTR */
#endif /* !INCL_CMT_ASM_CMP */
#endif /* !INCL_CMT_ASM_XOR_PTR */
#endif /* !INCL_CMT_ASM_XOR */
#endif /* !INCL_CMT_ASM_OR_PTR */
#endif /* !INCL_CMT_ASM_OR */
#endif /* !INCL_CMT_ASM_AND_PTR */
#endif /* !INCL_CMT_ASM_AND */
#endif /* !INCL_CMT_ASM_SBB_PTR */
#endif /* !INCL_CMT_ASM_SBB */
#endif /* !INCL_CMT_ASM_SUB_PTR */
#endif /* !INCL_CMT_ASM_SUB */
#endif /* !INCL_CMT_ASM_ADC_PTR */
#endif /* !INCL_CMT_ASM_ADC */
#endif /* !INCL_CMT_ASM_ADD_PTR */
#endif /* !INCL_CMT_ASM_ADD */
#endif /* !INCL_CMT_ASM_MOV_PTR_SEGMENT */
#endif /* !INCL_CMT_ASM_MOV_PTR */
#endif /* !INCL_CMT_ASM_MOV */

/* MOVABS IS DOWNGRADED TO MOV ON 16/32-BIT SYSTEMS, SO IT NEEDS MOV TOO */
#ifdef INCL_CMT_ASM_MOVABS
#ifndef INCL_CMT_ASM_MOV
#define INCL_CMT_ASM_MOV
#endif /* !INCL_CMT_ASM_MOV */
#endif /* INCL_CMT_ASM_MOVABS */

#ifdef INCL_CMT_ASM_MOV_ABI
#ifndef INCL_CMT_ASM_MOV_PTR
#define INCL_CMT_ASM_MOV_PTR
#endif /* !INCL_CMT_ASM_MOV_PTR */
#endif /* INCL_CMT_ASM_MOV_ABI */

#ifndef INCL_CMT_ASM_INLINE
#ifndef INCL_CMT_ASM_SIZEOF
#ifndef INCL_CMT_ASM_OP
#define INCL_CMT_ASM_OP
#define INCL_CMT_ASM_SIZEOF
#define INCL_CMT_ASM_INLINE
#endif /* !INCL_CMT_ASM_OP */
#endif /* !INCL_CMT_ASM_SIZEOF */
#endif /* !INCL_CMT_ASM_INLINE */

#ifndef CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS
#include "ASM/CAN_CMT_USE_INLINE_ASM_FOR_SECTIONS.INL"
#endif /* !CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS */

#ifndef INCL_CMT_ASM_OP
#ifdef CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS
#define INCL_CMT_ASM_OP
#endif /* CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS */
#endif /* !INCL_CMT_ASM_OP */

/* **************************** [v] INCLUDES [v] **************************** */
#include "ENVIRONMENTS/CPU.H"
/******* "^^^^^^^^^^^^^^^^^^"
 * #define __CPU_INTEL__
 * #define __CPU_ARM__
 * #define __CPU_POWERPC__
 */
#include "ENVIRONMENTS/KNR_STYLE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define KNR_STYLE
 * #define unsigned
 */
#include "ENVIRONMENTS/ARCHITECTURE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define __SYSTEM_64_BIT__
 * #define __SYSTEM_32_BIT__
 * #define __SYSTEM_16_BIT__
 */
#include "ATTRIBUTES/EXTERN_C.H"
/******* "^^^^^^^^^^^^^^^^^^^^^"
 * #define EXTERN_C_START
 * #define EXTERN_C_END
 */
#include "CHECK_FEATURE/INLINE_ASM.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define IS__INLINE_ASM__SUPPORTED
 * #define INLINE_ASM_TYPE__GNU
 * #define INLINE_ASM_TYPE__MSVC
 */
#include "LINKER.H"
/******* "^^^^^^^^"
 * #define LINK_LOCAL(NAME)
 * #define CMT_LINK_LOCAL_NOW
 * #define CMT_LINK_LOCAL_AT_MAIN
 */
/* **************************** [^] INCLUDES [^] **************************** */

#include "ASM/OP.INL"

#ifdef INCL_CMT_ASM_INLINE
#ifndef CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS

/* ********************** [v] INLINE_ASM_TYPE__GNU [v] ********************** */
#ifdef INLINE_ASM_TYPE__GNU
#define LOCALMACRO__GNU_STYLE
#else /* !INLINE_ASM_TYPE__GNU */
#ifdef INLINE_ASM_TYPE__GNU_EXTENDED
#define LOCALMACRO__GNU_STYLE
#endif /* INLINE_ASM_TYPE__GNU_EXTENDED */
#endif /* INLINE_ASM_TYPE__GNU */

#ifdef LOCALMACRO__GNU_STYLE
#undef LOCALMACRO__GNU_STYLE
/******************************************************************************\
|* NOTE: MANY GNU INSTRUCTIONS (MEMORY OPERANDS, IMMEDIATES, XCHG, PUSH IMM)  *|
|* ARE EMITTED AS RAW BYTES (.byte/.short/.long/.quad) SO THEY ARE EXACTLY AS *|
|* LONG AS THEIR SIZEOF_* VALUE. BECAUSE OF THAT, "gcc -m16" (.code16gcc) IS  *|
|* NOT SUPPORTED: IT LOOKS LIKE 32-BIT TO THE PREPROCESSOR, AND THE ASSEMBLER *|
|* CAN'T ADD THE 16-BIT 0X66/0X67 PREFIXES TO RAW BYTES. REAL 16-BIT TARGETS  *|
|* ARE FINE.                                                                  *|
\******************************************************************************/
#define LOCALMACRO_ATNT_SYNTAX_STRING
#define SYMBOL(__SYBOL__) __SYBOL__
#define CMT_ASM(EVERYTHING) EVERYTHING"\n\t"
#define _(X) #X
#define SECTION(RETURN_TYPE, NAME, ARGUMENTS) \
	EXTERN_C_START\
	extern RETURN_TYPE NAME ARGUMENTS __asm__(#NAME);\
	__asm__ (".text\n\t.global " #NAME "\n\t" #NAME ":\n\t"
#define STATIC_SECTION(RETURN_TYPE, NAME, ARGUMENTS) \
	EXTERN_C_START\
	extern static RETURN_TYPE NAME ARGUMENTS;\
	__asm__ (#NAME ":\n\t"
#define SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)
#define STATIC_SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)
#define END ); EXTERN_C_END

#ifdef __CPU_INTEL__
#include "ASM/INLINE_ASM/GNU/INTEL.INL"
#endif /* __CPU_INTEL__ */

#ifdef __CPU_ARM__
#include "ASM/INLINE_ASM/GNU/ARM.INL"
#endif /* __CPU_ARM__ */

#ifdef __CPU_POWERPC__
#include "ASM/INLINE_ASM/GNU/POWERPC.INL"
#endif /* __CPU_POWERPC__ */

#endif /* LOCALMACRO__GNU_STYLE */
/* ********************** [^] INLINE_ASM_TYPE__GNU [^] ********************** */

/* ********************* [v] INLINE_ASM_TYPE__MSVC [v] ********************** */
#ifdef INLINE_ASM_TYPE__MSVC

/* **************************** [v] INCLUDES [v] **************************** */
#include "KEYWORDS/TYPES.H"
/******* "^^^^^^^^^^^^^^^^"
 * typedef	PTR;
 * typedef	BYTE;
 */
/* **************************** [^] INCLUDES [^] **************************** */

#define SYMBOL(__SYBOL__) OFFSET __SYBOL__

#ifndef KNR_STYLE /* STANDARD C */
#define SECTION(RETURN_TYPE, NAME, ARGUMENTS) \
	EXTERN_C_START\
	__declspec(naked) RETURN_TYPE NAME ARGUMENTS\
	{\
		__asm {
#define STATIC_SECTION(RETURN_TYPE, NAME, ARGUMENTS) \
	EXTERN_C_START\
	__declspec(naked) static RETURN_TYPE NAME ARGUMENTS\
	{\
		__asm {
#define SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)
#define STATIC_SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)
#else /* K&R */
#define SECTION(RETURN_TYPE, NAME, ARGUMENTS)
#define STATIC_SECTION(RETURN_TYPE, NAME, ARGUMENTS)
#define SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS) \
	EXTERN_C_START\
	__declspec(naked) RETURN_TYPE NAME ARGUMENTS\
	{\
		__asm {
#define STATIC_SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS) \
	EXTERN_C_START\
	__declspec(naked) static RETURN_TYPE NAME ARGUMENTS\
	{\
		__asm {
#endif /* !KNR_STYLE */

#define END \
		}\
	}\
	EXTERN_C_END

#ifdef __CPU_INTEL__
#include "ASM/INLINE_ASM/MSVC/INTEL.INL"
#endif /* __CPU_INTEL__ */

#ifdef __CPU_ARM__
#include "ASM/INLINE_ASM/MSVC/ARM.INL"
#endif /* __CPU_ARM__ */
#endif /* INLINE_ASM_TYPE__MSVC */
/* ********************* [^] INLINE_ASM_TYPE__MSVC [^] ********************** */

#else /* CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS */

#ifndef OP_FORCED__ASM_H
#define OP_FORCED__ASM_H

#ifndef INCL_CMT_ASM_OP
#define INCL_CMT_ASM_OP
#endif /* !INCL_CMT_ASM_OP */

/* ************************* [v] CMT_ASM_TABLE [v] ************************** */

/******************************************************************************\
|* 16-BIT X86 REAL MODE (MS-DOS) WITHOUT INLINE ASSEMBLY: THE OP CODES BECOME *|
|* A STATIC BYTE TABLE AND THE SECTION FUNCTION CALLS IT THROUGH A FAR        *|
|* POINTER.                                                                   *|
|*                                                                            *|
|* NOTHING IS REWRITTEN AT RUN TIME, SO THERE IS NO SETUP CALL. (A SETUP CALL *|
|* LEFT IN YOUR CODE STILL WORKS, BUT IT RUNS THE SECTION FOR REAL.)          *|
|*                                                                            *|
|* A SECTION WRITTEN FOR THE SELF REWRITE BACKEND RUNS UNCHANGED:             *|
|* - THE TABLE STARTS WITH A HEADER THAT DROPS THE C FRAME OF THE FUNCTION,   *|
|*   SO YOUR CODE SEES A NEAR CALL IN EVERY MEMORY MODEL: [SP] = RETURN       *|
|*   ADDRESS, [SP + 2] = ARG1 (ARG1 = [BP + 4] AFTER PUSH_BP + MOV_BP_SP).    *|
|*   END WITH RET.                                                            *|
|* - RET LANDS ON A SMALL THUNK IN THE HEADER THAT JUMPS BACK TO THE CALLER,  *|
|*   SO AX AND DX:AX REACH THE CALLER UNTOUCHED.                              *|
|* - AX, BX, CX, DX, ES AND THE FLAGS MAY NOT BE THE CALLER'S VALUES WHEN     *|
|*   YOUR CODE STARTS. SI, DI, BP, DS AND SS ARE.                             *|
|* - THE FUNCTION NEEDS THE USUAL "PUSH BP / MOV BP, SP" FRAME (THE LOCAL     *|
|*   __GO__ FORCES ONE). DON'T LET THE COMPILER INLINE SECTION FUNCTIONS.     *|
|* - NOT REENTRANT: THE CALLER'S RETURN ADDRESS STAYS IN THE TABLE UNTIL RET. *|
|* - OPEN WATCOM PASSES ARGUMENTS IN REGISTERS BY DEFAULT: COMPILE WITH -ecc  *|
|*   SO THEY ARE ON THE STACK, WHERE THE ARG MACROS LOOK.                     *|
|* - SYMBOL() CAN'T BE USED: AN ADDRESS CAN'T BE SPLIT INTO BYTES AT COMPILE  *|
|*   TIME.                                                                    *|
|*                                                                            *|
|* #define CMT_ASM_REWRITE BEFORE THE INCLUDE TO USE THE SELF REWRITE         *|
|* BACKEND.                                                                   *|
\******************************************************************************/

/* **************************** [v] INCLUDES [v] **************************** */
#include "ENVIRONMENTS/PLATFORM.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^"
 * #define __PLATFORM_MSDOS__
 */
#include "ATTRIBUTES/FAR.H"
/******* "^^^^^^^^^^^^^^^^"
 * #define FAR
 * #define IS__FAR__SUPPORTED
 */
/* **************************** [^] INCLUDES [^] **************************** */

#ifndef CMT_ASM_TABLE
#ifndef CMT_ASM_REWRITE
#ifdef __CPU_INTEL__
#ifdef __SYSTEM_16_BIT__
#ifdef __PLATFORM_MSDOS__
#ifdef IS__FAR__SUPPORTED
#define CMT_ASM_TABLE
#endif /* IS__FAR__SUPPORTED */
#endif /* __PLATFORM_MSDOS__ */
#endif /* __SYSTEM_16_BIT__ */
#endif /* __CPU_INTEL__ */
#endif /* !CMT_ASM_REWRITE */
#endif /* !CMT_ASM_TABLE */

#ifdef CMT_ASM_TABLE

/* **************************** [v] INCLUDES [v] **************************** */
#include "KEYWORDS/TYPES.H"
/******* "^^^^^^^^^^^^^^^^"
 * typedef	BYTE;
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* EVERY OP CODE BECOMES ONE BYTE OF THE TABLE */
#ifndef SEAL_ASM_OP
#define SEAL_ASM_OP
#endif /* !SEAL_ASM_OP */

#undef __ASM__OP__
#define __ASM__OP__(OP_CODE) ((BYTE)(OP_CODE)),

/******************************************************************************\
|* THE HEADER (37 BYTES) RUNS BEFORE YOUR CODE:                               *|
|*                                                                            *|
|*   v [ASM]                                                                  *|
|*  0| POP AX                ; RETURN OFFSET INTO THE SECTION FUNCTION        *|
|*  1| POP DX                ; ITS CODE SEGMENT                               *|
|*  2| MOV SP, BP            ; DROP THE C FRAME OF THE SECTION FUNCTION       *|
|*  4| POP BP                                                                 *|
|*  5| POP AX                ; RETURN OFFSET INTO THE CALLER                  *|
|*  6| POP DX / NOP          ; FAR CODE MODELS: THE CALLER'S CODE SEGMENT     *|
|*  7| CALL 10               ; BX = OFFSET OF BYTE 10                         *|
|* 10| POP BX                                                                 *|
|* 11| MOV CS:[BX + 23], AX  ; KEEP THE CALLER'S RETURN ADDRESS (BYTE 33)     *|
|* 15| MOV CS:[BX + 25], DX                                                   *|
|* 19| LEA AX, [BX + 15]     ; YOUR RET GOES TO THE THUNK (BYTE 25) INSTEAD   *|
|* 22| PUSH AX                                                                *|
|* 23| JMP SHORT 37                                                           *|
|* 25| CALL 28               ; THUNK: BX = OFFSET OF BYTE 28                  *|
|* 28| POP BX                                                                 *|
|* 29| JMP FAR CS:[BX + 5]   ; BACK TO THE CALLER                             *|
|* 33| DW 0, 0               ; THE CALLER'S RETURN ADDRESS                    *|
|* 37| YOUR CODE                                                              *|
|*                                                                            *|
\******************************************************************************/
#define LOCALMACRO__ASM_TABLE_HEADER \
	0X58, 0X5A, 0X8B, 0XE5, 0X5D, 0X58, \
	(sizeof(int (*)()) == 4 ? 0X5A : 0X90), \
	0XE8, 0X00, 0X00, 0X5B, \
	0X2E, 0X89, 0X47, 0X17, 0X2E, 0X89, 0X57, 0X19, \
	0X8D, 0X47, 0X0F, 0X50, 0XEB, 0X0C, \
	0XE8, 0X00, 0X00, 0X5B, 0X2E, 0XFF, 0X6F, 0X05, \
	0X00, 0X00, 0X00, 0X00,

/******************************************************************************\
|* FAR CODE MEMORY MODELS: THE SECTION FUNCTION IS ALWAYS FAR, SO THE HEADER  *|
|* KNOWS WHAT IS ON THE STACK. (A COMPILER MAY MAKE A static FUNCTION NEAR ON *|
|* ITS OWN, AS OPEN WATCOM DOES.)                                             *|
\******************************************************************************/
#ifndef LOCALMACRO__ASM_TABLE_FAR_CODE
#ifdef M_I86MM /* MICROSOFT, WATCOM: MEDIUM */
#define LOCALMACRO__ASM_TABLE_FAR_CODE
#endif /* M_I86MM */
#endif /* !LOCALMACRO__ASM_TABLE_FAR_CODE */
#ifndef LOCALMACRO__ASM_TABLE_FAR_CODE
#ifdef M_I86LM /* MICROSOFT, WATCOM: LARGE */
#define LOCALMACRO__ASM_TABLE_FAR_CODE
#endif /* M_I86LM */
#endif /* !LOCALMACRO__ASM_TABLE_FAR_CODE */
#ifndef LOCALMACRO__ASM_TABLE_FAR_CODE
#ifdef M_I86HM /* MICROSOFT, WATCOM: HUGE */
#define LOCALMACRO__ASM_TABLE_FAR_CODE
#endif /* M_I86HM */
#endif /* !LOCALMACRO__ASM_TABLE_FAR_CODE */
#ifndef LOCALMACRO__ASM_TABLE_FAR_CODE
#ifdef __MEDIUM__ /* BORLAND, WATCOM: MEDIUM */
#define LOCALMACRO__ASM_TABLE_FAR_CODE
#endif /* __MEDIUM__ */
#endif /* !LOCALMACRO__ASM_TABLE_FAR_CODE */
#ifndef LOCALMACRO__ASM_TABLE_FAR_CODE
#ifdef __LARGE__ /* BORLAND, WATCOM: LARGE */
#define LOCALMACRO__ASM_TABLE_FAR_CODE
#endif /* __LARGE__ */
#endif /* !LOCALMACRO__ASM_TABLE_FAR_CODE */
#ifndef LOCALMACRO__ASM_TABLE_FAR_CODE
#ifdef __HUGE__ /* BORLAND, WATCOM: HUGE */
#define LOCALMACRO__ASM_TABLE_FAR_CODE
#endif /* __HUGE__ */
#endif /* !LOCALMACRO__ASM_TABLE_FAR_CODE */

#ifdef LOCALMACRO__ASM_TABLE_FAR_CODE
#undef LOCALMACRO__ASM_TABLE_FAR_CODE
#define LOCALMACRO__ASM_TABLE_DISTANCE FAR
#else /* !LOCALMACRO__ASM_TABLE_FAR_CODE */
#define LOCALMACRO__ASM_TABLE_DISTANCE
#endif /* LOCALMACRO__ASM_TABLE_FAR_CODE */

#define LOCALMACRO__SECTION_TABLE_START \
	{\
		auto char FAR	*__GO__;\
		static BYTE		__OP__[] = {\
			LOCALMACRO__ASM_TABLE_HEADER

#ifndef KNR_STYLE /* STANDARD C */
#define SECTION(RETURN_TYPE, NAME, ARGUMENTS) \
	EXTERN_C_START\
	RETURN_TYPE LOCALMACRO__ASM_TABLE_DISTANCE NAME ARGUMENTS \
	LOCALMACRO__SECTION_TABLE_START

#define STATIC_SECTION(RETURN_TYPE, NAME, ARGUMENTS) \
	EXTERN_C_START\
	static RETURN_TYPE LOCALMACRO__ASM_TABLE_DISTANCE NAME ARGUMENTS \
	LOCALMACRO__SECTION_TABLE_START
#define SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)
#define STATIC_SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)
#else /* K&R */
#define SECTION(RETURN_TYPE, NAME, ARGUMENTS)
#define STATIC_SECTION(RETURN_TYPE, NAME, ARGUMENTS)
#define SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS) \
	EXTERN_C_START\
	RETURN_TYPE LOCALMACRO__ASM_TABLE_DISTANCE NAME ARGUMENTS \
	LOCALMACRO__SECTION_TABLE_START
#define STATIC_SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS) \
	EXTERN_C_START\
	static RETURN_TYPE LOCALMACRO__ASM_TABLE_DISTANCE NAME ARGUMENTS \
	LOCALMACRO__SECTION_TABLE_START
#endif /* !KNR_STYLE */

/******************************************************************************\
|* THE FUNCTION NEVER COMES BACK FROM THIS CALL: THE THUNK RETURNS STRAIGHT   *|
|* TO THE CALLER, SO THE CALL CAN BE void FOR EVERY RETURN TYPE.              *|
\******************************************************************************/
#define END \
			0X00\
		};\
		\
		__GO__ = (char FAR *)__OP__;\
		(*(void (FAR *)())__GO__)();\
	}\
	EXTERN_C_END

#ifndef INCL_CMT_ASM_MOV_PTR
#define INCL_CMT_ASM_MOV_PTR
#include "ASM/OP.INL" /* JUST IN CASE... */
#endif /* INCL_CMT_ASM_MOV_PTR */

#include "ASM/INLINE_ASM/OP_PURE/INTEL.INL"
#else /* !CMT_ASM_TABLE */
/* ************************* [^] CMT_ASM_TABLE [^] ************************** */

/******************************************************************************\
|* THE SELF REWRITE BACKEND WRITES INTO THE CODE SEGMENT. ON 16-BIT X86 A     *|
|* NEAR DATA POINTER WOULD WRITE INTO THE DATA SEGMENT INSTEAD (SMALL AND     *|
|* MEDIUM MEMORY MODELS), SO THE POINTER IS FAR THERE.                        *|
\******************************************************************************/
#define LOCALMACRO__ASM_CODE_FAR
#ifdef __CPU_INTEL__
#ifdef __SYSTEM_16_BIT__
#ifdef IS__FAR__SUPPORTED
#undef LOCALMACRO__ASM_CODE_FAR
#define LOCALMACRO__ASM_CODE_FAR FAR
#endif /* IS__FAR__SUPPORTED */
#endif /* __SYSTEM_16_BIT__ */
#endif /* __CPU_INTEL__ */

/* **************************** [v] INCLUDES [v] **************************** */
#include "OS_API/CLEAR_INSTRUCTION_CACHE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define CLEAR_INSTRUCTION_CACHE(ADDRESS, SIZE)
 */
#include "KEYWORDS/TYPES.H"
/******* "^^^^^^^^^^^^^^^^"
 * typedef	PTR;
 * typedef	LET;
 * typedef	BYTE;
 */
#include "ENVIRONMENTS/PLATFORM.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^"
 * #define __PLATFORM_WINDOWS__
 */
#include "OS_API/MEMORY.H"
/******* "^^^^^^^^^^^^^^^"
 * #define PTR_MODE_RWX
 * #define PTR_MODE_RW
 * #define PTR_MODE_RX
 * LET		PAGE_SIZE;
 * BOOLEAN	MEMORY_MODE(PTR, LET, BIT32);
 * LET		GET_PAGE_SIZE(void);
 */
#include "ATTRIBUTES/NOINLINE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^"
 * #define NOINLINE
 */
/* **************************** [^] INCLUDES [^] **************************** */

/******************************************************************************\
|* THE SECTION FUNCTION REWRITES ITS OWN MACHINE CODE ON ITS FIRST CALL, SO   *|
|* THE PAGE(S) IT LIVES IN MUST BECOME WRITABLE FOR A MOMENT.                 *|
|*                                                                            *|
|* - mprotect() NEEDS A PAGE ALIGNED ADDRESS, SO WE START FROM THE PAGE THAT  *|
|*   CONTAINS THE FUNCTION (VirtualProtect() ROUNDS BY ITSELF, BUT IT DOESN'T *|
|*   HURT).                                                                   *|
|* - THE FIRST TRY COVERS TWO PAGES (A SECTION MAY CROSS ONE PAGE EDGE). IF   *|
|*   IT FAILS, A DRY RUN COUNTS THE BYTES AND WE TRY AGAIN WITH THE EXACT     *|
|*   SPAN.                                                                    *|
|* - THERE IS NO "RW" FALLBACK: THIS CODE IS RUNNING FROM THE VERY SAME PAGE, *|
|*   SO DROPPING THE EXECUTE PERMISSION WOULD CRASH ON THE NEXT INSTRUCTION.  *|
\******************************************************************************/
#ifdef __unix__
#define LOCALMACRO__ASM_MODERN_OS
#else /* !__unix__ */
#ifdef __PLATFORM_WINDOWS__
#define LOCALMACRO__ASM_MODERN_OS
#endif /* __PLATFORM_WINDOWS__ */
#endif /* __unix__ */

#ifdef LOCALMACRO__ASM_MODERN_OS
#undef LOCALMACRO__ASM_MODERN_OS

/* **************************** [v] INCLUDES [v] **************************** */
#include "KEYWORDS/BOOLEAN.H"
/******* "^^^^^^^^^^^^^^^^^^"
 * #define TRUE
 * #define FALSE
 * #define BOOLEAN
 */
#include "ATTRIBUTES/LOCAL.H"
/******* "^^^^^^^^^^^^^^^^^^"
 * #define LOCAL
 */
#include "ATTRIBUTES/REGISTER.H"
/******* "^^^^^^^^^^^^^^^^^^^^^"
 * #define REGISTER
 */
/* **************************** [^] INCLUDES [^] **************************** */

#undef LOCALMACRO__ASM_FILLING_CONDITION /* "ASM/OP.INL" MAY SET AN EMPTY ONE */
#define LOCALMACRO__ASM_FILLING_CONDITION if (G_ASM_MEMORY_MODE_ERROR == FALSE)
#define LOCALMACRO__SECTION_START(RETURN_TYPE, NAME) \
	{\
		typedef RETURN_TYPE	LOCALTYPE__SECTION_RETURN;\
		LET					INDEX = 0;\
		BYTE				*__OP__ = (BYTE *)(NAME);\
		BYTE				*__PAGE_START__;\
		LET					PAGE;\
		\
		if (PAGE_SIZE == 0)\
			PAGE_SIZE = 4096;\
		\
		__PAGE_START__ = (BYTE *)((LET)__OP__ & ~(LET)(PAGE_SIZE - 1));\
		PAGE = (LET)2 * PAGE_SIZE;\
		\
	TRY_AGAIN:\
		\
		if (INDEX != 0)\
			PAGE = \
				((LET)(__OP__ - __PAGE_START__) + INDEX + PAGE_SIZE - 1) & \
				~(LET)(PAGE_SIZE - 1);\
		\
		if (!MEMORY_MODE((PTR)__PAGE_START__, PAGE, PTR_MODE_RWX))\
		{\
			if (INDEX != 0)\
			{\
				G_ASM_MEMORY_MODE_ERROR = FALSE;\
				return ((LOCALTYPE__SECTION_RETURN)(LET)1);\
			}\
			\
			G_ASM_MEMORY_MODE_ERROR = TRUE;\
		}\
		else\
			G_ASM_MEMORY_MODE_ERROR = FALSE;\
		\
		INDEX = 0;

/******************************************************************************\
|* THE FIRST (SETUP) CALL RETURNS (RETURN_TYPE)0 ON SUCCESS AND               *|
|* (RETURN_TYPE)1 IF THE PAGE COULDN'T BE MADE WRITABLE. FOR void SECTIONS    *|
|* THIS IS A "return (void)...;", WHICH C++ ALLOWS AND C COMPILERS ONLY WARN  *|
|* ABOUT UNDER -pedantic.                                                     *|
\******************************************************************************/
#define END \
		if (G_ASM_MEMORY_MODE_ERROR == TRUE)\
			goto TRY_AGAIN;\
		\
		if (!MEMORY_MODE((PTR)__PAGE_START__, PAGE, PTR_MODE_RX))\
			return ((LOCALTYPE__SECTION_RETURN)(LET)1);\
		\
		CLEAR_INSTRUCTION_CACHE(__OP__, __OP__ + INDEX);\
		return ((LOCALTYPE__SECTION_RETURN)(LET)0);\
	}\
	EXTERN_C_END
#else /* !LOCALMACRO__ASM_MODERN_OS */
#define LOCALMACRO__SECTION_START(RETURN_TYPE, NAME) \
	{\
		REGISTER LET	INDEX = 0;\
		BYTE LOCALMACRO__ASM_CODE_FAR	*__OP__ = \
			(BYTE LOCALMACRO__ASM_CODE_FAR *)(NAME);
#define END \
	}\
	EXTERN_C_END
#endif /* LOCALMACRO__ASM_MODERN_OS */

/******************************************************************************\
|* THE C BODY OF A SECTION IS ONLY A PLACEHOLDER THAT GETS OVERWRITTEN. THE   *|
|* COMPILER MUST NOT LEARN ANYTHING FROM IT (E.G. "THIS FUNCTION NEVER READS  *|
|* *POINTER"), OTHERWISE CALLERS GET OPTIMIZED WRONG AT -O2.                  *|
\******************************************************************************/
#ifdef __has_attribute
#if (__has_attribute(__noipa__)) /* GCC 8+ */
#define LOCALMACRO__ASM_SECTION_OPAQUE __attribute__((__noipa__))
#else /* !__has_attribute(__noipa__) */
#if (__has_attribute(__optnone__)) /* CLANG */
#define LOCALMACRO__ASM_SECTION_OPAQUE __attribute__((__optnone__))
#endif /* __has_attribute(__optnone__) */
#endif /* __has_attribute(__noipa__) */
#endif /* __has_attribute */
#ifndef LOCALMACRO__ASM_SECTION_OPAQUE
#define LOCALMACRO__ASM_SECTION_OPAQUE
#endif /* !LOCALMACRO__ASM_SECTION_OPAQUE */

#ifndef KNR_STYLE /* STANDARD C */
#define SECTION(RETURN_TYPE, NAME, ARGUMENTS) \
	EXTERN_C_START \
	RETURN_TYPE NOINLINE LOCALMACRO__ASM_SECTION_OPAQUE NAME ARGUMENTS \
	LOCALMACRO__SECTION_START(RETURN_TYPE, NAME)

#define STATIC_SECTION(RETURN_TYPE, NAME, ARGUMENTS) \
	EXTERN_C_START\
	static RETURN_TYPE NOINLINE LOCALMACRO__ASM_SECTION_OPAQUE NAME ARGUMENTS \
	LOCALMACRO__SECTION_START(RETURN_TYPE, NAME)
#define SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)
#define STATIC_SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)
#else /* K&R */
#define SECTION(RETURN_TYPE, NAME, ARGUMENTS)
#define STATIC_SECTION(RETURN_TYPE, NAME, ARGUMENTS)
#define SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS) \
	EXTERN_C_START\
	RETURN_TYPE NOINLINE LOCALMACRO__ASM_SECTION_OPAQUE NAME ARGUMENTS \
	LOCALMACRO__SECTION_START(RETURN_TYPE, NAME)
#define STATIC_SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS) \
	EXTERN_C_START\
	static RETURN_TYPE NOINLINE LOCALMACRO__ASM_SECTION_OPAQUE NAME ARGUMENTS \
	LOCALMACRO__SECTION_START(RETURN_TYPE, NAME)
#endif /* !KNR_STYLE */

#ifdef __SYSTEM_8_BIT__
#define SYMBOL(__SYBOL__) __ASM__IMM8__(&(__SYBOL__))
#else /* !__SYSTEM_8_BIT__ */
#ifdef __SYSTEM_16_BIT__
#define SYMBOL(__SYBOL__) __ASM__IMM16__(&(__SYBOL__))
#else /* !__SYSTEM_16_BIT__ */
#ifdef __SYSTEM_32_BIT__
#define SYMBOL(__SYBOL__) __ASM__IMM32__(&(__SYBOL__))
#else /* !__SYSTEM_32_BIT__ */
#ifdef __SYSTEM_64_BIT__
#define SYMBOL(__SYBOL__) __ASM__IMM64__(&(__SYBOL__))
#endif /* __SYSTEM_64_BIT__ */
#endif /* __SYSTEM_32_BIT__ */
#endif /* __SYSTEM_16_BIT__ */
#endif /* __SYSTEM_8_BIT__ */

#ifdef __CPU_INTEL__
#ifndef INCL_CMT_ASM_MOV_PTR
#define INCL_CMT_ASM_MOV_PTR
#include "ASM/OP.INL" /* JUST IN CASE... */
#endif /* INCL_CMT_ASM_MOV_PTR */

#include "ASM/INLINE_ASM/OP_PURE/INTEL.INL"
#endif /* __CPU_INTEL__ */

#ifdef __CPU_ARM__
#include "ASM/INLINE_ASM/OP_PURE/ARM.INL"
#endif /* __CPU_ARM__ */

#ifdef __CPU_POWERPC__
#include "ASM/INLINE_ASM/OP_PURE/POWERPC.INL"
#endif /* __CPU_POWERPC__ */

/* *************************** [v] MVS LINKER [v] *************************** */
/* **** MVS LINKER DOES NOT SUPPORT EXTERNAL NAMES LARGER THAN 8 BYTES!! **** */
#ifdef __MVS__ /* IBM Z/OS XL C/C++ */
#define G_ASM_MEMORY_MODE_ERROR G_ASMMME
#endif /* __MVS__ */
/* *************************** [^] MVS LINKER [^] *************************** */

/* **************************** [v] EXTERNS [v] ***************************** */
EXTERN_C_START
extern LOCAL BOOLEAN	G_ASM_MEMORY_MODE_ERROR;
EXTERN_C_END
/* **************************** [^] EXTERNS [^] ***************************** */

/**@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@**\
|**@                                                                        @**|
|**@            @@@@@@@@@   @@@@@  @@@@@ @@@@@@@@@@@    @@@@@@@             @**|
|**@           @@@:::::@@@ ::@@@  ::@@@ :@:::@@@:::@  @@@:::::@@@           @**|
|**@          :@@@    :@@@  :@@@   :@@@ :   :@@@  :  @@@     ::@@@          @**|
|**@          :@@@@@@@@@@@  :@@@   :@@@     :@@@    :@@@      :@@@          @**|
|**@          :@@@:::::@@@  :@@@   :@@@     :@@@    :@@@      :@@@          @**|
|**@          :@@@    :@@@  :@@@   :@@@     :@@@    ::@@@     @@@           @**|
|**@          @@@@@   @@@@@ ::@@@@@@@@      @@@@@    :::@@@@@@@:            @**|
|**@         :::::   :::::   ::::::::      :::::       :::::::              @**|
|**@                                                                        @**|
|**@ @@@@@       @@@@@ @@@@@@   @@@@@ @@@@@   @@@@ @@@@@@@@@@ @@@@@@@@@@@   @**|
|**@::@@@       ::@@@ ::@@@@@@ ::@@@ ::@@@   @@@: ::@@@:::::@::@@@:::::@@@  @**|
|**@ :@@@        :@@@  :@@@:@@@ :@@@  :@@@  @@@    :@@@  @ :  :@@@    :@@@  @**|
|**@ :@@@        :@@@  :@@@::@@@:@@@  :@@@@@@@     :@@@@@@    :@@@@@@@@@@   @**|
|**@ :@@@        :@@@  :@@@ ::@@@@@@  :@@@::@@@    :@@@::@    :@@@:::::@@@  @**|
|**@ :@@@      @ :@@@  :@@@  ::@@@@@  :@@@ ::@@@   :@@@ :   @ :@@@    :@@@  @**|
|**@ @@@@@@@@@@@ @@@@@ @@@@@  ::@@@@@ @@@@@ ::@@@@ @@@@@@@@@@ @@@@@   @@@@@ @**|
|**@::::::::::: ::::: :::::    ::::: :::::   :::: :::::::::: :::::   :::::  @**|
|**@                                                                        @**|
\**@@[v]*[v]*[v]*[v]*[v]*[v]*[v]*[v]*[v][v]*[v]*[v]*[v]*[v]*[v]*[v]*[v]*[v]@@**/

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                 LINKABLE MEMBER CREATION                 |  \\//  */
/*   \/   #==========================================================#   \/   */

#undef LOCALLINKER__ASM
#define LOCALLINKER__ASM \
	LINK_LOCAL(G_ASM_MEMORY_MODE_ERROR)\
	LOCAL BOOLEAN	G_ASM_MEMORY_MODE_ERROR = FALSE;

/*   /\   #==========================================================#   /\   */
/*  //\\  |                 LINKABLE MEMBER CREATION                 |  //\\  */
/* '""""' #==========================================================# '""""' */

#ifdef CMT_LINK_LOCAL_NOW /* COMPILE THEM HERE */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
EXTERN_C_START
LOCALLINKER__ASM
EXTERN_C_END
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* CMT_LINK_LOCAL_NOW */

#ifdef CMT_LINK_LOCAL_AT_MAIN /* LEAVE THEM TO THE FILE WITH main */
/* [v] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#undef GLOBALLINKER__ASM
#define GLOBALLINKER__ASM \
	LOCALLINKER__ASM
/* [^] %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% /!\ IMPORTANT /!\ */
#endif /* CMT_LINK_LOCAL_AT_MAIN */

/**@@[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^][^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]*[^]@@**\
|**@          _    _ _______ ____    _      _____ _   _ _  ________ _____   @**|
|**@     /\  | |  | |__   __/ __ \  | |    |_   _| \ | | |/ /  ____|  __ \  @**|
|**@    /  \ | |  | |  | | | |  | |_| |      | | |  \| | ' /| |__  | |__) | @**|
|**@   / /\ \| |  | |  | | | |  | |_| |      | | | . ` |  < |  __| |  _  /  @**|
|**@  / ____ \ |__| |  | | | |__| | | |____ _| |_| |\  | . \| |____| | \ \  @**|
|**@ /_/    \_\____/   |_|  \____/  |______|_____|_| \_|_|\_\______|_|  \_\ @**|
|**@                                                                        @**|
\**@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@**/

#endif /* CMT_ASM_TABLE */
#endif /* !OP_FORCED__ASM_H */
#endif /* !CMT_CANT_USE_INLINE_ASM_FOR_SECTIONS */
#endif /* INCL_CMT_ASM_INLINE */

#ifndef INCL_CMT_ASM_DISABLE_AUTO_DOWNGRADER
#include "ASM/AUTO_DOWNGRADER.INL"
#endif /* !INCL_CMT_ASM_DISABLE_AUTO_DOWNGRADER */

#ifdef ABI_H
#ifndef __ABI__PASS_REG_WINDOWS__
#ifndef __ABI__PASS_REG_UNIX__
#ifndef __ABI__PASS_STACK__
#undef ABI_H /* FUCKING HELL, RETRY AGAIN? */
#include "ENVIRONMENTS/ABI.H"
#endif /* !__ABI__PASS_STACK__ */
#endif /* !__ABI__PASS_REG_UNIX__ */
#endif /* !__ABI__PASS_REG_WINDOWS__ */
#else /* !ABI_H */
#include "ENVIRONMENTS/ABI.H"
/******* "^^^^^^^^^^^^^^^^^^"
 * #define __ABI__PASS_REG_WINDOWS__
 * #define __ABI__PASS_REG_UNIX__
 * #define __ABI__PASS_STACK__
 */
#endif /* ABI_H */

#include "ASM/ABI.INL"

/* ************************ [v] TI CGT CCS (POP) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_pop
#endif /* __TI_COMPILER_VERSION__ */
/* ************************ [^] TI CGT CCS (POP) [^] ************************ */

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
