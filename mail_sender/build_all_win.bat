

rem run this script from developer command promt for VS2015

rem compile cmd_ssh_telnet

cd /D "%~dp0cmd_ssh_telnet\VS2015"
mkdir "Release"
cd "Release"
cl.exe "%~dp0cmd_ssh_telnet\*.c" /GS- /c /arch:IA32 /GL /analyze- /W0 /Gy /Zc:wchar_t /Zi /Gm- /Ox /sdl- /Zc:inline /fp:precise /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_UNICODE" /D "UNICODE" /D "_CRT_NONSTDC_NO_WARNINGS" /errorReport:prompt /WX- /Zc:forScope /Gd /Oy- /Oi /MT /EHsc /nologo /Os
link.exe /OUT:"cmd_ssh_telnet.exe" "*.obj" /MANIFEST /LTCG:incremental /NXCOMPAT /DYNAMICBASE "kernel32.lib" "user32.lib" "gdi32.lib" "winspool.lib" "comdlg32.lib" "advapi32.lib" "shell32.lib" "ole32.lib" "oleaut32.lib" "uuid.lib" "odbc32.lib" "odbccp32.lib" /DEBUG /MACHINE:X86 /OPT:REF /SAFESEH /INCREMENTAL:NO /SUBSYSTEM:CONSOLE /MANIFESTUAC:"level='asInvoker' uiAccess='false'" /OPT:ICF /ERRORREPORT:PROMPT /NOLOGO /TLBID:1 
copy "cmd_ssh_telnet.exe" "%~dp0..\bin"

rem compile brut_ssh_telnet

cd /D "%~dp0brut_ssh_telnet\VS2015"
mkdir "Release"
cd "Release"
cl.exe "%~dp0brut_ssh_telnet\*.c" /GS- /c /arch:IA32 /GL /analyze- /W0 /Gy /Zc:wchar_t /Zi /Gm- /Ox /sdl- /Zc:inline /fp:precise /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_UNICODE" /D "UNICODE" /D "_CRT_NONSTDC_NO_WARNINGS" /errorReport:prompt /WX- /Zc:forScope /Gd /Oy- /Oi /MT /EHsc /nologo /Os
link.exe /OUT:"brut_ssh_telnet.exe" "*.obj" /MANIFEST /LTCG:incremental /NXCOMPAT /DYNAMICBASE "kernel32.lib" "user32.lib" "gdi32.lib" "winspool.lib" "comdlg32.lib" "advapi32.lib" "shell32.lib" "ole32.lib" "oleaut32.lib" "uuid.lib" "odbc32.lib" "odbccp32.lib" /DEBUG /MACHINE:X86 /OPT:REF /SAFESEH /INCREMENTAL:NO /SUBSYSTEM:CONSOLE /MANIFESTUAC:"level='asInvoker' uiAccess='false'" /OPT:ICF /ERRORREPORT:PROMPT /NOLOGO /TLBID:1 
copy "brut_ssh_telnet.exe" "%~dp0..\bin"

rem compile scan_sniff

cd /D "%~dp0scan_sniff\VS2015"
mkdir "Release"
cd "Release"
cl.exe "%~dp0scan_sniff\*.c" "%~dp0scan_sniff\*.cpp" /I"%~dp0scan_sniff\pcap\include" /GS- /arch:IA32 /GL /analyze- /W0 /Gy /Zc:wchar_t /Zi /Gm- /Ox /sdl- /Zc:inline /fp:precise /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_UNICODE" /D "UNICODE" /D "_CRT_NONSTDC_NO_WARNINGS" /errorReport:prompt /WX- /Zc:forScope /Gd /Oy- /Oi /MT /EHsc /nologo /Os
link.exe /OUT:"scan_sniff.exe" "*.obj"  /LIBPATH:"%~dp0scan_sniff\pcap\lib" /MANIFEST /LTCG:incremental /NXCOMPAT /DYNAMICBASE "wpcap.lib" "kernel32.lib" "user32.lib" "gdi32.lib" "winspool.lib" "comdlg32.lib" "advapi32.lib" "shell32.lib" "ole32.lib" "oleaut32.lib" "uuid.lib" "odbc32.lib" "odbccp32.lib" /DEBUG /MACHINE:X86 /OPT:REF /SAFESEH /INCREMENTAL:NO /SUBSYSTEM:CONSOLE /MANIFESTUAC:"level='asInvoker' uiAccess='false'" /OPT:ICF /ERRORREPORT:PROMPT /NOLOGO /TLBID:1 
copy "scan_sniff.exe" "%~dp0..\bin"

rem compile lproxy

cd /D "%~dp0lproxy\VS2015"
mkdir "Release"
cd "Release"
cl.exe "%~dp0lproxy\*.c" /GS- /c /arch:IA32 /GL /analyze- /W0 /Gy /Zc:wchar_t /Zi /Gm- /Ox /sdl- /Zc:inline /fp:precise /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_UNICODE" /D "UNICODE" /D "_CRT_NONSTDC_NO_WARNINGS" /errorReport:prompt /WX- /Zc:forScope /Gd /Oy- /Oi /MT /EHsc /nologo /Os
link.exe /OUT:"lproxy.exe" "*.obj" /MANIFEST /LTCG:incremental /NXCOMPAT /DYNAMICBASE "kernel32.lib" "user32.lib" "gdi32.lib" "winspool.lib" "comdlg32.lib" "advapi32.lib" "shell32.lib" "ole32.lib" "oleaut32.lib" "uuid.lib" "odbc32.lib" "odbccp32.lib" /DEBUG /MACHINE:X86 /OPT:REF /SAFESEH /INCREMENTAL:NO /SUBSYSTEM:CONSOLE /MANIFESTUAC:"level='asInvoker' uiAccess='false'" /OPT:ICF /ERRORREPORT:PROMPT /NOLOGO /TLBID:1 
copy "lproxy.exe" "%~dp0..\bin"

rem compile mailx

cd /D "%~dp0mailx\VS2015"
mkdir "Release"
cd "Release"
cl.exe "%~dp0mailx\*.c" /I"%~dp0mailx\VS2015\openssl-1.1.0f-vs2015\include" /D "SMTP_OPENSSL" /GS- /c /arch:IA32 /GL /analyze- /W0 /Gy /Zc:wchar_t /Zi /Gm- /Ox /sdl- /Zc:inline /fp:precise /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_UNICODE" /D "UNICODE" /D "_CRT_NONSTDC_NO_WARNINGS" /errorReport:prompt /WX- /Zc:forScope /Gd /Oy- /Oi /MT /EHsc /nologo /Os
link.exe /OUT:"mailx.exe" "*.obj" /LIBPATH:"%~dp0mailx\VS2015\openssl-1.1.0f-vs2015\lib" /MANIFEST /LTCG:incremental /NXCOMPAT /DYNAMICBASE  "libcryptoMT.lib" "libsslMT.lib" "kernel32.lib" "user32.lib" "gdi32.lib" "winspool.lib" "comdlg32.lib" "advapi32.lib" "shell32.lib" "ole32.lib" "oleaut32.lib" "uuid.lib" "odbc32.lib" "odbccp32.lib" /DEBUG /MACHINE:X86 /OPT:REF /SAFESEH /INCREMENTAL:NO /SUBSYSTEM:CONSOLE /MANIFESTUAC:"level='asInvoker' uiAccess='false'" /OPT:ICF /ERRORREPORT:PROMPT /NOLOGO /TLBID:1 
copy "mailx.exe" "%~dp0..\bin"

rem compile lproxy_client

cd /D "%~dp0lproxy_client\VS2015"
mkdir "Release"
cd "Release"
cl.exe "%~dp0lproxy_client\*.c" /GS- /c /arch:IA32 /GL /analyze- /W0 /Gy /Zc:wchar_t /Zi /Gm- /Ox /sdl- /Zc:inline /fp:precise /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /D "_UNICODE" /D "UNICODE" /D "_CRT_NONSTDC_NO_WARNINGS" /errorReport:prompt /WX- /Zc:forScope /Gd /Oy- /Oi /MT /EHsc /nologo /Os
link.exe /OUT:"lproxy_client.exe" "*.obj" /MANIFEST /LTCG:incremental /NXCOMPAT /DYNAMICBASE "kernel32.lib" "user32.lib" "gdi32.lib" "winspool.lib" "comdlg32.lib" "advapi32.lib" "shell32.lib" "ole32.lib" "oleaut32.lib" "uuid.lib" "odbc32.lib" "odbccp32.lib" /DEBUG /MACHINE:X86 /OPT:REF /SAFESEH /INCREMENTAL:NO /SUBSYSTEM:CONSOLE /MANIFESTUAC:"level='asInvoker' uiAccess='false'" /OPT:ICF /ERRORREPORT:PROMPT /NOLOGO /TLBID:1 
copy "lproxy_client.exe" "%~dp0..\bin"
