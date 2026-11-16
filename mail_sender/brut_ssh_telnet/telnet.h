#pragma once

#include <stdint.h>


#ifdef __cplusplus
extern "C" {
#endif

#define SCANNER_RDBUF_SIZE  256
#define SCANNER_WRBUF_SIZE  256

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

	typedef struct scanner_auth {
		char *username;
		char *password;
		uint8_t username_len, password_len;
	} scanner_auth;

	typedef struct scanner_connection {
		int index_auth;
		int index_end_auth;
		int index_last_auth;
		int fd;
		time_t start_work;
		time_t last_recv;
		connstate_t state;
		union {
			struct sockaddr_in addr4;
			struct sockaddr_in6 addr6;
		};
		char* hostname;
		int rdbuf_pos;
		int wrbuf_sz;
		char rdbuf[SCANNER_RDBUF_SIZE];
		char wrbuf[SCANNER_WRBUF_SIZE];
		uint16_t tries;
		unsigned int id;
		char* id_by_user;
		void* ssh_data;
	} scanner_connection;

	typedef struct brut_task {
		union {
			struct sockaddr_in addr4;
			struct sockaddr_in6 addr6;
		};

		int count_ports;
		uint16_t* ports;
		char* hostname;
		unsigned int id;
		char* id_by_user;
	} brut_task;

#pragma pack(pop)

#define conn_write_to_buf(conn, src, src_size) do{ \
					unsigned int sz = (src_size);\
					if(((conn)->wrbuf_sz + (sz)) < sizeof((conn)->wrbuf)) { \
					memcpy((conn)->wrbuf + (conn)->wrbuf_sz, (src), (sz)); \
					(conn)->wrbuf_sz += (sz);} }while(0)

#define conn_flush_buf(conn) conn_write((conn), NULL, 0)

	brut_task* new_brut_task();
	void delete_brut_task(brut_task* bt);
	int telnet_ssh_main_loop();
	int conn_write(scanner_connection* conn, const void* buf, int len);
	extern int max_conn_count;
	extern int telnet_count_conn_on_each_host;
	extern int ssh_count_conn_on_each_host;

#ifdef __cplusplus
}
#endif