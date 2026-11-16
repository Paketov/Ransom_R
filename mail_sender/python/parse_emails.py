#!/usr/bin/env python3

"""
Parse text emails files for adding in table mails
for install MySQL for Python

pip install mysql-connector-python

in mysql
SHOW VARIABLES LIKE 'validate_password%';
SET GLOBAL validate_password_policy = 'LOW';
SET GLOBAL validate_password_length = 8;
SET PASSWORD FOR 'root'@'localhost' = PASSWORD('root_password');

MySQL Luks encryption
https://www.percona.com/blog/mysql-encryption-at-rest-part-1-luks/
Email parse
https://en.wikipedia.org/wiki/Email_address
https://en.wikipedia.org/wiki/List_of_RFCs

"""

import re
import os
import mysql.connector
import db_init
import tarfile
import sys
_mswindows = (sys.platform == "win32")

# Establishing the connection
db = db_init.db_open()

db_cursor = db.cursor(buffered=True)

db_init.db_init(db_cursor)

#select_query = "SELECT * FROM "+ db_init.emailes_table_name + " WHERE mail = \"{}\" LIMIT 1;"
#insert_query = "INSERT INTO "+ db_init.emailes_table_name + " (mail) VALUES (\"{}\");"

insert_query3 = "INSERT INTO "+ db_init.emailes_table_name + " (mail) VALUES "

#def email_add_in_table_and_file(email_str, out_file = None):
#   db_cursor.execute(select_query.format(email_str))
#   db_data = db_cursor.fetchall()
#   if len(db_data) <= 0:
#      db_cursor.execute(insert_query.format(email_str))
#      db.commit()
#      if out_file != None:
#         out_file.writelines(email_str)

#def email_add_in_table_and_file2(email_str, out_file = None):
#    res = db_cursor.execute("INSERT INTO " + db_init.emailes_table_name + " (mail)"
#    "SELECT \"" + email_str + "\" WHERE NOT EXISTS (SELECT 1 FROM " + db_init.emailes_table_name +
#    " WHERE mail = \"" + email_str + "\");")
#    db.commit()

#def email_add_in_table_and_file3(email_str, out_file = None):
#    query = insert_query3
#    i = 0
#    m = len(email_str)
#    for i in range(0, m):
#        query = query + "(\"" + s + "\")"
#        if (i + 1) >= m:
#            query = query + ";"
#        else:
#            query = query + ","
#    res = db_cursor.execute(query)
#    db.commit()


def parse_mail_file(file_with_emails, dest_file = None):
    f = -1
    try:
        f = open(file_with_emails, "rt", encoding="utf-8", errors="ignore")
    except:
        return
    while True:
        lines = f.readlines(50000)
        if (len(lines) <= 0) and (f.tell() == os.fstat(f.fileno()).st_size):
            break
        query = insert_query3
        line_index = 0
        lines_count = len(lines)
        print_email = ""
        is_last_inquiry_dot = False
        for line_index in range(0, lines_count):
            line = lines[line_index]
            m = len(line)
            if m < 3:
                continue

            email_a = line.find("@")
            if (email_a <= 0) or ((email_a + 1) >= m):
                continue
            start_email = -1
            end_email = -1
            #parse Local-part
            i = email_a
            while True:
                i = i - 1
                if i < 0:
                    start_email = 0
                    break;
                c = line[i]
                if not (
                    (ord('0') <= ord(c) <= ord('9')) or
                    (ord('A') <= ord(c) <= ord('Z')) or
                    (ord('a') <= ord(c) <= ord('z')) or
                    (".!#$%&'*+-/=?^_`{|}~".find(c) != -1)
                ):
                    start_email = i + 1
                    break

            if start_email == email_a:
                continue
            #parse Domain
            i = email_a
       
            while True:
                i = i + 1
                if i >= m:
                    end_email = i
                    break
                c = line[i]
                if not (
                    (ord('0') <= ord(c) <= ord('9')) or
                    (ord('A') <= ord(c) <= ord('Z')) or
                    (ord('a') <= ord(c) <= ord('z')) or
                    (c == ".") or
                    (c == "-")
                ):
                    end_email = i
                    break

            str_email = line[start_email:end_email]
            str_email_len = len(str_email)
            
            if (
                (str_email_len < 4) or
                (str_email_len > 42) or
                (str_email.find("@.") != -1) or
                (str_email.find(".@") != -1) or
                (str_email[-1:] == ".") or
                (str_email[-1:] == "@") or
                (str_email[0] == ".") or
                (str_email[0] == "@")
            ):
                continue
            #print(str_email)

            query = query + "(\"" + str_email + "\")"
            if (line_index + 1) >= lines_count:
                query += ";"
                is_last_inquiry_dot = True
            else:
                query += ","
            print_email = str_email
            #email_add_in_table_and_file(str_email, dest_file)
        print(print_email)
        if not is_last_inquiry_dot:
            query = query[:-1] + ";"
        try:
            db_cursor.execute(query)
            db.commit()
        except:
            value = 0
    f.close();


def enum_files_and_parse_recursive(dir, root_dir):
    if _mswindows:
        if not dir.endswith("\\"):
            dir += "\\"
    else:
        if not dir.endswith("/"):
            dir += "/"
    files = os.listdir(dir)

    for file in files:
        path = dir + file
        if os.path.isfile(path):
            if tarfile.is_tarfile(path):
                   tar = tarfile.open(path)
                   members = tar.getmembers()
                   for member in members:
                       if member.isfile():
                           file_name_in_tar = member.name
                           print("extract file: \"" + file_name_in_tar + "\" from: \"" + path + "\"")
                           dir_to_extract = root_dir + "_temp_extracted"
                           tar.extract(file_name_in_tar, dir_to_extract)

                           if _mswindows:
                              if not dir_to_extract.endswith("\\"):
                                dir_to_extract += "\\"
                           else:
                              if not dir_to_extract.endswith("/"):
                                 dir_to_extract += "/"
                           parse_mail_file(dir_to_extract + file_name_in_tar)
                           os.remove(dir_to_extract + file_name_in_tar)
                   tar.close()
            else:
               print("parse file: " + path)
               parse_mail_file(path)
        else:
            print("parse subdir: " + path)
            enum_files_and_parse_recursive(path, root_dir)
        
    sf = 0

def enum_files_and_parse(root_dir):
    if _mswindows:
        if not root_dir.endswith("\\"):
            root_dir += "\\"
    else:
        if not root_dir.endswith("/"):
            root_dir += "/"
    enum_files_and_parse_recursive(root_dir, root_dir)

if len(sys.argv) < 2:
    print("Error: not have dir with list of emails")
    print("Syntax: python parse_emails.py <dir with tar or text> [<dir with tar or text> [...]]")
    exit(1)
else:
    arg_index = 0
    max_arg_index = len(sys.argv)
    while True:
        arg_index = arg_index + 1
        if arg_index >= max_arg_index:
            break

        if not os.path.isdir(sys.argv[arg_index]):
            print("Error: " + sys.argv[arg_index] + " is not a dir")
            exit(1)
    arg_index = 0
    while True:
        arg_index = arg_index + 1
        if arg_index >= max_arg_index:
            break

        enum_files_and_parse(sys.argv[arg_index])


#enum_files_and_parse("C:\\Users\\I\\Desktop\\emails_example")



#remove same mails
print("remove same emails from table")
db_cursor.execute("CREATE TABLE t_mails LIKE mails;")
db.commit()
db_cursor.execute("INSERT INTO t_mails (mail) SELECT DISTINCT mail FROM mails;")
db.commit()
db_cursor.execute("DROP TABLE mails;")
db.commit()
db_cursor.execute("ALTER TABLE t_mails RENAME TO mails;")
db.commit()

db.close()
