##get remote side processor arch

#lrecv 30
#mltses 700


export a=$(uname -m)

#set $march 0

#if [ $a = "x86_64" ] || [ $a = "i686" ] || [ $a = "i386" ] || [ $a = "x86" ]
	#set $march x86
#elseif [ $a = "armv6l" ] || [ $a = "armv7l" ] || [ $a = "armv8l" ] || [ $a = "aarch64" ]
	#set $march armv7l
#elseif [ $a = "armv4l" ] || [ $a = "armv5l" ]
	#set $march armv4l
#elseif [ $a = "mips" ]
	#set $march mips
#elseif [ $a = "mipsel" ]
	#set $march mipsel
#else
	#if [ -x /bin ]
		#arch $march /bin/echo
		#synch
	#elseif [ -x /system/bin ]
		#arch $march /system/bin/echo
		#synch
	#else
		#set $march "none"
	#endif
#endif

