
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable: 4996)

#if	defined(_WIN32)	|| defined(_WIN64)
# if  defined(_WINDOWS_) &&	!defined(_WINSOCK2API_)
#  error "Must stay	before windows.h!"
# endif
# include <winsock2.h>
# include <ws2tcpip.h>
# include <ws2def.h>
# include <ws2ipdef.h>
# include <wchar.h>

#define	gai_strerror gai_strerrorA



#define	SHUT_RD	   SD_RECEIVE
#define	SHUT_WR	   SD_SEND
#define	SHUT_RDWR  SD_BOTH

# pragma comment(lib, "Ws2_32.lib")
# pragma comment(lib, "Mswsock.lib")


# ifndef WSA_VERSION
#  define WSA_VERSION MAKEWORD(2, 2)
# endif

# include <io.h>
# include <errno.h>


static LPWSADATA __init_wsa() {
	static WSADATA wd;
	WSAStartup(WSA_VERSION, &wd);
	return &wd;
}

//static struct _wsa_data
//{
//	LPWSADATA wsa;
//	_wsa_data()
//	{
//		static WSADATA wd;
//		WSAStartup(WSA_VERSION, &wd);
//		wsa = &wd;
//	}
//	~_wsa_data()
//	{
//		WSACleanup();
//	}
//} wsa_data;

#define poll WSAPoll

#define	MSG_NOSIGNAL 0

int sock_switch_non_block(int fd, int is_non_block) {
	u_long non_blocking = is_non_block;
	if (ioctlsocket(fd, FIONBIO, &non_blocking) == -1) {
		return -1;
	}
	return 0;
}

int sock_is_would_block() {
	switch (GetLastError()) {
	case ERROR_IO_PENDING:
	case WSAEWOULDBLOCK:
		return 1;
	}
	return 0;
}

#else
# include <stdio.h>
# include <sys/types.h>
# include <sys/socket.h>
# include <netinet/in.h>
# include <arpa/inet.h>
# include <netdb.h>
# include <unistd.h>
# include <poll.h>
# include <sys/ioctl.h>
# include <fcntl.h>
# include <unistd.h>
# include <sys/wait.h>
# include <netinet/tcp.h> //Provides declarations for tcp header
# include <netinet/ip.h>  //Provides declarations for ip header
# include <sys/eventfd.h>
# include <poll.h>
# include <errno.h>
# define closesocket(socket)  close(socket)

int sock_switch_non_block(int fd, int is_non_block) {
	int fl = fcntl(fd, F_GETFL, 0);
	if (fcntl(fd, F_SETFL, (is_non_block) ? (fl | O_NONBLOCK) : (fl & ~O_NONBLOCK)) == -1)
		return -1;
	return 0;
}

int sock_is_would_block() {
#  if defined(__sun__)
	return (uwsgi_is_again());
#  elif defined(EWOULDBLOCK) && defined(EAGAIN) && defined(EINPROGRESS)
	return ((errno == EWOULDBLOCK) || (errno == EAGAIN) || (errno == EINPROGRESS));
#  elif defined(EWOULDBLOCK) && defined(EINPROGRESS)
	return ((errno == EWOULDBLOCK) || (errno == EINPROGRESS));
#  elif defined(EAGAIN) && defined(EINPROGRESS)
	return ((errno == EAGAIN) || (errno == EINPROGRESS));
#  elif defined(EWOULDBLOCK) && defined(EAGAIN)
	return ((errno == EWOULDBLOCK) || (errno == EAGAIN));
#  else
	return (errno == EAGAIN);
#  endif
}

#endif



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



#include "lproxy_client.h"

void __init_lproxy() {
#if	defined(_WIN32)	|| defined(_WIN64)
	__init_wsa();
#endif
}

static uint32_t data_decrypt_encrypt(const void* Source, void* Dest, uint32_t Size, uint32_t _Seed);
static uint32_t data_decrypt_skip(uint32_t Size, uint32_t _Seed);

lproxy_conn_t* lproxy_connect(
	const char* proxy_addr,
	const char* proxy_port,
	const char* dest_host_addr,
	const char* dest_host_port,
	int is_non_block,
	long connect_wait_sec
) {
	int res;
	int s = -1;
	struct addrinfo hi = { 0 }, *ah = NULL, *i;
	hi.ai_family = AF_UNSPEC;
	hi.ai_socktype = SOCK_STREAM; // SOCK_STREAM;
	hi.ai_protocol = IPPROTO_TCP; // IPPROTO_TCP;
	hi.ai_flags = 0;//AI_ALL;


	if ((res = getaddrinfo(proxy_addr, proxy_port, &hi, &ah)) != 0) {
		return NULL;
	}

	for (i = ah; i != NULL; i = i->ai_next) {
		if ((s = socket(i->ai_family, i->ai_socktype, i->ai_protocol)) == -1)
			continue;
		if (is_non_block)
			sock_switch_non_block(s, 1);
		if (
			(
				(connect_wait_sec > 0)? 
				connect_wait_timeout(s, i->ai_addr, i->ai_addrlen, connect_wait_sec):
				connect(s, i->ai_addr, i->ai_addrlen)
			)!= -1)
			break;
		if (is_non_block && sock_is_would_block())
			break;
		closesocket(s);
	}
		
	if (i == NULL) {
		if (ah != NULL)
			freeaddrinfo(ah);
		return NULL;
	}
	if (ah != NULL)
		freeaddrinfo(ah);
	sock_switch_non_block(s, (is_non_block) ? 1: 0);
	lproxy_conn_t* conn = malloc(sizeof(lproxy_conn_t));
	memset(conn, 0, sizeof(lproxy_conn_t));

	conn->fd = s;
	conn->state = CS_CONNECTING_TO_PROXY;
	conn->in_seed = rand() * rand() + rand();

	lproxy_in_sign_t* sign = (lproxy_in_sign_t*)conn->outbuf;

	if ((res = getaddrinfo(dest_host_addr, dest_host_port, &hi, &ah)) != 0) {
		free(conn);
		closesocket(s);
		return NULL;
	}
	if (ah == NULL) {
		free(conn);
		closesocket(s);
		return NULL;
	}
	for (i = ah; i != NULL; i = i->ai_next) {
		memcpy(&sign->encr_val.dest_addr, i->ai_addr, i->ai_addrlen);
		break;
	}
	freeaddrinfo(ah);

	*((uint32_t*)sign->encr_val.serv_sign) = *((uint32_t*)"prx");

	sign->obf_init = htonl(conn->in_seed);

	conn->in_seed = data_decrypt_encrypt(&conn->in_seed, &conn->out_seed, sizeof(conn->out_seed), conn->in_seed);
	conn->in_seed = data_decrypt_encrypt(
		conn->outbuf + sizeof(uint32_t),
		conn->outbuf + sizeof(uint32_t),
		sizeof(sign->encr_val),
		conn->in_seed
	);

	conn->outbuf_sz += sizeof(lproxy_in_sign_t);

	lproxy_init(conn);
	return conn;
}

lproxy_conn_t* lproxy_connect_by_addr(
	const lproxy_conn_addr_t* proxy_addr,
	const lproxy_conn_addr_t* dest_host_addr,
	int is_non_block,
	long connect_wait_sec
) {
	int res;
	int s = -1;

	s = socket(proxy_addr->inet4.sin_family, SOCK_STREAM, 0);
	if (s == -1)
		return NULL;
	if (is_non_block)
		sock_switch_non_block(s, 1);
	if (
		(
			(connect_wait_sec > 0) ?
			connect_wait_timeout(s, (struct sockaddr*)proxy_addr, (proxy_addr->inet4.sin_family == AF_INET) ? sizeof(proxy_addr->inet4) : sizeof(proxy_addr->inet6), connect_wait_sec) :
			connect(s, (struct sockaddr*)proxy_addr, (proxy_addr->inet4.sin_family == AF_INET) ? sizeof(proxy_addr->inet4) : sizeof(proxy_addr->inet6))
		) == -1
	) {
		if (!(is_non_block && sock_is_would_block()))
			return NULL;
	}
	sock_switch_non_block(s, (is_non_block) ? 1 : 0);
	//if (connect(s, (struct sockaddr*)proxy_addr, (proxy_addr->inet4.sin_family == AF_INET) ? sizeof(proxy_addr->inet4) : sizeof(proxy_addr->inet6)) == -1) {
	//	if (!(is_non_block && sock_is_would_block()))
	//		return NULL;
	//}

	lproxy_conn_t* conn = malloc(sizeof(lproxy_conn_t));
	memset(conn, 0, sizeof(lproxy_conn_t));

	conn->fd = s;
	conn->state = CS_CONNECTING_TO_PROXY;
	conn->in_seed = rand() * rand() + rand();

	lproxy_in_sign_t* sign = (lproxy_in_sign_t*)conn->outbuf;
	memcpy(&sign->encr_val.dest_addr, dest_host_addr, (proxy_addr->inet4.sin_family == AF_INET) ? sizeof(proxy_addr->inet4) : sizeof(proxy_addr->inet6));
	*((uint32_t*)sign->encr_val.serv_sign) = *((uint32_t*)"prx");

	sign->obf_init = htonl(conn->in_seed);

	conn->in_seed = data_decrypt_encrypt(&conn->in_seed, &conn->out_seed, sizeof(conn->out_seed), conn->in_seed);
	conn->in_seed = data_decrypt_encrypt(
		conn->outbuf + sizeof(uint32_t),
		conn->outbuf + sizeof(uint32_t),
		sizeof(sign->encr_val),
		conn->in_seed
	);

	conn->outbuf_sz += sizeof(lproxy_in_sign_t);

	lproxy_init(conn);
	return conn;
}

int lproxy_recv(lproxy_conn_t* conn, void* dest_buf, int size_dest_buf) {
	if (lproxy_init(conn) == -1) {
		errno = EAGAIN;
		return -1;
	}

	int readed = recv(conn->fd, dest_buf, size_dest_buf, 0);
	if (readed == -1)
		return -1;
	conn->out_seed = data_decrypt_encrypt(dest_buf, dest_buf, readed, conn->out_seed);
	return readed;
}

int lproxy_send(lproxy_conn_t* conn, const void* src_buf, int size_src_buf) {
	if (lproxy_init(conn) == -1) {
		errno = EAGAIN;
		return -1;
	}
	char buf[2048];
	char* buf2 = buf;
	if (size_src_buf > sizeof(buf))
		buf2 = malloc(size_src_buf);

	uint32_t in_seed = data_decrypt_encrypt(src_buf, buf2, size_src_buf, conn->in_seed);
	int written = send(conn->fd, buf2, size_src_buf, 0);
	if (written == -1)
		goto lbl_out;
	if (written == size_src_buf)
		conn->in_seed = in_seed;
	else
		conn->in_seed = data_decrypt_skip(written, conn->in_seed);
lbl_out:
	if (buf2 != buf)
		free(buf2);
	return written;
}

void lproxy_close(lproxy_conn_t* conn) {
	if (conn->fd != -1)
		closesocket(conn->fd);
	free(conn);
}

int lproxy_init(lproxy_conn_t* conn) {
	if (conn->state == CS_CONNECTING_TO_PROXY) {
		int written = send(conn->fd, conn->outbuf, conn->outbuf_sz, 0);
		if (written > 0) {
			conn->outbuf_sz -= written;
			memmove(conn->outbuf, conn->outbuf + written, conn->outbuf_sz);
			if (conn->outbuf_sz == 0)
				conn->state = CS_CONNECTING;
			else
				return -1;
		}
		else {
			return -1;
		}
	}
	if (conn->state == CS_CONNECTING) {
		int readed = recv(conn->fd, conn->inbuf + conn->inbuf_sz, sizeof(uint32_t) - conn->inbuf_sz, 0);
		if (readed > 0) {
			conn->inbuf_sz += readed;
			if (conn->inbuf_sz >= sizeof(uint32_t)) {
				conn->out_seed = data_decrypt_encrypt(conn->inbuf, conn->inbuf, sizeof(uint32_t), conn->out_seed);
				conn->err = htonl(*(uint32_t*)conn->inbuf);
				conn->inbuf_sz = 0;
				conn->state = CS_DATA_EXCHG;
			}
			else
				return -1;
		}
		else {
			return -1;
		}
	}
	return 0;
}

static uint32_t data_decrypt_encrypt(const void* Source, void* Dest, uint32_t Size, uint32_t _Seed) {
	register const uint8_t* v = (uint8_t*)Source;
	register uint8_t* d = (uint8_t*)Dest;
	register uint32_t i = 0;
	register uint32_t Seed = _Seed;

	for (; i < Size; i++) {
		d[i] = v[i] ^ (((Seed = Seed * 214013UL + 2531011UL) >> 16) & 0xff);
	}
	return Seed;
}


static uint32_t data_decrypt_skip(uint32_t Size, uint32_t _Seed) {
	register uint32_t i = 0;
	register uint32_t Seed = _Seed;
	for (; i < Size; i++) {
		Seed = Seed * 214013UL + 2531011UL;
	}
	return Seed;
}

int connect_wait_timeout(int s, const struct sockaddr* name, int namelen, long wait_sec) {
	fd_set writefds, errfds;
	struct timeval timeout;
	int res, opt;


	sock_switch_non_block(s, 1);

	if ((res = connect(s, name, namelen)) < 0) {
		if (sock_is_would_block()) {
			FD_ZERO(&writefds);
			FD_ZERO(&errfds);
			FD_SET(s, &writefds);
			FD_SET(s, &errfds);
			timeout.tv_sec = wait_sec;
			timeout.tv_usec = 0;
			res = select(s + 1, NULL, &writefds, &errfds, &timeout);
			if (FD_ISSET(s, &errfds))
				res = 0;
		}
	} else {
		res = 1;
	}
	sock_switch_non_block(s, 0);

	if (res < 1)
		return -1;

	socklen_t len = sizeof(opt);
	if (getsockopt(s, SOL_SOCKET, SO_ERROR, &opt, &len) < 0) {
		return -1;
	}
	return opt ? -1 : 0;
}
