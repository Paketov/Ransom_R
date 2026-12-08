in this directory scripts, sources for send r via mail to users
1. for compile: run build_all_linux.sh in linux or build_all_win.bat in Visual Studio Developer Command Prompt on windows
2. for install: run install_in_linux.sh with root priveleges in linux or install_in_win.bat in windows
3. for parse mails run: python /etc/mail_sender/bin/python/parse_emails.py "/dir/with/emails/files" in linux or 
	python C:\mail_sender\bin\python\parse_emails.py "dir\with\emails\files" in windows
	input file must be in format "user@email.com\n" or "data;user@email.com;data\n"
4. for use: run /etc/mail_sender/bin/start_mail_send.sh in linux or C:\mail_sender\bin\start_mail_send.bat in windows
5. for end send mailes: run on linux /etc/mail_sender/bin/end_mail_send.sh or C:\mail_sender\bin\end_mail_send.bat on windows
