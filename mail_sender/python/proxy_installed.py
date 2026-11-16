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
from threading import Thread
from queue import Queue
import time
import random
import db_init
import nonblock_stdin




# Establishing the connection
db = db_init.db_open()

db_cursor = db.cursor(buffered=True)

db_init.db_init(db_cursor)

ip_port_parse_re = re.compile(r"[ \t]*([0-9.A-Fa-f:]+)[ \t]+([0-9]+)[ \t]+([^\t\n:]+)[:]([^\r\n ]+)[ \t]+([0-9]+)")
while True:
    input_line = nonblock_stdin.nonblock_stdin_read()
    if input_line == None:
        time.sleep(0.150) #wait 150 milliseconds

    if input_line == None:
        continue

    m = ip_port_parse_re.match(input_line.strip("\n\r"))
    if m == None:
        continue
    ip = m.group(1)
    port = m.group(2)
    login = m.group(3)
    password = m.group(4)
    proxy_port = m.group(5)

    db_cursor.execute("LOCK TABLE {} WRITE;".format(db_init.remote_proxy_table_name))
    db_cursor.execute("START TRANSACTION;")
    db_cursor.execute("SELECT * FROM {} WHERE ip = \"{}\" AND port = {};".format(db_init.remote_proxy_table_name, ip, str(port)))
    db_data = db_cursor.fetchall()
    if len(db_data) > 0:
        db_cursor.execute("DELETE FROM {} WHERE id = {};".format(db_init.remote_proxy_table_name, db_data[0][0]))
    db_cursor.execute(
        "INSERT INTO {} (ip, port, added, login, pass, proxy_port)"
        " VALUES (\"{}\",{}, CURRENT_TIMESTAMP, \"{}\", \"{}\", {});".format(
            db_init.remote_proxy_table_name, ip, str(port), login, password, str(proxy_port)
        )
    )
    db_cursor.execute("COMMIT;")
    db_cursor.execute("UNLOCK TABLES;")

    if len(db_data) == 0:
        print("ip: " + str(ip) + " port: " + str(port) + " proxy_port: " + str(proxy_port))
        sys.stdout.flush()

db.close()
