#!/bin/sh

### mount encrypted var ###

#shrink partition (for example)#
#sudo parted /dev/sda	#shrink partition /dev/sda
#resizepart
#1						#shrink partition /dev/sda1
#40000 					#40 gb
#print 					#print partition info
#mkpart				    #make new partition
#primary
#ext4					#file system for new partition
#41000					#start new partition
#50000					#end new partition
#quit

#https://www.digitalocean.com/community/tutorials/how-to-use-dm-crypt-to-create-an-encrypted-volume-on-an-ubuntu-vps

sudo cryptsetup luksOpen /root/edisk vol1				#open encrypted disk file. enter encryption password
sudo mount /dev/mapper/vol1 /var/www					#mount encrypted file system

sudo service php7.2-fpm restart
sudo rm /var/run/nginx1.sock
sudo systemctl restart nginx
sudo killall tor
tor
