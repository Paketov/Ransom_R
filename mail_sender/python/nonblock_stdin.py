#!/usr/bin/env python3

from queue import Queue
from threading import Thread
import time
import sys

_input_queue = Queue()
_is_inited = False

def _stdin_reader():
    while True:
        line = sys.stdin.readline()
        if line:
            _input_queue.put(line)
            while not _input_queue.empty():
                time.sleep(0.270)


_input_thread = Thread(target=_stdin_reader)

#Multithreading input from stdin
def nonblock_stdin_read():
    global _is_inited
    if _is_inited == False:
        _is_inited = True
        _input_thread.daemon = True
        _input_thread.start()

    if _input_queue.empty():
        return None
    return _input_queue.get()
