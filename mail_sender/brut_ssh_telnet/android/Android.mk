
LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)

LOCAL_CFLAGS := -w -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -fexceptions -fpermissive -fno-stack-protector

ifdef DEBUG
LOCAL_CFLAGS := $(LOCAL_CFLAGS) -O0 -g
else
LOCAL_CFLAGS := $(LOCAL_CFLAGS) -O3
endif

LOCAL_LDFLAGS := -rdynamic -fvisibility=hidden -fvisibility-inlines-hidden
LOCAL_MODULE := brut_ssh_telnet
LOCAL_SHARED_LIBRARIES := 

LOCAL_SRC_FILES     := ../utils.c ../telnet.c ../ssh.c ../main.c
LOCAL_C_INCLUDES    := ../


include $(BUILD_EXECUTABLE)
