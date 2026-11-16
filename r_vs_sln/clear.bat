del /Q "%~dp0r.VC.db"
del /Q "%~dp0r.VC.VC.opendb"
rmdir /Q /S "%~dp0Release"
rmdir /Q /S "%~dp0Debug"
rmdir /Q /S "%~dp0.vs"

rmdir /Q /S "%~dp0..\r\Release"
rmdir /Q /S "%~dp0..\r\Debug"
rmdir /Q /S "%~dp0..\r\x64"


rmdir /Q /S "%~dp0..\r_after_compile\Release"
rmdir /Q /S "%~dp0..\r_after_compile\Debug"
rmdir /Q /S "%~dp0..\r_after_compile\x64"


rmdir /Q /S "%~dp0..\r_config\Release"
rmdir /Q /S "%~dp0..\r_config\Debug"
rmdir /Q /S "%~dp0..\r_config\x64"

rmdir /Q /S "%~dp0..\r_decrypt_key\Release"
rmdir /Q /S "%~dp0..\r_decrypt_key\Debug"
rmdir /Q /S "%~dp0..\r_decrypt_key\x64"

rmdir /Q /S "%~dp0..\r_icon_randomizer\Release"
rmdir /Q /S "%~dp0..\r_icon_randomizer\Debug"
rmdir /Q /S "%~dp0..\r_icon_randomizer\x64"
