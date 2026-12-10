/******************************************************************************\
# H - CMT                                        #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2025/06/22 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - Apache2.0 :: Update - 2026/12/10 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

#ifndef CMT_H
#define CMT_H 202612 /* VERSION */
#endif /* !CMT_H */

/* *********************** [v] TI CGT CCS (PUSH) [v] ************************ */
#ifdef __TI_COMPILER_VERSION__ /* TI CGT CCS COMPILER DIRECTIVES */
#pragma diag_push
#pragma CHECK_MISRA("-2.2")
/****** """"""""""""""^^^""
 * THE END OF FILE TREATMENT USES "//"
 */
#pragma CHECK_MISRA("-5.1")
/****** """"""""""""""^^^""
 * SOME NAMES ARE LONGER THAN 31 CHARACTERS: INCL_CMT_CLEAR_INSTRUCTION_CACHE
 */
#pragma CHECK_MISRA("-19.6")
/****** """"""""""""""^^^^""
 * THIS FILE USES #undef
 */
#pragma CHECK_MISRA("-19.15")
/****** """"""""""""""^^^^^""
 * THIS FILE IS MEANT TO BE INCLUDED MORE THAN ONCE
 */
#pragma CHECK_MISRA("-20.1")
/****** """"""""""""""^^^^""
 * THIS FILE DEFINES NAMES THAT START WITH "_": __CMT__END_OF_FILE__
 */
#endif /* __TI_COMPILER_VERSION__ */
/* *********************** [^] TI CGT CCS (PUSH) [^] ************************ */

/* ****************** [v] LOCALMACRO_DEFINE_ALL_TRY_1 [v] ******************* */
#ifndef INCL_CMT_KNR_STYLE
#ifndef INCL_CMT_STRINGIFICATION
#ifndef INCL_CMT_ROM
#ifndef INCL_CMT_OBJECT
#ifndef INCL_CMT_FAR
#ifndef INCL_CMT_NEAR
#ifndef INCL_CMT_HUGE
#ifndef INCL_CMT_PACK
#ifndef INCL_CMT_REGPARM
#ifndef INCL_CMT_ARCHITECTURE
#ifndef INCL_CMT_CPU
#ifndef INCL_CMT_RAX
#ifndef INCL_CMT_R10
#ifndef INCL_CMT_X17
#ifndef INCL_CMT_STDCALL
#ifndef INCL_CMT_COMMA_OPERATOR
#ifndef INCL_CMT_TOKEN_PASTING
#ifndef INCL_CMT_INLINE_ASM
#ifndef INCL_CMT_ALIGN
#ifndef INCL_CMT_FASTCALL
#ifndef INCL_CMT_REGPASS
#ifndef INCL_CMT_EXTERN_C
#ifndef INCL_CMT_PLATFORM
#ifndef INCL_CMT_CPUID
#ifndef INCL_CMT_MIDR
#ifndef INCL_CMT_ABI
#ifndef INCL_CMT_MFSPR_287
#ifndef INCL_CMT_PEB_LOADER
#ifndef INCL_CMT_CDECL
#ifndef INCL_CMT_PASCAL
#ifndef INCL_CMT_KERNEL32
#ifndef INCL_CMT_TYPES
#ifndef INCL_CMT_CLEAR_INSTRUCTION_CACHE
#ifndef INCL_CMT_IGNORE_VAR
#ifndef INCL_CMT_W_XOR_X
#ifndef INCL_CMT_BOOLEAN
#ifndef INCL_CMT_MUTEX
#ifndef INCL_CMT_THREAD
#ifndef INCL_CMT_MEMORY
#ifndef INCL_CMT_NOINLINE
#ifndef INCL_CMT_USER32
#ifndef INCL_CMT_LOCAL
#ifndef INCL_CMT_TRY_CATCH
#ifndef INCL_CMT_UNUSED
#ifndef INCL_CMT_INLINE
#ifndef INCL_CMT_VA_ARGS
#ifndef INCL_CMT_CONSOLE
#ifndef INCL_CMT_CONSOLE_OOP
#ifndef INCL_CMT_VOLATILE
#ifndef INCL_CMT_MAYBE_ARGS
#ifndef INCL_CMT_SETJMP
#ifndef INCL_CMT_REGISTER
#ifndef INCL_CMT_RESTRICT
#define LOCALMACRO_DEFINE_ALL_TRY_1
#endif /* !INCL_CMT_RESTRICT */
#endif /* !INCL_CMT_REGISTER */
#endif /* !INCL_CMT_SETJMP */
#endif /* !INCL_CMT_MAYBE_ARGS */
#endif /* !INCL_CMT_VOLATILE */
#endif /* !INCL_CMT_CONSOLE_OOP */
#endif /* !INCL_CMT_CONSOLE */
#endif /* !INCL_CMT_VA_ARGS */
#endif /* !INCL_CMT_INLINE */
#endif /* !INCL_CMT_UNUSED */
#endif /* !INCL_CMT_TRY_CATCH */
#endif /* !INCL_CMT_LOCAL */
#endif /* !INCL_CMT_USER32 */
#endif /* !INCL_CMT_NOINLINE */
#endif /* !INCL_CMT_MEMORY */
#endif /* !INCL_CMT_THREAD */
#endif /* !INCL_CMT_MUTEX */
#endif /* !INCL_CMT_BOOLEAN */
#endif /* !INCL_CMT_W_XOR_X */
#endif /* !INCL_CMT_IGNORE_VAR */
#endif /* !INCL_CMT_CLEAR_INSTRUCTION_CACHE */
#endif /* !INCL_CMT_TYPES */
#endif /* !INCL_CMT_KERNEL32 */
#endif /* !INCL_CMT_PASCAL */
#endif /* !INCL_CMT_CDECL */
#endif /* !INCL_CMT_PEB_LOADER */
#endif /* !INCL_CMT_MFSPR_287 */
#endif /* !INCL_CMT_ABI */
#endif /* !INCL_CMT_MIDR */
#endif /* !INCL_CMT_CPUID */
#endif /* !INCL_CMT_PLATFORM */
#endif /* !INCL_CMT_EXTERN_C */
#endif /* !INCL_CMT_REGPASS */
#endif /* !INCL_CMT_FASTCALL */
#endif /* !INCL_CMT_ALIGN */
#endif /* !INCL_CMT_INLINE_ASM */
#endif /* !INCL_CMT_TOKEN_PASTING */
#endif /* !INCL_CMT_COMMA_OPERATOR */
#endif /* !INCL_CMT_STDCALL */
#endif /* !INCL_CMT_X17 */
#endif /* !INCL_CMT_R10 */
#endif /* !INCL_CMT_RAX */
#endif /* !INCL_CMT_CPU */
#endif /* !INCL_CMT_ARCHITECTURE */
#endif /* !INCL_CMT_REGPARM */
#endif /* !INCL_CMT_PACK */
#endif /* !INCL_CMT_HUGE */
#endif /* !INCL_CMT_NEAR */
#endif /* !INCL_CMT_FAR */
#endif /* !INCL_CMT_OBJECT */
#endif /* !INCL_CMT_ROM */
#endif /* !INCL_CMT_STRINGIFICATION */
#endif /* !INCL_CMT_KNR_STYLE */
/* ****************** [^] LOCALMACRO_DEFINE_ALL_TRY_1 [^] ******************* */

/* ********************* [v] LOCALMACRO_DEFINE_ALL [v] ********************** */
#ifdef LOCALMACRO_DEFINE_ALL_TRY_1
#undef LOCALMACRO_DEFINE_ALL_TRY_1
#ifndef INCL_CMT_ASM
#ifndef INCL_CMT_ATTRIBUTES
#ifndef INCL_CMT_CHECK_FEATURE
#ifndef INCL_CMT_ENVIRONMENTS
#ifndef INCL_CMT_WIN_CORE
#ifndef INCL_CMT_KEYWORDS
#ifndef INCL_CMT_OS_API
#ifndef INCL_CMT_LIB
#define LOCALMACRO_DEFINE_ALL
#endif /* !INCL_CMT_LIB */
#endif /* !INCL_CMT_OS_API */
#endif /* !INCL_CMT_KEYWORDS */
#endif /* !INCL_CMT_WIN_CORE */
#endif /* !INCL_CMT_ENVIRONMENTS */
#endif /* !INCL_CMT_CHECK_FEATURE */
#endif /* !INCL_CMT_ATTRIBUTES */
#endif /* !INCL_CMT_ASM */
#endif /* LOCALMACRO_DEFINE_ALL_TRY_1 */
/* ********************* [^] LOCALMACRO_DEFINE_ALL [^] ********************** */

/* ************************ [v] CMT JUST CALLED [v] ************************* */
#ifdef LOCALMACRO_DEFINE_ALL
#ifndef __cplusplus /* PLEASE USE CLASSES IN C++ */
#define INCL_CMT_OBJECT
#endif /* !__cplusplus */

#define INCL_CMT_ASM
#define INCL_CMT_ATTRIBUTES
#define INCL_CMT_CHECK_FEATURE
#define INCL_CMT_ENVIRONMENTS
#define INCL_CMT_WIN_CORE
#define INCL_CMT_KEYWORDS
#define INCL_CMT_OS_API
#define INCL_CMT_LIB
#endif /* LOCALMACRO_DEFINE_ALL */
/* ************************ [^] CMT JUST CALLED [^] ************************* */

/* *************************** [v] ATTRIBUTES [v] *************************** */
#ifdef INCL_CMT_ATTRIBUTES
#undef INCL_CMT_ATTRIBUTES
#ifndef INCL_CMT_FAR
#define INCL_CMT_FAR
#endif /* !INCL_CMT_FAR */

#ifndef INCL_CMT_NEAR
#define INCL_CMT_NEAR
#endif /* !INCL_CMT_NEAR */

#ifndef INCL_CMT_HUGE
#define INCL_CMT_HUGE
#endif /* !INCL_CMT_HUGE */

#ifndef INCL_CMT_STDCALL
#define INCL_CMT_STDCALL
#endif /* !INCL_CMT_STDCALL */

#ifndef INCL_CMT_CDECL
#define INCL_CMT_CDECL
#endif /* !INCL_CMT_CDECL */

#ifndef INCL_CMT_ALIGN
#define INCL_CMT_ALIGN
#endif /* !INCL_CMT_ALIGN */

#ifndef INCL_CMT_EXTERN_C
#define INCL_CMT_EXTERN_C
#endif /* !INCL_CMT_EXTERN_C */

#ifndef INCL_CMT_FASTCALL
#define INCL_CMT_FASTCALL
#endif /* !INCL_CMT_FASTCALL */

#ifndef INCL_CMT_PACK
#define INCL_CMT_PACK
#endif /* !INCL_CMT_PACK */

#ifndef INCL_CMT_REGPARM
#define INCL_CMT_REGPARM
#endif /* !INCL_CMT_REGPARM */

#ifndef INCL_CMT_REGPASS
#define INCL_CMT_REGPASS
#endif /* !INCL_CMT_REGPASS */

#ifndef INCL_CMT_PASCAL
#define INCL_CMT_PASCAL
#endif /* !INCL_CMT_PASCAL */

#ifndef INCL_CMT_NOINLINE
#define INCL_CMT_NOINLINE
#endif /* !INCL_CMT_NOINLINE */

#ifndef INCL_CMT_LOCAL
#define INCL_CMT_LOCAL
#endif /* !INCL_CMT_LOCAL */

#ifndef INCL_CMT_UNUSED
#define INCL_CMT_UNUSED
#endif /* !INCL_CMT_UNUSED */

#ifndef INCL_CMT_INLINE
#define INCL_CMT_INLINE
#endif /* !INCL_CMT_INLINE */

#ifndef INCL_CMT_VOLATILE
#define INCL_CMT_VOLATILE
#endif /* !INCL_CMT_VOLATILE */

#ifndef INCL_CMT_MAYBE_ARGS
#define INCL_CMT_MAYBE_ARGS
#endif /* !INCL_CMT_MAYBE_ARGS */

#ifndef INCL_CMT_REGISTER
#define INCL_CMT_REGISTER
#endif /* !INCL_CMT_REGISTER */

#ifndef INCL_CMT_RESTRICT
#define INCL_CMT_RESTRICT
#endif /* !INCL_CMT_RESTRICT */
#endif /* INCL_CMT_ATTRIBUTES */
/* *************************** [^] ATTRIBUTES [^] *************************** */

/* ************************* [v] CHECK FEATURE [v] ************************** */
#ifdef INCL_CMT_CHECK_FEATURE
#undef INCL_CMT_CHECK_FEATURE
#ifndef INCL_CMT_STRINGIFICATION
#define INCL_CMT_STRINGIFICATION
#endif /* !INCL_CMT_STRINGIFICATION */

#ifndef INCL_CMT_TOKEN_PASTING
#define INCL_CMT_TOKEN_PASTING
#endif /* !INCL_CMT_TOKEN_PASTING */

#ifndef INCL_CMT_COMMA_OPERATOR
#define INCL_CMT_COMMA_OPERATOR
#endif /* !INCL_CMT_COMMA_OPERATOR */

#ifndef INCL_CMT_INLINE_ASM
#define INCL_CMT_INLINE_ASM
#endif /* !INCL_CMT_INLINE_ASM */
#endif /* INCL_CMT_CHECK_FEATURE */
/* ************************* [^] CHECK FEATURE [^] ************************** */

/* ************************** [v] ENVIRONMENTS [v] ************************** */
#ifdef INCL_CMT_ENVIRONMENTS
#undef INCL_CMT_ENVIRONMENTS
#ifndef INCL_CMT_ABI
#define INCL_CMT_ABI
#endif /* !INCL_CMT_ABI */

#ifndef INCL_CMT_ARCHITECTURE
#define INCL_CMT_ARCHITECTURE
#endif /* !INCL_CMT_ARCHITECTURE */

#ifndef INCL_CMT_CPU
#define INCL_CMT_CPU
#endif /* !INCL_CMT_CPU */

#ifndef INCL_CMT_KNR_STYLE
#define INCL_CMT_KNR_STYLE
#endif /* !INCL_CMT_KNR_STYLE */

#ifndef INCL_CMT_PLATFORM
#define INCL_CMT_PLATFORM
#endif /* !INCL_CMT_PLATFORM */

#ifndef INCL_CMT_W_XOR_X
#define INCL_CMT_W_XOR_X
#endif /* !INCL_CMT_W_XOR_X */
#endif /* INCL_CMT_ENVIRONMENTS */
/* ************************** [^] ENVIRONMENTS [^] ************************** */

/* **************************** [v] KEYWORDS [v] **************************** */
#ifdef INCL_CMT_KEYWORDS
#undef INCL_CMT_KEYWORDS
#ifndef INCL_CMT_TYPES
#define INCL_CMT_TYPES
#endif /* !INCL_CMT_TYPES */

#ifndef INCL_CMT_IGNORE_VAR
#define INCL_CMT_IGNORE_VAR
#endif /* !INCL_CMT_IGNORE_VAR */

#ifndef INCL_CMT_BOOLEAN
#define INCL_CMT_BOOLEAN
#endif /* !INCL_CMT_BOOLEAN */

#ifndef INCL_CMT_TRY_CATCH
#define INCL_CMT_TRY_CATCH
#endif /* !INCL_CMT_TRY_CATCH */

#ifndef INCL_CMT_VA_ARGS
#define INCL_CMT_VA_ARGS
#endif /* !INCL_CMT_VA_ARGS */
#endif /* INCL_CMT_KEYWORDS */
/* **************************** [^] KEYWORDS [^] **************************** */

/* ****************************** [v] LIB [v] ******************************* */
#ifdef INCL_CMT_LIB
#ifndef INCL_CMT_SETJMP
#define INCL_CMT_SETJMP
#endif /* !INCL_CMT_SETJMP */
#endif /* INCL_CMT_LIB */
/* ****************************** [^] LIB [^] ******************************* */

/* ***************************** [v] OS_API [v] ***************************** */
#ifdef INCL_CMT_OS_API
#undef INCL_CMT_OS_API
#ifndef INCL_CMT_CLEAR_INSTRUCTION_CACHE
#define INCL_CMT_CLEAR_INSTRUCTION_CACHE
#endif /* !INCL_CMT_CLEAR_INSTRUCTION_CACHE */

#ifndef INCL_CMT_MUTEX
#define INCL_CMT_MUTEX
#endif /* !INCL_CMT_MUTEX */

#ifndef INCL_CMT_THREAD
#define INCL_CMT_THREAD
#endif /* !INCL_CMT_THREAD */

#ifndef INCL_CMT_MEMORY
#define INCL_CMT_MEMORY
#endif /* !INCL_CMT_MEMORY */
#endif /* INCL_CMT_OS_API */
/* ***************************** [^] OS_API [^] ***************************** */

/* **************************** [v] WIN_CORE [v] **************************** */
#ifdef INCL_CMT_WIN_CORE
#undef INCL_CMT_WIN_CORE
#ifndef INCL_CMT_PEB_LOADER
#define INCL_CMT_PEB_LOADER
#endif /* !INCL_CMT_PEB_LOADER */

#ifndef INCL_CMT_KERNEL32
#define INCL_CMT_KERNEL32
#endif /* !INCL_CMT_KERNEL32 */

#ifndef INCL_CMT_USER32
#define INCL_CMT_USER32
#endif /* !INCL_CMT_USER32 */
#endif /* INCL_CMT_WIN_CORE */
/* **************************** [^] WIN_CORE [^] **************************** */

/* ****************************** [v] ASM [v] ******************************* */
#ifdef INCL_CMT_ASM
#include "ASM.H"
/******* "^^^^^"
 * #define SECTION(RETURN_TYPE, NAME, ARGUMENTS)
 * #define STATIC_SECTION(RETURN_TYPE, NAME, ARGUMENTS)
 * #define SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)
 * #define STATIC_SECTION_KNR(RETURN_TYPE, NAME, ARGUMENTS)
 * #define END
 */
#undef INCL_CMT_ASM
#endif /* INCL_CMT_ASM */
/* ****************************** [^] ASM [^] ******************************* */

/* **************************** [v] GENERAL [v] ***************************** */
#ifdef INCL_CMT_OBJECT
#include "OBJECT.H"
/******* "^^^^^^^^"
 * #define OBJECT
 * #define object
 * #define OBJ(OBJECT_NAME, VARIABLE_NAME)
 * #define obj(object_name, variable_name)
 * #define NEW(OBJECT_NAME, VARIABLE_NAME)
 * #define new(object_name, variable_name)
 * #define DELETE(OBJECT_POINTER)
 * #define delete(object_pointer)
 * #define DESTROY(THE_OBJECT)
 * #define destroy(the_object)
 * #define OBJECT__CONNECT(OBJECT_TYPE_NAME)
 * #define object__connect(object_type_name)
 * #define OBJECT__PROTOTYPE_ALLOC(ALLOC)
 * #define object__prototype_alloc(alloc)
 * #define OBJECT__PROTOTYPE_FREE(FREE)
 * #define object__prototype_free(free)
 * #define OBJECT__INJECT(TARGET, SOURCE)
 * #define object__inject(target, source)
 * #define OBJECT__EJECT(MEMBER_NAME)
 * #define object__eject(member_name)
 * #define OBJECT__INITIALIZE(VARIABLE, TYPE)
 * #define object__initialize(variable, type)
 * #define OBJECT__COPY(DST, SRC)
 * #define object__copy(dst, src)
 */
#undef INCL_CMT_OBJECT
#endif /* INCL_CMT_OBJECT */
/* **************************** [^] GENERAL [^] ***************************** */

/* ********************* [v] SUPER MASSIVE MODULES [v] ********************** */
#ifdef INCL_CMT_CONSOLE
#include "CONSOLE.H"
/******* "^^^^^^^^^"
 * struct s_console;
 */
#undef INCL_CMT_CONSOLE
#endif /* INCL_CMT_CONSOLE */

#ifdef INCL_CMT_CONSOLE_OOP
#include "CONSOLE.HPP"
/******* "^^^^^^^^^^^"
 * class cmt::console;
 * class cmt::CONSOLE;
 * object cmt_console;
 * OBJECT CMT_CONSOLE;
 * object cmt_console	console;
 * OBJECT CMT_CONSOLE	CONSOLE;
 */
#undef INCL_CMT_CONSOLE_OOP
#endif /* INCL_CMT_CONSOLE_OOP */
/* ********************* [^] SUPER MASSIVE MODULES [^] ********************** */

/* ****************************** [v] ASM [v] ******************************* */
#ifdef INCL_CMT_RAX
#include "ASM/C/INTEL/RAX.H"
/******* "^^^^^^^^^^^^^^^^^"
 * #define GET_RAX(VARIABLE)
 * #define get_rax(variable)
 * #define SET_RAX(VALUE)
 * #define set_rax(value)
 */
#undef INCL_CMT_RAX
#endif /* INCL_CMT_RAX */

#ifdef INCL_CMT_R10
#include "ASM/C/INTEL/R10.H"
/******* "^^^^^^^^^^^^^^^^^"
 * #define GET_R10(VARIABLE)
 * #define get_r10(variable)
 * #define SET_R10(VALUE)
 * #define set_r10(value)
 */
#undef INCL_CMT_R10
#endif /* INCL_CMT_R10 */

#ifdef INCL_CMT_CPUID
#include "ASM/C/INTEL/CPUID.H"
/******* "^^^^^^^^^^^^^^^^^^^"
 * #define GET_CPUID(LEAF, AX, BX, CX, DX)
 * #define get_cpuid(leaf, ax, bx, cx, dx)
 * #define CPUID_VENDOR_AMD
 * #define CPUID_VENDOR_AMD_OLD
 * #define CPUID_VENDOR_INTEL
 * #define CPUID_VENDOR_VIA
 * #define CPUID_VENDOR_TRANSMETA
 * #define CPUID_VENDOR_TRANSMETA_OLD
 * #define CPUID_VENDOR_CYRIX
 * #define CPUID_VENDOR_CENTAUR
 * #define CPUID_VENDOR_NEXGEN
 * #define CPUID_VENDOR_UMC
 * #define CPUID_VENDOR_SIS
 * #define CPUID_VENDOR_NSC
 * #define CPUID_VENDOR_RISE
 * #define CPUID_VENDOR_VORTEX
 * #define CPUID_VENDOR_AO486
 * #define CPUID_VENDOR_AO486_OLD
 * #define CPUID_VENDOR_ZHAOXIN
 * #define CPUID_VENDOR_HYGON
 * #define CPUID_VENDOR_ELBRUS
 * #define CPUID_VENDOR_QEMU
 * #define CPUID_VENDOR_KVM
 * #define CPUID_VENDOR_VMWARE
 * #define CPUID_VENDOR_VIRTUALBOX
 * #define CPUID_VENDOR_XEN
 * #define CPUID_VENDOR_HYPERV
 * #define CPUID_VENDOR_PARALLELS
 * #define CPUID_VENDOR_PARALLELS_ALT
 * #define CPUID_VENDOR_BHYVE
 * #define CPUID_VENDOR_QNX
 * #define CPUID_FEAT_EBX_BRAND_INDEX
 * #define CPUID_FEAT_EBX_CLFLUSH_LINE_SIZE
 * #define CPUID_FEAT_EBX_APIC_ID_SPACE
 * #define CPUID_FEAT_EBX_INITIAL_APIC_ID
 * #define CPUID_FEAT_ECX_SSE3
 * #define CPUID_FEAT_ECX_PCLMUL
 * #define CPUID_FEAT_ECX_DTES64
 * #define CPUID_FEAT_ECX_MONITOR
 * #define CPUID_FEAT_ECX_DS_CPL
 * #define CPUID_FEAT_ECX_VMX
 * #define CPUID_FEAT_ECX_SMX
 * #define CPUID_FEAT_ECX_EST
 * #define CPUID_FEAT_ECX_TM2
 * #define CPUID_FEAT_ECX_SSSE3
 * #define CPUID_FEAT_ECX_CID
 * #define CPUID_FEAT_ECX_SDBG
 * #define CPUID_FEAT_ECX_FMA
 * #define CPUID_FEAT_ECX_CX16
 * #define CPUID_FEAT_ECX_XTPR
 * #define CPUID_FEAT_ECX_PDCM
 * #define CPUID_FEAT_ECX_PCID
 * #define CPUID_FEAT_ECX_DCA
 * #define CPUID_FEAT_ECX_SSE4_1
 * #define CPUID_FEAT_ECX_SSE4_2
 * #define CPUID_FEAT_ECX_X2APIC
 * #define CPUID_FEAT_ECX_MOVBE
 * #define CPUID_FEAT_ECX_POPCNT
 * #define CPUID_FEAT_ECX_TSC
 * #define CPUID_FEAT_ECX_AES
 * #define CPUID_FEAT_ECX_XSAVE
 * #define CPUID_FEAT_ECX_OSXSAVE
 * #define CPUID_FEAT_ECX_AVX
 * #define CPUID_FEAT_ECX_F16C
 * #define CPUID_FEAT_ECX_RDRAND
 * #define CPUID_FEAT_ECX_HYPERVISOR
 * #define CPUID_FEAT_EDX_FPU
 * #define CPUID_FEAT_EDX_VME
 * #define CPUID_FEAT_EDX_DE
 * #define CPUID_FEAT_EDX_PSE
 * #define CPUID_FEAT_EDX_TSC
 * #define CPUID_FEAT_EDX_MSR
 * #define CPUID_FEAT_EDX_PAE
 * #define CPUID_FEAT_EDX_MCE
 * #define CPUID_FEAT_EDX_CX8
 * #define CPUID_FEAT_EDX_APIC
 * #define CPUID_FEAT_EDX_SEP
 * #define CPUID_FEAT_EDX_MTRR
 * #define CPUID_FEAT_EDX_PGE
 * #define CPUID_FEAT_EDX_MCA
 * #define CPUID_FEAT_EDX_CMOV
 * #define CPUID_FEAT_EDX_PAT
 * #define CPUID_FEAT_EDX_PSE36
 * #define CPUID_FEAT_EDX_PSN
 * #define CPUID_FEAT_EDX_CLFLUSH
 * #define CPUID_FEAT_EDX_DS
 * #define CPUID_FEAT_EDX_ACPI
 * #define CPUID_FEAT_EDX_MMX
 * #define CPUID_FEAT_EDX_FXSR
 * #define CPUID_FEAT_EDX_SSE
 * #define CPUID_FEAT_EDX_SSE2
 * #define CPUID_FEAT_EDX_SS
 * #define CPUID_FEAT_EDX_HTT
 * #define CPUID_FEAT_EDX_TM
 * #define CPUID_FEAT_EDX_IA64
 * #define CPUID_FEAT_EDX_PBE
 */
#undef INCL_CMT_CPUID
#endif /* INCL_CMT_CPUID */

#ifdef INCL_CMT_X17
#include "ASM/C/ARM/X17.H"
/******* "^^^^^^^^^^^^^^^"
 * #define GET_X17(VARIABLE)
 * #define get_x17(variable)
 * #define SET_X17(VALUE)
 * #define set_x17(value)
 */
#undef INCL_CMT_X17
#endif /* INCL_CMT_X17 */

#ifdef INCL_CMT_MIDR
#include "ASM/C/ARM/MIDR.H"
/******* "^^^^^^^^^^^^^^^^"
 * #define GET_MIDR(VARIABLE)
 * #define get_midr(variable)
 */
#undef INCL_CMT_MIDR
#endif /* INCL_CMT_MIDR */

#ifdef INCL_CMT_MFSPR_287
#include "ASM/C/POWERPC/MFSPR_287.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define GET_MFSPR_287(VARIABLE)
 * #define get_mfspr_287(variable)
 */
#undef INCL_CMT_MFSPR_287
#endif /* INCL_CMT_MFSPR_287 */
/* ****************************** [^] ASM [^] ******************************* */

/* *************************** [v] ATTRIBUTES [v] *************************** */
#ifdef INCL_CMT_ALIGN
#include "ATTRIBUTES/ALIGN.H"
/******* "^^^^^^^^^^^^^^^^^^"
 * #define MAX_ALIGNMENT
 * #define ALIGN_UP(VALUE)
 * #define align_up(value)
 * #define ALIGN_VARIABLE(VALUE)
 * #define align_variable(value)
 * #define ALIGN_STRUCT_PUSH(VALUE)
 * #define align_struct_push(value)
 * #define ALIGN_STRUCT_POP(VALUE)
 * #define align_struct_pop(value)
 */
#undef INCL_CMT_ALIGN
#endif /* INCL_CMT_ALIGN */

#ifdef INCL_CMT_EXTERN_C
#include "ATTRIBUTES/EXTERN_C.H"
/******* "^^^^^^^^^^^^^^^^^^^^^"
 * #define EXTERN_C_START
 * #define EXTERN_C_END
 * #define extern_c_start
 * #define extern_c_end
 */
#undef INCL_CMT_EXTERN_C
#endif /* INCL_CMT_EXTERN_C */

#ifdef INCL_CMT_FAR
#include "ATTRIBUTES/FAR.H"
/******* "^^^^^^^^^^^^^^^^"
 * #define FAR
 * #define IS__FAR__SUPPORTED
 */
#undef INCL_CMT_FAR
#endif /* INCL_CMT_FAR */

#ifdef INCL_CMT_NEAR
#include "ATTRIBUTES/NEAR.H"
/******* "^^^^^^^^^^^^^^^^^"
 * #define NEAR
 * #define IS__NEAR__SUPPORTED
 */
#undef INCL_CMT_NEAR
#endif /* INCL_CMT_NEAR */

#ifdef INCL_CMT_HUGE
#include "ATTRIBUTES/HUGE.H"
/******* "^^^^^^^^^^^^^^^^^"
 * #define HUGE
 * #define IS__HUGE__SUPPORTED
 */
#undef INCL_CMT_HUGE
#endif /* INCL_CMT_HUGE */

#ifdef INCL_CMT_FASTCALL
#include "ATTRIBUTES/FASTCALL.H"
/******* "^^^^^^^^^^^^^^^^^^^^^"
 * #define FASTCALL
 * #define fastcall
 * #define IS__FASTCALL__SUPPORTED
 */
#undef INCL_CMT_FASTCALL
#endif /* INCL_CMT_FASTCALL */

#ifdef INCL_CMT_PACK
#include "ATTRIBUTES/PACK.H"
/******* "^^^^^^^^^^^^^^^^^"
 * #define PRAGMA_PACK_PUSH
 * #define PRAGMA_PACK_POP
 * #define PACK
 */
#undef INCL_CMT_PACK
#endif /* INCL_CMT_PACK */

#ifdef INCL_CMT_REGPARM
#include "ATTRIBUTES/REGPARM.H"
/******* "^^^^^^^^^^^^^^^^^^^^"
 * #define REGPARM(ARGS)
 * #define regparm(args)
 * #define IS__REGPARM__SUPPORTED
 */
#undef INCL_CMT_REGPARM
#endif /* INCL_CMT_REGPARM */

#ifdef INCL_CMT_REGPASS
#include "ATTRIBUTES/REGPASS.H"
/******* "^^^^^^^^^^^^^^^^^^^^"
 * #define REGPASS
 * #define regpass
 */
#undef INCL_CMT_REGPASS
#endif /* INCL_CMT_REGPASS */

#ifdef INCL_CMT_CDECL
#include "ATTRIBUTES/CDECL.H"
/******* "^^^^^^^^^^^^^^^^^^"
 * #define CDECL
 */
#undef INCL_CMT_CDECL
#endif /* INCL_CMT_CDECL */

#ifdef INCL_CMT_STDCALL
#include "ATTRIBUTES/STDCALL.H"
/******* "^^^^^^^^^^^^^^^^^^^^"
 * #define STDCALL
 * #define PASCAL
 */
#undef INCL_CMT_STDCALL
#endif /* INCL_CMT_STDCALL */

#ifdef INCL_CMT_PASCAL
#include "ATTRIBUTES/PASCAL.H"
/******* "^^^^^^^^^^^^^^^^^^^"
 * #define PASCAL
 * #define STDCALL
 */
#undef INCL_CMT_PASCAL
#endif /* INCL_CMT_PASCAL */

#ifdef INCL_CMT_NOINLINE
#include "ATTRIBUTES/NOINLINE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^"
 * #define NOINLINE
 */
#undef INCL_CMT_NOINLINE
#endif /* INCL_CMT_NOINLINE */

#ifdef INCL_CMT_LOCAL
#include "ATTRIBUTES/LOCAL.H"
/******* "^^^^^^^^^^^^^^^^^^"
 * #define LOCAL
 * #define local
 */
#undef INCL_CMT_LOCAL
#endif /* INCL_CMT_LOCAL */

#ifdef INCL_CMT_UNUSED
#include "ATTRIBUTES/UNUSED.H"
/******* "^^^^^^^^^^^^^^^^^^^"
 * #define UNUSED
 */
#undef INCL_CMT_UNUSED
#endif /* INCL_CMT_UNUSED */

#ifdef INCL_CMT_INLINE
#include "ATTRIBUTES/INLINE.H"
/******* "^^^^^^^^^^^^^^^^^^^"
 * #define INLINE
 * #define FORCE_INLINE
 */
#undef INCL_CMT_INLINE
#endif /* INCL_CMT_INLINE */

#ifdef INCL_CMT_VOLATILE
#include "ATTRIBUTES/VOLATILE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^"
 * #define VOLATILE
 * #define IS__VOLATILE__SUPPORTED
 */
#undef INCL_CMT_VOLATILE
#endif /* INCL_CMT_VOLATILE */

#ifdef INCL_CMT_MAYBE_ARGS
#include "ATTRIBUTES/MAYBE_ARGS.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^"
 * #define MAYBE_ARGS
 * #define maybe_args
 */
#undef INCL_CMT_MAYBE_ARGS
#endif /* INCL_CMT_MAYBE_ARGS */

#ifdef INCL_CMT_REGISTER
#include "ATTRIBUTES/REGISTER.H"
/******* "^^^^^^^^^^^^^^^^^^^^^"
 * #define REGISTER
 * #define register
 */
#undef INCL_CMT_REGISTER
#endif /* INCL_CMT_REGISTER */

#ifdef INCL_CMT_RESTRICT
#include "ATTRIBUTES/RESTRICT.H"
/******* "^^^^^^^^^^^^^^^^^^^^^"
 * #define RESTRICT
 * #define restrict
 * #define IS__RESTRICT__SUPPORTED
 */
#undef INCL_CMT_RESTRICT
#endif /* INCL_CMT_RESTRICT */
/* *************************** [^] ATTRIBUTES [^] *************************** */

/* ************************* [v] CHECK FEATURE [v] ************************** */
#ifdef INCL_CMT_COMMA_OPERATOR
#include "CHECK_FEATURE/COMMA_OPERATOR.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define IS__COMMA_OPERATOR__SUPPORTED
 */
#undef INCL_CMT_COMMA_OPERATOR
#endif /* INCL_CMT_COMMA_OPERATOR */

#ifdef INCL_CMT_INLINE_ASM
#include "CHECK_FEATURE/INLINE_ASM.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define IS__INLINE_ASM__SUPPORTED
 * #define INLINE_ASM_TYPE__AZTEC
 * #define INLINE_ASM_TYPE__BORLAND
 * #define INLINE_ASM_TYPE__CC65
 * #define INLINE_ASM_TYPE__CODEWARRIOR
 * #define INLINE_ASM_TYPE__DIGITAL_MARS
 * #define INLINE_ASM_TYPE__GNU
 * #define INLINE_ASM_TYPE__GNU_EXTENDED
 * #define INLINE_ASM_TYPE__IMAGECRAFT
 * #define INLINE_ASM_TYPE__KEIL_C166
 * #define INLINE_ASM_TYPE__LATTICE
 * #define INLINE_ASM_TYPE__MSVC
 * #define INLINE_ASM_TYPE__RENESAS
 * #define INLINE_ASM_TYPE__SDCC_OLD
 * #define INLINE_ASM_TYPE__SDCC
 * #define INLINE_ASM_TYPE__SOLARIS
 * #define INLINE_ASM_TYPE__TI
 * #define INLINE_ASM_TYPE__VBCC
 * #define INLINE_ASM_TYPE__WATCOM
 */
#undef INCL_CMT_INLINE_ASM
#endif /* INCL_CMT_INLINE_ASM */

#ifdef INCL_CMT_STRINGIFICATION
#include "CHECK_FEATURE/STRINGIFICATION.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define IS__STRINGIFICATION__SUPPORTED
 */
#undef INCL_CMT_STRINGIFICATION
#endif /* INCL_CMT_STRINGIFICATION */

#ifdef INCL_CMT_TOKEN_PASTING
#include "CHECK_FEATURE/TOKEN_PASTING.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define IS__TOKEN_PASTING__SUPPORTED
 */
#undef INCL_CMT_TOKEN_PASTING
#endif /* INCL_CMT_TOKEN_PASTING */
/* ************************* [^] CHECK FEATURE [^] ************************** */

/* ************************** [v] ENVIRONMENTS [v] ************************** */
#ifdef INCL_CMT_ABI
#include "ENVIRONMENTS/ABI.H"
/******* "^^^^^^^^^^^^^^^^^^"
 * #define __ABI__LITTLE_ENDIAN__
 * #define __ABI__BIG_ENDIAN__
 * #define __ABI__ENDIAN__
 * #define __ABI__CALLEE_SAVED_WINDOWS__
 * #define __ABI__CALLEE_SAVED_UNIX__
 * #define __ABI__CALLER_SAVED_WINDOWS__
 * #define __ABI__CALLER_SAVED_UNIX__
 * #define __ABI__PASS_REG_WINDOWS__
 * #define __ABI__PASS_REG_UNIX__
 * #define __ABI__PASS_STACK__
 */
#undef INCL_CMT_ABI
#endif /* INCL_CMT_ABI */

#ifdef INCL_CMT_ARCHITECTURE
#include "ENVIRONMENTS/ARCHITECTURE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define __SYSTEM_64_BIT__
 * #define __SYSTEM_32_BIT__
 * #define __SYSTEM_31_BIT__
 * #define __SYSTEM_16_BIT__
 * #define __SYSTEM_8_BIT__
 * #define __SYSTEM_BIT__
 * #define __HAS_128_BIT__
 * #define __HAS_64_BIT__
 * #define __HAS_512_BIT_VECTOR__
 * #define __HAS_256_BIT_VECTOR__
 * #define __HAS_128_BIT_VECTOR__
 */
#undef INCL_CMT_ARCHITECTURE
#endif /* INCL_CMT_ARCHITECTURE */

#ifdef INCL_CMT_CPU
#include "ENVIRONMENTS/CPU.H"
/******* "^^^^^^^^^^^^^^^^^^"
 * #define __CPU_INTEL__
 * #define __CPU_ARM__
 * #define __CPU_AMD_X86__
 * #define __CPU_POWERPC__
 * #define __CPU_RISCV__
 * #define __CPU_HC12__
 * #define __CPU_HCS08__
 * #define __CPU_HC08__
 * #define __CPU_COLDFIRE__
 * #define __CPU_M68K__
 * #define __CPU_SH__
 * #define __CPU_MIPS__
 * #define __CPU_SPARC__
 * #define __CPU_6502__
 * #define __CPU_Z80__
 * #define __CPU_TI__
 * #define __CPU_SHARC__
 * #define __CPU_BLACKFIN__
 * #define __CPU_DSP56K__
 * #define __SYSTEM_370__
 * const char	*CPU_VERSION;
 */
#undef INCL_CMT_CPU
#endif /* INCL_CMT_CPU */

#ifdef INCL_CMT_KNR_STYLE
#include "ENVIRONMENTS/KNR_STYLE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define KNR_STYLE
 * #define void
 * #define const
 * #define volatile
 * #define signed
 * #define unsigned
 */
#undef INCL_CMT_KNR_STYLE
#endif /* INCL_CMT_KNR_STYLE */

#ifdef INCL_CMT_PLATFORM
#include "ENVIRONMENTS/PLATFORM.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^"
 * #define __PLATFORM_AIX__
 * #define __PLATFORM_ANDROID__
 * #define __PLATFORM_AMDAHL_UTS__
 * #define __PLATFORM_AMIGAOS__
 * #define __PLATFORM_APOLLO_AEGIS__
 * #define __PLATFORM_APOLLO_DOMAIN_OS__
 * #define __PLATFORM_BEOS__
 * #define __PLATFORM_BLUE_GENE__
 * #define __PLATFORM_BSD_ENVIRONMENT__
 * #define __PLATFORM_BSD_OS__
 * #define __PLATFORM_CONVEXOS__
 * #define __PLATFORM_CYGWIN_ENVIRONMENT__
 * #define __PLATFORM_DG_UX__
 * #define __PLATFORM_DRAGONFLY__
 * #define __PLATFORM_DYNIX_PTX__
 * #define __PLATFORM_ECOS__
 * #define __PLATFORM_EMX_ENVIRONMENT__
 * #define __PLATFORM_FREEBSD__
 * #define __PLATFORM_GNU_HURD__
 * #define __PLATFORM_GNU_KFREEBSD__
 * #define __PLATFORM_GNU_LINUX__
 * #define __PLATFORM_HI_UX_MPP__
 * #define __PLATFORM_HP_UX__
 * #define __PLATFORM_IBM_OS_400__
 * #define __PLATFORM_INTEGRITY__
 * #define __PLATFORM_INTERIX_ENVIRONMENT__
 * #define __PLATFORM_IRIX__
 * #define __PLATFORM_LINUX_KERNEL__
 * #define __PLATFORM_LYNXOS__
 * #define __PLATFORM_MACOS__
 * #define __PLATFORM_MICROWARE_OS_9__
 * #define __PLATFORM_MINIX__
 * #define __PLATFORM_MORPHOS__
 * #define __PLATFORM_MPE_IX__
 * #define __PLATFORM_MSDOS__
 * #define __PLATFORM_NETBSD__
 * #define __PLATFORM_NONSTOP__
 * #define __PLATFORM_NUCLEUS_RTOS__
 * #define __PLATFORM_OPENBSD__
 * #define __PLATFORM_OS2__
 * #define __PLATFORM_PALM_OS__
 * #define __PLATFORM_PLAN9__
 * #define __PLATFORM_PYRAMID_DC_OSX__
 * #define __PLATFORM_QNX__
 * #define __PLATFORM_RELIANT_UNIX__
 * #define __PLATFORM_SCO_OPENSERVER__
 * #define __PLATFORM_SOLARIS__
 * #define __PLATFORM_STRATUS_VOS__
 * #define __PLATFORM_SVR4_ENVIRONMENT__
 * #define __PLATFORM_SYLLABLE__
 * #define __PLATFORM_SYMBIAN_OS__
 * #define __PLATFORM_TRU64_OSF__
 * #define __PLATFORM_ULTRIX__
 * #define __PLATFORM_UNICOS__
 * #define __PLATFORM_UNICOS_MP__
 * #define __PLATFORM_UNIX_ENVIRONMENT__
 * #define __PLATFORM_UNIXWARE__
 * #define __PLATFORM_UWIN_ENVIRONMENT__
 * #define __PLATFORM_VMS__
 * #define __PLATFORM_VXWORKS__
 * #define __PLATFORM_WINDOWS__
 * #define __PLATFORM_WINDOWS_CE__
 * #define __PLATFORM_WINDU_ENVIRONMENT__
 * #define __PLATFORM_ZOS__
 */
#undef INCL_CMT_PLATFORM
#endif /* INCL_CMT_PLATFORM */

#ifdef INCL_CMT_W_XOR_X
#include "ENVIRONMENTS/W_XOR_X.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^"
 * #define W_XOR_X
 * #define W_NOT_TO_X
 * #define IS_W_XOR_X
 * #define IS_W_NOT_TO_X
 */
#undef INCL_CMT_W_XOR_X
#endif /* INCL_CMT_W_XOR_X */
/* ************************** [^] ENVIRONMENTS [^] ************************** */

/* **************************** [v] KEYWORDS [v] **************************** */
#ifdef INCL_CMT_IGNORE_VAR
#include "KEYWORDS/IGNORE_VAR.H"
/******* "^^^^^^^^^^^^^^^^^^^^^"
 * #define IGNORE_VAR(VARIABLE)
 * #define ignore_var(variable)
 */
#undef INCL_CMT_IGNORE_VAR
#endif /* INCL_CMT_IGNORE_VAR */

#ifdef INCL_CMT_TYPES
#include "KEYWORDS/TYPES.H"
/******* "^^^^^^^^^^^^^^^^"
 * #define SUPPORTED__BIT64
 * #define SUPPORTED__BIT128
 * #define SUPPORTED__FLOAT64
 * #define SUPPORTED__FLOAT128
 * typedef	BYTE;
 * typedef	byte;
 * typedef	LET;
 * typedef	let;
 * typedef	VAR;
 * typedef	var;
 * typedef	PTR;
 * typedef	ptr;
 * typedef	FAR_PTR;
 * typedef	far_ptr;
 * typedef	BIT8;
 * typedef	bit8;
 * typedef	BIT16;
 * typedef	bit16;
 * typedef	BIT32;
 * typedef	bit32;
 * typedef	BIT64;
 * typedef	bit64;
 * typedef	BIT128;
 * typedef	bit128;
 * typedef	FLOAT32;
 * typedef	float32;
 * typedef	FLOAT64;
 * typedef	float64;
 * typedef	FLOAT128;
 * typedef	float128;
 */
#undef INCL_CMT_TYPES
#endif /* INCL_CMT_TYPES */

#ifdef INCL_CMT_BOOLEAN
#include "KEYWORDS/BOOLEAN.H"
/******* "^^^^^^^^^^^^^^^^^^"
 * #define BOOLEAN
 * #define boolean
 * #define TRUE
 * #define true
 * #define FALSE
 * #define false
 * #define bool
 * #define __bool_true_false_are_defined
 */
#undef INCL_CMT_BOOLEAN
#endif /* INCL_CMT_BOOLEAN */

#ifdef INCL_CMT_TRY_CATCH
#include "KEYWORDS/TRY_CATCH.H"
/******* "^^^^^^^^^^^^^^^^^^^^"
 * #define TRY
 * #define try
 * #define CATCH(ERROR_VARIABLE)
 * #define catch(error_variable)
 * #define CANCEL
 * #define cancel
 * #define IS_IN_TRY
 * #define is_in_try
 * static int	THROW(VAR);
 * static int	throw(var);
 */
#undef INCL_CMT_TRY_CATCH
#endif /* INCL_CMT_TRY_CATCH */

#ifdef INCL_CMT_VA_ARGS
#include "KEYWORDS/VA_ARGS.H"
/******* "^^^^^^^^^^^^^^^^^^"
 * #define VA_ARG
 * #define va_arg
 * #define VA_COPY
 * #define va_copy
 * #define VA_BEGIN
 * #define va_begin
 * #define VA_END
 * #define va_end
 * #define VA_ARGS
 * #define va_args
 * #define VA_DECLARE
 * #define va_declare
 * typedef	VA_LIST;
 * typedef	va_list;
 */
#undef INCL_CMT_VA_ARGS
#endif /* INCL_CMT_VA_ARGS */
/* **************************** [^] KEYWORDS [^] **************************** */

/* ****************************** [v] LIB [v] ******************************* */
#ifdef INCL_CMT_SETJMP
#include "LIB/SETJMP.H"
/******* "^^^^^^^^^^^^"
 * #define jmp_buf
 * #define JMP_BUF
 * #define setjmp(env)
 * #define SETJMP(ENV)
 * #define longjmp(env, val)
 * #define LONGJMP(ENV, VAL)
 */
#undef INCL_CMT_SETJMP
#endif /* INCL_CMT_SETJMP */
/* ****************************** [^] LIB [^] ******************************* */

/* ***************************** [v] OS_API [v] ***************************** */
#ifdef INCL_CMT_CLEAR_INSTRUCTION_CACHE
#include "OS_API/CLEAR_INSTRUCTION_CACHE.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"
 * #define CLEAR_INSTRUCTION_CACHE(BEGIN, END)
 * #define clear_instruction_cache(begin, end)
 */
#undef INCL_CMT_CLEAR_INSTRUCTION_CACHE
#endif /* INCL_CMT_CLEAR_INSTRUCTION_CACHE */

#ifdef INCL_CMT_MUTEX
#include "OS_API/MUTEX.H"
/******* "^^^^^^^^^^^^^^"
 * int		MUTEX_CREATE(T_MUTEX *);
 * int		mutex_create(t_mutex *);
 * int		MUTEX_DESTROY(T_MUTEX *);
 * int		mutex_destroy(t_mutex *);
 * #define MUTEX_LOCK(MUTEX)
 * #define mutex_lock(MUTEX)
 * #define MUTEX_UNLOCK(MUTEX)
 * #define mutex_unlock(MUTEX)
 * typedef	T_MUTEX;
 * typedef	t_mutex;
 */
#undef INCL_CMT_MUTEX
#endif /* INCL_CMT_MUTEX */

#ifdef INCL_CMT_THREAD
#include "OS_API/THREAD.H"
/******* "^^^^^^^^^^^^^^^"
 * T_THREAD	THREAD_CREATE(void *(*) (void *), void *);
 * t_thread	thread_create(void *(*) (void *), void *);
 * int		THREAD_JOIN(T_THREAD, void **);
 * int		thread_join(t_thread, void **);
 * typedef	T_THREAD;
 * typedef	t_thread;
 */
#undef INCL_CMT_THREAD
#endif /* INCL_CMT_THREAD */

#ifdef INCL_CMT_MEMORY
#include "OS_API/MEMORY.H"
/******* "^^^^^^^^^^^^^^^"
 * #define PTR_MODE_NONE
 * #define PTR_MODE_R
 * #define PTR_MODE_W
 * #define PTR_MODE_X
 * #define PTR_MODE_RW
 * #define PTR_MODE_RX
 * #define PTR_MODE_WX
 * #define PTR_MODE_RWX
 * PTR		ALLOC(LET);
 * PTR		ALLOC_EXE(const PTR, LET);
 * PTR		ALLOC_PAGE(LET, BIT32, BIT32);
 * PTR		CALLOC(LET);
 * FAR_PTR	FAR_ALLOC(LET);
 * FAR_PTR	FAR_ALLOC_EXE(const PTR, LET);
 * FAR_PTR	FAR_CALLOC(LET);
 * void		FAR_FREE(FAR_PTR);
 * void		FAR_FREE_EXE(FAR_PTR);
 * LET		FAR_LENGTH(FAR_PTR);
 * LET		FAR_LENGTH_EXE(FAR_PTR);
 * BOOLEAN	FAR_MEMORY_MODE(FAR_PTR, LET, BIT32);
 * FAR_PTR	FAR_REALLOC(FAR_PTR, LET);
 * void		FREE(PTR);
 * void		FREE_EXE(PTR);
 * void		FREE_PAGE(PTR);
 * LET		GET_PAGE_SIZE(void);
 * LET		LENGTH(PTR);
 * LET		LENGTH_EXE(PTR);
 * BOOLEAN	MEMORY_MODE(PTR, LET, BIT32);
 * PTR		REALLOC(PTR, LET);
 * LET		PAGE_SIZE;
 * BOOLEAN	IS_HEAP(PTR);
 * BOOLEAN	IS_HEAP_FAR(FAR_PTR);
 * BOOLEAN	IS_HEAP_EXE(PTR);
 * BOOLEAN	IS_HEAP_FAR_EXE(FAR_PTR);
 */
#undef INCL_CMT_MEMORY
#endif /* INCL_CMT_MEMORY */
/* ***************************** [^] OS_API [^] ***************************** */

/* **************************** [v] WIN_CORE [v] **************************** */
#ifdef INCL_CMT_PEB_LOADER
#include "WIN_CORE/__PEB_LOADER__.H"
/******* "^^^^^^^^^^^^^^^^^^^^^^^^^"
 * void	*PEB_GET_MODULE_BASE(const char *);
 * void	*peb_get_module_base(const char *);
 * void	*PEB_GET_EXPORT(const unsigned char *, const char *);
 * void	*peb_get_export(const unsigned char *, const char *);
 */
#undef INCL_CMT_PEB_LOADER
#endif /* INCL_CMT_PEB_LOADER */

#ifdef INCL_CMT_KERNEL32
#include "WIN_CORE/KERNEL32.H"
/******* "^^^^^^^^^^^^^^^^^^^"
 * struct S_KERNEL32;
 * struct S_KERNEL32	KERNEL32;
 */
#undef INCL_CMT_KERNEL32
#endif /* INCL_CMT_KERNEL32 */

#ifdef INCL_CMT_USER32
#include "WIN_CORE/USER32.H"
/******* "^^^^^^^^^^^^^^^^^"
 * struct S_USER32;
 * struct S_USER32	USER32;
 */
#undef INCL_CMT_USER32
#endif /* INCL_CMT_USER32 */
/* **************************** [^] WIN_CORE [^] **************************** */

#undef LOCALMACRO_DEFINE_ALL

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
