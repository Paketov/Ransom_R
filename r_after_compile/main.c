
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
#include <math.h>

#pragma warning(disable : 4996)

#define OPTIONAL_HEADER_MAGIC_PE32 0x10b

//IMAGE_DEBUG_DIRECTORY
//https://github.com/horsicq/Detect-It-Easy/tree/master/db - Compilers detecting

BOOL PERemoveDebugDirectory(char* Exe);
BOOL PERandomizeTimeDateStamp(char* Exe);
BOOL PERandomizeLinkerVersion(char* Exe);
BOOL RandomizeDosStub(char* Exe);
int RVA2Offset(unsigned char* Exe, DWORD rva);
BOOL PEConvertToWin95(char* Exe);
BOOL PEis32(char* Exe);

static void PrintHelp() {
	printf(
		"Use: r_after_compile.exe <input r exe file> <output r exe file>\n"
		" For post compile r exe transformations"
	);
}


int main(int argc, char* argv[]) {

	srand((unsigned int)(__rdtsc() & 0x7fffffffu));
	int NumArgs = 0;
	LPWSTR* Argv = CommandLineToArgvW(GetCommandLineW(), &NumArgs);



	if (argc < 3) {
		fprintf(stderr, "Invalid arguments\n");
		PrintHelp();
		return 1;
	}

	wchar_t* InputExeFileW = Argv[1];
	wchar_t* OutputExeFileW = Argv[2];

	FILE* OpenedInputFile = _wfopen(InputExeFileW, L"rb");
	if (OpenedInputFile == NULL) {
		fprintf(stderr, "Input exe not opened\n");
		PrintHelp();
		return 1;
	}

	fseek(OpenedInputFile, 0, SEEK_END);
	size_t InputFileSize = ftell(OpenedInputFile);
	fseek(OpenedInputFile, 0, SEEK_SET);
	char* BufExe = (char*)malloc(InputFileSize);
	if (BufExe == NULL) {
		fprintf(stderr, "Input file too big\n");
		PrintHelp();
		return 1;
	}
	if (fread(BufExe, 1, InputFileSize, OpenedInputFile) < InputFileSize) {
		fprintf(stderr, "Input file not readed\n");
		PrintHelp();
		return 1;
	}
	fclose(OpenedInputFile);

	if (!PERemoveDebugDirectory(BufExe)) {
		fprintf(stderr, "Input exe is not valid\n");
		PrintHelp();
		return 1;
	}

	PERandomizeTimeDateStamp(BufExe);

	PERandomizeLinkerVersion(BufExe);

	RandomizeDosStub(BufExe);

	PEConvertToWin95(BufExe);

	FILE* OpenedOutputFile = _wfopen(OutputExeFileW, L"wb");

	if (OpenedOutputFile == NULL) {
		fprintf(stderr, "Output exe not created\n");
		PrintHelp();
		return 1;
	}

	if (fwrite(BufExe, 1, InputFileSize, OpenedOutputFile) < InputFileSize) {
		fprintf(stderr, "Output file not written\n");
		PrintHelp();
		return 1;
	}

	fclose(OpenedOutputFile);


	return 0;
}

BOOL PEis32(char* Exe) {
	PIMAGE_NT_HEADERS32 NtHeaders = Exe + ((PIMAGE_DOS_HEADER)Exe)->e_lfanew;
	return NtHeaders->OptionalHeader.Magic == OPTIONAL_HEADER_MAGIC_PE32;
}

BOOL PERemoveDebugDirectory(char* Exe) {
	if (((IMAGE_DOS_HEADER*)Exe)->e_magic != IMAGE_DOS_SIGNATURE)
		return FALSE;

	PIMAGE_NT_HEADERS32 NtHeaders = Exe + ((IMAGE_DOS_HEADER*)Exe)->e_lfanew;

	if (NtHeaders->Signature != IMAGE_NT_SIGNATURE)
		return FALSE;

	if (NtHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].VirtualAddress == 0)
		return TRUE;

	int OffsetDebugDir = RVA2Offset(Exe, NtHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].VirtualAddress);
	if (OffsetDebugDir == 0)
		return FALSE;

	PIMAGE_DEBUG_DIRECTORY DebugDir = (PIMAGE_DEBUG_DIRECTORY)(Exe + OffsetDebugDir);
	DWORD DebugDirSize = NtHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].Size;

	for (int i = 0; ((char*)(DebugDir + i)) < (((char*)DebugDir) + DebugDirSize); i++) {
		if (DebugDir[i].AddressOfRawData != 0) {
			int Offset = RVA2Offset(Exe, DebugDir[i].AddressOfRawData);
			if (Offset == 0)
				return FALSE;
			char* DebugInfo = Exe + Offset;
			memset(DebugInfo, 0, DebugDir[i].SizeOfData);
		}
	}

	memset(DebugDir, 0, DebugDirSize);

	NtHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].VirtualAddress = 0;
	NtHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG].Size = 0;
	return TRUE;
}

BOOL PERandomizeTimeDateStamp(char* Exe) {
	if (((IMAGE_DOS_HEADER*)Exe)->e_magic != IMAGE_DOS_SIGNATURE)
		return FALSE;
	PIMAGE_NT_HEADERS32 NtHeaders = Exe + ((IMAGE_DOS_HEADER*)Exe)->e_lfanew;
	if (NtHeaders->Signature != IMAGE_NT_SIGNATURE)
		return FALSE;
	NtHeaders->FileHeader.TimeDateStamp -= (((DWORD)(__rdtsc() & 0xffffffffu)) % (DWORD)(10 * 365 * 60 * 60 * 24)); //- ~10 year
	return TRUE;
}

BOOL PERandomizeLinkerVersion(char* Exe) {
	if (((IMAGE_DOS_HEADER*)Exe)->e_magic != IMAGE_DOS_SIGNATURE)
		return FALSE;
	if (PEis32(Exe)) {
		PIMAGE_NT_HEADERS32 NtHeaders = Exe + ((IMAGE_DOS_HEADER*)Exe)->e_lfanew;
		if (NtHeaders->Signature != IMAGE_NT_SIGNATURE)
			return FALSE;

		NtHeaders->OptionalHeader.MajorLinkerVersion = 0;
		NtHeaders->OptionalHeader.MinorLinkerVersion = 0;

		NtHeaders->OptionalHeader.MajorImageVersion = 0;
		NtHeaders->OptionalHeader.MinorImageVersion = 0;
	} else {
		PIMAGE_NT_HEADERS64 NtHeaders = Exe + ((IMAGE_DOS_HEADER*)Exe)->e_lfanew;
		if (NtHeaders->Signature != IMAGE_NT_SIGNATURE)
			return FALSE;

		NtHeaders->OptionalHeader.MajorLinkerVersion = 0;
		NtHeaders->OptionalHeader.MinorLinkerVersion = 0;

		NtHeaders->OptionalHeader.MajorImageVersion = 0;
		NtHeaders->OptionalHeader.MinorImageVersion = 0;
	}
	return TRUE;
}

BOOL PEConvertToWin95(char* Exe) {
	if (((IMAGE_DOS_HEADER*)Exe)->e_magic != IMAGE_DOS_SIGNATURE)
		return FALSE;

	if (PEis32(Exe)) {
		PIMAGE_NT_HEADERS32 NtHeaders = (PIMAGE_NT_HEADERS32)(Exe + ((IMAGE_DOS_HEADER*)Exe)->e_lfanew);
		if (NtHeaders->Signature != IMAGE_NT_SIGNATURE)
			return FALSE;

		NtHeaders->OptionalHeader.MajorOperatingSystemVersion = 4;
		NtHeaders->OptionalHeader.MinorOperatingSystemVersion = 0;

		NtHeaders->OptionalHeader.MajorSubsystemVersion = 4;
		NtHeaders->OptionalHeader.MinorSubsystemVersion = 0;

		NtHeaders->OptionalHeader.Win32VersionValue = 0;

		NtHeaders->FileHeader.Characteristics &= ~((WORD)IMAGE_FILE_LARGE_ADDRESS_AWARE);
	} else {
		PIMAGE_NT_HEADERS64 NtHeaders = (PIMAGE_NT_HEADERS64)(Exe + ((IMAGE_DOS_HEADER*)Exe)->e_lfanew);
		if (NtHeaders->Signature != IMAGE_NT_SIGNATURE)
			return FALSE;

		NtHeaders->OptionalHeader.MajorOperatingSystemVersion = 4;
		NtHeaders->OptionalHeader.MinorOperatingSystemVersion = 0;

		NtHeaders->OptionalHeader.MajorSubsystemVersion = 4;
		NtHeaders->OptionalHeader.MinorSubsystemVersion = 0;

		NtHeaders->OptionalHeader.Win32VersionValue = 0;
	}
	return TRUE;
}

BOOL RandomizeDosStub(char* Exe) {
	if (((IMAGE_DOS_HEADER*)Exe)->e_magic != IMAGE_DOS_SIGNATURE)
		return FALSE;
	PIMAGE_NT_HEADERS32 NtHeaders = Exe + ((IMAGE_DOS_HEADER*)Exe)->e_lfanew;
	if (NtHeaders->Signature != IMAGE_NT_SIGNATURE)
		return FALSE;

	unsigned char* c = Exe + sizeof(IMAGE_DOS_HEADER);
	unsigned char* mc = (char*)NtHeaders;

	for (; c < mc; c++) {
		if (strncmp("!This", c, sizeof("!This") - 1) == 0) {
			for (; (c < mc) && (*c != '\0'); c++);
		}
		else if (strncmp("This", c, sizeof("This") - 1) == 0) {
			for (; (c < mc) && (*c != '\0'); c++);
		}
		else {
			*c = (rand() & 0xffu);
		}

	}
	return TRUE;
}

int RVA2Offset(unsigned char * Exe, DWORD rva) {
	if (PEis32(Exe)) {
		PIMAGE_NT_HEADERS32 header = (PIMAGE_NT_HEADERS32)(Exe + ((IMAGE_DOS_HEADER*)Exe)->e_lfanew);
		PIMAGE_SECTION_HEADER section = (PIMAGE_SECTION_HEADER)(header + 1);
		PIMAGE_SECTION_HEADER max_sec = section + header->FileHeader.NumberOfSections;
		for (; section < max_sec; section++) {
			if ((rva >= section->VirtualAddress) && (rva <= (section->VirtualAddress + section->SizeOfRawData)))
				return section->PointerToRawData + (rva - section->VirtualAddress);
		}
	}
	else {
		PIMAGE_NT_HEADERS64 header = (PIMAGE_NT_HEADERS64)(Exe + ((IMAGE_DOS_HEADER*)Exe)->e_lfanew);
		PIMAGE_SECTION_HEADER section = (PIMAGE_SECTION_HEADER)(header + 1);
		PIMAGE_SECTION_HEADER max_sec = section + header->FileHeader.NumberOfSections;
		for (; section < max_sec; section++) {
			if ((rva >= section->VirtualAddress) && (rva <= (section->VirtualAddress + section->SizeOfRawData)))
				return section->PointerToRawData + (rva - section->VirtualAddress);
		}
	}
	return 0;
}
