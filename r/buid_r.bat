



cd /D "%~dp0"
rem v140_xp
rem in 1 argument target exe name

del "r.obj"

cl.exe "r.c" /GS- /TC /c /analyze- /W0 /Gy /Zc:wchar_t ^
/Zi /Gm- /O1 /Zc:inline /fp:precise /D "WIN32" /D "NDEBUG" ^
/D "_WINDOWS" /D "_USING_V110_SDK71_" /D "_UNICODE" /D "UNICODE" ^
/errorReport:prompt /WX- /Zc:forScope /arch:IA32 /Gd /Oy- /MT /nologo /Zl /Os /DEBUG:NONE

rem "%~dp0..\bin\r_icon_randomizer.exe" -r 10 "%~dp0Icon1.ico" "%~dp011.ico"

"C:\Program Files (x86)\Windows Kits\8.1\bin\x86\rc.exe" /D "_USING_V110_SDK71_" /D "_UNICODE" /D "UNICODE" /l 0x0409 /nologo /fo"%~dp0r.res" "Resource.rc" 

link.exe /OUT:"%1" /MANIFEST:NO /LTCG:incremental /NXCOMPAT ^
/DYNAMICBASE "kernel32.lib" "user32.lib" "gdi32.lib" "winspool.lib" "comdlg32.lib" "advapi32.lib" "shell32.lib" "ole32.lib" "oleaut32.lib" "uuid.lib" "odbc32.lib" "odbccp32.lib" "Shlwapi.lib" "r.obj" "r.res" /MACHINE:X86 /OPT:REF /SAFESEH:NO /INCREMENTAL:NO /SUBSYSTEM:WINDOWS",5.01" ^
/ENTRY:"wWinMain" /NODEFAULTLIB /OPT:ICF /ERRORREPORT:PROMPT /NOLOGO /TLBID:1 /DEBUG:NONE /EMITPOGOPHASEINFO 
