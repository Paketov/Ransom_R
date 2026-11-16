

CURRENT_DIR         := $(shell pwd)
CC                  := gcc $(COMPILE_FLAGS)
rwildcard           = $(wildcard $1$2) $(foreach d,$(wildcard $1*),$(call rwildcard,$d/,$2))

CFLAGS              :=
LDLIBS              :=

#for debug run: make all DEBUG=sdfsf
#for compile x86 run: sudo apt-get install gcc-multilib

ifdef DEBUG
CFLAGS 				:= -O0 -g
else
CFLAGS 				:= -O3 -fomit-frame-pointer -fdata-sections -ffunction-sections -Wl,--gc-sections
endif

CFLAGS              := $(CFLAGS) -static -w -DMAILXBUILD -DSMTP_OPENSSL -lssl -lcrypto -lpthread -ldl -lrt -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -fpermissive  -fno-stack-protector
LDFLAGS             := -static -fPIC -fvisibility=hidden -fvisibility-inlines-hidden -L../Linux/Obj -fpermissive -fno-stack-protector

LDLIBS              := $(LDLIBS) -lpthread -ldl -lrt
PROGRAM             := mailx
SOURCE_DIR          := ..
INCLUDE_DIRS        := ..
OBJECT_DIR          := Obj




SOURCE_SUBDIRS      := $(sort $(dir $(call rwildcard,$(SOURCE_DIR)/,*.c) $(call rwildcard,$(SOURCE_DIR)/,*.cpp)))
INCLUDE_SUBDIRS     := $(sort $(dir $(call rwildcard,$(INCLUDE_DIRS)/,*)))

SOURCES             := $(sort $(call rwildcard,$(SOURCE_DIR)/,*.c) $(call rwildcard,$(SOURCE_DIR)/,*.cpp))

OBJECTS_SUBDIRS     := $(sort $(dir $(SOURCES)))
OBJECTS_SUBDIRS     := $(OBJECTS_SUBDIRS:$(SOURCE_DIR)%=%)
OBJECTS_SUBDIRS     := $(addprefix $(OBJECT_DIR),$(OBJECTS_SUBDIRS))

OBJECTS             := $(SOURCES:$(SOURCE_DIR)%=%)
OBJECTS             := $(addprefix $(OBJECT_DIR),$(OBJECTS))

OBJECTS             := $(OBJECTS:%.cpp=%.o)
OBJECTS             := $(OBJECTS:%.c=%.o)



all : $(PROGRAM)

$(PROGRAM) :
	@echo " Compile module"
	@$(CC) $(SOURCE_DIR)/*.c $(addprefix -I, $(INCLUDE_SUBDIRS)) -o $(PROGRAM) $(CFLAGS)
	@strip $(PROGRAM) -S --strip-unneeded --remove-section=.note.gnu.gold-version --remove-section=.comment --remove-section=.note --remove-section=.note.gnu.build-id --remove-section=.note.ABI-tag --remove-section=.jcr --remove-section=.got.plt --remove-section=.eh_frame --remove-section=.eh_frame_ptr --remove-section=.eh_frame_hdr
	
obj_dirs :
	@echo " Create object subdirs"
	@mkdir -p $(OBJECTS_SUBDIRS)

$(OBJECT_DIR)/%.o: $(SOURCE_DIR)/%.cpp
	@echo " Compile " $<
	@$(CC) -o $@ -c $< $(CFLAGS) $(addprefix -I, $(INCLUDE_SUBDIRS))

$(OBJECT_DIR)/%.o: $(SOURCE_DIR)/%.c
	@echo " Compile " $<
	@$(CC) -o $@ -c $< $(CFLAGS) $(addprefix -I, $(INCLUDE_SUBDIRS))

clear :
	@echo " Remove object subdirs" $(OBJECTS_SUBDIRS) " remove module" $(PROGRAM)
	@rm -rf $(OBJECTS_SUBDIRS) $(PROGRAM)


include $(wildcard $(addsuffix /*.d, $(OBJECTS_SUBDIRS)))

