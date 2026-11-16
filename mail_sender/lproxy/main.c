/*
	lproxy - ligthweigth proxy with obfuscating traffic
*/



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

static int ____windows_errno()
{
	// Translate win error to unix error
	switch (GetLastError())
	{
	case NO_ERROR:                          return 0;
	case ERROR_INVALID_OPERATION:           return EPERM;
	case ERROR_ALREADY_EXISTS:
	case ERROR_FILE_EXISTS:                 return EEXIST;
	case ERROR_BAD_EXE_FORMAT:              return ENOEXEC;
	case ERROR_INVALID_HANDLE:              return EBADF;
	case ERROR_WAIT_NO_CHILDREN:            return ECHILD;
	case ERROR_NOT_READY:
	case ERROR_MORE_DATA:
	case ERROR_ACTIVE_CONNECTIONS:
	case ERROR_MAX_THRDS_REACHED:
	case ERROR_NO_PROC_SLOTS:
	case ERROR_NO_SYSTEM_RESOURCES:         return EAGAIN;
	case ERROR_OUTOFMEMORY:
	case ERROR_NOT_ENOUGH_MEMORY:           return ENOMEM;
	case ERROR_CANNOT_MAKE:
	case ERROR_SHARING_VIOLATION:
	case ERROR_CURRENT_DIRECTORY:
	case ERROR_INVALID_ACCESS:
	case ERROR_LOCK_VIOLATION:
	case ERROR_LOCKED:
	case ERROR_NOACCESS:
	case ERROR_ACCESS_DENIED:               return EACCES;
	case ERROR_PROCESS_ABORTED:
	case ERROR_INVALID_ADDRESS:             return EFAULT;
	case ERROR_DIRECTORY:                   return ENOTDIR;
	case ERROR_DIR_NOT_EMPTY:               return ENOTEMPTY;
	case ERROR_INVALID_NAME:
	case ERROR_INVALID_PARAMETER:
	case ERROR_BAD_PIPE:
	case ERROR_BAD_USERNAME:
	case ERROR_INVALID_DATA:
	case ERROR_INVALID_SIGNAL_NUMBER:
	case ERROR_META_EXPANSION_TOO_LONG:
	case ERROR_NEGATIVE_SEEK:
	case ERROR_NO_TOKEN:
	case ERROR_THREAD_1_INACTIVE:
	case ERROR_BAD_ARGUMENTS:               return EINVAL;
	case ERROR_TOO_MANY_OPEN_FILES:         return ENFILE;
	case ERROR_DEVICE_IN_USE:
	case ERROR_BUSY:
	case ERROR_BUSY_DRIVE:
	case ERROR_CHILD_NOT_COMPLETE:
	case ERROR_PIPE_BUSY:
	case ERROR_PIPE_CONNECTED:
	case ERROR_SIGNAL_PENDING:
	case ERROR_OPEN_FILES:                  return EBUSY;
	case ERROR_HANDLE_DISK_FULL:
	case ERROR_END_OF_MEDIA:
	case ERROR_EOM_OVERFLOW:
	case ERROR_NO_DATA_DETECTED:
	case ERROR_DISK_FULL:                   return ENOSPC;
	case ERROR_WRITE_PROTECT:               return EROFS;
	case ERROR_BROKEN_PIPE:                 return EPIPE;
	case ERROR_BUFFER_OVERFLOW:
	case ERROR_FILENAME_EXCED_RANGE:        return ENAMETOOLONG;
	case ERROR_INVALID_FUNCTION:
	case ERROR_CALL_NOT_IMPLEMENTED:
	case ERROR_NOT_SUPPORTED:               return ENOSYS;
	case ERROR_BAD_UNIT:
	case ERROR_DEVICE_REMOVED:
	case ERROR_DEVICE_NOT_AVAILABLE:
	case ERROR_DEV_NOT_EXIST:
	case ERROR_INVALID_DRIVE:
	case ERROR_BAD_DEVICE:
	case ERROR_DEVICE_NOT_CONNECTED:        return ENODEV;
	case ERROR_FILE_NOT_FOUND:
	case ERROR_BAD_PATHNAME:
	case ERROR_MOD_NOT_FOUND:
	case ERROR_PATH_NOT_FOUND:              return ENOENT;
	case ERROR_IO_DEVICE:
	case ERROR_CRC:
	case ERROR_NO_SIGNAL_SENT:
	case ERROR_CANTOPEN:
	case ERROR_CANTREAD:
	case ERROR_CANTWRITE:
	case ERROR_OPEN_FAILED:
	case ERROR_READ_FAULT:
	case ERROR_WRITE_FAULT:
	case ERROR_SIGNAL_REFUSED:
	case ERROR_SEEK:                        return EIO;
	case ERROR_NOT_SAME_DEVICE:             return EXDEV;
	case ERROR_POSSIBLE_DEADLOCK:           return EDEADLOCK;
	case ERROR_INVALID_AT_INTERRUPT_TIME:   return EINTR;
	case ERROR_NO_MORE_SEARCH_HANDLES:      return EMFILE;
	case ERROR_HANDLE_EOF:                  return ENODATA;
	case ERROR_SHARING_BUFFER_EXCEEDED:     return ENOLCK;
	case ERROR_NOT_CONNECTED:               return ENOLINK;
	case ERROR_FILE_INVALID:                return ENXIO;
	case ERROR_ARITHMETIC_OVERFLOW:         return EOVERFLOW;
	case ERROR_SETMARK_DETECTED:
	case ERROR_BEGINNING_OF_MEDIA:          return ESPIPE;
#ifdef ENOTUNIQ
	case ERROR_DUP_NAME:                    return ENOTUNIQ;
#endif
#ifdef ENOSHARE
	case ERROR_BAD_NETPATH:                 return ENOSHARE;
	case ERROR_BAD_NET_NAME:                return ENOSHARE;
#endif
#ifdef ENONET
	case ERROR_REM_NOT_LIST:                return ENONET;
#endif
#ifdef ECOMM
	case ERROR_PIPE_NOT_CONNECTED:
	case ERROR_PIPE_LISTENING:              return ECOMM;
#endif
#ifdef ENMFILE
	case ERROR_NO_MORE_FILES:               return ENMFILE;
#endif

		//WsaErrors
	case WSAENOTEMPTY:                      return ENOTEMPTY;
#ifdef EADDRINUSE
	case WSAEADDRINUSE:                     return EADDRINUSE;
#endif
#ifdef EADDRNOTAVAIL
	case WSAEADDRNOTAVAIL:                  return EADDRNOTAVAIL;
#endif
#ifdef EAFNOSUPPORT
	case WSAEAFNOSUPPORT:                   return EAFNOSUPPORT;
#endif
#ifdef EALREADY
	case WSAEALREADY:                       return EALREADY;
#endif
	case WSAEBADF:                          return EBADF;
#ifdef ECONNABORTED
	case WSAECONNABORTED:                   return ECONNABORTED;
#endif
#ifdef ECONNREFUSED
	case WSAECONNREFUSED:                   return ECONNREFUSED;
#endif
#ifdef ECONNRESET
	case WSAECONNRESET:                     return ECONNRESET;
#endif
#ifdef EDESTADDRREQ
	case WSAEDESTADDRREQ:                   return EDESTADDRREQ;
#endif
	case WSAEFAULT:                         return EFAULT;
#ifdef EHOSTDOWN
	case WSAEHOSTDOWN:                      return EHOSTDOWN;
#endif
#ifdef EINPROGRESS
	case WSAEINPROGRESS:                    return EINPROGRESS;
#endif
	case WSAEINTR:                          return EINTR;
	case WSAEINVAL:                         return EINVAL;
#ifdef EISCONN
	case WSAEISCONN:                        return EISCONN;
#endif
#ifdef ELOOP
	case WSAELOOP:                          return ELOOP;
#endif
	case WSAEMFILE:                         return EMFILE;
#ifdef EMSGSIZE
	case WSAEMSGSIZE:                       return EMSGSIZE;
#endif
	case WSAENAMETOOLONG:                   return ENAMETOOLONG;
#ifdef ENETDOWN
	case WSAENETDOWN:                       return ENETDOWN;
#endif
#ifdef ENETRESET
	case WSAENETRESET:                      return ENETRESET;
#endif
#ifdef ENETUNREACH
	case WSAENETUNREACH:                    return ENETUNREACH;
#endif
#ifdef ENOBUFS
	case WSAENOBUFS:                        return ENOBUFS;
#endif
#ifdef ENOPROTOOPT
	case WSAENOPROTOOPT:                    return ENOPROTOOPT;
#endif
#ifdef ENOTCONN
	case WSAENOTCONN:                       return ENOTCONN;
#endif
	case WSANOTINITIALISED:                 return EAGAIN;
#ifdef ENOTSOCK
	case WSAENOTSOCK:                       return ENOTSOCK;
#endif
	case WSAEOPNOTSUPP:                     return EOPNOTSUPP;
#ifdef EPFNOSUPPORT
	case WSAEPFNOSUPPORT:                   return EPFNOSUPPORT;
#endif
#ifdef EPROTONOSUPPORT
	case WSAEPROTONOSUPPORT:                return EPROTONOSUPPORT;
#endif
#ifdef EPROTOTYPE
	case WSAEPROTOTYPE:                     return EPROTOTYPE;
#endif
#ifdef ESHUTDOWN
	case WSAESHUTDOWN:                      return ESHUTDOWN;
#endif
#ifdef ESOCKTNOSUPPORT
	case WSAESOCKTNOSUPPORT:                return ESOCKTNOSUPPORT;
#endif
#ifdef ETIMEDOUT
	case WSAETIMEDOUT:                      return ETIMEDOUT;
#endif

#ifdef ETOOMANYREFS
	case WSAETOOMANYREFS:                   return ETOOMANYREFS;
#endif
	case ERROR_IO_PENDING:
	case WSAEWOULDBLOCK:
#ifdef EWOULDBLOCK
		return EWOULDBLOCK;
#else
		return EAGAIN;
#endif
#ifdef EHOSTUNREACH
	case WSAEHOSTUNREACH:
	case WSAHOST_NOT_FOUND:                 return EHOSTUNREACH;
#endif
	case WSASYSNOTREADY:
	case WSATRY_AGAIN:                      return EAGAIN;
#ifdef DB_OPNOTSUP
	case WSAVERNOTSUPPORTED:                return DB_OPNOTSUP;
#endif
	case WSAEACCES:                         return EACCES;
#ifdef EREMOTE
	case WSAEREMOTE:                        return EREMOTE;
#endif
#ifdef ESTALE
	case WSAESTALE:                         return ESTALE;
#endif
#ifdef EDQUOT
	case WSAEDQUOT:                         return EDQUOT;
#endif
#ifdef EUSERS
	case WSAEUSERS:                         return EUSERS;
#endif
#ifdef EPROCLIM
	case WSAEPROCLIM:                       return EPROCLIM;
#endif
	}
	return EOTHER;
}

static int get_last_error() {
	return ____windows_errno();
}

static int sock_switch_non_block(int fd, int is_non_block) {
	u_long non_blocking = is_non_block;
	if (ioctlsocket(fd, FIONBIO, &non_blocking) == -1) {
		errno = ____windows_errno();
		return -1;
	}
	return 0;
}


#include <stdio.h>
#include <stdlib.h> 
#include <fcntl.h>

#define open _open
#define read _read
#define write _write
#define close _close

#else
# include <stdio.h>
# include <string.h>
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
//# include <sys/eventfd.h>
# include <poll.h>
# include <errno.h>
# include <sys/syscall.h>
# define __USE_MISC
# include <sys/mman.h>
//# define closesocket(socket)  close(socket)

#ifdef __ARM_EABI__
#define SCN(n) ((n) & 0xfffff)
#else
#define SCN(n) (n)
#endif

static int get_last_error() {
	return errno;
}

static int sock_switch_non_block(int fd, int is_non_block) {
	int fl = fcntl(fd, F_GETFL, 0);
	if (fcntl(fd, F_SETFL, (is_non_block) ? (fl | O_NONBLOCK) : (fl & ~O_NONBLOCK)) == -1)
		return -1;
	return 0;
}

static int xsocket(int domain, int type, int protocol) {
#if defined(__NR_socketcall)
	struct {
		int domain, type, protocol;
	} socketcall;
	socketcall.domain = domain;
	socketcall.type = type;
	socketcall.protocol = protocol;

	// 1 == SYS_SOCKET
	return syscall(SCN(SYS_socketcall), 1, &socketcall);
#else
	return syscall(SCN(SYS_socket), domain, type, protocol);
#endif
}

static int xconnect(int fd, struct sockaddr_in *addr, int len) {
#if defined(__NR_socketcall)
	struct {
		int fd;
		struct sockaddr_in *addr;
		int len;
	} socketcall;
	socketcall.fd = fd;
	socketcall.addr = addr;
	socketcall.len = len;
	// 3 == SYS_CONNECT
	return syscall(SCN(SYS_socketcall), 3, &socketcall);
#else
	return syscall(SCN(SYS_connect), fd, addr, len);
#endif
}

static int xread(int fd, void *buf, int len) {
	return syscall(SCN(SYS_read), fd, buf, len);
}

static int xwrite(int fd, void *buf, int len) {
	return syscall(SCN(SYS_write), fd, buf, len);
}

static int xopen(char *path, int flags, int other) {
	return syscall(SCN(SYS_open), path, flags, other);
}

static int xclose(int fd) {
	return syscall(SCN(SYS_close), fd);
}




static void* xmalloc(size_t size) {
	void* addr = mmap(NULL, size + sizeof(size_t), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS/*MAP_ANON*/, -1, 0);
	if (addr == MAP_FAILED) {
		//printf("mmap returned MAP_FAILED %s\n", strerror(errno));
		return NULL;
	}
	*((size_t*)addr) = size;
	return  ((size_t*)addr) + 1;
}

static void xfree(void* mem) {
	if (mem == NULL)
		return;
	void* block = (((size_t*)mem) - 1);
	size_t size = *((size_t*)block);
	munmap(block, size + sizeof(size_t));
	return;
}

static void* xrealloc(void* mem, size_t size) {
	if (mem == NULL)
		return xmalloc(size);
	if (size == 0) {
		xfree(mem);
		return NULL;
	}
	void* old_block = (((size_t*)mem) - 1);
	size_t old_size = *((size_t*)old_block);
	void* new_mem = xmalloc(size);
	if (new_mem == NULL)
		return NULL;
	memmove(new_mem, mem, (old_size > size) ? size : old_size);
	xfree(mem);
	return new_mem;
}

static void x_exit(int code) {
	syscall(SCN(SYS_exit), code);
}

static int xfork() {
	return syscall(SCN(SYS_fork));
}

static int xsetsid() {
	return syscall(SCN(SYS_setsid));
}

#define write xwrite
#define read xread
#define open xopen
#define close xclose

#define socket xsocket
#define connect xconnect
#define send(fd, buf, size, flag) xwrite((fd), (buf), (size))
#define recv(fd, buf, size, flag) xread((fd), (buf), (size))
#define closesocket xclose

#define malloc xmalloc
#define free xfree
#define realloc xrealloc

#define exit x_exit

#define fork xfork
#define setsid xsetsid

#define memcpy memmove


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
#include <fcntl.h>


#define RDBUF_SIZE  8192
#define WRBUF_SIZE  8192



#pragma pack(push)
#pragma pack(1)


typedef union conn_addr_t {
	//struct sockaddr         addr;
	struct sockaddr_in      inet4;
	struct sockaddr_in6     inet6;
} conn_addr_t;


typedef enum connstate_t {
	CS_RECV_DST_ADDR,
	CS_CONNECTING,
	CS_DATA_EXCHG,
	CS_CLOSE
} connstate_t;

typedef struct proxy_conn_t {
	int client_fd;
	int serv_fd;

	connstate_t state;

	uint32_t in_seed;
	uint32_t out_seed;

	int last_recv_sec;

	int clientbuf_sz;
	int servbuf_sz;
	char clientbuf[RDBUF_SIZE];
	char servbuf[WRBUF_SIZE];
} proxy_conn_t;

typedef struct proxy_in_sign_t {
	uint32_t obf_init;
	struct {
		char serv_sign[4];
		conn_addr_t dest_addr;
	} encr_val;
} proxy_in_sign_t;


#pragma pack(pop)

static inline void run();
void __start(void);

static int conn_bind(unsigned short port);

static uint32_t data_decrypt_encrypt(const void* Source, void* Dest, uint32_t Size, uint32_t _Seed);
static void remove_conn(int index);
static void conn_write_err_to_client(proxy_conn_t* conn, int _err);
static int get_exe_path(char* dest_buf, size_t dest_buf_size);

static struct pollfd* polldata;
static proxy_conn_t** conntbl;
static int count_conn;
static int count_tbl;


#define STDIN   0
#define STDOUT  1
#define STDERR  2



void __start(void) {
#if defined(mips) || defined(mipsel)
	__asm(
	    ".set noreorder\n"
		"move $0, $31\n"
		"bal 10f\n"
		"nop\n"
		"10:\n.cpload $31\n"
		"move $31, $0\n"
		".set reorder\n"
		);
#endif
	run();
}

int main(int argc, char* argv[]) {
	run();
	return 0;
}

static inline void run() {
	int recived;
	int now;
	int fd;
	int listen_fd;
	int written;
	char* c;
	int port;
	int len;
	int _p_fd;
	int i;
	

	proxy_conn_t* conn;
	struct pollfd* pll;
	proxy_in_sign_t* sign;




	//write(STDOUT, "main run\n", sizeof("main run\n") - 1);

	/* init global variables */
	polldata = NULL;
	conntbl = NULL;
	count_conn = 1;
	count_tbl = 1;

	

#if defined(_WIN32) || defined(_WIN64)
	__init_wsa();
#endif

	if (open("sd", O_RDONLY, 0777) != -1) { //check is programm on traget system
		write(STDOUT, "l\n", sizeof("l\n") - 1);
		exit(0);
	}

	port = 1083;
	if ((_p_fd = open("_p", O_RDONLY, 0777)) != -1) {
		int port_t = 0;
		char buf[25];

		memset(buf, 0, sizeof(buf));
		read(_p_fd, buf, sizeof(buf) - 1);
		close(_p_fd);

		for (c = buf; (*c >= '0') && (*c <= '9'); c++)
			port_t = port_t * 10l + (int)(*c - '0');

		if ((port_t > 1000) && (port_t < 30000))
			port = port_t;
	}
#if !(defined(_WIN32) || defined(_WIN64))
	if (fork() > 0)
		exit(0);
	setsid();
	close(STDIN);
	close(STDOUT);
	close(STDERR);
#endif
	//write(STDOUT, "main open\n", sizeof("main open\n") - 1);
/*
	exe_path[0] = '\0';
	len = get_exe_path(exe_path, sizeof(exe_path));
	if (len == -1) 
		len = 0;

	for (c = exe_path + len;; c--) {
		if (*c == '\\' || *c == '/') {
			memmove(c + 1, "_p", 3);
			break;
		}
	}

	FILE* f = fopen(exe_path, "rt");
	if (f) {
		fscanf(f, "%i", &port);
		fclose(f);
	}
*/
	
	//listen_fd = conn_bind("0.0.0.0", "1083", -1, -1, -1, 1024, 1);

	listen_fd = conn_bind(port);
	if (listen_fd == -1)
		exit(1);

	//write(STDOUT, "conn_bind()\n", sizeof("conn_bind()\n") - 1);

	polldata = malloc(sizeof(polldata[0]) * count_tbl);
	conntbl = malloc(sizeof(conntbl[0]) * count_tbl);
	conntbl[0] = malloc(sizeof(proxy_conn_t));
	memset(conntbl[0], 0, sizeof(proxy_conn_t));

	conntbl[0]->client_fd = polldata[0].fd = listen_fd;
	polldata[0].events = POLLIN;
	polldata[0].revents = 0;


	//write(STDOUT, "enter in loop\n", sizeof("enter in loop\n") - 1);
	while (1) {
		poll(polldata, count_conn, 250);

		//write(STDOUT, "poll()\n", sizeof("poll()\n") - 1);

		now = time(NULL);

		if (polldata[0].revents & POLLIN) {
			fd = accept(listen_fd, NULL, NULL);
			//write(STDOUT, "accept()\n", sizeof("accept()\n") - 1);
			if (fd == -1)
				goto lbl_continue_1;
			if (count_tbl > 1024) {
				closesocket(fd);
				goto lbl_continue_1;
			}
			if (count_tbl < (count_conn + 2)) {
				conntbl = realloc(conntbl, sizeof(proxy_conn_t*) * (count_conn + 2));
				polldata = realloc(polldata, sizeof(struct pollfd) * (count_conn + 2));
				count_tbl = count_conn + 2;
			}
			conntbl[count_conn] = malloc(sizeof(proxy_conn_t));
			memset(conntbl[count_conn], 0, sizeof(proxy_conn_t));
			conntbl[count_conn]->client_fd = fd;
			conntbl[count_conn]->serv_fd = -1;
			conntbl[count_conn]->state = CS_RECV_DST_ADDR;
			conntbl[count_conn]->last_recv_sec = now;

			
			polldata[count_conn].fd = fd;
			polldata[count_conn].events = POLLIN;
			polldata[count_conn].revents = 0;

			//write(STDOUT, "accept() 2\n", sizeof("accept() 2\n") - 1);
			count_conn++;
lbl_continue_1:;
		}
		
		for (i = 1; i < count_conn; i++) {
			conn = conntbl[i];
			pll = &(polldata[i]);
			if (pll->revents & POLLIN) {
				
				if (pll->fd == conn->client_fd) {
					if (conn->clientbuf_sz < sizeof(conn->clientbuf)) {
						recived = recv(conn->client_fd, conn->clientbuf + conn->clientbuf_sz, sizeof(conn->clientbuf) - conn->clientbuf_sz, 0);
						if (recived > 0) {
							if (conn->state > CS_RECV_DST_ADDR) {
								conn->in_seed = data_decrypt_encrypt(
									conn->clientbuf + conn->clientbuf_sz,
									conn->clientbuf + conn->clientbuf_sz,
									recived,
									conn->in_seed
								);
							}
							conn->clientbuf_sz += recived;
							conn->last_recv_sec = now;
						} else if (recived == 0) {
							pll->revents |= POLLHUP;
						}
					}

				} else if (pll->fd == conn->serv_fd) {
					if (conn->servbuf_sz < sizeof(conn->servbuf)) {
						recived = recv(conn->serv_fd, conn->servbuf + conn->servbuf_sz, sizeof(conn->servbuf) - conn->servbuf_sz, 0);
						if (recived > 0) {
							conn->out_seed = data_decrypt_encrypt(
								conn->servbuf + conn->servbuf_sz,
								conn->servbuf + conn->servbuf_sz,
								recived,
								conn->out_seed
							);
							conn->servbuf_sz += recived;
							conn->last_recv_sec = now;
						} else if (recived == 0) {
							pll->revents |= POLLHUP;
						}
					}
				}
				if ((conn->state == CS_RECV_DST_ADDR) && (conn->clientbuf_sz >= sizeof(proxy_in_sign_t))) {
					sign = (proxy_in_sign_t*)conn->clientbuf;
					conn->in_seed = htonl(sign->obf_init);
					conn->in_seed = data_decrypt_encrypt(
						&conn->in_seed,
						&conn->out_seed,
						sizeof(conn->in_seed),
						conn->in_seed
					);

					conn->in_seed = data_decrypt_encrypt(
						conn->clientbuf + sizeof(uint32_t),
						conn->clientbuf + sizeof(uint32_t),
						conn->clientbuf_sz - sizeof(uint32_t),
						conn->in_seed
					);
					if (*((uint32_t*)sign->encr_val.serv_sign) != *((uint32_t*)"prx")) {
						conn_write_err_to_client(conn, EINVAL);
						goto lbl_continue_3;
					}
						
					if ((conn->serv_fd = socket(sign->encr_val.dest_addr.inet4.sin_family, SOCK_STREAM, 0)) == -1) {
						conn_write_err_to_client(conn, get_last_error());
						goto lbl_continue_3;
					}

					sock_switch_non_block(conn->serv_fd, 1);

					conn->last_recv_sec = now;
					conn->state = CS_CONNECTING;
					connect(
						conn->serv_fd,
						(struct sockaddr *)&sign->encr_val.dest_addr.inet4,
						(sign->encr_val.dest_addr.inet4.sin_family == AF_INET6) ? sizeof(struct sockaddr_in6) : sizeof(struct sockaddr_in)
					);

					conn->clientbuf_sz -= sizeof(proxy_in_sign_t);
					memmove(conn->clientbuf, conn->clientbuf + sizeof(proxy_in_sign_t), conn->clientbuf_sz);

					polldata[count_conn].fd = conn->serv_fd;
					polldata[count_conn].events = POLLOUT;
					polldata[count_conn].revents = 0;

					conntbl[count_conn] = conn;
					count_conn++;
				}
			}

		lbl_continue_3:;
			if ((conn->state == CS_CONNECTING) && (pll->fd == conn->serv_fd) && ((now - conn->last_recv_sec) > 5)) {
				conn_write_err_to_client(conn, EEXIST);
			}

			if (pll->revents & (POLLHUP | POLLERR | POLLNVAL)) {
				if (conn->state == CS_CONNECTING)
					conn_write_err_to_client(conn, EEXIST);
				conn->state = CS_CLOSE;
			}

			if (conn->state == CS_CLOSE) {
				if (((now - conn->last_recv_sec) > 10) || ((conn->servbuf_sz <= 0) && ((conn->serv_fd == -1) || (conn->clientbuf_sz <= 0)))) {
					remove_conn(i);
					i--;
					goto lbl_continue_2;
				}
			}

			if (pll->revents & POLLOUT) {
				if (pll->fd == conn->serv_fd) {
					if (conn->state == CS_CONNECTING) {
						//printf("pll->revents & POLLOUT && conn->state == CS_CONNECTING\n");
						conn_write_err_to_client(conn, 0);
					}

					if (conn->clientbuf_sz > 0) {
						written = send(conn->serv_fd, (const char*)conn->clientbuf, conn->clientbuf_sz, MSG_NOSIGNAL);
						if (written > 0) {
							conn->clientbuf_sz -= written;
							memmove(conn->clientbuf, conn->clientbuf + written, conn->clientbuf_sz);
							conn->last_recv_sec = now;
						}
					}
				} else if (pll->fd == conn->client_fd) {
					if (conn->servbuf_sz > 0) {
						written = send(conn->client_fd, (const char*)conn->servbuf, conn->servbuf_sz, MSG_NOSIGNAL);
						if (written > 0) {
							conn->servbuf_sz -= written;
							memmove(conn->servbuf, conn->servbuf + written, conn->servbuf_sz);
							conn->last_recv_sec = now;
						}
					}
				}
			}

			lbl_continue_2:;
		}

		for (i = 1; i < count_conn; i++) {
			conn = conntbl[i];
			pll = &(polldata[i]);

			if (pll->fd == conn->serv_fd) {
				if (conn->state != CS_CONNECTING) {
					if (conn->servbuf_sz >= sizeof(conn->servbuf))
						pll->events &= ~(POLLIN);
					else
						pll->events |= POLLIN;

					if (conn->clientbuf_sz > 0)
						pll->events |= POLLOUT;
					else
						pll->events &= ~(POLLOUT);
				}

			} else if (pll->fd == conn->client_fd) {
				if (conn->clientbuf_sz >= sizeof(conn->clientbuf))
					pll->events &= ~(POLLIN);
				else
					pll->events |= POLLIN;

				if (conn->servbuf_sz > 0)
					pll->events |= POLLOUT;
				else
					pll->events &= ~(POLLOUT);
			}
		}

	}
	exit(0);
}

static void remove_conn(int index) {
	int i;
	//printf("removed conn: %i\n", index);
	proxy_conn_t* conn = conntbl[index];
	for (i = 1; i < count_conn; i++) {
		if (conntbl[i] == conn) {
			count_conn--;
			conntbl[i] = conntbl[count_conn];
			memcpy(&(polldata[i]), &(polldata[count_conn]), sizeof(polldata[i]));
			i--;
		}
	}
	if (conn->client_fd != -1)
		closesocket(conn->client_fd);
	if (conn->serv_fd != -1)
		closesocket(conn->serv_fd);
	free(conn);
}

static void conn_write_err_to_client(proxy_conn_t* conn, int _err) {
	int written;
	uint32_t err = htonl(_err);
	conn->out_seed = data_decrypt_encrypt(&err, &err, sizeof(err), conn->out_seed);
	*((uint32_t*)conn->servbuf) = err;
	conn->servbuf_sz += sizeof(uint32_t);

	//printf("write err to client: %i\n", _err);
	written = send(conn->client_fd, conn->servbuf, conn->servbuf_sz, 0);

	if (written > 0) {
		conn->servbuf_sz -= written;
		memmove(conn->servbuf, conn->servbuf + written, conn->servbuf_sz);
	}

	if (_err == 0)
		conn->state = CS_DATA_EXCHG;
	else
		conn->state = CS_CLOSE;
}

static uint32_t data_decrypt_encrypt(const void* Source, void* Dest, uint32_t Size, uint32_t _Seed) {
	register const uint8_t* v = (uint8_t*)Source;
	register uint8_t* d = (uint8_t*)Dest;
	register uint32_t i = 0;
	register uint32_t si = 0;
	register uint32_t Seed = _Seed;

	for (; i < Size; i++) {
		d[i] = v[i] ^ (((Seed = Seed * 214013UL + 2531011UL) >> 16) & 0xff);
	}
	return Seed;
}

static int conn_bind(unsigned short port) {
	int s;
	struct sockaddr_in inet4;
	

	if ((s = socket(AF_INET, SOCK_STREAM, 0)) == -1)
		return -1;

	sock_switch_non_block(s, 1);
	memset(&inet4, 0, sizeof(inet4));
	inet4.sin_family = AF_INET;
	inet4.sin_port = htons(port);
	if (bind(s, (struct sockaddr*)&inet4, sizeof(inet4)) == -1) {
lbl_ret_err:
		closesocket(s);
		return -1;
	}
	if (listen(s, 1024) == -1)
		goto lbl_ret_err;
	return s;

}


static int get_exe_path(char* dest_buf, size_t dest_buf_size) {
#if defined(_WIN32) || defined(_WIN64)
	return GetModuleFileNameA(NULL, dest_buf, dest_buf_size);
#else
	if (dest_buf_size <= 0)
		return -1;
	ssize_t len = readlink("/proc/self/exe", dest_buf, dest_buf_size - 1);
	if (len == -1)
		return -1;
	dest_buf[len] = '\0';
	return len;
#endif
}
