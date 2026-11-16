#!/bin/bash

FLAGS=""

cur_script_dir="$(dirname "$(realpath "$0")")"
SOURCE_DIR=$cur_script_dir/..

# Cross compiler toolchains
export PATH=$PATH:/etc/xcompile/armv4l/bin
export PATH=$PATH:/etc/xcompile/armv5l/bin
export PATH=$PATH:/etc/xcompile/armv6l/bin
export PATH=$PATH:/etc/xcompile/i586/bin
export PATH=$PATH:/etc/xcompile/m68k/bin
export PATH=$PATH:/etc/xcompile/mips/bin
export PATH=$PATH:/etc/xcompile/mipsel/bin
export PATH=$PATH:/etc/xcompile/powerpc/bin
export PATH=$PATH:/etc/xcompile/powerpc-440fp/bin
export PATH=$PATH:/etc/xcompile/sh4/bin
export PATH=$PATH:/etc/xcompile/sparc/bin

#function compile_bot {
#    echo "Build for $1"
#    "$1-gcc" -std=c99 $3 $SOURCE_DIR/*.c -Os -rdynamic -w -DLPROXYBUILD -D $1 -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -fpermissive  -fno-stack-protector -fomit-frame-pointer -fdata-sections -ffunction-sections  -Wl,--gc-sections -o $cur_script_dir/bin/$2
#    "$1-strip" $cur_script_dir/bin/"$2" -S --strip-unneeded --remove-section=.note.gnu.gold-version --remove-section=.comment --remove-section=.note --remove-section=.note.gnu.build-id --remove-section=.note.ABI-tag --remove-section=.jcr --remove-section=.got.plt --remove-section=.eh_frame --remove-section=.eh_frame_ptr --remove-section=.eh_frame_hdr
#}

function compile_bot {
	echo "Build for $1"
	"$1-gcc" -Os -DLPROXYBUILD -D $1 -Wl,--gc-sections -fdata-sections -ffunction-sections -e __start -nostartfiles -static $SOURCE_DIR/main.c -o $cur_script_dir/bin/$2
	"$1-strip" -S --strip-unneeded --remove-section=.note.gnu.gold-version --remove-section=.comment --remove-section=.note --remove-section=.note.gnu.build-id --remove-section=.note.ABI-tag --remove-section=.jcr --remove-section=.got.plt --remove-section=.eh_frame --remove-section=.eh_frame_ptr --remove-section=.eh_frame_hdr "$cur_script_dir/bin/$2"
}



mkdir $cur_script_dir/bin

compile_bot i586 lproxy.x86 "$FLAGS -static -e main -nostartfiles"
compile_bot mips lproxy.mips "$FLAGS -static -e main -nostartfiles"
compile_bot mipsel lproxy.mipsel "$FLAGS -static -e main -nostartfiles"
compile_bot armv4l lproxy.armv4l "$FLAGS -static -e main -nostartfiles"
compile_bot armv5l lproxy.armv5l "$FLAGS -static -e main -nostartfiles"
compile_bot armv6l lproxy.armv7l "$FLAGS -static -e main -nostartfiles"
compile_bot powerpc lproxy.powerpc "$FLAGS -static -e main -nostartfiles"
compile_bot sparc lproxy.sparc "$FLAGS -static -e main -nostartfiles"
compile_bot m68k lproxy.m68k "$FLAGS -static -e main -nostartfiles"
compile_bot sh4 lproxy.sh4 "$FLAGS -static -e main -nostartfiles"

