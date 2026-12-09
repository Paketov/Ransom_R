#pragma once

/*
* TELNET/SSH brutforce tools
* Solodov A. N. (hotSAN, SANshine)
* 2025
*/


#include "telnet.h"

#ifdef __cplusplus
extern "C" {
#endif
#pragma pack(push)
#pragma pack(1)

	typedef enum cmd_type {
		CMD_PROGRAMM,
		CMD_SEND_FILE, //use echo for send file
		CMD_COMMAND,
		CMD_GET_ARCH,
		CMD_IF,
		CMD_ELSE,
		CMD_ELSEIF,
		CMD_END_IF,
		CMD_WRITE,
		CMD_LABEL,
		CMD_GOTO,
		CMD_EXIT,
		CMD_SET,
		CMD_LRECV,
		CMD_MLTSES, //Max Live Time Session
		CMD_SYNCH,	//Synchronization enter commands
		CMD_WAIT,
		CMD_CTRL_C
	}cmd_type;

	typedef struct cmd_file_or_programm_t {
		cmd_type type;
		union {
			struct {
				char* val;
				int len;
			} command;
			struct {
				char* local_src_file;
				char* remote_dst_file;
			} send_file;
			struct {
				char* path;
				char* args;
			} run_local_programm;
			struct {
				char* var_name;
				char* remote_binary;
			} arch;

			struct {
				char* cond;//condition string for send on remote machine
			} if_cond;

			struct {
				char* val;
				int len;
			} write;

			struct {
				char* print_str;
				int len;
			} exit;

			struct {
				char* dst;
				char* src;
			} set;

			struct {
				unsigned int wait_sec;
			} lrecv;

			struct {
				unsigned int wait_sec;
			} mltses;

			struct {
				unsigned int wait_millisec;
			} wait;

			struct {
				char* val;
			} label;

			struct {
				char* val;
			} goto_label;
		};


	} cmd_file_or_programm_t;

#pragma pack(pop)

	extern cmd_handlers_t cmd_handlers;

	extern cmd_file_or_programm_t** cmds;
	extern int count_cmds;

	//extern long long write_cmd_wait_millisec;



	int cmd_read_command_file(char* path_to_cmd_file, char* cmd_string);

	int read_file_path_from_string(char* in_string, int len, char** begin, char**end);

#ifdef __cplusplus
}
#endif