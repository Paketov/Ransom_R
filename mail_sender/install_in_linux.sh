#!/bin/sh

#sudo apt install -y nmap
#sudo apt install -y hydra

pip install mysql-connector-python
pip install psutil

cur_script_dir="$(dirname "$(realpath "$0")")"
cur_script="$(realpath "$0")"
dest_path="/etc/mail_sender"


cd "$cur_script_dir/.."

mkdir "$dest_path"
mkdir "$dest_path/bin"


cp "$cur_script_dir/../bin/scan_sniff" "$dest_path/bin"
cp "$cur_script_dir/../bin/brut_ssh_telnet" "$dest_path/bin"
cp "$cur_script_dir/../bin/cmd_ssh_telnet" "$dest_path/bin"
cp "$cur_script_dir/../bin/mailx" "$dest_path/bin"
cp -R "$cur_script_dir/../bin/lproxy" "$dest_path/bin"


cp -R "$cur_script_dir/python" "$dest_path/bin"

cp "$cur_script_dir/start_mail_send.sh" "$dest_path/bin"
cp "$cur_script_dir/end_mail_send.sh" "$dest_path/bin"

cp -R "$cur_script_dir/../bin_r" "$dest_path/"

cp "$cur_script_dir/brut_ssh_telnet/pass.txt" "$dest_path"

cp "$cur_script_dir/cmd_ssh_telnet/cmds.sh" "$dest_path"
cp "$cur_script_dir/cmd_ssh_telnet/cmds_arch.sh" "$dest_path"


read -p "Enter mysql server address:" db_adress
read -p "Enter mysql login:" db_login
read -p "Enter mysql password:" db_pass

echo HOST=\"$db_adress\" > "$dest_path/bin/python/db_login_pass.py"
echo LOGIN=\"$db_login\" >> "$dest_path/bin/python/db_login_pass.py"
echo PASSWORD=\"$db_pass\" >> "$dest_path/bin/python/db_login_pass.py"

chmod 777 "$dest_path/bin"
chmod -R 777 "$dest_path/bin"
