#pragma once

#include <windows.h>
#include <tlhelp32.h>
#include <WinReg.h>
#include <stdint.h>
#include "config.h"
//#include "r.h"



//#define R_FUNCTIONS_IMPORT_RAND1 0 // 0xffffffff
//#define R_FUNCTIONS_IMPORT_RAND2 0 // 0xffffffff
//#define R_FUNCTIONS_IMPORT_RAND3 0 // 0xffffffff
//#define R_FUNCTIONS_IMPORT_RAND4 0 // 0xffffffff

typedef HANDLE(WINAPI * CreateFileW_t)(LPCWSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode,
	LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition,
	DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 0u)
CreateFileW_t _CreateFileW;
#define CreateFileW_i 1
#else
#define _CreateFileW CreateFileW
#define CreateFileW_i 0
#endif
typedef BOOL(WINAPI * WriteFile_t)(HANDLE hFile, LPCVOID lpBuffer, DWORD nNumberOfBytesToWrite, LPDWORD lpNumberOfBytesWritten, LPOVERLAPPED lpOverlapped);
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 1u)
WriteFile_t _WriteFile;
#define WriteFile_i 1
#else
#define _WriteFile WriteFile
#define WriteFile_i 0
#endif
typedef BOOL(WINAPI* ReadFile_t)(HANDLE hFile, LPVOID lpBuffer,DWORD nNumberOfBytesToRead,LPDWORD lpNumberOfBytesRead,LPOVERLAPPED lpOverlapped);
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 2u)
ReadFile_t _ReadFile;
#define ReadFile_i 1
#else
#define _ReadFile ReadFile
#define ReadFile_i 0
#endif
typedef BOOL(WINAPI*CloseHandle_t)(HANDLE hObject);
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 3u)
CloseHandle_t _CloseHandle;
#define CloseHandle_i 1
#else
#define _CloseHandle CloseHandle
#define CloseHandle_i 0
#endif
typedef BOOL(WINAPI*DeleteFileW_t)(LPCWSTR lpFileName);
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 4u)
DeleteFileW_t _DeleteFileW;
#define DeleteFileW_i 1
#else
#define _DeleteFileW DeleteFileW
#define DeleteFileW_i 0
#endif
typedef DWORD(WINAPI*ExpandEnvironmentStringsW_t)(LPCWSTR lpSrc,LPWSTR lpDst,DWORD nSize);
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 5u)
ExpandEnvironmentStringsW_t _ExpandEnvironmentStringsW;
#define ExpandEnvironmentStringsW_i 1
#else
#define _ExpandEnvironmentStringsW ExpandEnvironmentStringsW
#define ExpandEnvironmentStringsW_i 0
#endif
typedef ATOM(WINAPI*RegisterClassExW_t)(CONST WNDCLASSEXW *);
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 17u)
RegisterClassExW_t _RegisterClassExW;
#define RegisterClassExW_i 1
#else
#define _RegisterClassExW RegisterClassExW
#define RegisterClassExW_i 0
#endif
typedef HWND(WINAPI*CreateWindowExW_t)(
	DWORD dwExStyle,
	LPCWSTR lpClassName,
	LPCWSTR lpWindowName,
	DWORD dwStyle,
	int X,
	int Y,
	int nWidth,
	int nHeight,
	HWND hWndParent,
	HMENU hMenu,
	HINSTANCE hInstance,
	LPVOID lpParam);
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 18u)
CreateWindowExW_t _CreateWindowExW;
#define CreateWindowExW_i 1
#else
#define _CreateWindowExW CreateWindowExW
#define CreateWindowExW_i 0
#endif
typedef BOOL(WINAPI*GetWindowRect_t)(HWND hWnd,LPRECT lpRect);
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 19u)
GetWindowRect_t _GetWindowRect;
#define GetWindowRect_i 1
#else
#define _GetWindowRect GetWindowRect
#define GetWindowRect_i 0
#endif
typedef HWND(WINAPI*CreateWindowExA_t)(
	DWORD dwExStyle,
	LPCSTR lpClassName,
	LPCSTR lpWindowName,
	DWORD dwStyle,
	int X,
	int Y,
	int nWidth,
	int nHeight,
	HWND hWndParent,
	HMENU hMenu,
	HINSTANCE hInstance,
	LPVOID lpParam);
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 20u)
CreateWindowExA_t _CreateWindowExA;
#define CreateWindowExA_i 1
#else
#define _CreateWindowExA CreateWindowExA
#define CreateWindowExA_i 0
#endif
typedef int(WINAPI*GetWindowTextA_t)(HWND hWnd,LPSTR lpString,int nMaxCount);
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 21u)
GetWindowTextA_t _GetWindowTextA;
#define GetWindowTextA_i 1
#else
#define _GetWindowTextA GetWindowTextA
#define GetWindowTextA_i 0
#endif
typedef BOOL(WINAPI*SetWindowTextW_t)(HWND hWnd,LPCWSTR lpString);
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 22u)
SetWindowTextW_t _SetWindowTextW;
#define SetWindowTextW_i 1
#else
#define _SetWindowTextW SetWindowTextW
#define SetWindowTextW_i 0
#endif
typedef int(WINAPI*GetDlgCtrlID_t)(HWND hWnd);
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 23u)
GetDlgCtrlID_t _GetDlgCtrlID;
#define GetDlgCtrlID_i 1
#else
#define _GetDlgCtrlID GetDlgCtrlID
#define GetDlgCtrlID_i 0
#endif
typedef VOID(WINAPI*PostQuitMessage_t)(int nExitCode);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 0u)
PostQuitMessage_t _PostQuitMessage;
#define PostQuitMessage_i 1
#else
#define _PostQuitMessage PostQuitMessage
#define PostQuitMessage_i 0
#endif
typedef LRESULT(WINAPI*DefWindowProcW_t)(HWND hWnd, UINT Msg, WPARAM wParam,LPARAM lParam);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 1u)
DefWindowProcW_t _DefWindowProcW;
#define DefWindowProcW_i 1
#else
#define _DefWindowProcW DefWindowProcW
#define DefWindowProcW_i 0
#endif
typedef BOOL(WINAPI*ShowWindow_t)(HWND hWnd, int nCmdShow);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 2u)
ShowWindow_t _ShowWindow;
#define ShowWindow_i 1
#else
#define _ShowWindow ShowWindow
#define ShowWindow_i 0
#endif
typedef BOOL(WINAPI*GetMessageW_t)(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin,UINT wMsgFilterMax);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 3u)
GetMessageW_t _GetMessageW;
#define GetMessageW_i 1
#else
#define _GetMessageW GetMessageW
#define GetMessageW_i 0
#endif
typedef BOOL(WINAPI*TranslateMessage_t)(CONST MSG *lpMsg);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 4u)
TranslateMessage_t _TranslateMessage;
#define TranslateMessage_i 1
#else
#define _TranslateMessage TranslateMessage
#define TranslateMessage_i 0
#endif
typedef LRESULT(WINAPI*DispatchMessageW_t)(CONST MSG *lpMsg);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 5u)
DispatchMessageW_t _DispatchMessageW;
#define DispatchMessageW_i 1
#else
#define _DispatchMessageW DispatchMessageW
#define DispatchMessageW_i 0
#endif
typedef BOOL(WINAPI*UpdateWindow_t)(HWND hWnd);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 6u)
UpdateWindow_t _UpdateWindow;
#define UpdateWindow_i 1
#else
#define _UpdateWindow UpdateWindow
#define UpdateWindow_i 0
#endif
typedef LPWSTR(WINAPI*CharLowerW_t)(LPWSTR lpsz);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 7u)
CharLowerW_t _CharLowerW;
#define CharLowerW_i 1
#else
#define _CharLowerW CharLowerW
#define CharLowerW_i 0
#endif
typedef DWORD(WINAPI*GetFileSize_t)(HANDLE hFile,LPDWORD lpFileSizeHigh);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 8u)
GetFileSize_t _GetFileSize;
#define GetFileSize_i 1
#else
#define _GetFileSize GetFileSize
#define GetFileSize_i 0
#endif
typedef DWORD(WINAPI*SetFilePointer_t)(HANDLE hFile,LONG lDistanceToMove,PLONG lpDistanceToMoveHigh,DWORD dwMoveMethod);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 9u)
SetFilePointer_t _SetFilePointer;
#define SetFilePointer_i 1
#else
#define _SetFilePointer SetFilePointer
#define SetFilePointer_i 0
#endif
typedef int(WINAPI*MultiByteToWideChar_t)(UINT CodePage,DWORD dwFlags,LPCSTR lpMultiByteStr,int cbMultiByte, LPWSTR lpWideCharStr, int cchWideChar);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 10u)
MultiByteToWideChar_t _MultiByteToWideChar;
#define MultiByteToWideChar_i 1
#else
#define _MultiByteToWideChar MultiByteToWideChar
#define MultiByteToWideChar_i 0
#endif
typedef int(WINAPI*WideCharToMultiByte_t)(UINT CodePage,DWORD dwFlags,LPCWSTR lpWideCharStr,int cchWideChar,LPSTR lpMultiByteStr,int cbMultiByte,
	LPCSTR lpDefaultChar,LPBOOL lpUsedDefaultChar);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 11u)
WideCharToMultiByte_t _WideCharToMultiByte;
#define WideCharToMultiByte_i 1
#else
#define _WideCharToMultiByte WideCharToMultiByte
#define WideCharToMultiByte_i 0
#endif
typedef LPWSTR(WINAPI*GetCommandLineW_t)();
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 12u)
GetCommandLineW_t _GetCommandLineW;
#define GetCommandLineW_i 1
#else
#define _GetCommandLineW GetCommandLineW
#define GetCommandLineW_i 0
#endif
typedef HANDLE(WINAPI*GetProcessHeap_t)();
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 13u)
GetProcessHeap_t _GetProcessHeap;
#define GetProcessHeap_i 1
#else
#define _GetProcessHeap GetProcessHeap
#define GetProcessHeap_i 0
#endif
typedef LPVOID(WINAPI*HeapAlloc_t)(HANDLE hHeap,DWORD dwFlags,SIZE_T dwBytes);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 14u)
HeapAlloc_t _HeapAlloc;
#define HeapAlloc_i 1
#else
#define _HeapAlloc HeapAlloc
#define HeapAlloc_i 0
#endif
typedef BOOL(WINAPI*HeapFree_t)(HANDLE hHeap,DWORD dwFlags,LPVOID lpMem);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 15u)
HeapFree_t _HeapFree;
#define HeapFree_i 1
#else
#define _HeapFree HeapFree
#define HeapFree_i 0
#endif
typedef VOID(WINAPI*GetSystemInfo_t)(LPSYSTEM_INFO lpSystemInfo);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 16u)
GetSystemInfo_t _GetSystemInfo;
#define GetSystemInfo_i 1
#else
#define _GetSystemInfo GetSystemInfo
#define GetSystemInfo_i 0
#endif
typedef VOID(WINAPI*Sleep_t)(DWORD dwMilliseconds);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 17u)
Sleep_t _Sleep;
#define Sleep_i 1
#else
#define _Sleep Sleep
#define Sleep_i 0
#endif
typedef DWORD(WINAPI*GetTickCount_t)();
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 18u)
GetTickCount_t _GetTickCount;
#define GetTickCount_i 1
#else
#define _GetTickCount GetTickCount
#define GetTickCount_i 0
#endif
typedef BOOL(WINAPI*CreateProcessW_t)(
	LPCWSTR lpApplicationName,
	LPWSTR lpCommandLine,
	LPSECURITY_ATTRIBUTES lpProcessAttributes,
	LPSECURITY_ATTRIBUTES lpThreadAttributes,
	BOOL bInheritHandles,
	DWORD dwCreationFlags,
	LPVOID lpEnvironment,
	LPCWSTR lpCurrentDirectory,
	LPSTARTUPINFOW lpStartupInfo,
	LPPROCESS_INFORMATION lpProcessInformation
);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 19u)
CreateProcessW_t _CreateProcessW;
#define CreateProcessW_i 1
#else
#define _CreateProcessW CreateProcessW
#define CreateProcessW_i 0
#endif
typedef DWORD(WINAPI*GetLogicalDriveStringsW_t)(DWORD nBufferLength,LPWSTR lpBuffer);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 20u)
GetLogicalDriveStringsW_t _GetLogicalDriveStringsW;
#define GetLogicalDriveStringsW_i 1
#else
#define _GetLogicalDriveStringsW GetLogicalDriveStringsW
#define GetLogicalDriveStringsW_i 0
#endif
typedef BOOL(WINAPI*CopyFileW_t)(LPCWSTR lpExistingFileName,LPCWSTR lpNewFileName,BOOL bFailIfExists);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 22u)
CopyFileW_t _CopyFileW;
#define CopyFileW_i 1
#else
#define _CopyFileW CopyFileW
#define CopyFileW_i 0
#endif
typedef HANDLE(WINAPI*FindFirstFileW_t)(LPCWSTR lpFileName,LPWIN32_FIND_DATAW lpFindFileData);
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 23u)
FindFirstFileW_t _FindFirstFileW;
#define FindFirstFileW_i 1
#else
#define _FindFirstFileW FindFirstFileW
#define FindFirstFileW_i 0
#endif
typedef BOOL(WINAPI*FindNextFileW_t)(HANDLE hFindFile,LPWIN32_FIND_DATAW lpFindFileData);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 0u)
FindNextFileW_t _FindNextFileW;
#define FindNextFileW_i 1
#else
#define _FindNextFileW FindNextFileW
#define FindNextFileW_i 0
#endif
typedef BOOL(WINAPI*FindClose_t)(HANDLE hFindFile);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 1u)
FindClose_t _FindClose;
#define FindClose_i 1
#else
#define _FindClose FindClose
#define FindClose_i 0
#endif
typedef BOOL(WINAPI*CryptImportKey_t)(HCRYPTPROV  hProv,CONST BYTE *pbData,DWORD dwDataLen, HCRYPTKEY hPubKey,DWORD dwFlags,HCRYPTKEY *phKey);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 2u)
CryptImportKey_t _CryptImportKey;
#define CryptImportKey_i 1
#else
#define _CryptImportKey CryptImportKey
#define CryptImportKey_i 0
#endif
typedef BOOL(WINAPI*CryptGenRandom_t)(HCRYPTPROV hProv,DWORD dwLen, BYTE *pbBuffer);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 3u)
CryptGenRandom_t _CryptGenRandom;
#define CryptGenRandom_i 1
#else
#define _CryptGenRandom CryptGenRandom
#define CryptGenRandom_i 0
#endif
typedef BOOL(WINAPI*CryptAcquireContextW_t)(HCRYPTPROV *phProv,LPCWSTR szContainer,LPCWSTR szProvider,DWORD dwProvType,DWORD dwFlags);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 4u)
CryptAcquireContextW_t _CryptAcquireContextW;
#define CryptAcquireContextW_i 1
#else
#define _CryptAcquireContextW CryptAcquireContextW
#define CryptAcquireContextW_i 0
#endif
typedef BOOL(WINAPI*CryptEncrypt_t)(HCRYPTKEY hKey,HCRYPTHASH  hHash,BOOL Final,DWORD dwFlags,BYTE *pbData,DWORD*pdwDataLen,DWORD dwBufLen);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 5u)
CryptEncrypt_t _CryptEncrypt;
#define CryptEncrypt_i 1
#else
#define _CryptEncrypt CryptEncrypt
#define CryptEncrypt_i 0
#endif
typedef BOOL(WINAPI*CryptDestroyKey_t)(HCRYPTKEY hKey);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 6u)
CryptDestroyKey_t _CryptDestroyKey;
#define CryptDestroyKey_i 1
#else
#define _CryptDestroyKey CryptDestroyKey
#define CryptDestroyKey_i 0
#endif
typedef HGDIOBJ(WINAPI*GetStockObject_t)(int i);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 7u)
GetStockObject_t _GetStockObject;
#define GetStockObject_i 1
#else
#define _GetStockObject GetStockObject
#define GetStockObject_i 0
#endif
typedef BOOL(WINAPI*CreatePipe_t)(PHANDLE hReadPipe, PHANDLE hWritePipe, LPSECURITY_ATTRIBUTES lpPipeAttributes, DWORD nSize);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 8u)
CreatePipe_t _CreatePipe;
#define CreatePipe_i 1
#else
#define _CreatePipe CreatePipe
#define CreatePipe_i 0
#endif
typedef HMODULE(WINAPI*GetModuleHandleW_t)(LPCWSTR lpModuleName);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 10u)
GetModuleHandleW_t _GetModuleHandleW;
#define GetModuleHandleW_i 1
#else
#define _GetModuleHandleW GetModuleHandleW
#define GetModuleHandleW_i 0
#endif
typedef COLORREF(WINAPI*SetTextColor_t)(HDC hdc, COLORREF color);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 11u)
SetTextColor_t _SetTextColor;
#define SetTextColor_i 1
#else
#define _SetTextColor SetTextColor
#define SetTextColor_i 0
#endif
typedef HANDLE(WINAPI*CreateMutexW_t)(LPSECURITY_ATTRIBUTES lpMutexAttributes,BOOL bInitialOwner, LPCWSTR lpName);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 12u)
CreateMutexW_t _CreateMutexW;
#define CreateMutexW_i 1
#else
#define _CreateMutexW CreateMutexW
#define CreateMutexW_i 0
#endif
typedef int(WINAPI*MessageBoxW_t)(HWND hWnd,LPCWSTR lpText,LPCWSTR lpCaption,UINT uType);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 13u)
MessageBoxW_t _MessageBoxW;
#define MessageBoxW_i 1
#else
#define _MessageBoxW MessageBoxW
#define MessageBoxW_i 0
#endif
typedef VOID(WINAPI*SetLastError_t)(DWORD dwErrCode);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 14u)
SetLastError_t _SetLastError;
#define SetLastError_i 1
#else
#define _SetLastError SetLastError
#define SetLastError_i 0
#endif
typedef DWORD(WINAPI*GetLastError_t)(VOID);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 15u)
GetLastError_t _GetLastError;
#define GetLastError_i 1
#else
#define _GetLastError GetLastError
#define GetLastError_i 0
#endif
typedef BOOL(WINAPI*MoveFileW_t)(LPCWSTR lpExistingFileName,LPCWSTR lpNewFileName);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 16u)
MoveFileW_t _MoveFileW;
#define MoveFileW_i 1
#else
#define _MoveFileW MoveFileW
#define MoveFileW_i 0
#endif
typedef BOOL(WINAPI*SetEvent_t)(HANDLE hEvent);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 17u)
SetEvent_t _SetEvent;
#define SetEvent_i 1
#else
#define _SetEvent SetEvent
#define SetEvent_i 0
#endif
typedef HANDLE(WINAPI*CreateEventW_t)(LPSECURITY_ATTRIBUTES lpEventAttributes,BOOL bManualReset,BOOL bInitialState,LPCWSTR lpName);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 18u)
CreateEventW_t _CreateEventW;
#define CreateEventW_i 1
#else
#define _CreateEventW CreateEventW
#define CreateEventW_i 0
#endif
typedef HMODULE(WINAPI*LoadLibraryW_t)(LPCWSTR lpLibFileName);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 19u)
LoadLibraryW_t _LoadLibraryW;
#define LoadLibraryW_i 1
#else
#define _LoadLibraryW LoadLibraryW
#define LoadLibraryW_i 0
#endif
typedef LPWSTR*(STDAPICALLTYPE*CommandLineToArgvW_t)(LPCWSTR lpCmdLine, int* pNumArgs);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 20u)
CommandLineToArgvW_t _CommandLineToArgvW;
#define CommandLineToArgvW_i 1
#else
#define _CommandLineToArgvW CommandLineToArgvW
#define CommandLineToArgvW_i 0
#endif
typedef HANDLE(WINAPI*GetCurrentProcess_t)(VOID);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 21u)
GetCurrentProcess_t _GetCurrentProcess;
#define GetCurrentProcess_i 1
#else
#define _GetCurrentProcess GetCurrentProcess
#define GetCurrentProcess_i 0
#endif
typedef DWORD(WINAPI*GetVersion_t)(VOID);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 22u)
GetVersion_t _GetVersion;
#define GetVersion_i 1
#else
#define _GetVersion GetVersion
#define GetVersion_i 0
#endif
typedef LPWCH(WINAPI*GetEnvironmentStringsW_t)(VOID);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 23u)
GetEnvironmentStringsW_t _GetEnvironmentStringsW;
#define GetEnvironmentStringsW_i 1
#else
#define _GetEnvironmentStringsW GetEnvironmentStringsW
#define GetEnvironmentStringsW_i 0
#endif
typedef VOID(WINAPI* ExitProcess_t)(UINT uExitCode);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 24u)
ExitProcess_t _ExitProcess;
#define ExitProcess_i 1
#else
#define _ExitProcess ExitProcess
#define ExitProcess_i 0
#endif
typedef BOOL(WINAPI*SetEndOfFile_t)(HANDLE hFile);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 25u)
SetEndOfFile_t _SetEndOfFile;
#define SetEndOfFile_i 1
#else
#define _SetEndOfFile SetEndOfFile
#define SetEndOfFile_i 0
#endif

typedef DWORD(WINAPI* WaitForSingleObject_t)(HANDLE hHandle, DWORD dwMilliseconds);
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 26u)
WaitForSingleObject_t _WaitForSingleObject;
#define WaitForSingleObject_i 1
#else
#define _WaitForSingleObject WaitForSingleObject
#define WaitForSingleObject_i 0
#endif
typedef HANDLE(WINAPI*CreateToolhelp32Snapshot_t)(DWORD dwFlags, DWORD th32ProcessID);
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 0u)
CreateToolhelp32Snapshot_t _CreateToolhelp32Snapshot;
#define CreateToolhelp32Snapshot_i 1
#else
#define _CreateToolhelp32Snapshot CreateToolhelp32Snapshot
#define CreateToolhelp32Snapshot_i 0
#endif
typedef BOOL(WINAPI*Process32FirstW_t)(HANDLE hSnapshot, LPPROCESSENTRY32W lppe);
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 1u)
Process32FirstW_t _Process32FirstW;
#define Process32FirstW_i 1
#else
#define _Process32FirstW Process32FirstW
#define Process32FirstW_i 0
#endif
typedef BOOL(WINAPI*Process32NextW_t)(HANDLE hSnapshot, LPPROCESSENTRY32W lppe);
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 2u)
Process32NextW_t _Process32NextW;
#define Process32NextW_i 1
#else
#define _Process32NextW Process32NextW
#define Process32NextW_i 0
#endif
typedef UINT(WINAPI*GetDriveTypeW_t)(LPCWSTR lpRootPathName);
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 3u)
GetDriveTypeW_t _GetDriveTypeW;
#define GetDriveTypeW_i 1
#else
#define _GetDriveTypeW GetDriveTypeW
#define GetDriveTypeW_i 0
#endif
typedef LANGID(WINAPI*GetSystemDefaultUILanguage_t)();
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 4u)
GetSystemDefaultUILanguage_t _GetSystemDefaultUILanguage;
#define GetSystemDefaultUILanguage_i 1
#else
#define _GetSystemDefaultUILanguage GetSystemDefaultUILanguage
#define GetSystemDefaultUILanguage_i 0
#endif
typedef BOOL(WINAPI*GetCursorPos_t)(LPPOINT lpPoint);
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 5u)
GetCursorPos_t _GetCursorPos;
#define GetCursorPos_i 1
#else
#define _GetCursorPos GetCursorPos
#define GetCursorPos_i 0
#endif
typedef DWORD(APIENTRY*WNetOpenEnumW_t)(DWORD dwScope,DWORD dwType,DWORD dwUsage, LPNETRESOURCEW lpNetResource, LPHANDLE lphEnum);
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 6u)
WNetOpenEnumW_t _WNetOpenEnumW;
#define WNetOpenEnumW_i 1
#else
#define _WNetOpenEnumW WNetOpenEnumW
#define WNetOpenEnumW_i 0
#endif
typedef DWORD (APIENTRY*WNetEnumResourceW_t)(HANDLE hEnum, LPDWORD lpcCount, LPVOID lpBuffer, LPDWORD lpBufferSize);
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 7u)
WNetEnumResourceW_t _WNetEnumResourceW;
#define WNetEnumResourceW_i 1
#else
#define _WNetEnumResourceW WNetEnumResourceW
#define WNetEnumResourceW_i 0
#endif
typedef DWORD(APIENTRY*WNetCloseEnum_t)(HANDLE hEnum);
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 8u)
WNetCloseEnum_t _WNetCloseEnum;
#define WNetCloseEnum_i 1
#else
#define _WNetCloseEnum WNetCloseEnum
#define WNetCloseEnum_i 0
#endif
typedef BOOL (WINAPI*GetVolumeInformationA_t)(
	LPCSTR lpRootPathName,
	LPSTR lpVolumeNameBuffer,
	DWORD nVolumeNameSize,
	LPDWORD lpVolumeSerialNumber,
	LPDWORD lpMaximumComponentLength,
	LPDWORD lpFileSystemFlags,
	LPSTR lpFileSystemNameBuffer,
	DWORD nFileSystemNameSize
);
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 9u)
GetVolumeInformationA_t _GetVolumeInformationA;
#define GetVolumeInformationA_i 1
#else
#define _GetVolumeInformationA GetVolumeInformationA
#define GetVolumeInformationA_i 0
#endif

#ifndef R_SINGLE_THREAD
typedef DWORD(WINAPI*WaitForMultipleObjects_t)(
	DWORD nCount,
	CONST HANDLE *lpHandles,
	BOOL bWaitAll,
	DWORD dwMilliseconds
);
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 10u)
WaitForMultipleObjects_t _WaitForMultipleObjects;
#define WaitForMultipleObjects_i 1
#else
#define _WaitForMultipleObjects WaitForMultipleObjects
#define WaitForMultipleObjects_i 0
#endif

typedef HANDLE(WINAPI*CreateThread_t)(
	LPSECURITY_ATTRIBUTES lpThreadAttributes,
	SIZE_T dwStackSize,
	LPTHREAD_START_ROUTINE lpStartAddress,
	LPVOID lpParameter,
	DWORD dwCreationFlags,
	LPDWORD lpThreadId
);
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 11u)
CreateThread_t _CreateThread;
#define CreateThread_i 1
#else
#define _CreateThread CreateThread
#define CreateThread_i 0
#endif

typedef BOOL(WINAPI*SetEvent_t)(HANDLE hEvent);
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 12u)
SetEvent_t _SetEvent;
#define SetEvent_i 1
#else
#define _SetEvent SetEvent
#define SetEvent_i 0
#endif

typedef BOOL(WINAPI*ResetEvent_t)(HANDLE hEvent);
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 13u)
ResetEvent_t _ResetEvent;
#define ResetEvent_i 1
#else
#define _ResetEvent ResetEvent
#define ResetEvent_i 0
#endif

#endif


#define API(FuncName) ((FuncName##_t)((FuncName##_i)?(((UINT_PTR)_##FuncName) ^ ((UINT_PTR)R_API_HASH)): ((UINT_PTR)_##FuncName)))

static void CALL_TYPE3 RLoadImportFunctions() {
	wchar_t Buf[32 + R_RANDOM_ADD_ARRAY_SIZE_1];

	R_DECRYPT_CONST_STRING(Buf, R_ENCRYPTED_STRING_ADVAPI32_DOT_DLL);
	HMODULE kernell32 = __GetModuleHandle(0x12B9375Cu + (uint32_t)R_FUNCTION_HASH_ADD);//kernel32
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 19u)
	_LoadLibraryW = __GetProcAddress(kernell32, 0x896caa22u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
	HMODULE advapi32 = API(LoadLibraryW)(Buf);//Advapi32.dll
	R_DECRYPT_CONST_STRING(Buf, R_ENCRYPTED_STRING_USER32_DOT_DLL);
	HMODULE user32 = API(LoadLibraryW)(Buf);//User32.dll
	R_DECRYPT_CONST_STRING(Buf, R_ENCRYPTED_STRING_GDI32_DOT_DLL);
	HMODULE gdi32 = API(LoadLibraryW)(Buf);//gdi32.dll
	R_DECRYPT_CONST_STRING(Buf, R_ENCRYPTED_STRING_SHELL32_DOT_DLL);
	HMODULE shell32 = API(LoadLibraryW)(Buf);//shell32.dll

#ifndef R_WITHOUT_WNET_ENCRYPT
	R_DECRYPT_CONST_STRING(Buf, R_ENCRYPTED_STRING_MPR_DOT_DLL);
	HMODULE mpr = API(LoadLibraryW)(Buf);//mpr.dll
#endif

#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 0u)
	_CreateFileW = __GetProcAddress(kernell32, 0x44990e9fu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 1u)
	_WriteFile = __GetProcAddress(kernell32, 0x2398d9dbu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 2u)
	_ReadFile = __GetProcAddress(kernell32, 0xd01e6c52u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 3u)
	_CloseHandle = __GetProcAddress(kernell32, 0x59e68620u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 4u)
	_DeleteFileW = __GetProcAddress(kernell32, 0x1f26bf50u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 5u)
	_ExpandEnvironmentStringsW = __GetProcAddress(kernell32, 0xb73f002eu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 17u)
	_RegisterClassExW = __GetProcAddress(user32, 0xe944d94fu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 18u)
	_CreateWindowExW = __GetProcAddress(user32, 0x604f0238u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 19u)
	_GetWindowRect = __GetProcAddress(user32, 0x8ce319cau + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 20u)
	_CreateWindowExA = __GetProcAddress(user32, 0x604f0222u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 21u)
	_GetWindowTextA = __GetProcAddress(user32, 0xf9c9d8eu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 22u)
	_SetWindowTextW = __GetProcAddress(user32, 0xa6021118u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND1 & (1u << 23u)
	_GetDlgCtrlID = __GetProcAddress(user32, 0x8881afefu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 0u)
	_PostQuitMessage = __GetProcAddress(user32, 0xe54131d8u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 1u)
	_DefWindowProcW = __GetProcAddress(user32, 0xfe199c8cu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 2u)
	_ShowWindow = __GetProcAddress(user32, 0xabb58d6du + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 3u)
	_GetMessageW = __GetProcAddress(user32, 0xc3b8e686u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 4u)
	_TranslateMessage = __GetProcAddress(user32, 0xb50176f9u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 5u)
	_DispatchMessageW = __GetProcAddress(user32, 0x9425d3eau + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 6u)
	_UpdateWindow = __GetProcAddress(user32, 0xd7f6da39u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 7u)
	_CharLowerW = __GetProcAddress(user32, 0x9de2388cu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 8u)
	_GetFileSize = __GetProcAddress(kernell32, 0xb36c10f3u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 9u)
	_SetFilePointer = __GetProcAddress(kernell32, 0x8dce837fu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 10u)
	_MultiByteToWideChar = __GetProcAddress(kernell32, 0x1f8fc105u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 11u)
	_WideCharToMultiByte = __GetProcAddress(kernell32, 0xf4844fdu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 12u)
	_GetCommandLineW = __GetProcAddress(kernell32, 0x990ea0aeu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 13u)
	_GetProcessHeap = __GetProcAddress(kernell32, 0xaa29a3e5u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 14u)
	_HeapAlloc = __GetProcAddress(kernell32, 0x7d37d889u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 15u)
	_HeapFree = __GetProcAddress(kernell32, 0xc1fbe698u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 16u)
	_GetSystemInfo = __GetProcAddress(kernell32, 0x442c8353u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 17u)
	_Sleep = __GetProcAddress(kernell32, 0x4c43eb7u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 18u)
	_GetTickCount = __GetProcAddress(kernell32, 0x31a4edcu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 19u)
	_CreateProcessW = __GetProcAddress(kernell32, 0xbf5ac504u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 20u)
	_GetLogicalDriveStringsW = __GetProcAddress(kernell32, 0x6ba3408cu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 22u)
	_CopyFileW = __GetProcAddress(kernell32, 0xcfcb9bc6u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND2 & (1u << 23u)
	_FindFirstFileW = __GetProcAddress(kernell32, 0x79e4b044u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 0u)
	_FindNextFileW = __GetProcAddress(kernell32, 0x853fd94fu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 1u)
	_FindClose = __GetProcAddress(kernell32, 0x8f86c39fu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 2u)
	_CryptImportKey = __GetProcAddress(advapi32, 0x36b53eccu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 3u)
	_CryptGenRandom = __GetProcAddress(advapi32, 0x32e80e85u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 4u)
	_CryptAcquireContextW = __GetProcAddress(advapi32, 0xcfa4f450u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 5u)
	_CryptEncrypt = __GetProcAddress(advapi32, 0xbb710937u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 6u)
	_CryptDestroyKey = __GetProcAddress(advapi32, 0x7850abf3u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 7u)
	_GetStockObject = __GetProcAddress(gdi32, 0x508170dfu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 8u)
	_CreatePipe = __GetProcAddress(kernell32, 0xc86c94eau + (uint32_t)R_FUNCTION_HASH_ADD);;
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 10u)
	_GetModuleHandleW = __GetProcAddress(kernell32, 0x5314778du + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 11u)
	_SetTextColor = __GetProcAddress(gdi32, 0x2627b414u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 12u)
	_CreateMutexW = __GetProcAddress(kernell32, 0x5b2772f4u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 13u)
	_MessageBoxW = __GetProcAddress(user32, 0x2f56fc73u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 14u)
	_SetLastError = __GetProcAddress(kernell32, 0xdc1e02f0u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 15u)
	_GetLastError = __GetProcAddress(kernell32, 0x7fca427cu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 16u)
	_MoveFileW = __GetProcAddress(kernell32, 0xb5bc68eau + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 17u)
	_SetEvent = __GetProcAddress(kernell32, 0x56cc9778u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 18u)
	_CreateEventW = __GetProcAddress(kernell32, 0x4d881539u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 20u)
	_CommandLineToArgvW = __GetProcAddress(shell32, 0x1986fdu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 21u)
	_GetCurrentProcess = __GetProcAddress(kernell32, 0x68259b8cu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 22u)
	_GetVersion = __GetProcAddress(kernell32, 0xc99434c2u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 23u)
	_GetEnvironmentStringsW = __GetProcAddress(kernell32, 0xdef40a32u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 24u)
	_ExitProcess = __GetProcAddress(kernell32, 0xd6f0c751u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 25u)
	_SetEndOfFile = __GetProcAddress(kernell32, 0xbdca5e8cu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND3 & (1u << 26u)
	_WaitForSingleObject = __GetProcAddress(kernell32, 0xd12beebbu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 0u)
	_CreateToolhelp32Snapshot = __GetProcAddress(kernell32, 0x14b95d18u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 1u)
	_Process32FirstW = __GetProcAddress(kernell32, 0xa811ea35u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 2u)
	_Process32NextW = __GetProcAddress(kernell32, 0x3fa96376u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 3u)
	_GetDriveTypeW = __GetProcAddress(kernell32, 0x3fb61cc9u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 4u)
	_GetSystemDefaultUILanguage = __GetProcAddress(kernell32, 0x80dd7c88u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 5u)
	_GetCursorPos = __GetProcAddress(user32, 0x32ae2488u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif

#ifndef R_WITHOUT_WNET_ENCRYPT
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 6u)
	_WNetOpenEnumW = __GetProcAddress(mpr, 0xa855d426u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 7u)
	_WNetEnumResourceW = __GetProcAddress(mpr, 0x98ebdde2u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 8u)
	_WNetCloseEnum = __GetProcAddress(mpr, 0x30d2abf3u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#endif

#ifndef R_WITHOUT_MOUNT_HIDDEN_VOLUMES
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 9u)
	_GetVolumeInformationA = __GetProcAddress(kernell32, 0xd45846a5u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#endif

#ifndef R_SINGLE_THREAD
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 10u)
	_WaitForMultipleObjects = __GetProcAddress(kernell32, 0xb48f0b50u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 11u)
	_CreateThread = __GetProcAddress(kernell32, 0x66614246u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 12u)
	_SetEvent = __GetProcAddress(kernell32, 0x56cc9778u + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#if R_FUNCTIONS_IMPORT_RAND4 & (1u << 13u)
	_ResetEvent = __GetProcAddress(kernell32, 0x11783aabu + (uint32_t)R_FUNCTION_HASH_ADD);
#endif
#endif
}