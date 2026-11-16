#!/bin/sh

sudo su -

killall tor
killall nginx

echo 1 > /proc/sys/vm/drop_caches
echo 2 > /proc/sys/vm/drop_caches
echo 3 > /proc/sys/vm/drop_caches

#https://stackoverflow.com/questions/7878707/how-to-unmount-a-busy-device
umount -l /var/www					#umount encrypted file system
cryptsetup luksClose vol1			#close the LUKS file to encrypt the data
df -h								#for check mounted directories
lsblk								#for check block devices

exit
