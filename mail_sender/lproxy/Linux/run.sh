./cmd_ssh_telnet -r -s -pt 23 -pt 2323 -ps 22 -ps 2222 -n -d -f "/home/user/cmd_ssh_telnet/cmds_linux.sh"

//For memory leak
valgrind --leak-check=full ./brut_ssh_telnet -r -s -i "SSH-2.0-OpenSSH" -i "SSH-2.0-Dropbear" -i "SSH-2.0-PuTTY_Release_0.75" -pt 23 -pt 2323 -ps 22 -ps 2222 -et 9 -es 9 -n -c /home/user/BrutTelnet/pass.txt