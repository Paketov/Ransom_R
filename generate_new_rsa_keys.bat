mkdir "%~dp0backup_rsa"
copy "%~dp0r\private_key.txt" "%~dp0backup_rsa"
copy "%~dp0r\public_key.txt" "%~dp0backup_rsa"

"%~dp0bin\r_decrypt_key.exe" -k "%~dp0r"

