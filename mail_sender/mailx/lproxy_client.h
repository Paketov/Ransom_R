#pragma once

#include <stdint.h>

#if	defined(_WIN32)	|| defined(_WIN64)
# if  defined(_WINDOWS_) &&	!defined(_WINSOCK2API_)
#  error "Must stay	before windows.h!"
# endif
# include <winsock2.h>
# include <ws2tcpip.h>
# include <ws2def.h>
# include <ws2ipdef.h>
# include <wchar.h>
#else
# include <sys/socket.h>
# include <netinet/in.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define RDBUF_SIZE  8192
#define WRBUF_SIZE  8192



#pragma pack(push)
#pragma pack(1)


	typedef union lproxy_conn_addr_t {
		//struct sockaddr         addr;
		struct sockaddr_in      inet4;
		struct sockaddr_in6     inet6;
	} lproxy_conn_addr_t;


	typedef enum lproxy_connstate_t {
		CS_CONNECTING_TO_PROXY,
		CS_CONNECTING,
		CS_DATA_EXCHG,
		CS_CLOSE
	} lproxy_connstate_t;



	typedef struct lproxy_in_sign_t {
		uint32_t obf_init;
		struct {
			char serv_sign[4];
			lproxy_conn_addr_t dest_addr;
		} encr_val;
	} lproxy_in_sign_t;


	typedef struct lproxy_conn_t {
		int fd;
		lproxy_connstate_t state;

		uint32_t err;
		uint32_t in_seed;
		uint32_t out_seed;

		int inbuf_sz;
		int outbuf_sz;
		char inbuf[32];
		char outbuf[sizeof(lproxy_in_sign_t) + 32];
	} lproxy_conn_t;

#pragma pack(pop)

	void __init_lproxy();

	lproxy_conn_t* lproxy_connect(
		const char* proxy_addr,
		const char* proxy_port,
		const char* dest_host_addr,
		const char* dest_host_port,
		int is_non_block,
		long connect_wait_sec
	);

	lproxy_conn_t* lproxy_connect_by_addr(
		const lproxy_conn_addr_t* proxy_addr,
		const lproxy_conn_addr_t* dest_host_addr,
		int is_non_block,
		long connect_wait_sec
	);

	int lproxy_init(lproxy_conn_t* conn);
	int lproxy_recv(lproxy_conn_t* conn, void* dest_buf, int size_dest_buf);
	int lproxy_send(lproxy_conn_t* conn, const void* src_buf, int size_src_buf);
	void lproxy_close(lproxy_conn_t* conn);


	int sock_switch_non_block(int fd, int is_non_block);
	int sock_is_would_block();
	int connect_wait_timeout(int s, const struct sockaddr* name, int namelen, long wait_sec);

#ifdef __cplusplus
}
#endif

