#pragma once


#define _CRT_SECURE_NO_WARNINGS

#include <Windows.h>
#include <stdint.h>
#include "config.h"




#define R_PLATFORM_WINDOWS
#define R_STDCALL __stdcall
#define R_CDECL   __cdecl
#define R_FASTCALL __fastcall
#define R_NOINLINE __declspec(noinline)
#define R_NAKED_FUNCTION __declspec(naked)
#define R_UNREACHABLE() __assume(0)

#define R_USE_VIRTUAL_ALLOC_FOR_PE

#ifdef _DEBUG
#define R_FORCEINLINE
#else
#define R_FORCEINLINE __forceinline
#endif


#if R_RAND_CALL_TYPES & (1u << 0u)
#define CALL_TYPE1 R_FASTCALL
#elif R_RAND_CALL_TYPES & (1u << 1u)
#define CALL_TYPE1 R_STDCALL
#else
#define CALL_TYPE1 R_CDECL
#endif

#if R_RAND_CALL_TYPES & (1u << 2u)
#define CALL_TYPE2 R_FASTCALL
#elif R_RAND_CALL_TYPES & (1u << 3u)
#define CALL_TYPE2 R_STDCALL
#else
#define CALL_TYPE2 R_CDECL
#endif

#if R_RAND_CALL_TYPES & (1u << 4u)
#define CALL_TYPE3 R_FASTCALL
#elif R_RAND_CALL_TYPES & (1u << 5u)
#define CALL_TYPE3 R_STDCALL
#else
#define CALL_TYPE3 R_CDECL
#endif

#ifdef R_ENCRYPTED_STRINGS_IN_TABLE

#define R_DECRYPT_CONST_STRING(DestBuf, EncryptedChain)  \
 { const ENCRYPTED_STRING* v = &(__EncryptedStrings[EncryptedChain]); \
_RCodeDecrypt(v->EncodedString, (DestBuf),v->Size,v->Key);}

#define R_DECRYPT_CONST_STRING_SIZE(DestBuf, EncryptedChain, OutputSize)  \
 { const ENCRYPTED_STRING* v = &(__EncryptedStrings[EncryptedChain]); \
OutputSize = _RCodeDecrypt(v->EncodedString, (DestBuf),v->Size,v->Key);}

# ifdef R_ZERO_AFTER_EACH_ENCRYPTED_BYTE

#  define R_GET_ENCRYPTED_STRING_SIZE(EncryptedChain, OutputSize)  \
 { const ENCRYPTED_STRING* v = &(__EncryptedStrings[EncryptedChain]); \
   OutputSize = (((uint32_t)v->Size) ^ (uint32_t)((unsigned short)v->Key)) / 2;}

# else

#  define R_GET_ENCRYPTED_STRING_SIZE(EncryptedChain, OutputSize)  \
 { const ENCRYPTED_STRING* v = &(__EncryptedStrings[EncryptedChain]); \
OutputSize = (((uint32_t)v->Size) ^ (uint32_t)((unsigned short)v->Key));}

# endif


#else

#define R_DECRYPT_CONST_STRING(DestBuf, EncryptedChain)  \
 { static const char ____Buf[] = EncryptedChain; \
_RCodeDecrypt(____Buf, (DestBuf),__l,__k);}

#define R_DECRYPT_CONST_STRING_SIZE(DestBuf, EncryptedChain, OutputSize)  \
 { static const char ____Buf[] = EncryptedChain; \
OutputSize = _RCodeDecrypt(____Buf, (DestBuf),__l,__k);}

# ifdef R_ZERO_AFTER_EACH_ENCRYPTED_BYTE

#  define R_GET_ENCRYPTED_STRING_SIZE(EncryptedChain, OutputSize)  \
 { static const char ____Buf[] = EncryptedChain; \
   OutputSize = (((uint32_t)__l) ^ (uint32_t)((unsigned short)__k)) / 2;}

# else

#  define R_GET_ENCRYPTED_STRING_SIZE(EncryptedChain, OutputSize)  \
 { static const char ____Buf[] = EncryptedChain; \
OutputSize = (((uint32_t)__l) ^ (uint32_t)((unsigned short)__k));}

# endif

#endif

static uint32_t CALL_TYPE1 _RCodeDecrypt(const void* Source, void* Dest, uint32_t Size, uint32_t _Seed);
static HMODULE CALL_TYPE1 __GetModuleHandle(uint32_t HashName);
static void* CALL_TYPE2 __GetProcAddress(HMODULE module, uint32_t HashFunction);


#include "ApiImport.h"

//#define R_DECRYPT_CONST_STRING2(___DestBuf, ___InputBuf, __DecriptionKey)  { _RCodeEncrypt(___InputBuf, (___DestBuf), sizeof(___InputBuf), __DecriptionKey);}

//#define R_DECRYPT_CONST_STRING(DestBuf, EncryptedChain) {}



R_FORCEINLINE static void RRandApiCall(unsigned int a, unsigned int b, DWORD Val1, DWORD Val2, DWORD Val3) {
#ifndef R_DISABLE_GARBAGE_CALLS

    switch ((b * 23242565u + a) % 13u) {
    case 0: {
        HANDLE Evnt = API(CreateEventW)(NULL, (BOOL)Val2, (BOOL)Val3, NULL);
		if ((Evnt != NULL) && (Evnt != INVALID_HANDLE_VALUE)) {
			API(SetEvent)(Evnt);
			API(CloseHandle)(Evnt);
		}
    }
          break;
    case 1: {
        HANDLE Mutex = API(CreateMutexW)(NULL, Val2 + Val1 + Val3, NULL);
		if ((Mutex != NULL) && (Mutex != INVALID_HANDLE_VALUE))
			API(CloseHandle)(Mutex);
    }
          break;
    case 2: {
        HANDLE hFile = API(CreateFileW)(
            L"",
            Val1,
            Val2,
            NULL,
            Val3,
            FILE_ATTRIBUTE_NORMAL,
            NULL
        );
    }
          break;
    case 3: {
		API(GetCommandLineW)();
    }
          break;
    case 4: {
		API(GetTickCount)();
    }
          break;
    case 5: {
		API(GetLastError)();
    }
          break;
    case 6: {
        API(GetVersion)();
    }
          break;
    case 7: {
        API(GetCurrentProcess)();
    }
          break;
    case 8: {
		API(GetProcessHeap)();
    }
          break;
    case 9: {
        API(GetEnvironmentStringsW)();
    }
          break;
    case 10: {
		API(SetLastError)(Val1);
    }
	case 11: {
		API(GetModuleHandleW)(NULL);
	}
           break;
    }
#endif
}

R_FORCEINLINE static void RRandNops(unsigned int a, unsigned int b) {
#ifndef R_DISABLE_GARBAGE_NOPS
    switch ((b * 23242565u + a) % 12u) {
    case 0: {
        __asm {
            __asm __emit(0x90)
        }
    }  break;
    case 1: {
        __asm {
            __asm __emit(0x90)
            __asm __emit(0x90)
        }
    }
          break;
    case 2: {
        __asm {
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
        }
    }
          break;
    case 3: {
        __asm {
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
        }
    }
          break;
    case 4: {
        __asm {
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
        }
    }
          break;
    case 5: {
        __asm {
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
        }
    }
          break;
    case 6: {
        __asm {
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
            __asm __emit(0x90)
        }
    }break;
    case 7: {
        __asm {
            __asm __emit(0x50) //push eax
            __asm __emit(0xB8) __asm __emit(0x00) __asm __emit(0x01) __asm __emit(0x02)  __asm __emit(0x00) //mov eax, 0
            __asm __emit(0x58) //pop eax
        }
    }break;
	case 8: {
		__asm {
			__asm __emit(0x90)
			__asm __emit(0x89) __asm __emit(0xC0) //mov eax, eax
		}
	}break;
	case 9: {
		__asm {
			__asm __emit(0x90)
			__asm __emit(0x89) __asm __emit(0xDB) //mov ebx, ebx
			__asm __emit(0x90)
		}
	}break;
	case 10: {
		__asm {
			__asm __emit(0x89) __asm __emit(0xC9) //mov ebx, ebx
			__asm __emit(0x90)
		}
	}break;
    }
#endif
}

////Utils

static void* CALL_TYPE1 Rmemset(void* _Dst, int Val, size_t _Size);
static void* CALL_TYPE2 Rmemcpy(void* _Dst, void const* _Src, size_t _Size);
static wchar_t* CALL_TYPE3 Rwcscat(wchar_t* Dest, wchar_t const* Source);
static char* CALL_TYPE1 Rstrcat(char* Dest, char const* Source);
static char* CALL_TYPE2 Rstrcatchr(char* _String, char Chr);
static int CALL_TYPE3 Rwcscmp(const wchar_t* str1, const wchar_t* str2);
static wchar_t* CALL_TYPE1 Rwcscpy(wchar_t* Dest, wchar_t const* Source);
static size_t CALL_TYPE2 Rwcslen(wchar_t const* _String);
static size_t CALL_TYPE3 Rstrlen(char const* _Str);
static int CALL_TYPE1 Rstrcmp(const char* str1, const char* str2);
static wchar_t CALL_TYPE2 Rwcslower(wchar_t r);
static int CALL_TYPE3 Rwcsicmp(wchar_t const* str1, wchar_t const* str2);
static char* CALL_TYPE1 Rstrcpy(char* _Dest, char const* _Source);
static wchar_t* CALL_TYPE2 Rwcscatchr(wchar_t* _String, wchar_t Chr);
