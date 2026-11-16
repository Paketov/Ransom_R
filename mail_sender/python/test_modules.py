#!/usr/bin/env python3

"""
 Test is all modules installed
"""

import sys
_mswindows = (sys.platform == "win32")
import psutil
import db_init

db = db_init.db_open()
processes = psutil.process_iter()
for process in processes:
    v = 0


