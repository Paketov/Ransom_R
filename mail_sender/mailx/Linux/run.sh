sudo sysctl -w net.ipv4.tcp_syn_retries=2 #when connect to windows waiting too long
echo "Message body" | ./mailx -s "Test mail SSL" -b "Message body" -S smtp-security=starttls -S smtp-flag=no-cert-verify -S lproxy-server=192.168.1.156 -S lproxy-port=1083 -S smtp-from=user@testPC -S smtp-server=192.168.1.86 -S smtp-port=25 user@pc


//For memory leak
valgrind --leak-check=full ./brut_ssh_telnet -r -s -i "SSH-2.0-OpenSSH" -i "SSH-2.0-Dropbear" -i "SSH-2.0-PuTTY_Release_0.75" -pt 23 -pt 2323 -ps 22 -ps 2222 -et 9 -es 9 -n -c /home/user/BrutTelnet/pass.txt