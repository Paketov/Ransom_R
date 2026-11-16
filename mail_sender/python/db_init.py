#!/usr/bin/env python3

import mysql.connector
import db_login_pass

db_name = "main_db"
scanned_table_name = "scanned"
remote_proxy_table_name = "remote_proxy"
brut_queue_table_name = "need_brut"
cmd_queue_table_name = "need_send_cmd"
emailes_table_name = "mails"


def db_open():
    # Establishing the connection
    db = mysql.connector.connect(
        host=db_login_pass.HOST,
        user=db_login_pass.LOGIN,
        password=db_login_pass.PASSWORD        
        #database="your_database"
    )
    return db

def db_init(db_cursor):
    db_cursor.execute("CREATE DATABASE IF NOT EXISTS {} DEFAULT CHARACTER SET 'utf8';".format(db_name)) #create db db_name
    db_cursor.execute("USE {};".format(db_name))

    db_cursor.execute(
        "CREATE TABLE IF NOT EXISTS {} (\n"
        "id INT UNSIGNED NOT NULL AUTO_INCREMENT,\n"
        "ip varchar(43),\n"
        "port INT UNSIGNED,"
        "added datetime NOT NULL,\n"
        "PRIMARY KEY (id)"
        ") ENGINE=InnoDB".format(scanned_table_name)
    )

    db_cursor.execute(
        "CREATE TABLE IF NOT EXISTS {} (\n"
        "id INT UNSIGNED NOT NULL AUTO_INCREMENT,\n"
        "ip varchar(43),\n"
        "port INT UNSIGNED,"
        "added datetime NOT NULL,\n"
        "login varchar(128),\n"
        "pass varchar(128),\n"
        "proxy_port INT UNSIGNED,\n"
        "PRIMARY KEY (id)\n"
        ") ENGINE=InnoDB".format(remote_proxy_table_name)
    )

    db_cursor.execute(
        "CREATE TABLE IF NOT EXISTS {} (\n"
        "id INT UNSIGNED NOT NULL AUTO_INCREMENT,\n"
        "ip varchar(43),\n"
        "port INT UNSIGNED,"
        "added datetime NOT NULL,\n"
        "login varchar(128),\n"
        "pass varchar(128),\n"
        "PRIMARY KEY (id)"
        ") ENGINE=InnoDB".format(brut_queue_table_name)
    )

    db_cursor.execute(
        "CREATE TABLE IF NOT EXISTS {} (\n"
        "id INT UNSIGNED NOT NULL AUTO_INCREMENT,\n"
        "ip varchar(43),\n"
        "port INT UNSIGNED,"
        "added datetime NOT NULL,\n"
        "login varchar(128),\n"
        "pass varchar(128),\n"
        "proxy_port INT UNSIGNED,\n"
        "PRIMARY KEY (id)"
        ") ENGINE=InnoDB".format(cmd_queue_table_name)
    )

    db_cursor.execute(
        "CREATE TABLE IF NOT EXISTS {} (\n"
        "id INT UNSIGNED NOT NULL AUTO_INCREMENT,\n"
        "mail varchar(43),\n"
        "PRIMARY KEY (id)"
        ") ENGINE=InnoDB".format(emailes_table_name)
    )

