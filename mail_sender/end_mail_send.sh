#!/bin/sh

cur_script_dir="$(dirname "$(realpath "$0")")"
cur_script="$(realpath "$0")"

python "$cur_script_dir/python/end_mail_send.py"
