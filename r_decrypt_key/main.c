
#define _CRT_SECURE_NO_WARNINGS

#include <stdbool.h>

#define bool int
#define false 0
#define true 1

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <malloc.h>
#include <time.h>
#include <wincrypt.h>


#pragma warning(disable : 4996)

#define R_RSA2048BIT_KEY 0x8000000
#define R_FORCEINLINE __forceinline


static uint32_t RCalcHashStringLowerCaseW(const wchar_t* ptr);

int base64_encode(bool isUrl, bool AddEq, uint8_t* SrcData, size_t SrcDataSize, char* DestStr, size_t DestStrSize);
int base64_decode(bool IsUrl, bool IsReadEq, const char* src_string, size_t input_length, void* dst_buf, size_t size_dst_buf);


static void PrintHelp() {
	printf(
		"Use: r_decrypt_key <options> <r project dir>\n"
		"Create public and private key. Encrypt or decrypt key from user for decrypt all files.\n"
		"List of available options:\n"
		"-k	Generate new RSA private/public key only\n"
		"-d <decrypt base64> Decrypt with private RSA key\n"
		"-e <encrypt string> Encrypt with public RSA key\n"
		"-s <exe file> Code exe file for Word document\n"
		"-h <string> Get hash from multibyte char string\n"
		"-w <string> Get hash from wide char lower case string\n"
	);
}

HCRYPTPROV InitCryptoContext() {
	HCRYPTPROV phProv;
	if (!CryptAcquireContextW(&phProv, NULL, NULL, PROV_RSA_AES, 0)) {
		DWORD dwResult = GetLastError();
		if (dwResult == NTE_BAD_KEYSET) {
			if (!CryptAcquireContextW(&phProv, NULL, NULL, PROV_RSA_AES, CRYPT_NEWKEYSET))
			{
				dwResult = GetLastError();
				printf("Erorr %x: CryptAcquireContextW() failed.", dwResult);
				return NULL;
			}
		}
		else {
			dwResult = GetLastError();
			printf("Erorr %x: CryptAcquireContextW() failed.", dwResult);
			return NULL;
		}
	}
	return phProv;
}


bool IsGenerateRSAKeyPair = false;
bool IsDecryptWithPrivateRSA = false;
bool IsEncryptWithPublicRSA = false;
bool IsCodeExeFileForWord = false;
bool IsGenerateHashFromString = false;
bool IsGenerateHashFromStringWideCharLowerCase = false;

int main(int argc, char* argv[]) {
	//uint8_t fff[] = {1,2,3, 4, 5, 6, 7,8,9,10,11,12, 13};
	//char DstBuf[255], DecodedData[255];
	//int leng = base64_encode(true, false, fff, sizeof(fff), DstBuf, 255);
	//int len2 = base64_decode(true, false, DstBuf, 0, DecodedData, 255);

	srand(time(NULL));

	int NumArgs = 0;
	LPWSTR* Argv = CommandLineToArgvW(GetCommandLineW(), &NumArgs);

	char* OutputEProjectDir = NULL; //argv[argc - 1];
	wchar_t* OutputRProjectDirW = NULL; // Argv[NumArgs - 1];
	char* Base64EncryptedValue = NULL;
	char* StringForEncrypt = NULL;
	wchar_t* InputExeFileName = NULL;
	wchar_t* StringForHash = NULL;

	for (int i = 1, m = argc; i < m; i++) {
		if (!stricmp(argv[i], "-k")) {
			IsGenerateRSAKeyPair = true;
		} else if (!stricmp(argv[i], "-d")) {
			IsDecryptWithPrivateRSA = true;
			i++;
			if (i >= m) {
				fprintf(stderr, "Invalid argument -d\n");
				PrintHelp();
				return 1;
			}
			Base64EncryptedValue = argv[i];
		} else if (!stricmp(argv[i], "-e")) {
			IsEncryptWithPublicRSA = true;
			i++;
			if (i >= m) {
				fprintf(stderr, "Invalid argument -e\n");
				PrintHelp();
				return 1;
			}
			StringForEncrypt = argv[i];
		} else if (!stricmp(argv[i], "-s")) {
			IsCodeExeFileForWord = true;
			i++;
			if (i >= m) {
				fprintf(stderr, "Invalid argument -s\n");
				PrintHelp();
				return 1;
			}
			InputExeFileName = Argv[i];
		} else if (!stricmp(argv[i], "-h")) {
			IsGenerateHashFromString = true;
			i++;
			if (i >= m) {
				fprintf(stderr, "Invalid argument -h\n");
				PrintHelp();
				return 1;
			}
			StringForHash = Argv[i];
		} else if (!stricmp(argv[i], "-w")) {
			IsGenerateHashFromStringWideCharLowerCase = true;
			i++;
			if (i >= m) {
				fprintf(stderr, "Invalid argument -w\n");
				PrintHelp();
				return 1;
			}
			StringForHash = Argv[i];
		} else {
			OutputEProjectDir = argv[i];
			OutputRProjectDirW = Argv[i];
		}
	}

	if (OutputRProjectDirW == NULL) {
		fprintf(stderr, "Invalid arguments: not have project dir\n");
		PrintHelp();
		return 1;
	}


	if (IsGenerateRSAKeyPair) { //Generate RSA private/public key
		wchar_t PrivateKeyPath[MAX_PATH + MAX_PATH] = { 0 };
		wcscpy(PrivateKeyPath, OutputRProjectDirW);
		size_t EndOpPath = wcslen(PrivateKeyPath);
		if ((EndOpPath > 1) && (PrivateKeyPath[EndOpPath - 1] != L'\\')) {
			wcscat(PrivateKeyPath, L"\\");
		}
		wcscat(PrivateKeyPath, L"private_key.txt");

		wchar_t PublicKeyPath[MAX_PATH + MAX_PATH] = { 0 };
		wcscpy(PublicKeyPath, OutputRProjectDirW);
		EndOpPath = wcslen(PublicKeyPath);
		if ((EndOpPath > 1) && (PublicKeyPath[EndOpPath - 1] != L'\\')) {
			wcscat(PublicKeyPath, L"\\");
		}
		wcscat(PublicKeyPath, L"public_key.txt");


		DWORD PrivateKeyLength = 0;
		DWORD PublicKeyLength = 0;
		HCRYPTPROV hProv = InitCryptoContext();
		if (hProv == NULL)
			return 1;
		HCRYPTKEY hSessionKey;
		if (!CryptGenKey(hProv, AT_KEYEXCHANGE, RSA1024BIT_KEY | CRYPT_EXPORTABLE, &hSessionKey)) {
			DWORD dwResult = GetLastError();
			wprintf(L"Erorr 0x%x: CryptGenKey() failed.", dwResult);
			return 1;
		}
		//Export private key
		BOOL Res = CryptExportKey(hSessionKey, NULL, PRIVATEKEYBLOB, 0, NULL, &PrivateKeyLength);
		if (!Res) {
			DWORD dwResult = GetLastError();
			wprintf(L"Erorr 0x%x: CryptExportKey() failed. Private key cannot be exported.", dwResult);
			return 1;
		}
		char* PrivateKey = (char*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, PrivateKeyLength + 5);
		Res = CryptExportKey(hSessionKey, NULL, PRIVATEKEYBLOB, 0, (BYTE*)PrivateKey, &PrivateKeyLength);
		FILE* PrivateKeyFile = _wfopen(PrivateKeyPath, L"wb");
		if (PrivateKeyFile == NULL) {
			wprintf(L"Erorr: fopen() failed. Private key file do not created \"%s\".", PrivateKeyPath);
			return 1;
		}
		if (fwrite(PrivateKey, 1, PrivateKeyLength, PrivateKeyFile) < 1) {
			wprintf(L"Erorr: fwrite() failed. Private key file do not written.");
			return 1;
		}
		fflush(PrivateKeyFile);
		fclose(PrivateKeyFile);

		Res = CryptExportKey(hSessionKey, NULL, PUBLICKEYBLOB, 0, NULL, &PublicKeyLength);
		if (!Res) {
			DWORD dwResult = GetLastError();
			wprintf(L"Erorr 0x%x: CryptExportKey() failed. Public key cannot be exported.", dwResult);
			return 1;
		}
		char* PublicKey = (char*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, PublicKeyLength + 5);
		Res = CryptExportKey(hSessionKey, NULL, PUBLICKEYBLOB, 0, (BYTE*)PublicKey, &PublicKeyLength);
		FILE* PublicKeyFile = _wfopen(PublicKeyPath, L"wb");
		if (PublicKeyFile == NULL) {
			wprintf(L"Erorr: fopen() failed. Public key file do not created \"%s\".", PublicKeyPath);
			return 1;
		}
		if (fwrite(PublicKey, 1, PublicKeyLength, PublicKeyFile) < 1) {
			wprintf(L"Erorr: fwrite() failed. Public key file do not written.");
			return 1;
		}
		fflush(PublicKeyFile);
		fclose(PublicKeyFile);
		return 0;
	}
	else if (IsDecryptWithPrivateRSA) { //Decrypt with private key
		wchar_t PrivateKeyPath[MAX_PATH + MAX_PATH] = { 0 };
		wcscpy(PrivateKeyPath, OutputRProjectDirW);
		size_t EndOpPath = wcslen(PrivateKeyPath);
		if ((EndOpPath > 1) && (PrivateKeyPath[EndOpPath - 1] != L'\\')) {
			wcscat(PrivateKeyPath, L"\\");
		}
		wcscat(PrivateKeyPath, L"private_key.txt");

		DWORD PrivateKeyLength;
		DWORD Readed = 0;
		HCRYPTPROV hProv = InitCryptoContext();
		HCRYPTKEY hSessionKey;
		DWORD EncryptedDataLength;

		if (hProv == NULL)
			return 1;

		HANDLE PrivateKeyFile = CreateFileW(
			PrivateKeyPath,
			GENERIC_READ,
			FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
			NULL,
			OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN,
			NULL
		);

		//FILE* PrivateKeyFile = _wfopen(PrivateKeyPath, L"rb");
		if ((PrivateKeyFile == NULL) || (PrivateKeyFile == INVALID_HANDLE_VALUE)) {
			wprintf(L"Erorr: fopen() failed. Private key file do not open \"%s\".", PrivateKeyPath);
			return 1;
		}
		PrivateKeyLength = GetFileSize(PrivateKeyFile, NULL);
		if (PrivateKeyLength == INVALID_FILE_SIZE) {
			wprintf(L"Erorr: fopen() failed. Private key file do not open \"%s\".", PrivateKeyPath);
			return 1;
		}
		//fseek(PrivateKeyFile, 0, SEEK_END);
		//PrivateKeyLength = ftell(PrivateKeyFile);
		//fseek(PrivateKeyFile, 0, SEEK_SET);
		char* PrivateKey = (char*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, PrivateKeyLength + 5);
		if ((ReadFile(PrivateKeyFile, PrivateKey, PrivateKeyLength, &Readed, NULL) == FALSE) || (PrivateKeyLength != Readed)) {
			wprintf(L"Erorr: fread() failed. Private key file do not read.");
			return 1;
		}
		CloseHandle(PrivateKeyFile);
		//fflush(PrivateKeyFile);
		//fclose(PrivateKeyFile);

		if (!CryptImportKey(hProv, (BYTE*)PrivateKey, PrivateKeyLength, 0, 0, &hSessionKey)) {
			DWORD dwResult = GetLastError();
			wprintf(L"Erorr 0x%x: CryptImportKey() failed.", dwResult);
			return 1;
		}

		memset(PrivateKey, 0, PrivateKeyLength);
		HeapFree(GetProcessHeap(), 0, PrivateKey);

		char EncryptedValue[512];
		int SizeEncryptedValue = base64_decode(true, false, Base64EncryptedValue, 0, EncryptedValue, sizeof(EncryptedValue) - 2);

		if (SizeEncryptedValue == -1) {
			wprintf(L"Erorr: Invalid base64 sequence.");
			return 1;
		}

		DWORD DecryptSize = SizeEncryptedValue;
		if (!CryptDecrypt(hSessionKey, NULL, TRUE, 0, (BYTE*)EncryptedValue, &DecryptSize)) {
			DWORD dwResult = GetLastError();
			wprintf(L"Erorr %x: CryptDecrypt() failed. File cannot be decrypted.", dwResult);
			return 1;
		}
		char* Buf = (char*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, DecryptSize * 3);

		base64_encode(true, false, EncryptedValue, DecryptSize, Buf, DecryptSize * 3);
		printf("%s", Buf);

		return 0;
	}
	else if (IsEncryptWithPublicRSA) { //Encrypt use public key
		wchar_t PublicKeyPath[MAX_PATH + MAX_PATH] = { 0 };
		wcscpy(PublicKeyPath, OutputRProjectDirW);
		size_t EndOpPath = wcslen(PublicKeyPath);
		if ((EndOpPath > 1) && (PublicKeyPath[EndOpPath - 1] != L'\\')) {
			wcscat(PublicKeyPath, L"\\");
		}
		wcscat(PublicKeyPath, L"public_key.txt");

		DWORD PublicKeyLength;
		HCRYPTPROV hProv = InitCryptoContext();
		HCRYPTKEY hSessionKey;
		DWORD EncryptedDataLength;

		if (hProv == NULL)
			return 1;
		FILE* PublicKeyFile = _wfopen(PublicKeyPath, L"rb");
		if (PublicKeyFile == NULL) {
			wprintf(L"Erorr: fopen() failed. Public key file do not open \"%s\".", PublicKeyPath);
			return 1;
		}
		fseek(PublicKeyFile, 0, SEEK_END);
		PublicKeyLength = ftell(PublicKeyFile);
		fseek(PublicKeyFile, 0, SEEK_SET);
		char* PublicKey = (char*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, PublicKeyLength + 5);
		if (fread(PublicKey, 1, PublicKeyLength, PublicKeyFile) < 1) {
			wprintf(L"Erorr: fread() failed. Public key file do not read.");
			return 1;
		}
		fclose(PublicKeyFile);

		if (!CryptImportKey(hProv, (BYTE*)PublicKey, PublicKeyLength, 0, 0, &hSessionKey)) {
			DWORD dwResult = GetLastError();
			wprintf(L"Erorr 0x%x: CryptImportKey() failed.", dwResult);
			return 1;
		}

		DWORD InputStringSize = strlen(StringForEncrypt);

		EncryptedDataLength = max(InputStringSize, 256 + 5);

		char* StrBuf = (char*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, EncryptedDataLength);
		strcpy(StrBuf, StringForEncrypt);


		if (!CryptEncrypt(hSessionKey, NULL, TRUE, 0, (BYTE*)StrBuf, &InputStringSize, EncryptedDataLength)) {
			DWORD dwResult = GetLastError();
			wprintf(L"Erorr 0x%x: CryptEncrypt() failed. Cannot be encrypted.", dwResult);
			return 1;
		}
		char* StrBuf2 = (char*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, InputStringSize * 3);

		if (base64_encode(true, false, StrBuf, InputStringSize, StrBuf2, InputStringSize * 3) < 0) {
			wprintf(L"Erorr: base64_encode() failed. Files cannot be encrypted.");
			return 1;
		}
		printf("%s", StrBuf2);
		return 0;
	} else if (IsCodeExeFileForWord) {
		int ExeSize;
		FILE* InputExe = _wfopen(InputExeFileName, L"rb");
		if (InputExe == NULL) {
			wprintf(L"Erorr: fopen() failed. Exe input file do not open \"%s\".", InputExeFileName);
			return 1;
		}
		fseek(InputExe, 0, SEEK_END);
		ExeSize = ftell(InputExe);
		fseek(InputExe, 0, SEEK_SET);
		char* Exe = (char*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, ExeSize + 5);
		if (fread(Exe, 1, ExeSize, InputExe) < 1) {
			wprintf(L"Erorr: fread() failed. Exe input file do not read.");
			return 1;
		}
		fclose(InputExe);
		char* Base64 = (char*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, ExeSize * 4 + 5);

		base64_encode(false, true, Exe, ExeSize, Base64, ExeSize * 4);

		puts(Base64);
		return 0;
	} else if (IsGenerateHashFromString) {
		int len = wcslen(StringForHash);
		void* mem = malloc(len * 2 + 2);
		wcstombs((char*)mem, StringForHash, len * 2 + 2);
		uint32_t Hash = 0;
		for (char* c = (char*)mem; *c != '\0'; c++)
			Hash = 31u * Hash + ((uint32_t)((uint8_t)*c));
		wprintf(L"0x%x ", Hash);
		return 0;
	} else if (IsGenerateHashFromStringWideCharLowerCase) {
		uint32_t Hash = RCalcHashStringLowerCaseW(StringForHash);
		wprintf(L"0x%x ", Hash);
		return 0;
	}

	return 0;
}

static uint32_t RCalcHashStringLowerCaseW(const wchar_t* ptr) {
	register uint32_t Hash = 0;
	wchar_t Buf[2];
	Buf[1] = L'\0';
	for (wchar_t* ch = ptr; *ch != L'\0'; ch++) {
		Buf[0] = *ch;
		CharLowerW(Buf);
		Hash = 31u * Hash + ((uint32_t)((uint8_t)((char*)Buf)[0]));
		Hash = 31u * Hash + ((uint32_t)((uint8_t)((char*)Buf)[1]));
	}
	return Hash;
}


static const unsigned char _DecodeChain[] = {
	77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
	77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
	77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 62, 77, 77, 77, 63,
	52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 77, 77, 77, 77, 77, 77,
	77,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14,
	15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 77, 77, 77, 77, 77,
	77, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
	41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51
};

static const unsigned char _DecodeSeqURL[] = {
	77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
	77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77,
	77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 77, 62, 77, 77,
	52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 77, 77, 77, 77, 77, 77,
	77,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14,
	15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 77, 77, 77, 77, 63,
	77, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
	41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51
};

static const unsigned char CodeChainBase64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static const unsigned char CodeChainBase64URL[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

int base64_encode(bool isUrl, bool AddEq, uint8_t* SrcData, size_t SrcDataSize, char* DestStr, size_t DestStrSize) {
	int Written = 0;
	const unsigned char* CodeChain = (isUrl) ? CodeChainBase64URL : CodeChainBase64;
	const unsigned char* s = (const unsigned char*)SrcData;
	size_t MaxDataSize = (DestStrSize / 4) * 3;
	const unsigned char* sm = s + min(SrcDataSize, MaxDataSize);
	unsigned char* d = (unsigned char*)DestStr;

	while ((sm - s) > 2) {
		*d++ = CodeChain[(s[0] >> 2) & 0x3f];
		*d++ = CodeChain[((s[0] & 3) << 4) | (s[1] >> 4)];
		*d++ = CodeChain[((s[1] & 0x0f) << 2) | (s[2] >> 6)];
		*d++ = CodeChain[s[2] & 0x3f];
		s += 3;
	}
	if ((sm - s) > 0) {
		*d++ = CodeChain[(s[0] >> 2) & 0x3f];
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
	*d = '\0';
	return d - (unsigned char*)DestStr;
}


int base64_decode(bool IsUrl, bool IsReadEq, const char* src_string, size_t input_length, void* dst_buf, size_t size_dst_buf) {

	char* Seq = _DecodeChain;
	if (IsUrl)
		Seq = _DecodeSeqURL;

	if (input_length == 0)
		input_length = strlen(src_string);

	for (int i = 0, m = input_length; i < m; i++) {
		if (IsReadEq) {
			if ((i == (m - 1)) && (src_string[m - 1] == '='))
				continue;
			if ((i == (m - 2)) && (src_string[m - 2] == '='))
				continue;
		}
		if (src_string[i] >= sizeof(_DecodeChain))
			return -1;
		if (Seq[src_string[i]] == 77)
			return -1;
	}


	size_t a = input_length % 4;
	size_t output_len = input_length / 4 * 3;

	if (IsReadEq && (src_string[input_length - 1] == '=')) (output_len)--;
	if (IsReadEq && (src_string[input_length - 2] == '=')) (output_len)--;
	if (!IsReadEq && a > 0) output_len += (a - 1);

	if (output_len > size_dst_buf)
		output_len = size_dst_buf;



	unsigned char* d_buf = (char*)dst_buf;
	int j = 0;
	for (int i = 0; i < input_length;) {

		uint32_t sextet_a = ((IsReadEq) ? (src_string[i] == '=') : (i >= input_length)) ? 0 & i++ : Seq[src_string[i++]];
		uint32_t sextet_b = ((IsReadEq) ? (src_string[i] == '=') : (i >= input_length)) ? 0 & i++ : Seq[src_string[i++]];
		uint32_t sextet_c = ((IsReadEq) ? (src_string[i] == '=') : (i >= input_length)) ? 0 & i++ : Seq[src_string[i++]];
		uint32_t sextet_d = ((IsReadEq) ? (src_string[i] == '=') : (i >= input_length)) ? 0 & i++ : Seq[src_string[i++]];

		uint32_t triple = (sextet_a << 3 * 6)
			+ (sextet_b << 2 * 6)
			+ (sextet_c << 1 * 6)
			+ (sextet_d << 0 * 6);

		if (j < output_len) d_buf[j++] = (triple >> 2 * 8) & 0xFF;
		if (j < output_len) d_buf[j++] = (triple >> 1 * 8) & 0xFF;
		if (j < output_len) d_buf[j++] = (triple >> 0 * 8) & 0xFF;
	}
	return output_len;
}


