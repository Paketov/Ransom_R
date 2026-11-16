#!/usr/bin/env python3

"""
for install MySQL for Python

pip install mysql-connector-python

for this script needed psutil module:
    pip install psutil

on linux need instal dev package:
    sudo apt-get install python3.7-dev
info how use:
    https://github.com/giampaolo/psutil
    https://psutil.readthedocs.io/en/latest/
    https://coderscratchpad.com/python-accessing-and-managing-processes-by-pid-with-psutil/

"""

import psutil
import os
import subprocess

#first terminate process checker

processes = psutil.process_iter()
for process in processes:
    try:
        processcmdline = process.cmdline()
        if str(processcmdline[0]).find("python") != -1:
            for i in range(1, len(processcmdline), 1):
                if str(processcmdline[i]).find("process_checker.py") != -1:
                    process.terminate()
                    break
            continue
    except:
        v = 0

processes = psutil.process_iter()
for process in processes:
    try:
        processcmdline = process.cmdline()
        if str(processcmdline[0]).find("scan_sniff") != -1:
            process.terminate()
            continue
        if str(processcmdline[0]).find("brut_ssh_telnet") != -1:
            process.terminate()
            continue
        if str(processcmdline[0]).find("cmd_ssh_telnet") != -1:
            process.terminate()
            continue
        if str(processcmdline[0]).find("mailx") != -1:
            process.terminate()
            continue
        if str(processcmdline[0]).find("python") != -1:
            for i in range(1, len(processcmdline), 1):
                if str(processcmdline[i]).find("scanned.py") != -1:
                    process.terminate()
                    break
                if str(processcmdline[i]).find("cmd_send.py") != -1:
                    process.terminate()
                    break
                if str(processcmdline[i]).find("proxy_installed.py") != -1:
                    process.terminate()
                    break
                if str(processcmdline[i]).find("mail_sender.py") != -1:
                    process.terminate()
                    break
            continue
    except:
        v = 0
