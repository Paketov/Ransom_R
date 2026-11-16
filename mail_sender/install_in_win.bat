
rem install >= python3.7

pip install mysql-connector-python
pip install psutil

set dest_path=%HOMEDRIVE%\Users\%USERNAME%\Desktop\mail_sender

mkdir "%dest_path%"
mkdir "%dest_path%\bin"

copy "%~dp0..\bin\scan_sniff.exe" "%dest_path%\bin"
copy "%~dp0..\bin\brut_ssh_telnet.exe" "%dest_path%\bin"
copy "%~dp0..\bin\cmd_ssh_telnet.exe" "%dest_path%\bin"
copy "%~dp0..\bin\mailx.exe" "%dest_path%\bin"
copy "%~dp0start_mail_send.bat" "%dest_path%\bin"
copy "%~dp0end_mail_send.bat" "%dest_path%\bin"

xcopy "%~dp0..\bin\lproxy" "%dest_path%\bin\lproxy" /s /e /h /i /y

xcopy "%~dp0python" "%dest_path%\bin\python" /s /e /h /i /y

xcopy "%~dp0..\bin_r" "%dest_path%\bin_r" /s /e /h /i /y


copy "%~dp0brut_ssh_telnet\pass.txt" "%dest_path%"

copy "%~dp0cmd_ssh_telnet\cmds.sh" "%dest_path%"
copy "%~dp0cmd_ssh_telnet\cmds_arch.sh" "%dest_path%"

set /P db_adress="Enter mysql server address:"
set /P db_login="Enter mysql login:"
set /P db_pass="Enter mysql password:"

echo HOST="%db_adress%" > "%dest_path%\bin\python\db_login_pass.py"
echo LOGIN="%db_login%" >> "%dest_path%\bin\python\db_login_pass.py"
echo PASSWORD="%db_pass%" >> "%dest_path%\bin\python\db_login_pass.py"

