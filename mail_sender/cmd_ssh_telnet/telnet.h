#pragma once

#include <stdint.h>
#include "utils.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SCANNER_RDBUF_SIZE  8192
#define SCANNER_WRBUF_SIZE  8192

#define INET_ADDR(o1,o2,o3,o4) (htonl((o1 << 24) | (o2 << 16) | (o3 << 8) | (o4 << 0)))



	typedef enum connstate_t {
		SC_CLOSED,
		SC_CONNECTING,
		SC_HANDLE_IACS,
		SC_WAITING_USERNAME,
		SC_WAITING_PASSWORD,
		SC_WAITING_PASSWD_RESP,
		SC_WAITING_ENABLE_RESP,
		SC_WAITING_SYSTEM_RESP,
		SC_WAITING_SHELL_RESP,
		SC_WAITING_SH_RESP,
		SC_WAITING_TOKEN_RESP
	} connstate_t;

#pragma pack(push)
#pragma pack(1)

	typedef struct cmd_arg_t {
		char* name;
		char* val;
	} cmd_arg_t;

	typedef struct scanner_connection {
		int fd;
		time_t start_work;
		time_t last_recv;
		unsigned int last_recv_wait_time;
		unsigned int max_live_time_ses;
		connstate_t state;
		union {
			struct sockaddr_in addr4;
			struct sockaddr_in6 addr6;
		};
		char* hostname;
		char* login;
		char* pass;
		int rdbuf_pos;
		int wrbuf_sz;
		char rdbuf[SCANNER_RDBUF_SIZE];
		char wrbuf[SCANNER_WRBUF_SIZE];
		uint16_t tries;
		unsigned int id;
		cmd_arg_t* args;
		int args_count;
		int is_complited;
		char* id_by_user;
		void* user_data_for_handlers;
		void* cmd_handlers;
		void* ssh_data;
	} scanner_connection;


	typedef struct cmd_handlers_t {
		int(*open_handler)(scanner_connection* conn);
		int(*write_handler)(scanner_connection* conn, void const*  _Buf, unsigned int _MaxCharCount);
		int(*read_handler)(scanner_connection* conn, void* _DstBuf, unsigned int _MaxCharCount);
		int(*close_handler)(scanner_connection* conn);
	}cmd_handlers_t;



	typedef struct cmd_task {
		union {
			struct sockaddr_in addr4;
			struct sockaddr_in6 addr6;
		};

		int count_ports;
		uint16_t* ports;
		char* hostname;
		char* login;
		char* pass;
		int args_count;
		cmd_arg_t* args;
		unsigned int id;
		char* id_by_user;
	} cmd_task;

#pragma pack(pop)

#define conn_write_to_buf(conn, src, src_size) do{ \
					unsigned int sz = (src_size);\
					if(((conn)->wrbuf_sz + (sz)) < sizeof((conn)->wrbuf)) { \
					memcpy((conn)->wrbuf + (conn)->wrbuf_sz, (src), (sz)); \
					(conn)->wrbuf_sz += (sz);} }while(0)

#define conn_flush_buf(conn) conn_write((conn), NULL, 0)

#define conn_is_ssh(conn) ((conn)->ssh_data != NULL)

#define cmd_args_set(dest_args, count, var_name, var_new_val) do{\
	int ___i = 0; \
	for (; ___i < (count); ___i++) { \
		if (strcmp((dest_args)[___i].name, (var_name)) == 0) { \
			fastalloc_strfree16((dest_args)[___i].val); \
			(dest_args)[___i].val = fastalloc_strdup16(var_new_val); \
			break; \
		} \
	} \
	if (___i >= (count)) { \
		(dest_args) = fastalloc_realloc16((count) * sizeof(cmd_arg_t), (dest_args), ((count)+1) * sizeof(cmd_arg_t)); \
		(dest_args)[count].name = fastalloc_strdup16(var_name); \
		(dest_args)[count].val = fastalloc_strdup16(var_new_val); \
		(count)++; \
	} \
} while(0)


	cmd_task* new_cmd_task();
	void delete_cmd_task(cmd_task* bt);
	int telnet_ssh_main_loop();
	int conn_write(scanner_connection* conn, const void* buf, int len);
	extern int max_conn_count;

	void delete_cmd_args(cmd_arg_t* args, int count_args);
	cmd_arg_t* dup_cmd_args(cmd_arg_t* src_args, int count_args);

#ifdef __cplusplus
}
#endif