
rmdir /Q /S "%~dp0brut_ssh_telnet\VS2015\x64"
rmdir /Q /S "%~dp0brut_ssh_telnet\VS2015\Debug"
rmdir /Q /S "%~dp0brut_ssh_telnet\VS2015\Release"
rmdir /Q /S "%~dp0brut_ssh_telnet\Linux\Obj"
del /Q "%~dp0brut_ssh_telnet\VS2015\brut_ssh_telnet.VC.db"
del /Q "%~dp0brut_ssh_telnet\Linux\brut_ssh_telnet"

rmdir /Q /S "%~dp0cmd_ssh_telnet\VS2015\x64"
rmdir /Q /S "%~dp0cmd_ssh_telnet\VS2015\Debug"
rmdir /Q /S "%~dp0cmd_ssh_telnet\VS2015\Release"
rmdir /Q /S "%~dp0cmd_ssh_telnet\Linux\Obj"
del /Q "%~dp0cmd_ssh_telnet\Linux\cmd_ssh_telnet"
del /Q "%~dp0cmd_ssh_telnet\VS2015\cmd_ssh_telnet.VC.db"


rmdir /Q /S "%~dp0lproxy\VS2015\x64"
rmdir /Q /S "%~dp0lproxy\VS2015\Debug"
rmdir /Q /S "%~dp0lproxy\VS2015\Release"
del /Q "%~dp0lproxy\VS2015\lproxy.VC.db"


rmdir /Q /S "%~dp0lproxy_client\VS2015\x64"
rmdir /Q /S "%~dp0lproxy_client\VS2015\Debug"
rmdir /Q /S "%~dp0lproxy_client\VS2015\Release"
rmdir /Q /S "%~dp0lproxy_client\Linux\Obj"
del /Q "%~dp0lproxy_client\Linux\lproxy_client"
del /Q "%~dp0lproxy_client\VS2015\lproxy_client.VC.db"

rmdir /Q /S "%~dp0mailx\VS2015\x64"
rmdir /Q /S "%~dp0mailx\VS2015\Debug"
rmdir /Q /S "%~dp0mailx\VS2015\Release"
del /Q "%~dp0mailx\Linux\mailx"
del /Q "%~dp0mailx\VS2015\mailx.VC.db"

rmdir /Q /S "%~dp0scan_sniff\VS2015\x64"
rmdir /Q /S "%~dp0scan_sniff\VS2015\Debug"
rmdir /Q /S "%~dp0scan_sniff\VS2015\Release"
rmdir /Q /S "%~dp0scan_sniff\Linux\Obj"
del /Q "%~dp0scan_sniff\Linux\scan_sniff"
del /Q "%~dp0scan_sniff\VS2015\scan_sniff.VC.db"

