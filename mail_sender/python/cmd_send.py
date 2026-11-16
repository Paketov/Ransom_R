#!/usr/bin/env python3

"""
for install MySQL for Python

pip install mysql-connector-python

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
import time
import random
import db_init
import nonblock_stdin



is_have_data_in_need_brut = False


# Establishing the connection
db = db_init.db_open()

db_cursor = db.cursor(buffered=True)

db_init.db_init(db_cursor)

ip_port_parse_re = re.compile(r"[ \t]*([0-9.A-Fa-f:]+)[ \t]+([0-9]+)[ \t]+([^\t\n:]+)[:]([^\r\n ]+)")
while True:
    input_line = nonblock_stdin.nonblock_stdin_read()
    if input_line == None and not is_have_data_in_need_brut:
        time.sleep(0.150) #wait 150 milliseconds

    db_cursor.execute("LOCK TABLE {} WRITE;".format(db_init.cmd_queue_table_name))
    db_cursor.execute("START TRANSACTION;")
    db_cursor.execute("SELECT * FROM {} ORDER BY id LIMIT 1;".format(db_init.cmd_queue_table_name))
    db_queue = db_cursor.fetchall()
    if len(db_queue) > 0:
        db_cursor.execute("DELETE FROM {} WHERE id = {};".format(db_init.cmd_queue_table_name, db_queue[0][0]))
        is_have_data_in_need_brut = True
    else:
        is_have_data_in_need_brut = False
    db_cursor.execute("COMMIT;")
    db_cursor.execute("UNLOCK TABLES;")

    if len(db_queue) > 0:
        print(
            str(db_queue[0][1]) + " " + 
            str(db_queue[0][2]) + " " + 
            str(db_queue[0][4]) + ":" + str(db_queue[0][5]) + 
            " _proxy_port=" + str(db_queue[0][6])
        )#print after unlock table
        sys.stdout.flush()

    if input_line == None:
        continue
    m = ip_port_parse_re.match(input_line.strip("\n\r"))
    if m == None:
        continue
    ip = m.group(1)
    port = m.group(2)
    login = m.group(3)
    password = m.group(4)

    print(
        str(ip) + " " + 
        str(port) + " " + 
        str(login) + ":" + str(password) + 
        " _proxy_port=" + str(random.randint(1002, 30000)) + 
        " "
    )
    sys.stdout.flush()



db.close()