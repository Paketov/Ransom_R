./brut_ssh_telnet -r -s -l "hello:world" -pt 23 -pt 2323 -ps 22 -ps 2222 -et 9 -es 9 -a "192.168.1.86 23" -n -c ~/brut_ssh_telnet/pass.txt
./brut_ssh_telnet -r -s -pt 23 -pt 2323 -ps 22 -ps 2222 -et 9 -es 9 -n -c ~/brut_ssh_telnet/pass.txt

//For test memory leak
valgrind --leak-check=full ./brut_ssh_telnet -r -s -i "SSH-2.0-OpenSSH" -i "SSH-2.0-Dropbear" -i "SSH-2.0-PuTTY_Release_0.75" -pt 23 -pt 2323 -ps 22 -ps 2222 -et 9 -es 9 -n -c /home/user/brut_ssh_telnet/pass.txt