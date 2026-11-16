#!/usr/bin/env python3

"""
for install MySQL for Python

 sudo apt install mysql-server

 pip install mysql-connector-python

 python3 -m pip install "mysql-connector-python==8.0.28"

for adding version python
 sudo update-alternatives --install /usr/bin/python python /usr/bin/pythonX.Y <index>
or alias
 alias python=python3.8
sudo update-alternatives --config python3
https://askubuntu.com/questions/1272870/how-can-i-change-the-default-python-on-my-ubuntu-20-04-to-python3-8

in mysql
SHOW VARIABLES LIKE 'validate_password%';
SET GLOBAL validate_password_policy = 'LOW';
SET GLOBAL validate_password_length = 8;
SET PASSWORD FOR 'root'@'localhost' = PASSWORD('root_password');
"""

import sys
import re
import mysql.connector
from datetime import datetime
from threading import Thread
from queue import Queue
import time
import socket
import db_init
import nonblock_stdin



check_remove_old_rows_interval = 60 * 60 * 2 #2 hours
remove_old_rows_from_table_interval = 60 * 60 * 24 * 3 #3 days
last_remove_old_ip = datetime.now().timestamp()

is_have_data_in_need_brut = False



# Establishing the connection
db = db_init.db_open()

db_cursor = db.cursor(buffered=True)

db_init.db_init(db_cursor)

ip_port_parse_re = re.compile(r"[ \t]*([0-9.A-Fa-f:]+)[ \t]+([0-9]+)")
while True:
    input_line = nonblock_stdin.nonblock_stdin_read()
    if input_line == None and not is_have_data_in_need_brut:
        time.sleep(0.150) #wait 150 milliseconds

    db_cursor.execute("LOCK TABLE {} WRITE;".format(db_init.brut_queue_table_name))
    db_cursor.execute("START TRANSACTION;")
    db_cursor.execute("SELECT * FROM {} ORDER BY id LIMIT 1;".format(db_init.brut_queue_table_name))
    db_queue = db_cursor.fetchall()
    if len(db_queue) > 0:
        db_cursor.execute("DELETE FROM {} WHERE id = {};".format(db_init.brut_queue_table_name, db_queue[0][0]))
        is_have_data_in_need_brut = True
    else:
        is_have_data_in_need_brut = False
    db_cursor.execute("COMMIT;")
    db_cursor.execute("UNLOCK TABLES;")

    if len(db_queue) > 0:
        print(db_queue[0][1] + " " + str(db_queue[0][2]))#print after unlock table
        sys.stdout.flush()

    if input_line == None:
        continue

    m = ip_port_parse_re.match(input_line.strip("\n\r"))
    if m == None:
        continue
    ip = m.group(1)
    port = m.group(2)


    is_ssh_or_telnet: bool = (port == "22" or port == "23" or port == "2222" or port == "2323")

    db_cursor.execute("LOCK TABLE {} WRITE, {} READ;".format(db_init.scanned_table_name, db_init.remote_proxy_table_name)) #SELECT GET_LOCK('LOCKTABLE');
    db_cursor.execute("START TRANSACTION;")
    db_cursor.execute("SELECT * FROM {} WHERE ip = \"{}\" LIMIT 1;".format(db_init.scanned_table_name, ip))
    db_ip_port = db_cursor.fetchall()
    if len(db_ip_port) == 0:
        if is_ssh_or_telnet:
            db_cursor.execute("INSERT INTO {} (ip, port, added) VALUES (\"{}\",{}, CURRENT_TIMESTAMP);".format(db_init.scanned_table_name, ip, port))
    db_cursor.execute("SELECT * FROM {} WHERE ip = \"{}\" LIMIT 1;".format(db_init.remote_proxy_table_name, ip))
    is_have_in_remote_proxy = db_cursor.fetchall()
    if (last_remove_old_ip + check_remove_old_rows_interval) < datetime.now().timestamp():
        last_remove_old_ip = datetime.now().timestamp()
        db_cursor.execute("SELECT UNIX_TIMESTAMP();")
        db_time = db_cursor.fetchall()
        db_time_f = int(db_time[0][0] - remove_old_rows_from_table_interval)
        db_cursor.execute("DELETE FROM {} WHERE added < FROM_UNIXTIME({});".format(db_init.scanned_table_name, db_time_f))
    db_cursor.execute("COMMIT;")
    db_cursor.execute("UNLOCK TABLES;") #SELECT RELEASE_LOCK('LOCKTABLE');



    if len(db_ip_port) == 0:
        if not is_ssh_or_telnet:
            #scan ports
            target = socket.gethostbyname(ip)
            remote_opened_port = "0"
            for prt in [23, 22, 2323, 2222]:
                try:
                    s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
                    socket.setdefaulttimeout(1)
                    # returns an error indicator
                    result = s.connect_ex((target, prt))
                    s.close()
                    if result == 0:
                        port = remote_opened_port = str(prt)
                        break
                except:
                    try:
                        s.close()
                    except:
                        v = True
            db_cursor.execute("LOCK TABLE {} WRITE;".format(db_init.scanned_table_name)) #SELECT GET_LOCK('LOCKTABLE');
            db_cursor.execute("START TRANSACTION;")
            db_cursor.execute("SELECT * FROM {} WHERE ip = \"{}\" LIMIT 1;".format(db_init.scanned_table_name, ip))
            db_ip_port = db_cursor.fetchall()
            if len(db_ip_port) == 0:
                db_cursor.execute("INSERT INTO {} (ip, port, added) VALUES (\"{}\",{}, CURRENT_TIMESTAMP);".format(db_init.scanned_table_name, ip, remote_opened_port))
            db_cursor.execute("COMMIT;")
            db_cursor.execute("UNLOCK TABLES;") #SELECT RELEASE_LOCK('LOCKTABLE');
            if remote_opened_port == "0":
                continue
        if len(is_have_in_remote_proxy) == 0:
            print(ip + " " + port)#print after unlock table
            sys.stdout.flush()



db.close()


