# NEAR

<p align="center">
 <img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/NEAR.gif"/>
</p>

> ## ⚠️ Important
> ### File location: [**[📜 CMT/ATTRIBUTES/NEAR.H](https://github.com/TeomanDeniz/CMT/blob/main/ATTRIBUTES/NEAR.H)**]
> ### How to include:
> Recommended (via master header):
> ```c
> #define INCL_CMT_NEAR
> #include "CMT/CMT.H"
> ```
> Direct include:
> ```c
> #include "CMT/ATTRIBUTES/NEAR.H"
> ```

## Abstract

This header provides a minimal, portable abstraction for near-pointer support across compilers and platforms with segmented memory, mostly **16-bit architectures**.

A near pointer is only a 16-bit offset inside the current segment:
* **Near data**: inside the default data segment (`DS`)
* **Near function**: inside the current code segment (`CS`), called with a short `CALL`

In the small memory models, pointers are already near. In the compact, large and huge models, data pointers are far by default, so `NEAR` is how you get a 2 byte pointer back for data you know is in the default data segment.

It defines the `NEAR` macro to annotate near memory qualifiers where supported, and the `IS__NEAR__SUPPORTED` macro to allow compile-time detection of near-pointer availability.

When near pointers are not supported, the macros safely degrade to no-ops, preserving source compatibility without impacting behavior.

> **Pro-Tip**:
> * Near pointers are smaller (2 bytes) and faster than far pointers.
> * A near pointer can only reach its own segment. Pointing it at far data gives you the wrong memory, not an error.
> * On **modern systems** (32/64-bit), near pointers are obsolete and mostly ignored.
> * Use `NEAR` only if you're planning to compile your code on 16-bit environments.

## Contents

| Contents List                 |
| ----------------------------- |
| `#define NEAR`                |
| `#define IS__NEAR__SUPPORTED` |

----

### NEAR

```c
#define NEAR
```

The memory access type depending on the compiler and platform.

| Compiler                   | `NEAR` becomes |
| -------------------------- | -------------- |
| Microsoft C                | `_near`        |
| Turbo C, Borland C         | `_near`        |
| Open Watcom (16-bit)       | `__near`       |
| Digital Mars               | `__near`       |
| VBCC                       | `__near`       |
| GNU                        | Empty          |
| Other 16-bit / 8-bit       | `near`         |
| 32/64-bit, Open Watcom 386 | Empty          |

Since GNU does not support the `near` keyword, this keyword is defined as empty in GNU.

**Examples**:
```c
static char G_NAME[] = "CMT";
char NEAR *name = G_NAME; // 2 BYTES, EVEN IN THE LARGE MODEL
```

For functions:
```c
static int NEAR helper(int value); // ONLY CALLED FROM THIS CODE SEGMENT
```

For function pointers:
```c
int (NEAR *near_function)(int);
```

----

### IS__NEAR__SUPPORTED

```c
#define IS__NEAR__SUPPORTED
```

Checks whether the `NEAR` macro is defined as non-empty. This indicates that the compiler truly supports the `near` keyword.

**Example**:
```c
#ifdef IS__NEAR__SUPPORTED
char NEAR *name = G_NAME;
#else
char *name = G_NAME;
#endif
```

## References

 - [Near, Far and Huge Pointers in C - geeksforgeeks.org](https://www.geeksforgeeks.org/c/what-are-near-far-and-huge-pointers/)
 - [The __near Keyword for Open Watcom C/16 - open-watcom.github.io](https://open-watcom.github.io/open-watcom-v2-wikidocs/clr.html#The___near_Keyword_for_Open_Watcom_CD16)
 - [16 Bit Pointer Types and Type Modifiers - digitalmars.com](https://digitalmars.com/ctg/pointers16.html)
