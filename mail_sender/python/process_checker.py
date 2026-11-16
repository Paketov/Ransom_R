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

import sys
_mswindows = (sys.platform == "win32")
import psutil
import time
import os
import subprocess


if _mswindows:
    #https://docs.python.org/3/library/ctypes.html
    import ctypes
    mutex_name = "process_checker_mutex"
    is_exit = False
    try:
        handle = ctypes.windll.kernel32.CreateMutexA(None, False, mutex_name)
        if ctypes.windll.kernel32.GetLastError() == 183: #ERROR_ALREADY_EXISTS
            is_exit = True
    except Exception as e:
        print(f"Error: {e}")
        sys.exit(1)
    if is_exit:
        print("Error: Another instance of the script is already running.")
        sys.exit(1)
else:
    import fcntl
    lock_file_path = "/var/tmp/process_checker_lock"
    try:
        lock_file = open(lock_file_path, 'w')
        fcntl.flock(lock_file, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except IOError:
        print("Error: Another instance of the script is already running.")
        sys.exit(1)

cur_script_dir = os.path.dirname(__file__)
count_pipe_process = 2
run_mode = ""

if len(sys.argv) > 1:
    run_mode = str(sys.argv[1])
    count_pipe_process = 1

while True:
    time.sleep(2) #wait 2 seconds

    scan_sniff_count = 0
    brut_ssh_telnet_count = 0
    cmd_ssh_telnet_count = 0
    scanned_py_count = 0
    cmd_send_py_count = 0
    proxy_installed_py_count = 0
    mail_sender_py_count = 0;
    mailx_count = 0
    python_count = 0
    start_mail_send_sh_count = 0
    start_mail_send_bat_count = 0

    processes = psutil.process_iter()
    for process in processes:
        processid = None
        processname = None
        processcmdline = None
        try:
            processid = process.pid
            processname = process.name()
            processcmdline = process.cmdline()
        except:
            continue

        try:
            if processcmdline != None and processname != None:
                if len(processcmdline) <= 0:
                    continue
            else:
                continue

            if str(processcmdline[0]).find("scan_sniff") != -1:
                scan_sniff_count += 1
                continue
            if str(processcmdline[0]).find("brut_ssh_telnet") != -1:
                brut_ssh_telnet_count += 1
                continue
            if str(processcmdline[0]).find("cmd_ssh_telnet") != -1:
                cmd_ssh_telnet_count += 1
                continue
            if str(processcmdline[0]).find("mailx") != -1:
                mailx_count += 1
                continue
            if str(processcmdline[0]).find("python") != -1:
                python_count += 1
                for i in range(1, len(processcmdline), 1):
                    if str(processcmdline[i]).find("scanned.py") != -1:
                        scanned_py_count += 1
                        break
                    if str(processcmdline[i]).find("cmd_send.py") != -1:
                        cmd_send_py_count += 1
                        break
                    if str(processcmdline[i]).find("proxy_installed.py") != -1:
                        proxy_installed_py_count += 1
                        break
                    if str(processcmdline[i]).find("mail_sender.py") != -1:
                        mail_sender_py_count += 1
                        break
                continue

            if str(processcmdline[0]).find("/sh") != -1 or str(processcmdline[0]).find("\\cmd.exe") != -1:
                for i in range(1, len(processcmdline), 1):
                    if str(processcmdline[i]).find("start_mail_send.sh") != -1:
                        start_mail_send_sh_count += 1
                        break
                    if str(processcmdline[i]).find("start_mail_send.bat") != -1:
                        start_mail_send_bat_count += 1
                        break
                continue
        except:
            continue

    if scan_sniff_count != count_pipe_process or brut_ssh_telnet_count != count_pipe_process or \
       cmd_ssh_telnet_count != count_pipe_process or scanned_py_count != count_pipe_process or \
       cmd_send_py_count != count_pipe_process or proxy_installed_py_count != count_pipe_process or \
       mail_sender_py_count != 1 \
       :
        #remove all wrong processes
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
        if _mswindows:
            main_script = "{}/../start_mail_send.bat".format(cur_script_dir)
        else:
            main_script = "{}/../start_mail_send.sh".format(cur_script_dir)
        if run_mode == "":
            program_res = subprocess.run(
                  args = [
                        main_script
                  ]
            )
        else:
            program_res = subprocess.run(
                  args = [
                        main_script,
                        run_mode
                  ]
            )
#p.terminate()
