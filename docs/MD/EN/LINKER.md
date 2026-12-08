<p align="center">
 <img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/BANNERS/AUTO_LINKER_HEADER.png" alt="Header" style="width: 100%;"/>
 <img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/LINKER.gif" width="128" height="128"/>
</p>

# LINKER

> ## ⚠️ Important
> ### File location: [**[📜 CMT/LINKER.H](https://github.com/TeomanDeniz/CMT/blob/main/LINKER.H)**]
> ### How to include:
> Direct include:
> ```c
> #include "CMT/LINKER.H"
> ```

## Abstract

LINKER lets a header-only library define functions and global variables inside its headers, and still end up with **one copy** of each in the final program, no matter how many `.c` files include them.

It is the Auto Linker of CMT. Every CMT module marked with the **`AUTO-LINKER`** tag uses it. But it is a module on its own too, so you can use it for your own headers and libraries, even if you don't use anything else from CMT.

It also gives you **setup** and **setdown** code: code that runs before your `main` starts and after it returns, so a module can prepare and clean its own globals.

How it works:

* **Modern compilers.** The linker is told to keep one copy and throw the rest away. Every `.c` file that includes the header compiles the objects, and the linker keeps one. Nothing else to do.
* **Old or plain compilers.** There is no way to tell the linker that. So LINKER takes over your `main` (or `WinMain`), and the objects are compiled once, in the file that has it.

The same header works on both. You don't write anything special per compiler.

**It works per linked image.** An `.exe` and a `.dll` each get their own copy. LINKER is for static linking only.

## Compilers

| Compiler                         | Keep one copy                                   | Setup of a module `main` never included |
| -------------------------------- | ----------------------------------------------- | --------------------------------------- |
| Visual C++ 6                     | `__declspec(selectany)`, `__inline`             | Yes (a pointer)                         |
| Visual C++ 7 and newer, clang-cl | `__declspec(selectany)`, `__declspec(noinline)` | Yes (`/alternatename`)                  |
| GCC, Clang (Linux, BSD)          | `weak` (`.gnu.linkonce` for variables)          | Yes (`weak`)                            |
| GCC (MinGW)                      | `.linkonce discard` sections                    | Yes (`weak`)                            |
| Clang (Windows)                  | `weak`                                          | No                                      |
| Clang (MacOS, not tested)        | `weak`                                          | No                                      |
| TCC (not on Windows)             | `weak`                                          | Yes (`weak`)                            |
| Anything else (MSC, Watcom...)   | No: the file with `main` compiles them          | No                                      |

In C++, only GCC and Clang run the setups of modules `main` never included. With Visual C++, only the modules the file with `main` includes run their setups there.

MinGW's link-once sections don't survive `-flto`. If you build with `-flto` on MinGW, define `CMT_LINK_SOLO`.

On Linux and BSD every file keeps its copy of a function, and the linker uses one of them. Link with **`-Wl,--gc-sections`** to drop the unused copies. (A link-once section would drop them by itself, but it breaks on any function whose `switch` gets a jump table.)

## Contents

| Contents List                      |
| ---------------------------------- |
| `#define LINK_VARIABLE(NAME)`      |
| `#define LINK_FUNCTION(NAME)`      |
| `#define LINK_SETUP(NAME, CODE)`   |
| `#define LINK_SETDOWN(NAME, CODE)` |
| `#define CMT_CALL_SETUP(NAME)`     |
| `#define CMT_CALL_SETDOWN(NAME)`   |
| `#define CMT_RUN_SETUP(NAME)`      |
| `#define CMT_RUN_SETDOWN(NAME)`    |
| `#define CMT_LINK_ONCE`            |
| `#define CMT_LINK_NOW`             |
| `#define CMT_LINK_AT_MAIN`         |
| `#define CMT_LINK_SOLO_NOW`        |
| `#define CMT_LINK_SOLO_AT_MAIN`    |
| `#define LINK_LOCAL(NAME)`         |
| `#define CMT_LINK_LOCAL_ONCE`      |
| `#define CMT_LINK_LOCAL_NOW`       |
| `#define CMT_LINK_LOCAL_AT_MAIN`   |
| `#define EXPORT_LINKS`             |
| `#define EXPORT_SETUPS`            |
| `#define EXPORT_SETDOWNS`          |
| `#define EXPORT_CMT_LINKS`         |
| `#define EXPORT_CMT_SETUPS`        |
| `#define EXPORT_CMT_SETDOWNS`      |

Switches you can define before the first include:

| Switch          | What it does                                                     |
| --------------- | ---------------------------------------------------------------- |
| `CMT_LINK_SOLO` | Never ask the linker to keep one copy, act like a plain compiler |
| `CMT_SETUP`     | This file compiles every object (one file of the project)        |
| `CMT_EXTERN`    | This file compiles nothing, the `CMT_SETUP` file has them        |

----

### `LINK_VARIABLE` and `LINK_FUNCTION`

```c
#define LINK_VARIABLE(NAME)
#define LINK_FUNCTION(NAME)
```

Put them right before the definition of a global variable or a function. They mean "keep one copy". On compilers that can't do that, they are empty.

`NAME` is the name of the object you define.

Rules:

* Declare the object with `extern` first.
* **Give every variable a first value.** Visual C++ refuses the tag without one.

**Example**:
```c
extern int	G_COUNTER;
extern int	NEXT(void);

LINK_VARIABLE(G_COUNTER) int	G_COUNTER = 0;

LINK_FUNCTION(NEXT) int
	NEXT(void)
{
	return (++G_COUNTER);
}
```

----

### `CMT_LINK_NOW` and `CMT_LINK_AT_MAIN`

```c
#define CMT_LINK_ONCE
#define CMT_LINK_NOW
#define CMT_LINK_AT_MAIN
```

These tell your header where its objects must be compiled:

| Macro              | Defined when                                         | Your header           |
| ------------------ | ---------------------------------------------------- | --------------------- |
| `CMT_LINK_ONCE`    | The compiler can keep one copy                       | Nothing to do         |
| `CMT_LINK_NOW`     | Keep one copy works, or this is the `CMT_SETUP` file | Compiles them here    |
| `CMT_LINK_AT_MAIN` | Not now, and not a `CMT_EXTERN` file                 | Leaves them to `main` |

So your header keeps its objects inside one macro, writes it out when `CMT_LINK_NOW` is defined, and hands it to `main` when `CMT_LINK_AT_MAIN` is defined:

```c
#define MYLIB_LINKS \
	LINK_VARIABLE(G_COUNTER) int	G_COUNTER = 0;\
	LINK_FUNCTION(NEXT) int\
		NEXT(void)\
	{\
		return (++G_COUNTER);\
	}

#ifdef CMT_LINK_NOW
MYLIB_LINKS
#endif /* CMT_LINK_NOW */

#ifdef CMT_LINK_AT_MAIN
#undef MYLIB_AT_MAIN
#define MYLIB_AT_MAIN MYLIB_LINKS
#endif /* CMT_LINK_AT_MAIN */
```

`main` writes out `MYLIB_AT_MAIN` through your `EXPORT_LINKS` list (see below).

----

### `CMT_LINK_SOLO_NOW` and `CMT_LINK_SOLO_AT_MAIN`

```c
#define CMT_LINK_SOLO_NOW
#define CMT_LINK_SOLO_AT_MAIN
```

The same, for objects that **can't take a tag**: thread-local variables, functions written in assembly, and such. These are always compiled once, by the old rule:

| Macro                   | Defined when                      |
| ----------------------- | --------------------------------- |
| `CMT_LINK_SOLO_NOW`     | This is the `CMT_SETUP` file      |
| `CMT_LINK_SOLO_AT_MAIN` | Not `CMT_SETUP`, not `CMT_EXTERN` |

Objects like these only exist if the file with `main` includes their header (or there is a `CMT_SETUP` file).

----

### `LINK_LOCAL`

```c
#define LINK_LOCAL(NAME)
#define CMT_LINK_LOCAL_ONCE
#define CMT_LINK_LOCAL_NOW
#define CMT_LINK_LOCAL_AT_MAIN
```

The same as `LINK_VARIABLE`, for a **thread-local** variable (one copy per thread, not per file):

```c
extern LOCAL int	G_DEPTH;

LINK_LOCAL(G_DEPTH) LOCAL int	G_DEPTH = 0;
```

The linker can't do this everywhere, so `CMT_LINK_LOCAL_ONCE` tells you where it can:

| Compiler                       | `LINK_LOCAL`             |
| ------------------------------ | ------------------------ |
| GCC, Clang (Linux, BSD, MacOS) | `weak`                   |
| TCC                            | `weak`                   |
| clang-cl                       | `__declspec(selectany)`  |
| Visual C++                     | Empty (not tested yet)   |
| MinGW                          | Empty (emulated threads) |

A header with thread-local variables uses `CMT_LINK_LOCAL_NOW` and `CMT_LINK_LOCAL_AT_MAIN` in place of `CMT_LINK_NOW` and `CMT_LINK_AT_MAIN`. Where `LINK_LOCAL` works they are the same, and elsewhere they follow the old rule of `CMT_LINK_SOLO_NOW` and `CMT_LINK_SOLO_AT_MAIN`.

----

### `LINK_SETUP` and `LINK_SETDOWN`

```c
#define LINK_SETUP(NAME, CODE)
#define LINK_SETDOWN(NAME, CODE)
```

Defines the code a module runs before `main` starts (setup) and after `main` returns (setdown). They become two functions, so **put them inside your objects macro**, next to the objects they work on.

`NAME` is the name of your module, and it must be unique in the project. `CODE` is the code itself.

**Example**:
```c
#define MYLIB_LINKS \
	LINK_VARIABLE(G_COUNTER) int	G_COUNTER = 0;\
	LINK_SETUP(MYLIB, G_COUNTER = 10;)\
	LINK_SETDOWN(MYLIB, G_COUNTER = 0;)
```

----

### `CMT_CALL_SETUP` and `CMT_RUN_SETUP`

```c
#define CMT_CALL_SETUP(NAME)
#define CMT_CALL_SETDOWN(NAME)
#define CMT_RUN_SETUP(NAME)
#define CMT_RUN_SETDOWN(NAME)
```

These run the setup or setdown of the module `NAME`. You only use them in your lists:

| Macro                  | Use it when                                                   |
| ---------------------- | ------------------------------------------------------------- |
| `CMT_CALL_SETUP(NAME)` | The file with `main` included the module                      |
| `CMT_RUN_SETUP(NAME)`  | It did not: run it only if some other file has it (see above) |

So your header switches its name to `CMT_CALL_SETUP`, and your list keeps `CMT_RUN_SETUP` as the default:

```c
/* IN YOUR HEADER */
#undef MYLIB_SETUP
#define MYLIB_SETUP CMT_CALL_SETUP(MYLIB)

/* IN YOUR LIST */
#ifndef MYLIB_SETUP
#define MYLIB_SETUP CMT_RUN_SETUP(MYLIB)
#endif /* !MYLIB_SETUP */
```

**Visual C++ 7 and newer** needs one more line for `CMT_RUN_SETUP`, in your list, so a missing setup becomes "nothing":

```c
#ifdef CMT_LINK_ALIAS
#ifdef _M_IX86 /* 32-BIT NAMES START WITH "_" */
#pragma comment(linker, "/alternatename:_CMT_SETUP__MYLIB=_CMT_LINK_NOTHING")
#else /* !_M_IX86 */
#pragma comment(linker, "/alternatename:CMT_SETUP__MYLIB=CMT_LINK_NOTHING")
#endif /* _M_IX86 */
#endif /* CMT_LINK_ALIAS */
```

If you don't want that, leave the default empty. Then only the modules the file with `main` includes run their setups, on every compiler.

----

### `EXPORT_LINKS`, `EXPORT_SETUPS` and `EXPORT_SETDOWNS`

```c
#define EXPORT_LINKS
#define EXPORT_SETUPS
#define EXPORT_SETDOWNS
```

**These are your project's lists.** LINKER defines them empty, and you fill them in a small header of your own (I call it `LINK.H` here), included in the file that has `main`.

`main` uses them like this:

1. `EXPORT_CMT_LINKS` and `EXPORT_LINKS` are written out before `main`
2. `EXPORT_CMT_SETUPS`
3. `EXPORT_SETUPS`
4. Your `main`
5. `EXPORT_SETDOWNS`
6. `EXPORT_CMT_SETDOWNS`

`EXPORT_CMT_LINKS`, `EXPORT_CMT_SETUPS` and `EXPORT_CMT_SETDOWNS` are the lists of CMT's own modules. LINKER fills them by itself, don't touch them.

**Example** (`LINK.H`):
```c
#ifndef LINK_H
#define LINK_H

#ifndef MYLIB_AT_MAIN
#define MYLIB_AT_MAIN
#endif /* !MYLIB_AT_MAIN */

#ifndef MYLIB_SETUP
#define MYLIB_SETUP CMT_RUN_SETUP(MYLIB)
#endif /* !MYLIB_SETUP */

#ifndef MYLIB_SETDOWN
#define MYLIB_SETDOWN CMT_RUN_SETDOWN(MYLIB)
#endif /* !MYLIB_SETDOWN */

#undef EXPORT_LINKS
#define EXPORT_LINKS MYLIB_AT_MAIN

#undef EXPORT_SETUPS
#define EXPORT_SETUPS MYLIB_SETUP

#undef EXPORT_SETDOWNS
#define EXPORT_SETDOWNS MYLIB_SETDOWN

#endif /* !LINK_H */
```

The `#ifndef` parts matter: if the file with `main` never includes your header, the names still mean something.

The order of the includes doesn't matter. Everything is written out at `main`.

----

## Full Example

`MYLIB.H`:
```c
#ifndef MYLIB_H
#define MYLIB_H

#include "CMT/LINKER.H"

extern int	G_COUNTER;
extern int	NEXT(void);

#define MYLIB_LINKS \
	LINK_VARIABLE(G_COUNTER) int	G_COUNTER = 0;\
	LINK_FUNCTION(NEXT) int\
		NEXT(void)\
	{\
		return (++G_COUNTER);\
	}\
	LINK_SETUP(MYLIB, G_COUNTER = 10;)\
	LINK_SETDOWN(MYLIB, G_COUNTER = 0;)

#ifdef CMT_LINK_NOW
MYLIB_LINKS
#endif /* CMT_LINK_NOW */

#ifdef CMT_LINK_AT_MAIN
#undef MYLIB_AT_MAIN
#define MYLIB_AT_MAIN MYLIB_LINKS
#endif /* CMT_LINK_AT_MAIN */

#undef MYLIB_SETUP
#define MYLIB_SETUP CMT_CALL_SETUP(MYLIB)

#undef MYLIB_SETDOWN
#define MYLIB_SETDOWN CMT_CALL_SETDOWN(MYLIB)

#endif /* !MYLIB_H */
```

`OTHER.C`:
```c
#include "MYLIB.H"

int
	OTHER(void)
{
	return (NEXT());
}
```

`MAIN.C`:
```c
#include <stdio.h>
#include "LINK.H"
#include "MYLIB.H"

extern int	OTHER(void);

int
	main(void)
{
	const int	A = NEXT();

	printf("%d %d\n", A, OTHER()); /* 11 12 */
	return (0);
}
```

There is one `G_COUNTER` and one `NEXT` in the program, on every compiler, and `G_COUNTER` starts at 10.

----

## `main` and `WinMain`

LINKER takes over both. Write them as usual:

```c
int
	main(int ARGC, char **ARGV)
{
	return (0);
}
```

Your function is renamed, and a new `main` runs the setups, your function, then the setdowns. With C23 and C++, the new `main` also copies your parameter list, because there `()` means `(void)`.

----

## Libraries That Use LINKER

The C preprocessor can't add to a macro, it can only replace it. So a library can't put itself into your lists. **Only the project with `main` defines `EXPORT_LINKS`, `EXPORT_SETUPS` and `EXPORT_SETDOWNS`.**

A library defines its own lists under its own names, the same way CMT does with `EXPORT_CMT_*`, and tells you about them in a text file:

`LINKS.txt`:
```txt
For CMT Library's Auto Linker

Include "LIBPNG/LINK.H" in the file that has main, then add:

EXPORT_LIBPNG_LINKS
EXPORT_LIBPNG_SETUPS
EXPORT_LIBPNG_SETDOWNS
```

And you add them to your own lists:

```c
#include "LIBPNG/LINK.H"

#undef EXPORT_LINKS
#define EXPORT_LINKS EXPORT_LIBPNG_LINKS MYLIB_AT_MAIN

#undef EXPORT_SETUPS
#define EXPORT_SETUPS EXPORT_LIBPNG_SETUPS MYLIB_SETUP

#undef EXPORT_SETDOWNS
#define EXPORT_SETDOWNS MYLIB_SETDOWN EXPORT_LIBPNG_SETDOWNS
```

**Setdowns go in reverse order**, so a library is shut down only after the code that uses it.

The library's `LINK.H` must define its three names, with `#ifndef` defaults for the parts your project doesn't use.

----

## Old Compilers With Many `.c` Files

On compilers that can't keep one copy, the objects are compiled in the file with `main`. If a header is used in a `.c` file but the file with `main` never includes it, its objects are never compiled, and you get a link error.

To be safe there, give the project one file that compiles everything, and put `CMT_SETUP` at its end:

`SETUP.C`:
```c
#define CMT_SETUP
#include "MYLIB.H"
#include "LIBPNG/LIBPNG.H"
#include "LINK.H"
CMT_SETUP
```

And define `CMT_EXTERN` before the includes in every other `.c` file, the one with `main` included.

On modern compilers you don't need any of this.

## References

 - [selectany - microsoft.com](https://learn.microsoft.com/en-us/cpp/cpp/selectany)
 - [Common Function Attributes (weak) - gcc.gnu.org](https://gcc.gnu.org/onlinedocs/gcc/Common-Function-Attributes.html)
 - [Section Options (.linkonce) - sourceware.org](https://sourceware.org/binutils/docs/as/Linkonce.html)
 - [Weak symbol - wikipedia.org](https://en.wikipedia.org/wiki/Weak_symbol)
