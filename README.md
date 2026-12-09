<p align="center">
 <img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/BANNERS/HEADER.png" alt="Header" style="width: 100%;"/>
</p>

**CMT (C Maximum Tension)** is a header-only ecosystem for the C language: one folder that gives C what it never had built in, and runs anywhere a C compiler exists.

C is a small language on purpose. Everything outside the standard library depends on the platform, the compiler and the CPU, and every project ends up rebuilding the same foundations again. CMT builds those foundations once, from the lowest level up, and keeps building upward on top of them, from CPU instructions and memory to operating system services, objects, consoles and beyond.

Every CMT module, present and future, follows the same rules:

* **Works everywhere C works.** From K&R compilers and DOS to C23, C++20 and modern 64-bit systems. Compiler, platform and architecture differences are detected and handled inside CMT, never left to the user.
* **Owns its foundation.** CMT relies on its own layers instead of on what a platform happens to provide. If a compiler or OS is missing something, CMT implements it once and every module above benefits.
* **Header-only, no build step.** Copy the folder, include what you need, compile. Include a single module or everything.
* **One API, three ways to use it.** Plain C functions, CMT's object model for C (`thing.method(args)` with no `self` parameter), or native C++ classes, from the same module.
* **Low-level by design.** CMT talks directly to the CPU, the calling conventions and the operating system where that is the right tool, without hiding the cost.
* **Built to last.** Legacy systems and toolchains stay supported while new ones are added; nothing is dropped just because it is old.

Also if you need Highlighters, you can check [here](https://github.com/TeomanDeniz/CMT/blob/main/docs/SYNTAX_HIGHLIGHTERS).

<details>
  <summary><strong>Table of Contents</strong></summary>

- [Clone or Download CMT and Use it](#clone-or-download-cmt-and-use-it)
  - [Download](#download)
  - [Clone](#clone)
    - [Clone as HTTPS](#clone-as-https)
    - [Clone as SSH](#clone-as-ssh)
  - [Usage](#usage)
    - [Include Everything](#include-everything)
    - [Modular Include](#modular-include)
    - [Sectional Include](#sectional-include)
      - [Available Section Macros](#available-section-macros)
    - [Default Behavior](#default-behavior)
    - [C vs C-OOP vs CPP](#c-vs-c-oop-vs-cpp)
- [CMT Contents](#cmt-contents)
  - [![][__GENERAL_GIF__] General](#-general)
  - [![][__ASM_GIF__] Assembly](#-assembly)
  - [![][__ATTRIBUTES_GIF__] Attributes](#-attributes)
  - [![][__CHECK_FEATURE_GIF__] Check Feature](#-check-feature)
  - [![][__ENVIRONMENTS_GIF__] Environments](#-environments)
  - [![][__KEYWORDS_GIF__] Keywords](#-keywords)
  - [![][__LIB_GIF__] LIB](#-lib)
  - [![][__OS_API_GIF__] OS_API](#-os_api)
  - [![][__WIN_CORE_GIF__] WINDOWS CORE](#-windows-core)
- [Documentations](#documentations)
  - [BOUND_METHODS_IN_ISO_C_VIA_TRAMPOLINES](#-bound_methods_in_iso_c_via_trampolines)
  - [LINKER](#-linkermd)
  - [USE_ASSEMBLY_IN_PURE_C_WITHOUT_NEEDING_INLINE_ASSEMBLY](#-use_assembly_in_pure_c_without_needing_inline_assembly)
  - [THREAD_SUPPORT_IN_NON_MULTI_THREAD_PLATFORMS](#-thread_support_in_non_multi_thread_platforms)
- [Extras](#extras)
  - [CMT Auto-Linker](#cmt-auto-linker)
  - [Icons and Headers](#icons-and-headers)
    - [32x32 (Original Size)](#32x32-original-size)
    - [128x128 (Extended for a better view))](#128x128-extended-for-a-better-view)
  - [Openning Issues and Reporting Bugs](#openning-issues-and-reporting-bugs)
  - [Copyright](#copyright)

</details>

# Clone or Download CMT and Use it

## Download

> **The stable downloadable version is currently available:**
> 
> **[Stable release](https://github.com/TeomanDeniz/CMT/releases/latest)**
> 
> **[Latest release](https://github.com/TeomanDeniz/CMT/releases)**

For a minimal, stripped build (no documentation or comments), download the latest release from **[Here](https://github.com/TeomanDeniz/CMT/releases/latest)**.

## Clone

For the full source (including documentation), clone the repository:

```sh
git clone --depth 1 "git@github.com:TeomanDeniz/CMT.git"
```

`--depth 1` clones only the latest snapshot and skips full history.

### Clone as HTTPS

```sh
git clone --depth 1 "https://github.com/TeomanDeniz/CMT.git"
```

### Clone as SSH

```sh
git clone --depth 1 "git@github.com:TeomanDeniz/CMT.git"
```

---

## Usage

Place the `CMT` directory inside your project and include the main header:

```c
#include "CMT/CMT.H"
```

CMT is **header-only**.

No build system changes or linking steps are required.

But since it is a heavy macro library, it might slow the compiling process if you try to include everything while compiling your project. So, **Modular Include** is highly recommended.
 
### Include Everything

```c
#include "CMT/CMT.H"   // C
// or
#include "CMT/CMT.HPP" // C++ || C-OOP
```

This does not include modules such as `PNG`, `MAP`, `SERVER`, `GRAPHICS`, `AUDIO` etc., which depend on the `OBJECT` module.

---

### Modular Include

You can include **individual modules** by defining `INCL_CMT_<MODULE>` before including `CMT.H`.

```c
#define INCL_CMT_FAR
#include "CMT/CMT.H"
```

Multiple modules can be combined:

```c
#define INCL_CMT_INLINE
#define INCL_CMT_OBJECT
#include "CMT/CMT.H"
```

Only the specified modules will be pulled in.

---

### Sectional Include

Entire **sections** can be enabled using `INCL_CMT_<SECTION>` macros.

```c
#define INCL_CMT_KEYWORDS
#include "CMT/CMT.H"
```

Multiple sections can be combined:

```c
#define INCL_CMT_ATTRIBUTES
#define INCL_CMT_KEYWORDS
#define INCL_CMT_RAX
#include "CMT/CMT.H"
```

This includes:

* All ATTRIBUTES
* All KEYWORDS
* The RAX section

---

#### Available Section Macros

Currently supported section-level include macros:

* `INCL_CMT_ASM` - `ASM.H`
* `INCL_CMT_ATTRIBUTES` - `/ATTRIBUTES/*.H`
* `INCL_CMT_CHECK_FEATURE` - `/CHECK_FEATURE/*.H`
* `INCL_CMT_ENVIRONMENTS` - `/ENVIRONMENTS/*.H`
* `INCL_CMT_KEYWORDS` - `/KEYWORDS/*.H`
* `INCL_CMT_LIB` - `/LIB/*.H`
* `INCL_CMT_OS_API` - `/OS_API/*.H`
* `INCL_CMT_WIN_CORE` - `/WIN_CORE/*.H`

---

### Default Behavior

If **no** `INCL_CMT_...` macro is defined:

* **All sections and modules are included automatically** except `OBJECTS`.

Redundant definitions are safe:

* Defining a module that belongs to an already-included section has **no effect**
* No warnings or errors are generated

---

### C vs C-OOP vs CPP

If you include an `HPP` file in C Language, you will get objects made with `OBJECT.H`.

If you include an `HPP` file in C++, you will get objects made with classes.

If you include an `H` file in both C and C++, you just get stright functions or macros.

| Compiler | `.H`                | `.HPP`             |
| -------- | ------------------- | ------------------ |
| **C**    | C API / macros      | CMT object model   |
| **C++**  | Same C API / macros | Native C++ classes |

# CMT Contents

<p align="center">
 <img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/BANNERS/DOC_HEADER.gif" alt="DOC-Header" style="width: 100%;"/>
</p>
<p align="center">Come my child! I will show you the way.</p>

## ![][__GENERAL_GIF__] General
 * [![][__OBJECT_GIF__] **OBJECT**][__OBJECT_MD__]
 * [![][__CONSOLE_GIF__] **CONSOLE**][__CONSOLE_MD__]
 * [![][__LINKER_GIF__] **LINKER**][__LINKER_MD__]

## ![][__PUSH_POP_GIF__] Assembly
 * [![][__ASM_GIF__] **ASM**][__ASM_MD__]
   * ![][__INTEL_ASM_GIF__] Intel
     * [![][__ASM_CONTENT_GIF__] **RAX**][__RAX_MD__]
     * [![][__ASM_CONTENT_GIF__] **R10**][__R10_MD__]
     * [![][__ASM_CONTENT_GIF__] **CPUID**][__CPUID_MD__]
   * ![][__ARM_ASM_GIF__] ARM
     * [![][__ASM_CONTENT_GIF__] **MIDR**][__MIDR_MD__]
     * [![][__ASM_CONTENT_GIF__] **X17**][__X17_MD__]
   * ![][__POWERPC_ASM_GIF__] ARM
     * [![][__ASM_CONTENT_GIF__] **MFSPR_287**][__MFSPR_287_MD__]

## ![][__ATTRIBUTES_GIF__] Attributes
 * [![][__ALIGN_GIF__] **ALIGN**][__ALIGN_MD__]
 * [![][__CDECL_GIF__] **CDECL**][__CDECL_MD__]
 * [![][__EXTERN_C_GIF__] **EXTERN_C**][__EXTERN_C_MD__]
 * [![][__FAR_GIF__] **FAR**][__FAR_MD__]
 * [![][__FASTCALL_GIF__] **FASTCALL**][__FASTCALL_MD__]
 * [![][__HUGE_GIF__] **HUGE**][__HUGE_MD__]
 * [![][__INLINE_GIF__] **INLINE**][__INLINE_MD__]
 * [![][__LOCAL_GIF__] **LOCAL**][__LOCAL_MD__]
 * [![][__MAYBE_ARGS_GIF__] **MAYBE_ARGS**][__MAYBE_ARGS_MD__]
 * [![][__NEAR_GIF__] **NEAR**][__NEAR_MD__]
 * [![][__NOINLINE_GIF__] **NOINLINE**][__NOINLINE_MD__]
 * [![][__PACK_GIF__] **PACK**][__PACK_MD__]
 * [![][__PASCAL_GIF__] **PASCAL**][__PASCAL_MD__]
 * [![][__REGISTER_GIF__] **REGISTER**][__REGISTER_MD__]
 * [![][__REGPARM_GIF__] **REGPARM**][__REGPARM_MD__]
 * [![][__REGPASS_GIF__] **REGPASS**][__REGPASS_MD__]
 * [![][__RESTRICT_GIF__] **RESTRICT**][__RESTRICT_MD__]
 * [![][__STDCALL_GIF__] **STDCALL**][__STDCALL_MD__]
 * [![][__UNUSED_GIF__] **UNUSED**][__UNUSED_MD__]
 * [![][__VOLATILE_GIF__] **VOLATILE**][__VOLATILE_MD__]

## ![][__CHECK_FEATURE_GIF__] Check Feature
 * [![][__COMMA_OPERATOR_GIF__] **COMMA_OPERATOR**][__COMMA_OPERATOR_MD__]
 * [![][__INLINE_ASM_GIF__] **INLINE_ASM**][__INLINE_ASM_MD__]
 * [![][__STRINGIFICATION_GIF__] **STRINGIFICATION**][__STRINGIFICATION_MD__]
 * [![][__TOKEN_PASTING_GIF__] **TOKEN_PASTING**][__TOKEN_PASTING_MD__]

## ![][__ENVIRONMENTS_GIF__] Environments
 * [![][__ABI_GIF__] **ABI**][__ABI_MD__]
 * [![][__ARCHITECTURE_GIF__] **ARCHITECTURE**][__ARCHITECTURE_MD__]
 * [![][__CPU_GIF__] **CPU**][__CPU_MD__]
 * [![][__KNR_STYLE_GIF__] **KNR_STYLE**][__KNR_STYLE_MD__]
 * [![][__PLATFORM_GIF__] **PLATFORM**][__PLATFORM_MD__]
 * [![][__W_XOR_X_GIF__] **W_XOR_X**][__W_XOR_X_MD__]

## ![][__KEYWORDS_GIF__] Keywords
 * [![][__BOOLEAN_GIF__] **BOOLEAN**][__BOOLEAN_MD__]
 * [![][__IGNORE_VAR_GIF__] **IGNORE_VAR**][__IGNORE_VAR_MD__]
 * [![][__TRY_CATCH_GIF__] **TRY_CATCH**][__TRY_CATCH_MD__]
 * [![][__TYPES_GIF__] **TYPES**][__TYPES_MD__]
 * [![][__VA_ARGS_GIF__] **VA_ARGS**][__VA_ARGS_MD__]

## ![][__LIB_GIF__] LIB
 * [![][__SETJMP_GIF__] **SETJMP**][__SETJMP_MD__]
 * [![][__MATH_GIF__] **MATH**][__MATH_MD__]
 * [![][__STDIO_GIF__] **STDIO**][__STDIO_MD__]
 * [![][__STDLIB_GIF__] **STDLIB**][__STDLIB_MD__]

## ![][__OS_API_GIF__] OS_API
 * [![][__CLEAR_INSTRUCTION_CACHE_GIF__] **CLEAR_INSTRUCTION_CACHE**][__CLEAR_INSTRUCTION_CACHE_MD__]
 * [![][__MEMORY_GIF__] **MEMORY**][__MEMORY_MD__]
 * [![][__MUTEX_GIF__] **MUTEX**][__MUTEX_MD__]
 * [![][__THREAD_GIF__] **THREAD**][__THREAD_MD__]

## ![][__WIN_CORE_GIF__] WIN_CORE
 * [![][__PEB_LOADER_GIF__] **\_\_PEB_LOADER\_\_**][__PEB_LOADER_MD__]
 * [![][__KERNEL32_GIF__] **KERNEL32**][__KERNEL32_MD__]
 * [![][__USER32_GIF__] **USER32**][__USER32_MD__]

# Documentations

This section contains additional documentation explaining how I achieved the features in my ecosystem.

## [**[📜 BOUND_METHODS_IN_ISO_C_VIA_TRAMPOLINES.pdf](https://docs.google.com/viewer?url=https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/ARTICLES/EN/BOUND_METHODS_IN_ISO_C_VIA_TRAMPOLINES.pdf)**]

It explains how I managed to create real OOP ergonomics in pure C.

Instead of calling `struct.member(&struct, 42);`, you can simply write: `struct.member(42);`.

## [**[📜 LINKER.md](https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/LINKER.md)**]

It explains how I managed to define linkable functions and global variables only once, even though they are defined inside a header.

It also explains the setup and setdown system that runs before and after the `main` function.

## [**[📜 USE_ASSEMBLY_IN_PURE_C_WITHOUT_NEEDING_INLINE_ASSEMBLY.pdf](https://docs.google.com/viewer?url=https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/ARTICLES/EN/USE_ASSEMBLY_IN_PURE_C_WITHOUT_NEEDING_INLINE_ASSEMBLY.pdf)**]

It explains how I made Assembly code written in a `.c` file using my macro-based DSL continue to work even when the compiler does not support inline assembly.

## [**[📜 THREAD_SUPPORT_IN_NON_MULTI_THREAD_PLATFORMS.pdf](https://docs.google.com/viewer?url=https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/ARTICLES/EN/THREAD_SUPPORT_IN_NON_MULTI_THREAD_PLATFORMS.pdf)**]

It explains how I implemented a custom threading system for platforms like MS-DOS that do not support multithreading at all.

# Extras

## CMT Auto-Linker

<p align="center">
 <img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/BANNERS/AUTO_LINKER_HEADER.png" alt="Header" style="width: 100%;"/>
</p>

If you encounter a module marked with the **`AUTO-LINKER`** tag, it indicates that the module contains functions or global variables designed to be shared (linked) across your entire project.

All of it is done by the [![][__LINKER_GIF__] **LINKER**][__LINKER_MD__] module. You can also use it for your own headers and libraries.

If you're using CMT in a single `.c` file, you don't need to fully understand how this system works. You can simply do:

```c
// Your INCL_CMT_* definitions
#include <CMT.H>

// or

#include "CMT/<SECTION>/<MODULE>.H"

... /* Your code in the C file */
```

without any additional steps, and everything will work as expected.

**On modern compilers, the same goes for projects with multiple `.c` files.** Every `.c` file that includes a module compiles its functions and global variables, and the linker keeps only one copy of each. This works on Visual C++ 6 and newer, clang-cl, GCC, Clang, MinGW and TCC.

The modules also have setup and setdown code, which prepares global variables, structures, and mutexes before the `main` function starts, and cleans them after it returns. To do that without compiler-specific syntax like `__attribute__((constructor))`, CMT redefines `main` (or `WinMain`) internally. You write your `main` as usual.

> **Note:** Some modules (thread-local variables and Assembly functions) can't be kept as one copy by the linker yet. Their functions and global variables are still created in the file that has `main`, so include them in that file too.

On old or plain compilers (MSC, Watcom, Turbo C, ...), there is no way to tell the linker to keep one copy. There, the actual definitions are generated only once, within your `main.c` file. So if a module is used in a `.c` file but not included in `main.c`, its definitions are never generated, and you get a link error.

For better control and reliability there, it is recommended to use the following approach for projects that has multiple `.c` files:

### 1. Define `CMT_EXTERN`

Define a macro named `CMT_EXTERN` at the top of "CMT.H" header or direct module include in your C files (Including the file that has `main` or `WinMain` function).

```c
#define CMT_EXTERN

// Your INCL_CMT_* definitions
#include <CMT.H>

// or

#include "CMT/<SECTION>/<MODULE>.H"

... /* Your code in the C file */
```

### 2. Create a dedicated setup file (e.g., `CMT.c`)

Add this file to your build system (`Makefile`, `make.bat`, or CMake). In this file, define the `CMT_SETUP` macro before including any CMT headers, list all modules used across your project, and just put `CMT_SETUP` end of the file:

```c
#define CMT_SETUP

// Your INCL_CMT_* definitions
#include <CMT.H>
// or
#include "CMT/<SECTION>/<MODULE>.H"

CMT_SETUP // Yes, Don't forget to put it at the end.
```

### Why this approach?

Although this method may seem less elegant, it provides:

* Better control over which modules are linked
* More predictable behavior across different build environments
* Independence from shell, platform, or build tool variations

In short, on old compilers, relying on a dedicated setup file like `CMT.c` is the most robust and portable way to use it. On modern compilers, you don't need it.

Important note: It is not recommended to SETUP the entire CMT unless you're actually using all modules.

## Icons and Headers

The header images are made with [Bejamas's AI ASCII Art Generator](https://bejamas.com/tools/ai-ascii-art-generator).

* Yes, you can use them for free.
* These icons are inspired by the style of Windows 95 icons.
* They are all created by me and are not affiliated with or endorsed by Microsoft.
* Not mandatory but I'll be glad if you credit me when you are using my icon(s) on a project or something.

List of the icons:

<details>
<summary>
	<h3>32x32 (Original Size)</h3>
</summary>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/ABI.gif" alt="ABI" title="ABI"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/ALIGN.gif" alt="ALIGN" title="ALIGN"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/ARCHITECTURE.gif" alt="ARCHITECTURE" title="ARCHITECTURE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/ARM_ASM.gif" alt="ARM_ASM" title="ARM_ASM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/ASM.gif" alt="ASM" title="ASM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/ASM_CONTENT.gif" alt="ASM_CONTENT" title="ASM_CONTENT"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/ATTRIBUTES.gif" alt="ATTRIBUTES" title="ATTRIBUTES"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/BOOLEAN.gif" alt="BOOLEAN" title="BOOLEAN"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/CDECL.gif" alt="CDECL" title="CDECL"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/CHECK_FEATURE.gif" alt="CHECK_FEATURE" title="CHECK_FEATURE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/CLEAR_INSTRUCTION_CACHE.gif" alt="CLEAR_INSTRUCTION_CACHE" title="CLEAR_INSTRUCTION_CACHE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/COMMA_OPERATOR.gif" alt="COMMA_OPERATOR" title="COMMA_OPERATOR"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/CPU.gif" alt="CPU" title="CPU"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/ENVIRONMENTS.gif" alt="ENVIRONMENTS" title="ENVIRONMENTS"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/EXTERN_C.gif" alt="EXTERN_C" title="EXTERN_C"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/FAR.gif" alt="FAR" title="FAR"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/FASTCALL.gif" alt="FASTCALL" title="FASTCALL"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/GENERAL.gif" alt="GENERAL" title="GENERAL"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/GRAPHICS.gif" alt="GRAPHICS" title="GRAPHICS"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/IGNORE_VAR.gif" alt="IGNORE_VAR" title="IGNORE_VAR"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/INLINE_ASM.gif" alt="INLINE_ASM" title="INLINE_ASM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/INTEL_ASM.gif" alt="INTEL_ASM" title="INTEL_ASM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/KERNEL32.gif" alt="KERNEL32" title="KERNEL32"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/KEYWORDS.gif" alt="KEYWORDS" title="KEYWORDS"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/KNR_STYLE.gif" alt="KNR_STYLE" title="KNR_STYLE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/LIB.gif" alt="LIB" title="LIB"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/LOCAL.gif" alt="LOCAL" title="LOCAL"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/MEMORY.gif" alt="MEMORY" title="MEMORY"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/MUTEX.gif" alt="MUTEX" title="MUTEX"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/OBJECT.gif" alt="OBJECT" title="OBJECT"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/OBJECTS.gif" alt="OBJECTS" title="OBJECTS"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/OS_API.gif" alt="OS_API" title="OS_API"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/PACK.gif" alt="PACK" title="PACK"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/PASCAL.gif" alt="PASCAL" title="PASCAL"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/PLATFORM.gif" alt="PLATFORM" title="PLATFORM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/POWERPC_ASM.gif" alt="POWERPC_ASM" title="POWERPC_ASM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/PUSH_POP.gif" alt="PUSH_POP" title="PUSH_POP"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/READ_FILE.gif" alt="READ_FILE" title="READ_FILE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/REGPARM.gif" alt="REGPARM" title="REGPARM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/REGPASS.gif" alt="REGPASS" title="REGPASS"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/ROM.gif" alt="ROM" title="ROM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/STDCALL.gif" alt="STDCALL" title="STDCALL"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/STRINGIFICATION.gif" alt="STRINGIFICATION" title="STRINGIFICATION"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/THREAD.gif" alt="THREAD" title="THREAD"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/TOKEN_PASTING.gif" alt="TOKEN_PASTING" title="TOKEN_PASTING"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/TRY_CATCH.gif" alt="TRY_CATCH" title="TRY_CATCH"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/TYPES.gif" alt="TYPES" title="TYPES"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/UNUSED.gif" alt="UNUSED" title="UNUSED"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/USER32.gif" alt="USER32" title="USER32"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/VA_ARGS.gif" alt="VA_ARGS" title="VA_ARGS"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/WIN_CORE.gif" alt="WIN_CORE" title="WIN_CORE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/W_XOR_X.gif" alt="W_XOR_X" title="W_XOR_X"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/__PEB_LOADER__.gif" alt="__PEB_LOADER__" title="__PEB_LOADER__"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/NOINLINE.gif" alt="NOINLINE" title="NOINLINE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/INLINE.gif" alt="INLINE" title="INLINE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/VOLATILE.gif" alt="VOLATILE" title="VOLATILE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/MAYBE_ARGS.gif" alt="MAYBE_ARGS" title="MAYBE_ARGS"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/SETJMP.gif" alt="SETJMP" title="SETJMP"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/CONSOLE.gif" alt="CONSOLE" title="CONSOLE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/REGISTER.gif" alt="REGISTER" title="REGISTER"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/RESTRICT.gif" alt="RESTRICT" title="RESTRICT"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/DISK.gif" alt="DISK" title="DISK"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/ENV_VAR.gif" alt="ENV_VAR" title="ENV_VAR"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/SIGNAL.gif" alt="SIGNAL" title="SIGNAL"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/ARGUMENT.gif" alt="ARGUMENT" title="ARGUMENT"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/STDLIB.gif" alt="STDLIB" title="STDLIB"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/LINKER.gif" alt="LINKER" title="LINKER"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/NEAR.gif" alt="NEAR" title="NEAR"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/HUGE.gif" alt="HUGE" title="HUGE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/STDIO.gif" alt="STDIO" title="STDIO"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/32/MATH.gif" alt="MATH" title="MATH"/>
</details>

<details>
<summary>
	<h3>128x128 (Extended for a better view)</h3>
</summary>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/ABI.gif" alt="ABI" title="ABI"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/ALIGN.gif" alt="ALIGN" title="ALIGN"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/ARCHITECTURE.gif" alt="ARCHITECTURE" title="ARCHITECTURE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/ARM_ASM.gif" alt="ARM_ASM" title="ARM_ASM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/ASM.gif" alt="ASM" title="ASM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/ASM_CONTENT.gif" alt="ASM_CONTENT" title="ASM_CONTENT"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/ATTRIBUTES.gif" alt="ATTRIBUTES" title="ATTRIBUTES"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/BOOLEAN.gif" alt="BOOLEAN" title="BOOLEAN"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/CDECL.gif" alt="CDECL" title="CDECL"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/CHECK_FEATURE.gif" alt="CHECK_FEATURE" title="CHECK_FEATURE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/CLEAR_INSTRUCTION_CACHE.gif" alt="CLEAR_INSTRUCTION_CACHE" title="CLEAR_INSTRUCTION_CACHE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/COMMA_OPERATOR.gif" alt="COMMA_OPERATOR" title="COMMA_OPERATOR"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/CPU.gif" alt="CPU" title="CPU"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/ENVIRONMENTS.gif" alt="ENVIRONMENTS" title="ENVIRONMENTS"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/EXTERN_C.gif" alt="EXTERN_C" title="EXTERN_C"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/FAR.gif" alt="FAR" title="FAR"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/FASTCALL.gif" alt="FASTCALL" title="FASTCALL"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/GENERAL.gif" alt="GENERAL" title="GENERAL"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/GRAPHICS.gif" alt="GRAPHICS" title="GRAPHICS"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/IGNORE_VAR.gif" alt="IGNORE_VAR" title="IGNORE_VAR"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/INLINE_ASM.gif" alt="INLINE_ASM" title="INLINE_ASM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/INTEL_ASM.gif" alt="INTEL_ASM" title="INTEL_ASM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/KERNEL32.gif" alt="KERNEL32" title="KERNEL32"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/KEYWORDS.gif" alt="KEYWORDS" title="KEYWORDS"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/KNR_STYLE.gif" alt="KNR_STYLE" title="KNR_STYLE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/LIB.gif" alt="LIB" title="LIB"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/LOCAL.gif" alt="LOCAL" title="LOCAL"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/MEMORY.gif" alt="MEMORY" title="MEMORY"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/MUTEX.gif" alt="MUTEX" title="MUTEX"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/OBJECT.gif" alt="OBJECT" title="OBJECT"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/OBJECTS.gif" alt="OBJECTS" title="OBJECTS"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/OS_API.gif" alt="OS_API" title="OS_API"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/PACK.gif" alt="PACK" title="PACK"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/PASCAL.gif" alt="PASCAL" title="PASCAL"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/PLATFORM.gif" alt="PLATFORM" title="PLATFORM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/POWERPC_ASM.gif" alt="POWERPC_ASM" title="POWERPC_ASM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/PUSH_POP.gif" alt="PUSH_POP" title="PUSH_POP"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/READ_FILE.gif" alt="READ_FILE" title="READ_FILE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/REGPARM.gif" alt="REGPARM" title="REGPARM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/REGPASS.gif" alt="REGPASS" title="REGPASS"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/ROM.gif" alt="ROM" title="ROM"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/STDCALL.gif" alt="STDCALL" title="STDCALL"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/STRINGIFICATION.gif" alt="STRINGIFICATION" title="STRINGIFICATION"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/THREAD.gif" alt="THREAD" title="THREAD"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/TOKEN_PASTING.gif" alt="TOKEN_PASTING" title="TOKEN_PASTING"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/TRY_CATCH.gif" alt="TRY_CATCH" title="TRY_CATCH"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/TYPES.gif" alt="TYPES" title="TYPES"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/UNUSED.gif" alt="UNUSED" title="UNUSED"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/USER32.gif" alt="USER32" title="USER32"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/VA_ARGS.gif" alt="VA_ARGS" title="VA_ARGS"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/WIN_CORE.gif" alt="WIN_CORE" title="WIN_CORE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/W_XOR_X.gif" alt="W_XOR_X" title="W_XOR_X"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/__PEB_LOADER__.gif" alt="__PEB_LOADER__" title="__PEB_LOADER__"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/NOINLINE.gif" alt="NOINLINE" title="NOINLINE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/INLINE.gif" alt="INLINE" title="INLINE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/VOLATILE.gif" alt="VOLATILE" title="VOLATILE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/MAYBE_ARGS.gif" alt="MAYBE_ARGS" title="MAYBE_ARGS"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/SETJMP.gif" alt="SETJMP" title="SETJMP"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/CONSOLE.gif" alt="CONSOLE" title="CONSOLE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/REGISTER.gif" alt="REGISTER" title="REGISTER"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/RESTRICT.gif" alt="RESTRICT" title="RESTRICT"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/DISK.gif" alt="DISK" title="DISK"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/ENV_VAR.gif" alt="ENV_VAR" title="ENV_VAR"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/SIGNAL.gif" alt="SIGNAL" title="SIGNAL"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/ARGUMENT.gif" alt="ARGUMENT" title="ARGUMENT"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/STDLIB.gif" alt="STDLIB" title="STDLIB"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/LINKER.gif" alt="LINKER" title="LINKER"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/NEAR.gif" alt="NEAR" title="NEAR"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/HUGE.gif" alt="HUGE" title="HUGE"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/STDIO.gif" alt="STDIO" title="STDIO"/>
<img src="https://raw.githubusercontent.com/TeomanDeniz/CMT/main/docs/IMAGES/128/MATH.gif" alt="MATH" title="MATH"/>
</details>

---

## Openning Issues and Reporting Bugs

* There are no rules. You can swear at me, ask questions, suggest something, or report bugs.
* I am open to all kinds of criticisms and that would be so kind if criticisms are helpful or teachfull.

## Copyright

* CMT is licensed under the Apache License, Version 2.0.
* This permits use, modification, and redistribution, including in commercial and proprietary projects, subject to the terms of the license.
* See the `LICENSE` file for the full license text.
* © 2023 Maximum Tension™.

<!-- MARKDOWNS -->
[__OBJECT_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/OBJECT.md
[__ASM_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/ASM.md
[__RAX_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/RAX.md
[__CPUID_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/CPUID.md
[__MIDR_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/MIDR.md
[__X17_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/X17.md
[__MFSPR_287_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/MFSPR_287.md
[__ALIGN_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/ALIGN.md
[__CDECL_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/CDECL.md
[__EXTERN_C_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/EXTERN_C.md
[__FAR_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/FAR.md
[__FASTCALL_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/FASTCALL.md
[__NOINLINE_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/NOINLINE.md
[__PACK_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/PACK.md
[__PASCAL_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/PASCAL.md
[__REGPARM_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/REGPARM.md
[__REGPASS_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/REGPASS.md
[__STDCALL_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/STDCALL.md
[__COMMA_OPERATOR_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/COMMA_OPERATOR.md
[__INLINE_ASM_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/INLINE_ASM.md
[__STRINGIFICATION_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/STRINGIFICATION.md
[__TOKEN_PASTING_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/TOKEN_PASTING.md
[__ABI_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/ABI.md
[__ARCHITECTURE_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/ARCHITECTURE.md
[__CPU_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/CPU.md
[__KNR_STYLE_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/KNR_STYLE.md
[__PLATFORM_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/PLATFORM.md
[__W_XOR_X_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/W_XOR_X.md
[__BOOLEAN_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/BOOLEAN.md
[__IGNORE_VAR_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/IGNORE_VAR.md
[__TYPES_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/TYPES.md
[__CLEAR_INSTRUCTION_CACHE_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/CLEAR_INSTRUCTION_CACHE.md
[__MEMORY_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/MEMORY.md
[__MUTEX_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/MUTEX.md
[__THREAD_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/THREAD.md
[__PEB_LOADER_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/__PEB_LOADER__.md
[__KERNEL32_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/KERNEL32.md
[__USER32_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/USER32.md
[__LOCAL_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/LOCAL.md
[__TRY_CATCH_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/TRY_CATCH.md
[__UNUSED_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/UNUSED.md
[__INLINE_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/INLINE.md
[__VA_ARGS_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/VA_ARGS.md
[__R10_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/R10.md
[__VOLATILE_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/VOLATILE.md
[__MAYBE_ARGS_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/MAYBE_ARGS.md
[__SETJMP_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/SETJMP.md
[__CONSOLE_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/CONSOLE.md
[__REGISTER_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/REGISTER.md
[__RESTRICT_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/RESTRICT.md
[__DISK_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/DISK.md
[__ENV_VAR_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/ENV_VAR.md
[__SIGNAL_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/SIGNAL.md
[__ARGUMENT_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/ARGUMENT.md
[__STDLIB_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/STDLIB.md
[__LINKER_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/LINKER.md
[__NEAR_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/NEAR.md
[__HUGE_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/HUGE.md
[__STDIO_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/STDIO.md
[__MATH_MD__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/MD/EN/MATH.md
<!-- MARKDOWNS -->

<!-- ICONS -->
[__ABI_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/ABI.gif
[__ALIGN_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/ALIGN.gif
[__ARCHITECTURE_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/ARCHITECTURE.gif
[__ASM_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/ASM.gif
[__ARM_ASM_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/ARM_ASM.gif
[__ASM_CONTENT_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/ASM_CONTENT.gif
[__ATTRIBUTES_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/ATTRIBUTES.gif
[__BOOLEAN_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/BOOLEAN.gif
[__CDECL_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/CDECL.gif
[__CLEAR_INSTRUCTION_CACHE_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/CLEAR_INSTRUCTION_CACHE.gif
[__COMMA_OPERATOR_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/COMMA_OPERATOR.gif
[__CPU_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/CPU.gif
[__EXTERN_C_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/EXTERN_C.gif
[__FAR_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/FAR.gif
[__FASTCALL_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/FASTCALL.gif
[__NOINLINE_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/NOINLINE.gif
[__GENERAL_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/GENERAL.gif
[__GRAPHICS_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/GRAPHICS.gif
[__IGNORE_VAR_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/IGNORE_VAR.gif
[__INLINE_ASM_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/INLINE_ASM.gif
[__INTEL_ASM_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/INTEL_ASM.gif
[__KERNEL32_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/KERNEL32.gif
[__KEYWORDS_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/KEYWORDS.gif
[__KNR_STYLE_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/KNR_STYLE.gif
[__LIB_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/LIB.gif
[__LOCAL_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/LOCAL.gif
[__MEMORY_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/MEMORY.gif
[__MUTEX_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/MUTEX.gif
[__OBJECT_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/OBJECT.gif
[__OBJECTS_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/OBJECTS.gif
[__OS_API_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/OS_API.gif
[__PACK_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/PACK.gif
[__POWERPC_ASM_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/POWERPC_ASM.gif
[__CHECK_FEATURE_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/CHECK_FEATURE.gif
[__ENVIRONMENTS_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/ENVIRONMENTS.gif
[__PLATFORM_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/PLATFORM.gif
[__W_XOR_X_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/W_XOR_X.gif
[__PASCAL_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/PASCAL.gif
[__REGPARM_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/REGPARM.gif
[__REGPASS_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/REGPASS.gif
[__STDCALL_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/STDCALL.gif
[__STRINGIFICATION_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/STRINGIFICATION.gif
[__TOKEN_PASTING_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/TOKEN_PASTING.gif
[__TYPES_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/TYPES.gif
[__THREAD_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/THREAD.gif
[__WIN_CORE_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/WIN_CORE.gif
[__PEB_LOADER_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/__PEB_LOADER__.gif
[__USER32_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/USER32.gif
[__PUSH_POP_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/PUSH_POP.gif
[__TRY_CATCH_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/TRY_CATCH.gif
[__UNUSED_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/UNUSED.gif
[__INLINE_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/INLINE.gif
[__VA_ARGS_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/VA_ARGS.gif
[__VOLATILE_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/VOLATILE.gif
[__MAYBE_ARGS_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/MAYBE_ARGS.gif
[__SETJMP_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/SETJMP.gif
[__CONSOLE_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/CONSOLE.gif
[__REGISTER_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/REGISTER.gif
[__RESTRICT_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/RESTRICT.gif
[__DISK_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/DISK.gif
[__ENV_VAR_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/ENV_VAR.gif
[__SIGNAL_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/SIGNAL.gif
[__ARGUMENT_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/ARGUMENT.gif
[__STDLIB_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/STDLIB.gif
[__LINKER_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/LINKER.gif
[__NEAR_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/NEAR.gif
[__HUGE_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/HUGE.gif
[__STDIO_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/STDIO.gif
[__MATH_GIF__]: https://github.com/TeomanDeniz/CMT/blob/main/docs/IMAGES/32/MATH.gif
<!-- ICONS -->
