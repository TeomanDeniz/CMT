# HUGE

<p align="center">
 <img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/HUGE.gif"/>
</p>

> ## ⚠️ Important
> ### File location: [**[📜 CMT/ATTRIBUTES/HUGE.H](https://github.com/TeomanDeniz/CMT/blob/main/ATTRIBUTES/HUGE.H)**]
> ### How to include:
> Recommended (via master header):
> ```c
> #define INCL_CMT_HUGE
> #include "CMT/CMT.H"
> ```
> Direct include:
> ```c
> #include "CMT/ATTRIBUTES/HUGE.H"
> ```

## Abstract

This header provides a minimal, portable abstraction for huge-pointer support across compilers on **16-bit x86 architectures**.

A huge pointer is a far pointer (32-bit, segment:offset) that does not stop at the end of a segment:
* **Far**: arithmetic only changes the offset, so it wraps around at 64KB
* **Huge**: the compiler fixes the segment too, so one object can be **larger than 64KB**

It defines the `HUGE` macro to annotate huge memory qualifiers where supported, and the `IS__HUGE__SUPPORTED` macro to allow compile-time detection of huge-pointer availability.

When huge pointers are not supported, the macros safely degrade to no-ops, preserving source compatibility without impacting behavior.

> **Pro-Tip**:
> * Use `HUGE` only for objects larger than 64KB. Everything else is faster with `FAR`.
> * Huge pointers are the slowest pointers, every arithmetic needs extra code for the segment.
> * On **modern systems** (32/64-bit), huge pointers are obsolete and mostly ignored.
> * Use `HUGE` only if you're planning to compile your code on 16-bit real mode environments.

## Contents

| Contents List                 |
| ----------------------------- |
| `#define HUGE`                |
| `#define IS__HUGE__SUPPORTED` |

----

### HUGE

```c
#define HUGE
```

The memory access type depending on the compiler and platform.

| Compiler                   | `HUGE` becomes |
| -------------------------- | -------------- |
| Microsoft C                | `_huge`        |
| Turbo C, Borland C         | `_huge`        |
| Open Watcom (16-bit)       | `__huge`       |
| Digital Mars               | `__huge`       |
| VBCC, GNU                  | Empty          |
| Other 16-bit               | `huge`         |
| 32/64-bit, Open Watcom 386 | Empty          |

Since GNU and VBCC do not support the `huge` keyword, this keyword is defined as empty in them.

**Examples**:
```c
char HUGE big_table[100000L]; // DOES NOT FIT IN A FAR (64KB) OBJECT
```

```c
char HUGE *p = big_table;

p += 70000L; // MOVES TO THE NEXT SEGMENT, A FAR POINTER WOULD WRAP
*p = 1;
```

> **`<math.h>` has an old `HUGE` too**:
> 
> Some old `<math.h>` files name a number `HUGE` (it is `HUGE_VAL` today): MSVC and MinGW have `#define HUGE _HUGE`, Visual C++ 6 has `extern double HUGE;`, macOS and the BSDs have `#define HUGE MAXFLOAT`.
> 
> On these systems `HUGE.H` includes `<math.h>` first and takes the name, so a later `#include <math.h>` can't break it. **Use `HUGE_VAL` for the number.**

> Note:
> 
> Check your compiler's rules for huge objects. For example, Open Watcom only allows `__huge` on arrays (and on pointers to them).

----

### IS__HUGE__SUPPORTED

```c
#define IS__HUGE__SUPPORTED
```

Checks whether the `HUGE` macro is defined as non-empty. This indicates that the compiler truly supports the `huge` keyword.

> Note:
> 
> Checking `IS__HUGE__SUPPORTED` alone is not sufficient.
> 
> You must also verify that your target compiler runtime can allocate huge memory (like `halloc` or `farmalloc`).

**Example**:
```c
#ifdef IS__HUGE__SUPPORTED
char HUGE big_table[100000L];
...
#else
#ifdef __SYSTEM_16_BIT__
// 16-BIT, BUT NO HUGE: SPLIT IT INTO SMALLER TABLES
...
#else // 32/64-BIT: ONE NORMAL ARRAY IS ENOUGH
char big_table[100000L];
...
#endif
#endif
```

## References

 - [Near, Far and Huge Pointers in C - geeksforgeeks.org](https://www.geeksforgeeks.org/c/what-are-near-far-and-huge-pointers/)
 - [The __huge Keyword for Open Watcom C/16 - open-watcom.github.io](https://open-watcom.github.io/open-watcom-v2-wikidocs/clr.html#The___huge_Keyword_for_Open_Watcom_CD16)
 - [16 Bit Pointer Types and Type Modifiers - digitalmars.com](https://digitalmars.com/ctg/pointers16.html)
 - [HUGE_VAL, _HUGE - learn.microsoft.com](https://learn.microsoft.com/en-us/cpp/c-runtime-library/huge-val-huge?view=msvc-170)
