#!/bin/bash

cur_script_dir="$(dirname "$(realpath "$0")")"

mkdir "$cur_script_dir/../bin"

echo "Compile scan_sniff"
cd "$cur_script_dir/scan_sniff/Linux"
make
mv -f ./scan_sniff "$cur_script_dir/../bin"

echo "Compile brut_ssh_telnet"
cd "$cur_script_dir/brut_ssh_telnet/Linux"
make
mv -f ./brut_ssh_telnet "$cur_script_dir/../bin"


echo "Compile cmd_ssh_telnet"
cd "$cur_script_dir/cmd_ssh_telnet/Linux"
make
mv -f ./cmd_ssh_telnet "$cur_script_dir/../bin"

echo "Compile mailx"
cd "$cur_script_dir/mailx/Linux"
make
mv -f ./mailx "$cur_script_dir/../bin"

echo "Compile lproxy"
cd "$cur_script_dir/lproxy/Linux"
if ! [ -x /etc/xcompile ]; then
	sudo ./crosscompiler.setup.sh
fi
chmod 777 ./compile.sh
./compile.sh
rm -r "$cur_script_dir/../bin/lproxy"
mv -f ./bin "$cur_script_dir/../bin/lproxy"


