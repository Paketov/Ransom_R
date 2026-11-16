/*
	lproxy - ligthweigth proxy with obfuscating traffic
*/



#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable: 4996)

//#if	defined(_WIN32)	|| defined(_WIN64)
//# if  defined(_WINDOWS_) &&	!defined(_WINSOCK2API_)
//#  error "Must stay	before windows.h!"
//# endif
//# include <winsock2.h>
//# include <ws2tcpip.h>
//# include <ws2def.h>
//# include <ws2ipdef.h>
//# include <wchar.h>
//
//#define	gai_strerror gai_strerrorA
//
//
//
//#define	SHUT_RD	   SD_RECEIVE
//#define	SHUT_WR	   SD_SEND
//#define	SHUT_RDWR  SD_BOTH
//
//# pragma comment(lib, "Ws2_32.lib")
//# pragma comment(lib, "Mswsock.lib")
//
//
//# ifndef WSA_VERSION
//#  define WSA_VERSION MAKEWORD(2, 2)
//# endif
//
//# include <io.h>
//
//static LPWSADATA __init_wsa() {
//	static WSADATA wd;
//	WSAStartup(WSA_VERSION, &wd);
//	return &wd;
//}
//
////static struct _wsa_data
////{
////	LPWSADATA wsa;
////	_wsa_data()
////	{
////		static WSADATA wd;
////		WSAStartup(WSA_VERSION, &wd);
////		wsa = &wd;
////	}
////	~_wsa_data()
////	{
////		WSACleanup();
////	}
////} wsa_data;
//
//#define poll WSAPoll
//
//#define	MSG_NOSIGNAL 0
//
//static int sock_switch_non_block(int fd, int is_non_block) {
//	u_long non_blocking = is_non_block;
//	if (ioctlsocket(fd, FIONBIO, &non_blocking) == -1) {
//		return -1;
//	}
//	return 0;
//}
//
//static int sock_is_would_block() {
//	switch (GetLastError()) {
//	case ERROR_IO_PENDING:
//	case WSAEWOULDBLOCK:
//		return 1;
//	}
//	return 0;
//}
//
//#else
//# include <stdio.h>
//# include <sys/types.h>
//# include <sys/socket.h>
//# include <netinet/in.h>
//# include <arpa/inet.h>
//# include <netdb.h>
//# include <unistd.h>
//# include <poll.h>
//# include <sys/ioctl.h>
//# include <fcntl.h>
//# include <unistd.h>
//# include <sys/wait.h>
//# include <netinet/tcp.h> //Provides declarations for tcp header
//# include <netinet/ip.h>  //Provides declarations for ip header
//# include <sys/eventfd.h>
//# include <poll.h>
//# define closesocket(socket)  close(socket)
//
//static int sock_switch_non_block(int fd, int is_non_block) {
//	int fl = fcntl(fd, F_GETFL, 0);
//	if (fcntl(fd, F_SETFL, (is_non_block) ? (fl | O_NONBLOCK) : (fl & ~O_NONBLOCK)) == -1)
//		return -1;
//	return 0;
//}
//
//static int sock_is_would_block() {
//#  if defined(__sun__)
//	return (uwsgi_is_again());
//#  elif defined(EWOULDBLOCK) && defined(EAGAIN) && defined(EINPROGRESS)
//	return ((errno == EWOULDBLOCK) || (errno == EAGAIN) || (errno == EINPROGRESS));
//#  elif defined(EWOULDBLOCK) && defined(EINPROGRESS)
//	return ((errno == EWOULDBLOCK) || (errno == EINPROGRESS));
//#  elif defined(EAGAIN) && defined(EINPROGRESS)
//	return ((errno == EAGAIN) || (errno == EINPROGRESS));
//#  elif defined(EWOULDBLOCK) && defined(EAGAIN)
//	return ((errno == EWOULDBLOCK) || (errno == EAGAIN));
//#  else
//	return (errno == EAGAIN);
//#  endif
//}
//
//#endif



#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include <stdint.h>
#include <signal.h>
#include <errno.h>




//#include "main.h"
#include "lproxy_client.h"




static int consume_iacs(lproxy_conn_t *conn, char* rdbuf, int rdbuf_size);

int main(int argc, char* argv[]) {
	lproxy_conn_t* conn, *conn2;


	srand(time(NULL));

#if defined(_WIN32) || defined(_WIN64)
	__init_lproxy();
#endif

	conn = lproxy_connect("192.168.1.156", "1083", "192.168.1.1", "23", 0, 0);
	conn2 = lproxy_connect("192.168.1.156", "1083", "192.168.1.1", "23", 0, 0);
	char buf[256];
	int readed, written;

	

	//readed = lproxy_recv(conn, buf, 256);
	//consume_iacs(conn, buf, readed);

	//readed = lproxy_recv(conn, buf, 256);

	//consume_iacs(conn, buf, readed);

	readed = lproxy_recv(conn, buf, 256);

	written = lproxy_send(conn, "login\r\n", strlen("login\r\n"));

	readed = lproxy_recv(conn, buf, 256);

	written = lproxy_send(conn, "password\r\n", strlen("password\r\n"));

	readed = lproxy_recv(conn, buf, 256);

	written = lproxy_send(conn, "uname -m\r\n", strlen("uname -m\r\n"));

	readed = lproxy_recv(conn, buf, 256);

	written = lproxy_send(conn, "exit\r\n", strlen("exit\r\n"));

	readed = lproxy_recv(conn, buf, 256);

	lproxy_close(conn);
	lproxy_close(conn2);

	int yy = 0;
	return 0;
}

static int can_consume(lproxy_conn_t *conn, char* rdbuf, int rdbuf_size, uint8_t *ptr, int amount) {
	uint8_t *end = ((uint8_t*)rdbuf) + rdbuf_size;
	return ptr + amount < end;
}

static int consume_iacs(lproxy_conn_t *conn, char* rdbuf, int rdbuf_size) {
	int consumed = 0;
	uint8_t *ptr = (uint8_t*)rdbuf;

	while (consumed < rdbuf_size) {
		int i;

		if (*ptr != 0xff) {
			break;
		}
		else if (*ptr == 0xff) {
			if (!can_consume(conn, rdbuf, rdbuf_size,  ptr, 1))
				break;
			if (ptr[1] == 0xff) {
				ptr += 2;
				consumed += 2;
				continue;
			}
			else if (ptr[1] == 0xfd) {
				static const uint8_t tmp1[3] = { 255, 251, 31 };
				static const uint8_t tmp2[9] = { 255, 250, 31, 0, 80/*width*/, 0, 24, 255, 240 };

				if (!can_consume(conn, rdbuf, rdbuf_size, ptr, 2))
					break;
				if (ptr[2] != 31)
					goto iac_wont;

				ptr += 3;
				consumed += 3;
				lproxy_send(conn, tmp1, 3);
				lproxy_send(conn, tmp2, 9);
				//conn_flush_buf(conn);
			}
			else {
			iac_wont:
				if (!can_consume(conn, rdbuf, rdbuf_size, ptr, 2))
					break;

				for (i = 0; i < 3; i++) {
					if (ptr[i] == 0xfd)
						ptr[i] = 0xfc;
					else if (ptr[i] == 0xfb)
						ptr[i] = 0xfd;
				}
				lproxy_send(conn, ptr, 3);
				//conn_flush_buf(conn);
				ptr += 3;
				consumed += 3;
			}
		}
	}
	//conn_flush_buf(conn);

	return consumed;
}
