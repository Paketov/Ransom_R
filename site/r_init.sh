#!/bin/sh

#https://stackoverflow.com/questions/14219092/bash-script-bin-bashm-bad-interpreter-no-such-file-or-directory
#sed -i -e 's/\r$//' scriptname.sh   - for line ending


################################
###Script for configure site ###
################################


###instal and configure cryptsetup for encrypt /var/www directory###

#LUKS 2
#https://linuxconfig.org/partition-encryption
#https://hamy.io/post/0009/how-to-install-luks-encrypted-ubuntu-18.04.x-server-and-enable-remote-unlocking/
# Writed by this guide
#https://duckduckgo.com/?q=linux+LUKS+VPS&ia=web
#https://www.digitalocean.com/community/tutorials/how-to-use-dm-crypt-to-create-an-encrypted-volume-on-an-ubuntu-vps

cur_script_dir="$(dirname "$(realpath "$0")")"


#sudo su -

sudo apt update
sudo apt install -y cryptsetup 				#install cryptosetup
sudo fdisk -l 								#lookup disk partition
sudo dd if=/dev/urandom of=/root/edisk bs=1GB count=10 #create file for use as disk (10 GB size)
sudo cryptsetup -y luksFormat /root/edisk	#enter YES and enter your encryption password

sudo cryptsetup luksOpen /root/edisk vol1	#open encrypted disk file. enter encryption password
sudo mkfs.ext4 -j /dev/mapper/vol1			#make encrypted filesystem

#sudo cp -rp /var/www ~/vf					#copy /var/www to temp directory
#sudo rm -r /var/www/*
#sudo rm -r /var/www/.[^.]*
sudo mount /dev/mapper/vol1 /var/www 		#mount encrypted file system
#sudo cp -rp ~/vf/* /var/www
#sudo cp -rp ~/vf/.[^.]* /var/www
#sudo rm -r ~/vf

cp -rp "$cur_script_dir/html/*" /var/www/html
rm /var/www/html/.vscode
rm /var/www/html/.vs
rm /var/www/html/*.phpproj
rm /var/www/html/*.phpproj.user
rm /var/www/html/*.sln


sudo apt update

### install open ssh ###
sudo apt install -y openssh-server

### install nginx ###
sudo apt install -y nginx

#Configure nginx
#sudo nano /etc/nginx/sites-enabled/default

sudo su -
echo "" > /etc/nginx/sites-enabled/default
echo "server {" >> /etc/nginx/sites-enabled/default
echo " listen unix:/var/run/nginx1.sock;" >> /etc/nginx/sites-enabled/default
echo " server_name _;" >> /etc/nginx/sites-enabled/default
echo " root /var/www/html;" >> /etc/nginx/sites-enabled/default
echo " location ~ \.php$ {" >> /etc/nginx/sites-enabled/default
echo "  include snippets/fastcgi-php.conf;" >> /etc/nginx/sites-enabled/default
echo "  fastcgi_pass unix:/run/php/php7.2-fpm.sock;" >> /etc/nginx/sites-enabled/default
echo " }" >> /etc/nginx/sites-enabled/default
echo " location / {" >> /etc/nginx/sites-enabled/default
echo "  index index.html" >> /etc/nginx/sites-enabled/default
echo "  try_files  / =404;" >> /etc/nginx/sites-enabled/default
echo " }" >> /etc/nginx/sites-enabled/default
echo "}" >> /etc/nginx/sites-enabled/default
#exit from su
exit

### install tor ###
#https://blog.devgenius.io/hidden-onion-service-using-tor-nftables-and-nginx-de0cf02527e0
#http://rzuwtpc4wb3xdzrj3yeajsvm3fkq4vbeubm2tdxaqruzzzgs5dwemlad.onion/apt/tor-deb-repo/index.html
sudo apt install -y apt-transport-https
sudo su -
echo "deb     [signed-by=/usr/share/keyrings/tor-archive-keyring.gpg] https://deb.torproject.org/torproject.org $(lsb_release -sc) main" >> /etc/apt/sources.list.d/tor.list
echo "deb-src [signed-by=/usr/share/keyrings/tor-archive-keyring.gpg] https://deb.torproject.org/torproject.org $(lsb_release -sc) main" >> /etc/apt/sources.list.d/tor.list
wget -qO- https://deb.torproject.org/torproject.org/A3C4F0F979CAA22CDBA8F512EE8CBC9E886DDD89.asc | gpg --dearmor | tee /usr/share/keyrings/tor-archive-keyring.gpg >/dev/null
#exit from su
exit

sudo apt update
sudo apt install -y tor deb.torproject.org-keyring

#Configure tor
sudo su -
echo "" >> /etc/tor/torrc
echo "DataDirectory /var/www/tor" >> /etc/tor/torrc
echo "HiddenServiceDir /var/www/tor/site1/" >> /etc/tor/torrc
echo "HiddenServicePort 80 unix:/var/run/nginx1.sock" >> /etc/tor/torrc
echo "RunAsDaemon 1" >> /etc/tor/torrc
echo "" >> /etc/tor/torrc
exit

sudo cp -rp /var/lib/tor /var/www
sudo rm -r /var/lib/tor
sudo rm /var/run/nginx1.sock
sudo systemctl restart nginx
sudo chown -R $USER.users /var/www/tor
sudo killall tor
tor
echo "Onion site is: "
cat /var/www/tor/site1/hostname

### install PHP ###
sudo apt install -y php7.2 php7.2-cli php7.2-fpm php7.2-dev php7.2-gd php-pear

### install Sqlite3 on PHP ###
sudo apt install -y php7.2-sqlite3

#install Sqlite3
sudo apt install -y sqlite3

#configure SQLite3
sudo mkdir /var/www/db
sudo chmod 666 /var/www/db
sudo chown $USER.users /var/www/db
#cd /var/www/db
#echo "CREATE TABLE DefaultTable(Id INTEGER PRIMARY KEY, QueryCode TEXT, TransactionId TEXT, DestWallet TEXT, Paid INTEGER);" | sqlite3 local_db.db
#sudo chmod 666 /var/www/db/local_db.db

### install wine ###
sudo apt install -y wine64
sudo dpkg --add-architecture i386
wineboot

#Configure wine for PHP#
#https://stackoverflow.com/questions/1377388/how-to-use-wine-from-apache-php-var-www-is-not-owned-by-you
sudo cp -R ~/.wine /var/www
#sudo chown -R www-data.www-data /var/www/.wine

#copy decryptor
sudo mkdir /var/www/.wine/drive_c/r
sudo cp "$cur_script_dir/../r/private_key.txt" /var/www/.wine/drive_c/r
sudo cp "$cur_script_dir/../r/public_key.txt" /var/www/.wine/drive_c/r
sudo cp "$cur_script_dir/../bin/r_decrypt_key.exe" /var/www/.wine/drive_c

#set www-data own
sudo chown -R www-data.www-data /var/www/.wine

#restart all utilites
sudo service php7.2-fpm restart
sudo rm /var/run/nginx1.sock
sudo systemctl restart nginx
sudo killall tor
tor

#for configure site
sudo nano /var/www/html/config.php

#https://www.digitalocean.com/community/tutorials/create-a-partition-in-linux

#sudo service php7.2-fpm restart
#sudo rm /var/run/nginx1.sock
#sudo systemctl restart nginx

#copy site in /var/www/html
#copy r folder in /var/www/.wine/drive_c/
#copy r_settings.exe in /var/www/.wine/drive_c/





#### About VPS ################
#https://help.ovhcloud.com/csm/en-vps-getting-started?id=kb_article_view&sysparm_article=KB0047724


#!!!!!!!!!!!!!!!!!!!!!!!FOR DEBUG PHP!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
# sudo apt-get install samba
# sudo apt-get install php7.2-xdebug
# sudo service php7.2-fpm restart
# php --ini
# sudo nano /etc/php/7.2/cli/conf.d/20-xdebug.ini
#and add
# zend_extension=xdebug.so
# xdebug.remote_host = 192.168.1.157
# xdebug.remote_port = 9003
# xdebug.remote_enable=1
# xdebug.remote_autostart=1
# xdebug.start_with_request=yes
# xdebug.mode=debug
#
#
#in visaul studio code edit launch.json(in /var/www/html/.vscode)
#{
#    "version": "0.2.0",
#    "configurations": [
#        {
#            "name": "Listen for Xdebug",
#            "type": "php",
#            "request": "launch",
#            "port": 9003,
#            "pathMappings": {
#               "/var/www/html": "${workspaceRoot}"            
#            },
#            "xdebugSettings": {
#                "max_children": 128,
#                "max_data": -1,
#                "max_depth": 3
#            }
#        }
#    ]
#}
#