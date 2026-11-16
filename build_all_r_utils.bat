rem run this script from developer command promt for VS2015

rem compile r_after_compile

cd /D "%~dp0r_after_compile"
mkdir "Release"
cd "Release"
cl.exe "%~dp0r_after_compile\*.c" /GS- /c /arch:IA32 /GL /analyze- /W0 /Gy /Zc:wchar_t /Zi /Gm- /Ox /sdl- /Zc:inline /fp:precise /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_UNICODE" /D "UNICODE" /D "_CRT_NONSTDC_NO_WARNINGS" /errorReport:prompt /WX- /Zc:forScope /Gd /Oy- /Oi /MT /EHsc /nologo /Os
link.exe /OUT:"r_after_compile.exe" "*.obj" /MANIFEST /LTCG:incremental /NXCOMPAT /DYNAMICBASE "kernel32.lib" "user32.lib" "gdi32.lib" "winspool.lib" "comdlg32.lib" "advapi32.lib" "shell32.lib" "ole32.lib" "oleaut32.lib" "uuid.lib" "odbc32.lib" "odbccp32.lib" /DEBUG /MACHINE:X86 /OPT:REF /SAFESEH /INCREMENTAL:NO /SUBSYSTEM:CONSOLE /MANIFESTUAC:"level='asInvoker' uiAccess='false'" /OPT:ICF /ERRORREPORT:PROMPT /NOLOGO /TLBID:1 
copy "r_after_compile.exe" "%~dp0bin"

rem compile r_config

cd /D "%~dp0r_config"
mkdir "Release"
cd "Release"
cl.exe "%~dp0r_config\*.c" /GS- /c /arch:IA32 /GL /analyze- /W0 /Gy /Zc:wchar_t /Zi /Gm- /Ox /sdl- /Zc:inline /fp:precise /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_UNICODE" /D "UNICODE" /D "_CRT_NONSTDC_NO_WARNINGS" /errorReport:prompt /WX- /Zc:forScope /Gd /Oy- /Oi /MT /EHsc /nologo /Os
link.exe /OUT:"r_config.exe" "*.obj" /MANIFEST /LTCG:incremental /NXCOMPAT /DYNAMICBASE "kernel32.lib" "user32.lib" "gdi32.lib" "winspool.lib" "comdlg32.lib" "advapi32.lib" "shell32.lib" "ole32.lib" "oleaut32.lib" "uuid.lib" "odbc32.lib" "odbccp32.lib" /DEBUG /MACHINE:X86 /OPT:REF /SAFESEH /INCREMENTAL:NO /SUBSYSTEM:CONSOLE /MANIFESTUAC:"level='asInvoker' uiAccess='false'" /OPT:ICF /ERRORREPORT:PROMPT /NOLOGO /TLBID:1 
copy "r_config.exe" "%~dp0bin"

rem compile r_decrypt_key

cd /D "%~dp0r_decrypt_key"
mkdir "Release"
cd "Release"
cl.exe "%~dp0r_decrypt_key\*.c" /GS- /c /arch:IA32 /GL /analyze- /W0 /Gy /Zc:wchar_t /Zi /Gm- /Ox /sdl- /Zc:inline /fp:precise /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_UNICODE" /D "UNICODE" /D "_CRT_NONSTDC_NO_WARNINGS" /errorReport:prompt /WX- /Zc:forScope /Gd /Oy- /Oi /MT /EHsc /nologo /Os
link.exe /OUT:"r_decrypt_key.exe" "*.obj" /MANIFEST /LTCG:incremental /NXCOMPAT /DYNAMICBASE "kernel32.lib" "user32.lib" "gdi32.lib" "winspool.lib" "comdlg32.lib" "advapi32.lib" "shell32.lib" "ole32.lib" "oleaut32.lib" "uuid.lib" "odbc32.lib" "odbccp32.lib" /DEBUG /MACHINE:X86 /OPT:REF /SAFESEH /INCREMENTAL:NO /SUBSYSTEM:CONSOLE /MANIFESTUAC:"level='asInvoker' uiAccess='false'" /OPT:ICF /ERRORREPORT:PROMPT /NOLOGO /TLBID:1 
copy "r_decrypt_key.exe" "%~dp0bin"

rem compile r_icon_randomizer

cd /D "%~dp0r_icon_randomizer"
mkdir "Release"
cd "Release"
cl.exe "%~dp0r_icon_randomizer\*.cpp" /GS- /MD /c /arch:IA32 /GL /analyze- /W0 /Gy /Zc:wchar_t /Zi /Gm- /Ox /sdl- /Zc:inline /fp:precise /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_UNICODE" /D "UNICODE" /D "_CRT_NONSTDC_NO_WARNINGS" /errorReport:prompt /WX- /Zc:forScope /Gd /Oy- /Oi /EHsc /nologo /Os
link.exe /OUT:"r_icon_randomizer.exe" "*.obj" /MANIFEST /LTCG:incremental /NXCOMPAT /DYNAMICBASE "kernel32.lib" "user32.lib" "gdi32.lib" "winspool.lib" "comdlg32.lib" "advapi32.lib" "shell32.lib" "ole32.lib" "oleaut32.lib" "uuid.lib" "odbc32.lib" "odbccp32.lib" /DEBUG /MACHINE:X86 /OPT:REF /SAFESEH /INCREMENTAL:NO /SUBSYSTEM:CONSOLE /MANIFESTUAC:"level='asInvoker' uiAccess='false'" /OPT:ICF /ERRORREPORT:PROMPT /NOLOGO /TLBID:1 
copy "r_icon_randomizer.exe" "%~dp0bin"

