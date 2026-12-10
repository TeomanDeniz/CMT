/******************************************************************************\
# H - LINKER                                     #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/11/30 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - Apache2.0 :: Update - 2026/12/10 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/******************************************************************************\
|* __________________________________________________________________________ *|
|*|                                  LINKER                                  |*|
|*|__________________________________________________________________________|*|
|*|                                                                          |*|
|*| LINKER LETS A HEADER-ONLY LIBRARY DEFINE FUNCTIONS AND GLOBAL VARIABLES  |*|
|*| INSIDE ITS HEADERS, AND STILL END UP WITH <ONE COPY> OF EACH IN THE      |*|
|*| FINAL PROGRAM, NO MATTER HOW MANY .c FILES INCLUDE THEM.                 |*|
|*|                                   ^^                                     |*|
|*| IT IS THE AUTO LINKER OF CMT. EVERY CMT MODULE MARKED WITH THE           |*|
|*| **<AUTO-LINKER>** TAG USES IT. BUT IT IS A MODULE ON ITS OWN TOO, SO YOU |*|
|*| CAN USE IT FOR YOUR OWN HEADERS AND LIBRARIES, EVEN IF YOU DON'T USE     |*|
|*| ANYTHING ELSE FROM CMT.                                                  |*|
|*|                   _____     _______                                      |*|
|*| IT ALSO GIVES YOU SETUP AND SETDOWN CODE: CODE THAT RUNS BEFORE YOUR     |*|
|*| <main> STARTS AND AFTER IT RETURNS, SO A MODULE CAN PREPARE AND CLEAN    |*|
|*| ITS OWN GLOBALS.                                                         |*|
|*|                                                                          |*|
|*| O - HOW IT WORKS:                                                        |*|
|*| :    _________________                                                   |*|
|*| :.., MODERN COMPILERS. THE LINKER IS TOLD TO KEEP ONE COPY AND THROW     |*|
|*| :  : THE REST AWAY. EVERY .C FILE THAT INCLUDES THE HEADER COMPILES THE  |*|
|*| :  : OBJECTS, AND THE LINKER KEEPS ONE. NOTHING ELSE TO DO.              |*|
|*| :                                                                        |*|
|*| :.., <OLD OR PLAIN COMPILERS.> THERE IS NO WAY TO TELL THE LINKER THAT.  |*|
|*|    : SO LINKER TAKES OVER YOUR MAIN (OR WINMAIN), AND THE OBJECTS ARE    |*|
|*|    : COMPILED ONCE, IN THE FILE THAT HAS IT.                             |*|
|*|                                                                          |*|
|*| THE SAME HEADER WORKS ON BOTH. YOU DON'T WRITE ANYTHING SPECIAL PER      |*|
|*| COMPILER.                                                                |*|
|*| __________________________    ____       ____                            |*|
|*| IT WORKS PER LINKED IMAGE. AN .exe AND A .dll EACH GET THEIR OWN         |*|
|*| COPY. LINKER IS FOR STATIC LINKING ONLY.                                 |*|
|*|__________________________________________________________________________|*|
|*                                                                            *|
\******************************************************************************/

/*############################################################################*\
|*#                                 CONTENTS                                 #*|
|*############################################################################*|
|* __________________________________________________________________________ *|
|*| CONTENT                                                       | DOC LINE |*|
|*|===============================================================|==========|*|
|*| #define LINK_VARIABLE(NAME)                                   | 78       |*|
|*| #define LINK_FUNCTION(NAME)                                   |          |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define CMT_LINK_NOW                                          | 117      |*|
|*| #define CMT_LINK_AT_MAIN                                      |          |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define LINK_SETUP(NAME, CODE)                                | 167      |*|
|*| #define LINK_SETDOWN(NAME, CODE)                              |          |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define CMT_CALL_SETUP(NAME)                                  | 194      |*|
|*| #define CMT_CALL_SETDOWN(NAME)                                |          |*|
|*| #define CMT_RUN_SETUP(NAME)                                   |          |*|
|*| #define CMT_RUN_SETDOWN(NAME)                                 |          |*|
|*|---------------------------------------------------------------|----------|*|
|*| #define EXPORT_LINKS                                          | 252      |*|
|*| #define EXPORT_SETUPS                                         |          |*|
|*| #define EXPORT_SETDOWNS                                       |          |*|
|*|_______________________________________________________________|__________|*|
|*                                                                            *|
|*                    ...................................                     *|
|* ...................: LINK_VARIABLE and LINK_FUNCTION :.................... *|
|* :                  '''''''''''''''''''''''''''''''''''                   : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define LINK_VARIABLE(NAME)                                         : *|
|* : 3| #define LINK_FUNCTION(NAME)                                         : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* : PUT THEM RIGHT BEFORE THE DEFINITION OF A GLOBAL VARIABLE OR A         : *|
|* : FUNCTION. THEY MEAN "KEEP ONE COPY". ON COMPILERS THAT CAN'T DO THAT,  : *|
|* : THEY ARE EMPTY.                                                        : *|
|* :                                                                        : *|
|* : NAME IS THE NAME OF THE OBJECT YOU DEFINE.                             : *|
|* : ^^^^                                                                   : *|
|* : O - RULES:                                                             : *|
|* : :                            ______                                    : *|
|* : :.., DECLARE THE OBJECT WITH extern FIRST.                             : *|
|* : :                                                                      : *|
|* : :.., <GIVE EVERY VARIABLE A FIRST VALUE.> VISUAL C++ REFUSES THE TAG   : *|
|* :    : WITHOUT ONE.                                                      : *|
|* :                                                                        : *|
|* : EXAMPLE:                                                               : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| extern int    G_COUNTER;                                           : *|
|* :  3| extern int    NEXT(void);                                          : *|
|* :  4|                                                                    : *|
|* :  5| LINK_VARIABLE(G_COUNTER) int    G_COUNTER = 0;                     : *|
|* :  6|                                                                    : *|
|* :  7| LINK_FUNCTION(NEXT) int                                            : *|
|* :  8|     NEXT(void)                                                     : *|
|* :  9| {                                                                  : *|
|* : 10|     return (++G_COUNTER);                                          : *|
|* : 11| }                                                                  : *|
|* : 12|                                                                    : *|
|* :........................................................................: *|
|*                                                                            *|
|*                   .....................................                    *|
|* ..................: CMT_LINK_NOW and CMT_LINK_AT_MAIN :................... *|
|* :                 '''''''''''''''''''''''''''''''''''''                  : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define CMT_LINK_NOW                                                : *|
|* : 3| #define CMT_LINK_AT_MAIN                                            : *|
|* : 4|                                                                     : *|
|* :                                                                        : *|
|* : THESE TELL YOUR HEADER WHERE ITS OBJECTS MUST BE COMPILED:             : *|
|* :  _____________________________________________________________________ : *|
|* : | MACRO            | DEFINED WHEN               | YOUR HEADER         |: *|
|* : |==================|============================|=====================|: *|
|* : | CMT_LINK_NOW     | KEEP ONE COPY WORKS, OR    | COMPILES THEM HERE  |: *|
|* : | ^^^^^^^^^^^^     | THIS IS THE CMT_SETUP FILE |                     |: *|
|* : |                  |             ^^^^^^^^^      |                     |: *|
|* : |------------------|----------------------------|---------------------|: *|
|* : | CMT_LINK_AT_MAIN | NOT NOW, AND NOT A         | LEAVES THEM TO main |: *|
|* : | ^^^^^^^^^^^^^^^^ | CMT_EXTERN FILE            |                ^^^^ |: *|
|* : |                  | ^^^^^^^^^^                 |                     |: *|
|* : |__________________|____________________________|_____________________|: *|
|* :                                                                        : *|
|* : SO YOUR HEADER KEEPS ITS OBJECTS INSIDE ONE MACRO, WRITES IT OUT WHEN  : *|
|* : <CMT_LINK_NOW> IS DEFINED, AND HANDS IT TO <main> WHEN                 : *|
|* : CMT_LINK_AT_MAIN IS DEFINED:                                           : *|
|* : ^^^^^^^^^^^^^^^^                                                       : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| #define MYLIB_LINKS \                                              : *|
|* :  3|     LINK_VARIABLE(G_COUNTER) int    G_COUNTER = 0;\                : *|
|* :  4|     LINK_FUNCTION(NEXT) int\                                       : *|
|* :  5|         NEXT(void)\                                                : *|
|* :  6|     {\                                                             : *|
|* :  7|         return (++G_COUNTER);\                                     : *|
|* :  8|     }                                                              : *|
|* :  9|                                                                    : *|
|* : 10| #ifdef CMT_LINK_NOW                                                : *|
|* : 11| MYLIB_LINKS                                                        : *|
|* : 12| #endif // CMT_LINK_NOW                                             : *|
|* : 13|                                                                    : *|
|* : 14| #ifdef CMT_LINK_AT_MAIN                                            : *|
|* : 15| #undef MYLIB_AT_MAIN                                               : *|
|* : 16| #define MYLIB_AT_MAIN MYLIB_LINKS                                  : *|
|* : 17| #endif // CMT_LINK_AT_MAIN                                         : *|
|* : 18|                                                                    : *|
|* : ____            _____________              ____________                : *|
|* : main WRITES OUT MYLIB_AT_MAIN THROUGH YOUR EXPORT_LINKS LIST           : *|
|* : (SEE BELOW).                                                           : *|
|* :........................................................................: *|
|*                                                                            *|
|*                      ...............................                       *|
|* .....................: LINK_SETUP and LINK_SETDOWN :...................... *|
|* :                    '''''''''''''''''''''''''''''''                     : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define LINK_SETUP(NAME, CODE)                                      : *|
|* : 3| #define LINK_SETDOWN(NAME, CODE)                                    : *|
|* : 4|                                                                     : *|
|* :                                       ____                             : *|
|* : DEFINES THE CODE A MODULE RUNS BEFORE main STARTS (SETUP) AND AFTER    : *|
|* : <main> RETURNS (SETDOWN). THEY BECOME TWO FUNCTIONS, SO <PUT THEM>     : *|
|* : INSIDE YOUR OBJECTS MACRO, NEXT TO THE OBJECTS THEY WORK ON.           : *|
|* : ^^^^^^^^^^^^^^^^^^^^^^^^^                                              : *|
|* : <NAME> IS THE NAME OF YOUR MODULE, AND IT MUST BE UNIQUE IN THE        : *|
|* : PROJECT. CODE IS THE CODE ITSELF.                                      : *|
|* :          ^^^^                                                          : *|
|* : EXAMPLE:                                                               : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define MYLIB_LINKS \                                               : *|
|* : 3|     LINK_VARIABLE(G_COUNTER) int    G_COUNTER = 0;\                 : *|
|* : 4|     LINK_SETUP(MYLIB, G_COUNTER = 10;)\                             : *|
|* : 5|     LINK_SETDOWN(MYLIB, G_COUNTER = 0;)                             : *|
|* : 6|                                                                     : *|
|* :........................................................................: *|
|*                                                                            *|
|*                    ....................................                    *|
|* ...................: CMT_CALL_SETUP and CMT_RUN_SETUP :................... *|
|* :                  ''''''''''''''''''''''''''''''''''''                  : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define CMT_CALL_SETUP(NAME)                                        : *|
|* : 3| #define CMT_CALL_SETDOWN(NAME)                                      : *|
|* : 4| #define CMT_RUN_SETUP(NAME)                                         : *|
|* : 5| #define CMT_RUN_SETDOWN(NAME)                                       : *|
|* : 6|                                                                     : *|
|* :                                              ____                      : *|
|* : THESE RUN THE SETUP OR SETDOWN OF THE MODULE NAME. YOU ONLY USE THEM   : *|
|* : IN YOUR LISTS:                                                         : *|
|* :  _____________________________________________________________________ : *|
|* : | MACRO                | USE IT WHEN                                  |: *|
|* : |======================|==============================================|: *|
|* : | CMT_CALL_SETUP(NAME) | THE FILE WITH main INCLUDED THE MODULE       |: *|
|* : | ^^^^^^^^^^^^^^^^^^^^ |               ^^^^                           |: *|
|* : |----------------------|----------------------------------------------|: *|
|* : | CMT_RUN_SETUP(NAME)  | IT DID NOT: RUN IT ONLY IF SOME OTHER FILE   |: *|
|* : | ^^^^^^^^^^^^^^^^^^^  | HAS IT (SEE ABOVE)                           |: *|
|* : |______________________|______________________________________________|: *|
|* :                                                                        : *|
|* : SO YOUR HEADER SWITCHES ITS NAME TO <CMT_CALL_SETUP>, AND YOUR LIST    : *|
|* : KEEPS CMT_RUN_SETUP AS THE DEFAULT:                                    : *|
|* :       ^^^^^^^^^^^^^                                                    : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| // IN YOUR HEADER                                                  : *|
|* :  3| #undef MYLIB_SETUP                                                 : *|
|* :  4| #define MYLIB_SETUP CMT_CALL_SETUP(MYLIB)                          : *|
|* :  5|                                                                    : *|
|* :  6| // IN YOUR LIST                                                    : *|
|* :  7| #ifndef MYLIB_SETUP                                                : *|
|* :  8| #define MYLIB_SETUP CMT_RUN_SETUP(MYLIB)                           : *|
|* :  9| #endif // !MYLIB_SETUP                                             : *|
|* : 10|                                                                    : *|
|* : ______________________                         _____________           : *|
|* : VISUAL C++ 7 AND NEWER NEEDS ONE MORE LINE FOR CMT_RUN_SETUP, IN       : *|
|* : YOUR LIST, SO A MISSING SETUP BECOMES "NOTHING":                       : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| #ifdef CMT_LINK_ALIAS                                              : *|
|* :  3| #ifdef _M_IX86 // 32-BIT NAMES START WITH "_"                      : *|
|* :  4| #pragma comment(linker, "/alternatename:_CMT_SETUP__MYLIB=_CMT_LIN : *|
|* :  5|     K_NOTHING")                                                    : *|
|* :  6| #else // !_M_IX86                                                  : *|
|* :  7| #pragma comment(linker, "/alternatename:CMT_SETUP__MYLIB=CMT_LINK_ : *|
|* :  8|     NOTHING")                                                      : *|
|* :  9| #endif // _M_IX86                                                  : *|
|* : 10| #endif // CMT_LINK_ALIAS                                           : *|
|* : 11|                                                                    : *|
|* :                                                                        : *|
|* : IF YOU DON'T WANT THAT, LEAVE THE DEFAULT EMPTY. THEN ONLY THE MODULES : *|
|* : THE FILE WITH <main> INCLUDES RUN THEIR SETUPS, ON EVERY COMPILER.     : *|
|* :........................................................................: *|
|*                                                                            *|
|*            ...................................................             *|
|* ...........: EXPORT_LINKS, EXPORT_SETUPS and EXPORT_SETDOWNS :............ *|
|* :          '''''''''''''''''''''''''''''''''''''''''''''''''''           : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define EXPORT_LINKS                                                : *|
|* : 3| #define EXPORT_SETUPS                                               : *|
|* : 4| #define EXPORT_SETDOWNS                                             : *|
|* : 5|                                                                     : *|
|* : _______________________________                                        : *|
|* : THESE ARE YOUR PROJECT'S LISTS. LINKER DEFINES THEM EMPTY, AND YOU     : *|
|* : FILL THEM IN A SMALL HEADER OF YOUR OWN (I CALL IT <LINK.H> HERE),     : *|
|* : INCLUDED IN THE FILE THAT HAS main.                                    : *|
|* :                               ^^^^                                     : *|
|* : main USES THEM LIKE THIS:                                              : *|
|* : ^^^^                                                                   : *|
|* : 1. <EXPORT_CMT_LINKS> AND <EXPORT_LINKS> ARE WRITTEN OUT BEFORE <main> : *|
|* : 2. <EXPORT_CMT_SETUPS>                                                 : *|
|* : 3. <EXPORT_SETUPS>                                                     : *|
|* : 4. YOUR <main>                                                         : *|
|* : 5. <EXPORT_SETDOWNS>                                                   : *|
|* : 6. EXPORT_CMT_SETDOWNS                                                 : *|
|* :    ^^^^^^^^^^^^^^^^^^^                                                 : *|
|* : <EXPORT_CMT_LINKS>, <EXPORT_CMT_SETUPS> AND <EXPORT_CMT_SETDOWNS> ARE  : *|
|* : THE LISTS OF CMT'S OWN MODULES. LINKER FILLS THEM BY ITSELF, DON'T     : *|
|* : TOUCH THEM.                                                            : *|
|* :                                                                        : *|
|* : EXAMPLE (LINK.H):                                                      : *|
|* :                                                                        : *|
|* :   v [C LANGUAGE]                                                       : *|
|* :  1|                                                                    : *|
|* :  2| #ifndef LINK_H                                                     : *|
|* :  3| #define LINK_H                                                     : *|
|* :  4|                                                                    : *|
|* :  5| #ifndef MYLIB_AT_MAIN                                              : *|
|* :  6| #define MYLIB_AT_MAIN                                              : *|
|* :  7| #endif // !MYLIB_AT_MAIN                                           : *|
|* :  8|                                                                    : *|
|* :  9| #ifndef MYLIB_SETUP                                                : *|
|* : 10| #define MYLIB_SETUP CMT_RUN_SETUP(MYLIB)                           : *|
|* : 11| #endif // !MYLIB_SETUP                                             : *|
|* : 12|                                                                    : *|
|* : 13| #ifndef MYLIB_SETDOWN                                              : *|
|* : 14| #define MYLIB_SETDOWN CMT_RUN_SETDOWN(MYLIB)                       : *|
|* : 15| #endif // !MYLIB_SETDOWN                                           : *|
|* : 16|                                                                    : *|
|* : 17| #undef EXPORT_LINKS                                                : *|
|* : 18| #define EXPORT_LINKS MYLIB_AT_MAIN                                 : *|
|* : 19|                                                                    : *|
|* : 20| #undef EXPORT_SETUPS                                               : *|
|* : 21| #define EXPORT_SETUPS MYLIB_SETUP                                  : *|
|* : 22|                                                                    : *|
|* : 23| #undef EXPORT_SETDOWNS                                             : *|
|* : 24| #define EXPORT_SETDOWNS MYLIB_SETDOWN                              : *|
|* : 25|                                                                    : *|
|* : 26| #endif // !LINK_H                                                  : *|
|* : 27|                                                                    : *|
|* :     _______                                ____                        : *|
|* : THE #ifndef PARTS MATTER: IF THE FILE WITH main NEVER INCLUDES         : *|
|* : YOUR HEADER, THE NAMES STILL MEAN SOMETHING.                           : *|
|* :                                                                        : *|
|* : THE ORDER OF THE INCLUDES DOESN'T MATTER. EVERYTHING IS WRITTEN OUT AT : *|
|* : <main>.                                                                : *|
|* :........................................................................: *|
|*                                                                            *|
|*              ...............................................               *|
|* .............: CMT_LINK_SOLO_NOW and CMT_LINK_SOLO_AT_MAIN :.............. *|
|* :            '''''''''''''''''''''''''''''''''''''''''''''''             : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define CMT_LINK_SOLO_NOW                                           : *|
|* : 3| #define CMT_LINK_SOLO_AT_MAIN                                       : *|
|* : 4|                                                                     : *|
|* :      ____________     ________________                                 : *|
|* : LIKE CMT_LINK_NOW AND CMT_LINK_AT_MAIN, BUT FOR OBJECTS THAT           : *|
|* : <CAN'T TAKE A TAG>: THREAD-LOCAL VARIABLES, FUNCTIONS WRITTEN IN       : *|
|* : ASSEMBLY, AND SUCH. THESE ARE ALWAYS COMPILED ONCE, BY THE OLD RULE:   : *|
|* :  _______________________________________________________               : *|
|* : | MACRO                 | DEFINED WHEN                  |              : *|
|* : |=======================|===============================|              : *|
|* : | CMT_LINK_SOLO_NOW     | THIS IS THE CMT_SETUP FILE    |              : *|
|* : | ^^^^^^^^^^^^^^^^^     |             ^^^^^^^^^         |              : *|
|* : |-----------------------|-------------------------------|              : *|
|* : | CMT_LINK_SOLO_AT_MAIN | NOT CMT_SETUP, NOT CMT_EXTERN |              : *|
|* : | ^^^^^^^^^^^^^^^^^^^^^ |     ^^^^^^^^^      ^^^^^^^^^^ |              : *|
|* : |_______________________|_______________________________|              : *|
|* :                                                                        : *|
|* : OBJECTS LIKE THESE ONLY EXIST IF THE FILE WITH <main> INCLUDES THEIR   : *|
|* : HEADER (OR THERE IS A <CMT_SETUP> FILE).                               : *|
|* :........................................................................: *|
|*                                                                            *|
|*                               ..............                               *|
|* ..............................: LINK_LOCAL :.............................. *|
|* :                             ''''''''''''''                             : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| #define LINK_LOCAL(NAME)                                            : *|
|* : 3| #define CMT_LINK_LOCAL_NOW                                          : *|
|* : 4| #define CMT_LINK_LOCAL_AT_MAIN                                      : *|
|* : 5|                                                                     : *|
|* :             _____________        ____________                          : *|
|* : THE SAME AS LINK_VARIABLE, FOR A THREAD-LOCAL VARIABLE (ONE COPY       : *|
|* : PER THREAD, NOT PER FILE):                                             : *|
|* :                                                                        : *|
|* :  v [C LANGUAGE]                                                        : *|
|* : 1|                                                                     : *|
|* : 2| extern LOCAL int    G_DEPTH;                                        : *|
|* : 3|                                                                     : *|
|* : 4| LINK_LOCAL(G_DEPTH) LOCAL int    G_DEPTH = 0;                       : *|
|* : 5|                                                                     : *|
|* :                                                                        : *|
|* : THE LINKER CAN'T DO THIS EVERYWHERE:                                   : *|
|* :  ___________________________________________________________           : *|
|* : | COMPILER                       | LINK_LOCAL               |          : *|
|* : |                                | ^^^^^^^^^^               |          : *|
|* : |================================|==========================|          : *|
|* : | GCC, CLANG (LINUX, BSD, MACOS) | weak                     |          : *|
|* : |                                | ^^^^                     |          : *|
|* : |--------------------------------|--------------------------|          : *|
|* : | TCC                            | weak                     |          : *|
|* : |                                | ^^^^                     |          : *|
|* : |--------------------------------|--------------------------|          : *|
|* : | CLANG-CL                       | __declspec(selectany)    |          : *|
|* : |                                | ^^^^^^^^^^^^^^^^^^^^^    |          : *|
|* : |--------------------------------|--------------------------|          : *|
|* : | VISUAL C++                     | EMPTY (NOT TESTED YET)   |          : *|
|* : |--------------------------------|--------------------------|          : *|
|* : | MINGW                          | EMPTY (EMULATED THREADS) |          : *|
|* : |________________________________|__________________________|          : *|
|* :                                                                        : *|
|* : A HEADER WITH THREAD-LOCAL VARIABLES USES <CMT_LINK_LOCAL_NOW> AND     : *|
|* : <CMT_LINK_LOCAL_AT_MAIN> IN PLACE OF <CMT_LINK_NOW> AND                : *|
|* : <CMT_LINK_AT_MAIN>. WHERE <LINK_LOCAL> WORKS THEY ARE THE SAME, AND    : *|
|* : ELSEWHERE THEY FOLLOW THE OLD RULE OF <CMT_LINK_SOLO_NOW> AND          : *|
|* : <CMT_LINK_SOLO_AT_MAIN>.                                               : *|
|* :........................................................................: *|
|*                                                                            *|
|*    ___________                                                             *|
|*  _| COMPILERS |__________________________________________________________  *|
|* | '"""""""""""'                                                          | *|
|* |                                                                        | *|
|* |  _____________________________________________________________________ | *|
|* | |                  |                            | SETUP OF A MODULE   || *|
|* | | COMPILER         | KEEP ONE COPY              | main NEVER INCLUDED || *|
|* | |                  |                            | ^^^^                || *|
|* | |==================|============================|=====================|| *|
|* | | VISUAL C++ 6     | __declspec(selectany),     | YES (A POINTER)     || *|
|* | |                  | ^^^^^^^^^^^^^^^^^^^^^      |                     || *|
|* | |                  | __inline                   |                     || *|
|* | |                  | ^^^^^^^^                   |                     || *|
|* | |------------------|----------------------------|---------------------|| *|
|* | | VISUAL C++ 7 AND | __declspec(selectany),     | YES                 || *|
|* | | NEWER, CLANG-CL  | ^^^^^^^^^^^^^^^^^^^^^      | (/alternatename)    || *|
|* | |                  | __declspec(noinline)       |  ^^^^^^^^^^^^^^     || *|
|* | |                  | ^^^^^^^^^^^^^^^^^^^^       |                     || *|
|* | |------------------|----------------------------|---------------------|| *|
|* | | GCC, CLANG       | weak (.gnu.linkonce FOR    | YES (weak)          || *|
|* | | (LINUX, BSD)     | ^^^^  ^^^^^^^^^^^^^        |      ^^^^           || *|
|* | |                  | VARIABLES)                 |                     || *|
|* | |------------------|----------------------------|---------------------|| *|
|* | | GCC (MINGW)      | .linkonce discard SECTIONS | YES (weak)          || *|
|* | |                  | ^^^^^^^^^^^^^^^^^          |      ^^^^           || *|
|* | |------------------|----------------------------|---------------------|| *|
|* | | CLANG (WINDOWS)  | weak                       | NO                  || *|
|* | |                  | ^^^^                       |                     || *|
|* | |------------------|----------------------------|---------------------|| *|
|* | | CLANG (MACOS,    | weak                       | NO                  || *|
|* | | NOT TESTED)      | ^^^^                       |                     || *|
|* | |------------------|----------------------------|---------------------|| *|
|* | | TCC (NOT ON      | weak                       | YES (weak)          || *|
|* | | WINDOWS)         | ^^^^                       |      ^^^^           || *|
|* | |------------------|----------------------------|---------------------|| *|
|* | | ANYTHING ELSE    | NO: THE FILE WITH main     | NO                  || *|
|* | | (MSC, WATCOM...) |                   ^^^^     |                     || *|
|* | |                  | COMPILES THEM              |                     || *|
|* | |__________________|____________________________|_____________________|| *|
|* |                                                                        | *|
|* | IN C++, ONLY GCC AND CLANG RUN THE SETUPS OF MODULES <main> NEVER      | *|
|* | INCLUDED. WITH VISUAL C++, ONLY THE MODULES THE FILE WITH <main>       | *|
|* | INCLUDES RUN THEIR SETUPS THERE.                                       | *|
|* |                                          _____                         | *|
|* | MINGW'S LINK-ONCE SECTIONS DON'T SURVIVE -flto. IF YOU BUILD WITH      | *|
|* | -flto ON MINGW, DEFINE CMT_LINK_SOLO.                                  | *|
|* | ^^^^^                  ^^^^^^^^^^^^^                                   | *|
|* | ON LINUX AND BSD EVERY FILE KEEPS ITS COPY OF A FUNCTION, AND THE      | *|
|* | LINKER USES ONE OF THEM. LINK WITH **<-Wl,--gc-sections>** TO DROP THE | *|
|* | UNUSED COPIES. (A LINK-ONCE SECTION WOULD DROP THEM BY ITSELF, BUT IT  | *|
|* | BREAKS ON ANY FUNCTION WHOSE <switch> GETS A JUMP TABLE.)              | *|
|* |                                                                        | *|
|* |________________________________________________________________________| *|
|*                                                                            *|
|*    ______________                                                          *|
|*  _| FULL EXAMPLE |_______________________________________________________  *|
|* | '""""""""""""""'                                                       | *|
|* |                                                                        | *|
|* | MYLIB.H:                                                               | *|
|* |                                                                        | *|
|* |   v [C LANGUAGE]                                                       | *|
|* |  1|                                                                    | *|
|* |  2| #ifndef MYLIB_H                                                    | *|
|* |  3| #define MYLIB_H                                                    | *|
|* |  4|                                                                    | *|
|* |  5| #include "CMT/LINKER.H"                                            | *|
|* |  6|                                                                    | *|
|* |  7| extern int    G_COUNTER;                                           | *|
|* |  8| extern int    NEXT(void);                                          | *|
|* |  9|                                                                    | *|
|* | 10| #define MYLIB_LINKS \                                              | *|
|* | 11|     LINK_VARIABLE(G_COUNTER) int    G_COUNTER = 0;\                | *|
|* | 12|     LINK_FUNCTION(NEXT) int\                                       | *|
|* | 13|         NEXT(void)\                                                | *|
|* | 14|     {\                                                             | *|
|* | 15|         return (++G_COUNTER);\                                     | *|
|* | 16|     }\                                                             | *|
|* | 17|     LINK_SETUP(MYLIB, G_COUNTER = 10;)\                            | *|
|* | 18|     LINK_SETDOWN(MYLIB, G_COUNTER = 0;)                            | *|
|* | 19|                                                                    | *|
|* | 20| #ifdef CMT_LINK_NOW                                                | *|
|* | 21| MYLIB_LINKS                                                        | *|
|* | 22| #endif // CMT_LINK_NOW                                             | *|
|* | 23|                                                                    | *|
|* | 24| #ifdef CMT_LINK_AT_MAIN                                            | *|
|* | 25| #undef MYLIB_AT_MAIN                                               | *|
|* | 26| #define MYLIB_AT_MAIN MYLIB_LINKS                                  | *|
|* | 27| #endif // CMT_LINK_AT_MAIN                                         | *|
|* | 28|                                                                    | *|
|* | 29| #undef MYLIB_SETUP                                                 | *|
|* | 30| #define MYLIB_SETUP CMT_CALL_SETUP(MYLIB)                          | *|
|* | 31|                                                                    | *|
|* | 32| #undef MYLIB_SETDOWN                                               | *|
|* | 33| #define MYLIB_SETDOWN CMT_CALL_SETDOWN(MYLIB)                      | *|
|* | 34|                                                                    | *|
|* | 35| #endif // !MYLIB_H                                                 | *|
|* | 36|                                                                    | *|
|* |                                                                        | *|
|* | OTHER.C:                                                               | *|
|* |                                                                        | *|
|* |  v [C LANGUAGE]                                                        | *|
|* | 1|                                                                     | *|
|* | 2| #include "MYLIB.H"                                                  | *|
|* | 3|                                                                     | *|
|* | 4| int                                                                 | *|
|* | 5|     OTHER(void)                                                     | *|
|* | 6| {                                                                   | *|
|* | 7|     return (NEXT());                                                | *|
|* | 8| }                                                                   | *|
|* | 9|                                                                     | *|
|* |                                                                        | *|
|* | MAIN.C:                                                                | *|
|* |                                                                        | *|
|* |   v [C LANGUAGE]                                                       | *|
|* |  1|                                                                    | *|
|* |  2| #include <stdio.h>                                                 | *|
|* |  3| #include "LINK.H"                                                  | *|
|* |  4| #include "MYLIB.H"                                                 | *|
|* |  5|                                                                    | *|
|* |  6| extern int    OTHER(void);                                         | *|
|* |  7|                                                                    | *|
|* |  8| int                                                                | *|
|* |  9|     main(void)                                                     | *|
|* | 10| {                                                                  | *|
|* | 11|     const int    A = NEXT();                                       | *|
|* | 12|                                                                    | *|
|* | 13|     printf("%d %d\n", A, OTHER()); // 11 12                        | *|
|* | 14|     return (0);                                                    | *|
|* | 15| }                                                                  | *|
|* | 16|                                                                    | *|
|* |              _________         ____                                    | *|
|* | THERE IS ONE G_COUNTER AND ONE NEXT IN THE PROGRAM, ON EVERY           | *|
|* | COMPILER, AND <G_COUNTER> STARTS AT 10.                                | *|
|* |                                                                        | *|
|* |________________________________________________________________________| *|
|*                                                                            *|
|*    __________________                                                      *|
|*  _| MAIN AND WINMAIN |___________________________________________________  *|
|* | '""""""""""""""""""'                                                   | *|
|* |                                                                        | *|
|* | LINKER TAKES OVER BOTH. WRITE THEM AS USUAL:                           | *|
|* |                                                                        | *|
|* |  v [C LANGUAGE]                                                        | *|
|* | 1|                                                                     | *|
|* | 2| int                                                                 | *|
|* | 3|     main(int ARGC, char **ARGV)                                     | *|
|* | 4| {                                                                   | *|
|* | 5|     return (0);                                                     | *|
|* | 6| }                                                                   | *|
|* | 7|                                                                     | *|
|* |                                     ____                               | *|
|* | YOUR FUNCTION IS RENAMED, AND A NEW main RUNS THE SETUPS, YOUR         | *|
|* | FUNCTION, THEN THE SETDOWNS. WITH C23 AND C++, THE NEW <main> ALSO     | *|
|* | COPIES YOUR PARAMETER LIST, BECAUSE THERE <()> MEANS <(void)>.         | *|
|* |                                                                        | *|
|* |________________________________________________________________________| *|
|*                                                                            *|
|*    ___________________________                                             *|
|*  _| LIBRARIES THAT USE LINKER |__________________________________________  *|
|* | '"""""""""""""""""""""""""""'                                          | *|
|* |                                                                        | *|
|* | THE C PREPROCESSOR CAN'T ADD TO A MACRO, IT CAN ONLY REPLACE IT. SO A  | *|
|* | LIBRARY CAN'T PUT ITSELF INTO YOUR LISTS. **ONLY THE PROJECT WITH      | *|
|* | <main> DEFINES <EXPORT_LINKS>, <EXPORT_SETUPS> AND                     | *|
|* | EXPORT_SETDOWNS.**                                                     | *|
|* | ^^^^^^^^^^^^^^^                                                        | *|
|* | A LIBRARY DEFINES ITS OWN LISTS UNDER ITS OWN NAMES, THE SAME WAY CMT  | *|
|* | DOES WITH EXPORT_CMT_*, AND TELLS YOU ABOUT THEM IN A TEXT FILE:       | *|
|* |           ^^^^^^^^^^^^                                                 | *|
|* | LINKS.txt:                                                             | *|
|* |                                                                        | *|
|* |  v [C LANGUAGE]                                                        | *|
|* | 1|                                                                     | *|
|* | 2| For CMT Library's Auto Linker                                       | *|
|* | 3|                                                                     | *|
|* | 4| Include "LIBPNG/LINK.H" in the file that has main, then add:        | *|
|* | 5|                                                                     | *|
|* | 6| EXPORT_LIBPNG_LINKS                                                 | *|
|* | 7| EXPORT_LIBPNG_SETUPS                                                | *|
|* | 8| EXPORT_LIBPNG_SETDOWNS                                              | *|
|* | 9|                                                                     | *|
|* |                                                                        | *|
|* | AND YOU ADD THEM TO YOUR OWN LISTS:                                    | *|
|* |                                                                        | *|
|* |   v [C LANGUAGE]                                                       | *|
|* |  1|                                                                    | *|
|* |  2| #include "LIBPNG/LINK.H"                                           | *|
|* |  3|                                                                    | *|
|* |  4| #undef EXPORT_LINKS                                                | *|
|* |  5| #define EXPORT_LINKS EXPORT_LIBPNG_LINKS MYLIB_AT_MAIN             | *|
|* |  6|                                                                    | *|
|* |  7| #undef EXPORT_SETUPS                                               | *|
|* |  8| #define EXPORT_SETUPS EXPORT_LIBPNG_SETUPS MYLIB_SETUP             | *|
|* |  9|                                                                    | *|
|* | 10| #undef EXPORT_SETDOWNS                                             | *|
|* | 11| #define EXPORT_SETDOWNS MYLIB_SETDOWN EXPORT_LIBPNG_SETDOWNS       | *|
|* | 12|                                                                    | *|
|* | ____________________________                                           | *|
|* | SETDOWNS GO IN REVERSE ORDER, SO A LIBRARY IS SHUT DOWN ONLY AFTER     | *|
|* | THE CODE THAT USES IT.                                                 | *|
|* |               ______                                   _______         | *|
|* | THE LIBRARY'S LINK.H MUST DEFINE ITS THREE NAMES, WITH #ifndef         | *|
|* | DEFAULTS FOR THE PARTS YOUR PROJECT DOESN'T USE.                       | *|
|* |                                                                        | *|
|* |________________________________________________________________________| *|
|*                                                                            *|
|*    __________________________________                                      *|
|*  _| OLD COMPILERS WITH MANY .C FILES |___________________________________  *|
|* | '""""""""""""""""""""""""""""""""""'                                   | *|
|* |                                                                        | *|
|* | ON COMPILERS THAT CAN'T KEEP ONE COPY, THE OBJECTS ARE COMPILED IN THE | *|
|* | FILE WITH <main>. IF A HEADER IS USED IN A <.c> FILE BUT THE FILE WITH | *|
|* | <main> NEVER INCLUDES IT, ITS OBJECTS ARE NEVER COMPILED, AND YOU GET  | *|
|* | A LINK ERROR.                                                          | *|
|* |                                                                        | *|
|* | TO BE SAFE THERE, GIVE THE PROJECT ONE FILE THAT COMPILES EVERYTHING,  | *|
|* | AND PUT CMT_SETUP AT ITS END:                                          | *|
|* |         ^^^^^^^^^                                                      | *|
|* | SETUP.C:                                                               | *|
|* |                                                                        | *|
|* |  v [C LANGUAGE]                                                        | *|
|* | 1|                                                                     | *|
|* | 2| #define CMT_SETUP                                                   | *|
|* | 3| #include "MYLIB.H"                                                  | *|
|* | 4| #include "LIBPNG/LIBPNG.H"                                          | *|
|* | 5| #include "LINK.H"                                                   | *|
|* | 6| CMT_SETUP                                                           | *|
|* | 7|                                                                     | *|
|* |            __________                                    __            | *|
|* | AND DEFINE CMT_EXTERN BEFORE THE INCLUDES IN EVERY OTHER .c FILE,      | *|
|* | THE ONE WITH main INCLUDED.                                            | *|
|* |              ^^^^                                                      | *|
|* | ON MODERN COMPILERS YOU DON'T NEED ANY OF THIS.                        | *|
|* |                                                                        | *|
|* |________________________________________________________________________| *|
|*                                                                            *|
|*    __________                                                              *|
|*  _| ADVANCED |___________________________________________________________  *|
|* | '""""""""""'                                                           | *|
|* |                                                                        | *|
|* | YOU ONLY NEED THESE FOR OBJECTS THE MACROS ABOVE CAN'T HANDLE.         | *|
|* |                                                                        | *|
|* |________________________________________________________________________| *|
|*                                                                            *|
\******************************************************************************/

#ifndef LINKER_H
#define LINKER_H 202612 /* VERSION */

/* *********************** [v] TI CGT CCS (PUSH) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_push
#pragma CHECK_MISRA("-1.1")
/****** """"""""""""""^^^""
 * THIS FILE USES COMPILER EXTENSIONS: __declspec, __inline, __attribute__
 */
#pragma CHECK_MISRA("-2.2")
/****** """"""""""""""^^^""
 * THE END OF FILE TREATMENT USES "//"
 */
#pragma CHECK_MISRA("-5.1")
/****** """"""""""""""^^^""
 * SOME NAMES ARE LONGER THAN 31 CHARACTERS:
 * LOCALMACRO__LINK_MAIN_TAKES_ARGUMENTS
 */
#pragma CHECK_MISRA("-8.5")
/****** """"""""""""""^^^""
 * THIS HEADER-ONLY MODULE DEFINES ITS OBJECTS HERE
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
#pragma CHECK_MISRA("-19.12")
/****** """"""""""""""^^^^^""
 * SOME MACROS USE # / ## MORE THAN ONCE
 */
#pragma CHECK_MISRA("-19.13")
/****** """"""""""""""^^^^^""
 * THIS FILE USES THE # / ## OPERATORS
 */
#pragma CHECK_MISRA("-20.1")
/****** """"""""""""""^^^^""
 * THIS FILE DEFINES NAMES THAT START WITH "_": __CMT__END_OF_FILE__,
 * __LINK___INC, __SETUP___INC
 */
#endif /* __TI_COMPILER_VERSION__ */
/* *********************** [^] TI CGT CCS (PUSH) [^] ************************ */

/* **************************** [v] INCLUDES [v] **************************** */
#include "ENVIRONMENTS/KNR_STYLE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define KNR_STYLE
 * #define void
 */
#include "ATTRIBUTES/STDCALL.H"
/******* "^^^^^^^^^^^^^^^^^^^^"
 * #define STDCALL
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ************************* [v] KEEP ONE COPY [v] ************************** *\
 * CAN THE LINKER KEEP ONE COPY WHEN MANY FILES DEFINE THE SAME OBJECT?
 *
 * YES: CMT_LINK_ONCE IS DEFINED AND THE TWO TAGS MEAN "KEEP ONE COPY":
 *          LINK_VARIABLE(NAME) int NAME = 0;
 *          LINK_FUNCTION(NAME) int NAME(void) { ... }
 * NO:  THE TAGS ARE EMPTY AND ONE FILE DEFINES THE OBJECTS (THE FILE WITH
 *      main, OR THE CMT_SETUP FILE).
 *
 * RULES: DECLARE THE OBJECT WITH extern FIRST, AND GIVE EVERY VARIABLE A FIRST
 * VALUE (VISUAL C++ REFUSES THE TAG WITHOUT ONE).
 *
 * #define CMT_LINK_SOLO BEFORE THE FIRST INCLUDE TO SWITCH THIS OFF.
\* ************************* [v] KEEP ONE COPY [v] ************************** */
#ifndef CMT_LINK_SOLO

#ifdef _MSC_VER /* VISUAL C++ 6 AND NEWER, CLANG-CL */
#if (_MSC_VER >= 1200) /* 6.0+ (VISUAL C++ 6.0, 1998) */
#define CMT_LINK_ONCE
#define LINK_VARIABLE(NAME) __declspec(selectany)
#if (_MSC_VER >= 1300) /* 7.0+ (VISUAL STUDIO .NET 2002) */
#define LINK_FUNCTION(NAME) __declspec(noinline) __inline
#else /* _MSC_VER < 1300 */
#define LINK_FUNCTION(NAME) __inline
#endif /* _MSC_VER >= 1300 */
#endif /* _MSC_VER >= 1200 */
#endif /* _MSC_VER */

#ifndef CMT_LINK_ONCE
#ifdef __GNUC__ /* GCC, CLANG */
#if (__GNUC__ >= 3) /* 3.0+ (2001) */
#ifdef __ELF__ /* LINUX, BSD */
/*
 * NOT ".gnu.linkonce.t." FOR FUNCTIONS: THE JUMP TABLE OF A switch GOES TO
 * .rodata, AND THE LINKER STOPS WHEN IT THROWS AWAY THE CODE IT POINTS TO.
 * EVERY COPY STAYS UNTIL -Wl,--gc-sections DROPS THE UNUSED ONES.
 */
#define CMT_LINK_ONCE
#define LINK_VARIABLE(NAME) \
	__attribute__((weak, section(".gnu.linkonce.d." #NAME)))
#define LINK_FUNCTION(NAME) __attribute__((weak, section(".text." #NAME)))
#endif /* __ELF__ */

#ifdef __APPLE__ /* MAC (NOT TESTED) */
#define CMT_LINK_ONCE
#define LINK_VARIABLE(NAME) __attribute__((weak))
#define LINK_FUNCTION(NAME) __attribute__((weak))
#endif /* __APPLE__ */

#ifdef _WIN32 /* MINGW, CLANG FOR WINDOWS */
#define CMT_LINK_ONCE
#ifdef __clang__
#define LINK_VARIABLE(NAME) __attribute__((weak))
#define LINK_FUNCTION(NAME) __attribute__((weak))
#else /* GCC ON WINDOWS: "weak" IS BROKEN THERE, SO A NAMED LINK-ONCE SECTION */
#define LINK_VARIABLE(NAME) \
	__attribute__((\
		section(".data$cmt_" #NAME ",\"w\"\n\t.linkonce discard\n#")\
	))
#define LINK_FUNCTION(NAME) \
	__attribute__((noinline, section(".gnu.linkonce.t." #NAME)))
#endif /* __clang__ */
#endif /* _WIN32 */
#endif /* __GNUC__ >= 3 */
#endif /* __GNUC__ */
#endif /* !CMT_LINK_ONCE */

#ifndef CMT_LINK_ONCE
#ifdef __TINYC__ /* TCC (NOT ON WINDOWS) */
#ifndef _WIN32 /* WINDOWS */
#define CMT_LINK_ONCE
/* "__attribute", NOT "__attribute__": GLIBC ERASES THE LONG ONE FOR TCC */
#define LINK_VARIABLE(NAME) __attribute((weak))
#define LINK_FUNCTION(NAME) __attribute((weak))
#endif /* !_WIN32 */
#endif /* __TINYC__ */
#endif /* !CMT_LINK_ONCE */
#endif /* !CMT_LINK_SOLO */

#ifndef CMT_LINK_ONCE /* NO "KEEP ONE COPY": THE TAGS DO NOTHING */
#define LINK_VARIABLE(NAME)
#define LINK_FUNCTION(NAME)
#endif /* !CMT_LINK_ONCE */
/* ************************* [^] KEEP ONE COPY [^] ************************** */

/* *********************** [v] THREAD-LOCAL COPY [v] ************************ *\
 * THE SAME FOR A THREAD-LOCAL VARIABLE (ONE COPY PER THREAD, NOT PER FILE):
 *
 *     LINK_LOCAL(NAME) LOCAL int NAME = 0;
 *
 * CMT_LINK_LOCAL_ONCE IS DEFINED WHERE THE LINKER CAN DO IT. ELSEWHERE THE
 * TAG IS EMPTY AND ONE FILE DEFINES THE VARIABLE, LIKE OBJECTS WITHOUT A TAG.
 *
 * NOT ON VISUAL C++ (ONLY CLANG-CL WAS TESTED) AND NOT ON MINGW (EMULATED
 * THREAD-LOCAL VARIABLES).
\* *********************** [v] THREAD-LOCAL COPY [v] ************************ */
#ifdef CMT_LINK_ONCE

#ifdef __GNUC__ /* GCC, CLANG */
#ifdef __ELF__ /* LINUX, BSD */
#define CMT_LINK_LOCAL_ONCE
#define LINK_LOCAL(NAME) __attribute__((weak))
#endif /* __ELF__ */

#ifdef __APPLE__ /* MAC (NOT TESTED) */
#define CMT_LINK_LOCAL_ONCE
#define LINK_LOCAL(NAME) __attribute__((weak))
#endif /* __APPLE__ */
#endif /* __GNUC__ */

#ifndef CMT_LINK_LOCAL_ONCE
#ifdef __TINYC__ /* TCC */
#define CMT_LINK_LOCAL_ONCE
#define LINK_LOCAL(NAME) __attribute((weak))
#endif /* __TINYC__ */
#endif /* !CMT_LINK_LOCAL_ONCE */

#ifndef CMT_LINK_LOCAL_ONCE
#ifdef _MSC_VER
#ifdef __clang__ /* CLANG-CL */
#define CMT_LINK_LOCAL_ONCE
#define LINK_LOCAL(NAME) __declspec(selectany)
#endif /* __clang__ */
#endif /* _MSC_VER */
#endif /* !CMT_LINK_LOCAL_ONCE */

#endif /* CMT_LINK_ONCE */

#ifndef CMT_LINK_LOCAL_ONCE /* THE TAG DOES NOTHING */
#define LINK_LOCAL(NAME)
#endif /* !CMT_LINK_LOCAL_ONCE */
/* *********************** [^] THREAD-LOCAL COPY [^] ************************ */

/* ************************ [v] WHERE OBJECTS GO [v] ************************ *\
 * OBJECTS WITH A TAG (LINK_VARIABLE, LINK_FUNCTION):
 * CMT_LINK_NOW:          COMPILE THEM WHERE THE MODULE IS INCLUDED (EVERY FILE
 *                        WITH CMT_LINK_ONCE, OR THE CMT_SETUP FILE WITHOUT IT).
 * CMT_LINK_AT_MAIN:      HAND THEM TO main (NOT NOW, NOT A CMT_EXTERN FILE).
 *
 * OBJECTS THAT CAN NOT TAKE A TAG (ASSEMBLY TABLES):
 * CMT_LINK_SOLO_NOW:     COMPILE THEM HERE (THE CMT_SETUP FILE).
 * CMT_LINK_SOLO_AT_MAIN: HAND THEM TO main (NOT CMT_SETUP, NOT CMT_EXTERN).
 *
 * A MODULE WITH THREAD-LOCAL VARIABLES (LINK_LOCAL):
 * CMT_LINK_LOCAL_NOW:     CMT_LINK_NOW WITH CMT_LINK_LOCAL_ONCE, ELSE
 *                         CMT_LINK_SOLO_NOW.
 * CMT_LINK_LOCAL_AT_MAIN: CMT_LINK_AT_MAIN WITH CMT_LINK_LOCAL_ONCE, ELSE
 *                         CMT_LINK_SOLO_AT_MAIN.
 *
 * NONE OF THEM:          A CMT_EXTERN FILE: THE CMT_SETUP FILE HAS THEM.
\* ************************ [v] WHERE OBJECTS GO [v] ************************ */
#ifdef CMT_LINK_ONCE
#define CMT_LINK_NOW
#endif /* CMT_LINK_ONCE */

#ifdef CMT_SETUP
#define CMT_LINK_SOLO_NOW
#ifndef CMT_LINK_NOW
#define CMT_LINK_NOW
#endif /* !CMT_LINK_NOW */
#else /* !CMT_SETUP */
#ifndef CMT_EXTERN
#define CMT_LINK_SOLO_AT_MAIN
#ifndef CMT_LINK_NOW
#define CMT_LINK_AT_MAIN
#endif /* !CMT_LINK_NOW */
#endif /* !CMT_EXTERN */
#endif /* CMT_SETUP */

#ifdef CMT_LINK_LOCAL_ONCE
#ifdef CMT_LINK_NOW
#define CMT_LINK_LOCAL_NOW
#endif /* CMT_LINK_NOW */

#ifdef CMT_LINK_AT_MAIN
#define CMT_LINK_LOCAL_AT_MAIN
#endif /* CMT_LINK_AT_MAIN */
#else /* !CMT_LINK_LOCAL_ONCE */
#ifdef CMT_LINK_SOLO_NOW
#define CMT_LINK_LOCAL_NOW
#endif /* CMT_LINK_SOLO_NOW */

#ifdef CMT_LINK_SOLO_AT_MAIN
#define CMT_LINK_LOCAL_AT_MAIN
#endif /* CMT_LINK_SOLO_AT_MAIN */
#endif /* CMT_LINK_LOCAL_ONCE */
/* ************************ [^] WHERE OBJECTS GO [^] ************************ */

/* ********************** [v] SETUP AND SETDOWN [v] ************************* *\
 * A MODULE'S SETUP AND SETDOWN CODE IS COMPILED AS TWO FUNCTIONS. PUT THEM
 * WITH THE MODULE'S OBJECTS, SO THEY ARE COMPILED WHERE THE OBJECTS ARE:
 *
 *     LINK_SETUP(MUTEX, CODE)   -> void CMT_SETUP__MUTEX(void) {CODE}
 *     LINK_SETDOWN(MUTEX, CODE) -> void CMT_SETDOWN__MUTEX(void) {CODE}
 *
 * main CALLS THEM IN ONE OF TWO WAYS:
 *
 *     CMT_CALL_SETUP(MUTEX) -> THE FILE WITH main INCLUDED THE MODULE
 *     CMT_RUN_SETUP(MUTEX)  -> IT DID NOT: CALL IT ONLY IF SOME FILE HAS IT
 *
 * "ONLY IF SOME FILE HAS IT" NEEDS THE LINKER:
 *   CMT_LINK_WEAK     GCC, CLANG, TCC: A WEAK REFERENCE IS 0 IF NOBODY HAS IT
 *   CMT_LINK_ALIAS    VISUAL C++ 7+, CLANG-CL: A MISSING ONE BECOMES
 *                     CMT_LINK_NOTHING() (/alternatename IN THE .INC FILES)
 *   CMT_LINK_POINTER  VISUAL C++ 6: A POINTER THAT STAYS 0 IF NOBODY SETS IT
 *                     (THE EMPTY POINTER IS IN THE .INC FILES)
 *   (NONE)            CMT_RUN_* IS EMPTY: ONLY MODULES main INCLUDED RUN
\* ********************** [v] SETUP AND SETDOWN [v] ************************* */
#ifdef CMT_LINK_ONCE
#ifdef _MSC_VER /* MSVC */
#ifndef __cplusplus /* NOT IN C++: THE NAMES ARE MANGLED THERE */
#if (_MSC_VER >= 1300) /* 7.0+ (VISUAL STUDIO .NET 2002) */
#define CMT_LINK_ALIAS
#else /* _MSC_VER < 1300 */
#define CMT_LINK_POINTER
#endif /* _MSC_VER >= 1300 */
#endif /* !__cplusplus */
#else /* !_MSC_VER */
#define CMT_LINK_WEAK
#ifdef __APPLE__ /* NOT TESTED ON A MAC: KEEP THE OLD RULE THERE */
#undef CMT_LINK_WEAK
#endif /* __APPLE__ */
#ifdef __clang__ /* CLANG FOR WINDOWS: THE 0 CAN WIN OVER THE FUNCTION */
#ifdef _WIN32 /* WINDOWS */
#undef CMT_LINK_WEAK
#endif /* _WIN32 */
#endif /* __clang__ */
#endif /* _MSC_VER */
#endif /* CMT_LINK_ONCE */

#ifndef KNR_STYLE /* STANDARD C */
#define LOCALMACRO__LINK_TYPE(NAME) void NAME(void)
#else /* K&R */
#define LOCALMACRO__LINK_TYPE(NAME) int NAME()
#endif /* !KNR_STYLE */

#define LOCALMACRO__LINK_HEAD(NAME) \
	extern LOCALMACRO__LINK_TYPE(NAME);\
	LINK_FUNCTION(NAME) LOCALMACRO__LINK_TYPE(NAME)

#define CMT_CALL_SETUP(NAME) \
	{\
		extern LOCALMACRO__LINK_TYPE(CMT_SETUP__##NAME);\
		\
		CMT_SETUP__##NAME();\
	}
#define CMT_CALL_SETDOWN(NAME) \
	{\
		extern LOCALMACRO__LINK_TYPE(CMT_SETDOWN__##NAME);\
		\
		CMT_SETDOWN__##NAME();\
	}

#ifdef CMT_LINK_POINTER
#define LINK_SETUP(NAME, CODE) \
	LOCALMACRO__LINK_HEAD(CMT_SETUP__##NAME)\
	{\
		CODE\
	}\
	LINK_VARIABLE(CMT_P_SETUP__##NAME) void\
		(*CMT_P_SETUP__##NAME)(void) = CMT_SETUP__##NAME;
#define LINK_SETDOWN(NAME, CODE) \
	LOCALMACRO__LINK_HEAD(CMT_SETDOWN__##NAME)\
	{\
		CODE\
	}\
	LINK_VARIABLE(CMT_P_SETDOWN__##NAME) void\
		(*CMT_P_SETDOWN__##NAME)(void) = CMT_SETDOWN__##NAME;
#define CMT_RUN_SETUP(NAME) \
	if (CMT_P_SETUP__##NAME)\
		(*CMT_P_SETUP__##NAME)();
#define CMT_RUN_SETDOWN(NAME) \
	if (CMT_P_SETDOWN__##NAME)\
		(*CMT_P_SETDOWN__##NAME)();
#else /* !CMT_LINK_POINTER */
#define LINK_SETUP(NAME, CODE) \
	LOCALMACRO__LINK_HEAD(CMT_SETUP__##NAME)\
	{\
		CODE\
	}
#define LINK_SETDOWN(NAME, CODE) \
	LOCALMACRO__LINK_HEAD(CMT_SETDOWN__##NAME)\
	{\
		CODE\
	}
#endif /* CMT_LINK_POINTER */

#ifdef CMT_LINK_WEAK
#ifdef __TINYC__
#define LOCALMACRO__WEAK __attribute((weak))
#else /* !__TINYC__ */
#define LOCALMACRO__WEAK __attribute__((weak))
#endif /* __TINYC__ */

#define CMT_RUN_SETUP(NAME) \
	{\
		extern LOCALMACRO__WEAK LOCALMACRO__LINK_TYPE(CMT_SETUP__##NAME);\
		\
		if (CMT_SETUP__##NAME)\
			CMT_SETUP__##NAME();\
	}
#define CMT_RUN_SETDOWN(NAME) \
	{\
		extern LOCALMACRO__WEAK LOCALMACRO__LINK_TYPE(CMT_SETDOWN__##NAME);\
		\
		if (CMT_SETDOWN__##NAME)\
			CMT_SETDOWN__##NAME();\
	}
#endif /* CMT_LINK_WEAK */

#ifdef CMT_LINK_ALIAS
#define CMT_RUN_SETUP(NAME) \
	{\
		extern LOCALMACRO__LINK_TYPE(CMT_SETUP__##NAME);\
		\
		CMT_SETUP__##NAME();\
	}
#define CMT_RUN_SETDOWN(NAME) \
	{\
		extern LOCALMACRO__LINK_TYPE(CMT_SETDOWN__##NAME);\
		\
		CMT_SETDOWN__##NAME();\
	}

LOCALMACRO__LINK_HEAD(CMT_LINK_NOTHING) /* WHAT A MISSING ONE BECOMES */
{}
#endif /* CMT_LINK_ALIAS */

#ifndef CMT_RUN_SETUP /* NONE OF THEM */
#define CMT_RUN_SETUP(NAME)
#define CMT_RUN_SETDOWN(NAME)
#endif /* !CMT_RUN_SETUP */
/* ********************** [^] SETUP AND SETDOWN [^] ************************* */

/* **************************** [v] THE LISTS [v] *************************** *\
 * WHAT main COMPILES AND RUNS:
 *
 *     EXPORT_CMT_LINKS     EXPORT_LINKS     OBJECTS HANDED TO main
 *     EXPORT_CMT_SETUPS    EXPORT_SETUPS    RUN BEFORE YOUR main
 *     EXPORT_CMT_SETDOWNS  EXPORT_SETDOWNS  RUN AFTER YOUR main
 *
 * THE EXPORT_CMT_* LISTS ARE CMT'S OWN (CMT/LINK.INL). THE EXPORT_* LISTS ARE
 * YOURS: #undef AND #define THEM IN THE FILE WITH main. THEY ARE ONLY USED AT
 * main, SO THE ORDER OF THE INCLUDES DOES NOT MATTER.
\* **************************** [v] THE LISTS [v] *************************** */
#ifndef EXPORT_LINKS
#define EXPORT_LINKS
#endif /* !EXPORT_LINKS */

#ifndef EXPORT_SETUPS
#define EXPORT_SETUPS
#endif /* !EXPORT_SETUPS */

#ifndef EXPORT_SETDOWNS
#define EXPORT_SETDOWNS
#endif /* !EXPORT_SETDOWNS */

#include "CMT/LINK.INL"
/******* "^^^^^^^^^^^^"
 * #define EXPORT_CMT_LINKS
 * #define EXPORT_CMT_SETUPS
 * #define EXPORT_CMT_SETDOWNS
 */
/* **************************** [^] THE LISTS [^] *************************** */

/* ************************** [v] main WRAPPER [v] ************************** *\
 * YOUR "int main(...)" BECOMES "int __MAIN__(...)", AND A NEW main RUNS THE
 * SETUPS, YOUR main, THEN THE SETDOWNS. THE "int" YOU WROTE BEFORE main LANDS
 * ON A DUMMY VARIABLE:
 *
 *     int main(void)  ->  int __CMT_JAILBREAK_VARIABLE__;
 *     ... int __MAIN__(void)
 *
 * C23 AND C++ READ "()" AS "(void)", SO THERE main TAKES YOUR PARAMETERS TOO
 * AND __MAIN__ IS DECLARED WITH THEM.
 *
 * THE CMT_SETUP FILE: PUT CMT_SETUP AT ITS END. IT BECOMES THE TWO FUNCTIONS
 * THAT RUN THE LISTS, AND THE main OF EVERY CMT_EXTERN FILE CALLS THEM.
\* ************************** [v] main WRAPPER [v] ************************** */
#ifdef CMT_SETUP
#undef CMT_SETUP
#define CMT_SETUP \
	LOCALMACRO__LINK_HEAD(__CMT_CONSTRUCTOR__)\
	{\
		EXPORT_CMT_SETUPS\
		EXPORT_SETUPS\
	}\
	\
	LOCALMACRO__LINK_HEAD(__CMT_DESTRUCTOR__)\
	{\
		EXPORT_SETDOWNS\
		EXPORT_CMT_SETDOWNS\
	}
#endif /* CMT_SETUP */

#ifdef CMT_EXTERN
extern LOCALMACRO__LINK_TYPE(__CMT_CONSTRUCTOR__);
extern LOCALMACRO__LINK_TYPE(__CMT_DESTRUCTOR__);

#define LOCALMACRO__LINK_START __CMT_CONSTRUCTOR__();
#define LOCALMACRO__LINK_STOP __CMT_DESTRUCTOR__();
#else /* !CMT_EXTERN */
#define LOCALMACRO__LINK_START \
	{\
		EXPORT_CMT_SETUPS\
		EXPORT_SETUPS\
	}
#define LOCALMACRO__LINK_STOP \
	{\
		EXPORT_SETDOWNS\
		EXPORT_CMT_SETDOWNS\
	}
#endif /* CMT_EXTERN */

#define LOCALMACRO__LINK_OBJECTS \
	__CMT_JAILBREAK_VARIABLE__;\
	EXPORT_CMT_LINKS\
	EXPORT_LINKS

#ifdef __cplusplus /* C++: "()" IS "(void)" */
#if (__cplusplus >= 201103L)
#define LOCALMACRO__LINK_MAIN_TAKES_ARGUMENTS
#endif /* __cplusplus >= 201103L */
#ifdef _MSC_VER
#if (_MSC_VER >= 1400)
#define LOCALMACRO__LINK_MAIN_TAKES_ARGUMENTS
#endif /* _MSC_VER >= 1400 */
#endif /* _MSC_VER */
#ifdef __GNUC__
#define LOCALMACRO__LINK_MAIN_TAKES_ARGUMENTS
#endif /* __GNUC__ */
#else /* !__cplusplus */
#ifdef __STDC_VERSION__
#if (__STDC_VERSION__ > 201710L) /* C23: "()" IS "(void)" */
#define LOCALMACRO__LINK_MAIN_TAKES_ARGUMENTS
#endif /* __STDC_VERSION__ > 201710L */
#endif /* __STDC_VERSION__ */
#endif /* __cplusplus */

#undef main
#undef WinMain

#ifdef LOCALMACRO__LINK_MAIN_TAKES_ARGUMENTS
#undef LOCALMACRO__LINK_MAIN_TAKES_ARGUMENTS
#define main(...) \
	LOCALMACRO__LINK_OBJECTS\
	extern int	__MAIN__(__VA_ARGS__);\
	\
	int\
		main(int ARGC, char **ARGV)\
	{\
		int	RESULT;\
		\
		LOCALMACRO__LINK_START\
		RESULT = ((int (*)(int, char **))__MAIN__)(ARGC, ARGV);\
		LOCALMACRO__LINK_STOP\
		return (RESULT);\
	}\
	\
	int	__MAIN__(__VA_ARGS__)
#define WinMain(...) \
	LOCALMACRO__LINK_OBJECTS\
	extern int	__WIN_MAIN__(__VA_ARGS__);\
	\
	int\
		STDCALL WinMain(\
			void *HANDLE_INSTANCE, \
			void *HANDLE_PREVIOUS_INSTANCE, \
			char *CMD_LINE, \
			int CMD_SHOW\
		)\
	{\
		int	RESULT;\
		\
		LOCALMACRO__LINK_START\
		RESULT = ((int (*)(void *, void *, char *, int))__WIN_MAIN__)(\
			HANDLE_INSTANCE, \
			HANDLE_PREVIOUS_INSTANCE, \
			CMD_LINE, \
			CMD_SHOW\
		);\
		LOCALMACRO__LINK_STOP\
		return (RESULT);\
	}\
	\
	int	__WIN_MAIN__(__VA_ARGS__)
#else /* !LOCALMACRO__LINK_MAIN_TAKES_ARGUMENTS */
#ifndef KNR_STYLE /* STANDARD C */
#define main \
	LOCALMACRO__LINK_OBJECTS\
	extern int	__MAIN__();\
	\
	int\
		main(int ARGC, char **ARGV)\
	{\
		int	RESULT;\
		\
		LOCALMACRO__LINK_START\
		RESULT = ((int (*)(int, char **))__MAIN__)(ARGC, ARGV);\
		LOCALMACRO__LINK_STOP\
		return (RESULT);\
	}\
	\
	int	__MAIN__
#define WinMain \
	LOCALMACRO__LINK_OBJECTS\
	extern int	__WIN_MAIN__();\
	\
	int\
		STDCALL WinMain(\
			void *HANDLE_INSTANCE, \
			void *HANDLE_PREVIOUS_INSTANCE, \
			char *CMD_LINE, \
			int CMD_SHOW\
		)\
	{\
		int	RESULT;\
		\
		LOCALMACRO__LINK_START\
		RESULT = ((int (*)(void *, void *, char *, int))__WIN_MAIN__)(\
			HANDLE_INSTANCE, \
			HANDLE_PREVIOUS_INSTANCE, \
			CMD_LINE, \
			CMD_SHOW\
		);\
		LOCALMACRO__LINK_STOP\
		return (RESULT);\
	}\
	\
	int	__WIN_MAIN__
#else /* K&R */
#define main \
	LOCALMACRO__LINK_OBJECTS\
	extern int	__MAIN__();\
	\
	int\
		main(ARGC, ARGV)\
		int		ARGC;\
		char	**ARGV;\
	{\
		int	RESULT;\
		\
		LOCALMACRO__LINK_START\
		RESULT = __MAIN__(ARGC, ARGV);\
		LOCALMACRO__LINK_STOP\
		return (RESULT);\
	}\
	\
	int	__MAIN__
#define WinMain \
	LOCALMACRO__LINK_OBJECTS\
	extern int	__WIN_MAIN__();\
	\
	int\
		STDCALL WinMain(\
			HANDLE_INSTANCE, \
			HANDLE_PREVIOUS_INSTANCE, \
			CMD_LINE, \
			CMD_SHOW\
		)\
		char	*HANDLE_INSTANCE;\
		char	*HANDLE_PREVIOUS_INSTANCE;\
		char	*CMD_LINE;\
		int		CMD_SHOW;\
	{\
		int	RESULT;\
		\
		LOCALMACRO__LINK_START\
		RESULT = __WIN_MAIN__(\
			HANDLE_INSTANCE, \
			HANDLE_PREVIOUS_INSTANCE, \
			CMD_LINE, \
			CMD_SHOW\
		);\
		LOCALMACRO__LINK_STOP\
		return (RESULT);\
	}\
	\
	int	__WIN_MAIN__
#endif /* !KNR_STYLE */
#endif /* LOCALMACRO__LINK_MAIN_TAKES_ARGUMENTS */
/* ************************** [^] main WRAPPER [^] ************************** */

/* ************************ [v] TI CGT CCS (POP) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_pop
#endif /* __TI_COMPILER_VERSION__ */
/* ************************ [^] TI CGT CCS (POP) [^] ************************ */
#endif /* !LINKER_H */

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
