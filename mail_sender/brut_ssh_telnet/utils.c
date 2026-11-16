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

# include <Windows.h>
# include <process.h>

#define	MSG_NOSIGNAL 0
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
# include <unistd.h>
# include <pthread.h>
# include <errno.h>
# include <sys/time.h>
//# include <stdatomic.h> //C11 in linux
# define closesocket(socket)  close(socket)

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


#include "utils.h"


#if defined(_WIN32) || defined(_WIN64)

int ____windows_errno()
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

int get_last_error() {
	return ____windows_errno();
}

int sock_switch_non_block(int fd, int is_non_block) {
	u_long non_blocking = is_non_block;
	if (ioctlsocket(fd, FIONBIO, &non_blocking) == -1) {
		errno = ____windows_errno();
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

int sock_count_pending_data(int fd) {
	u_long res = 0;
	if (ioctlsocket(fd, FIONREAD, &res) == -1) {
		errno = ____windows_errno();
		return -1;
	}
	return res;
}

file_descriptor_t event_create() {
	HANDLE h = CreateEventW(NULL, TRUE, FALSE, NULL);
	if (h == NULL || h == INVALID_HANDLE_VALUE) {
		errno = ____windows_errno();
		return INVALID_FD;
	}
	return (file_descriptor_t)h;
}

int event_set(file_descriptor_t fd) {
	return SetEvent((HANDLE)fd) == TRUE;
}

int event_reset(file_descriptor_t fd) {
	return ResetEvent((HANDLE)fd) == TRUE;
}

int event_is_set(file_descriptor_t fd, int wait_time_millisec) {
	DWORD res = WaitForSingleObject((HANDLE)fd, wait_time_millisec);
	if (res == WAIT_OBJECT_0)
		return 1;
	if (res == WAIT_TIMEOUT)
		return 0;
	errno = ____windows_errno();
	return -1;
}

void fd_close(file_descriptor_t fd) {
	CloseHandle((HANDLE)fd);
}

int fd_set_inherit(file_descriptor_t fd, int IsInherit) {
	return (SetHandleInformation((HANDLE)fd, HANDLE_FLAG_INHERIT, IsInherit) == TRUE) ? 0 : -1;
}

typedef struct _thread_data {
	void(*proc)(void*);
	void* data;
} _thread_data;

static unsigned __stdcall _start_thread_proc(void* thread_data) {
	_thread_data*td = (_thread_data*)thread_data;
	void(*proc)(void*) = td->proc;
	void* data = td->data;
	free(td);
	proc(data);
	thread_exit_current();
	return 0;
}

int thread_create(void(*proc)(void*), void*proc_data) {
	_thread_data*td = (_thread_data*)malloc(sizeof(_thread_data));
	td->proc = proc;
	td->data = proc_data;

	unsigned thread_id = 0;
	uintptr_t Handler = _beginthreadex(NULL, 0, _start_thread_proc, td, 0, &thread_id);
	if ((Handler == -1L) || (Handler == 0)) {
		free(td);
		return -1;
	}
	CloseHandle((HANDLE)Handler);
	return thread_id;
}

void thread_exit_current() {
	_endthreadex(0);
}

void sleep_millisec(unsigned int millisec) {
	Sleep(millisec);
}

long long time_millisec() {
	FILETIME ft;
	GetSystemTimeAsFileTime(&ft);
	unsigned long long time = ((unsigned long long)ft.dwHighDateTime << 32) | ((unsigned long long)ft.dwLowDateTime);
	return (time / (10000000ULL / 1000ULL)) - 11644473600ULL * 1000ULL;
}


void* mutex_init() {
	return (void*)CreateMutexW(NULL, FALSE, NULL);
}

void mutex_lock(void*mutex) {
	WaitForSingleObject((HANDLE)mutex, INFINITE);
}

void mutex_unlock(void*mutex) {
	ReleaseMutex((HANDLE)mutex);
}

void mutex_close(void*mutex) {
	CloseHandle((HANDLE)mutex);
	
}

int util_atomic_cmpxchg(int volatile * dest, int new_val, int old_val) {
	return (int)InterlockedCompareExchange((volatile long*)dest, (long)new_val, (long)old_val);
}


static int _file_get_wflags_by_uflags(int openFlags) {
	switch (openFlags & (O_CREAT | O_TRUNC | O_EXCL)) {
	case 0:
	case O_EXCL:
		return OPEN_EXISTING;
	case O_CREAT:
		return OPEN_ALWAYS;
	case O_TRUNC:
	case O_TRUNC | O_EXCL:
		return TRUNCATE_EXISTING;
	case O_CREAT | O_TRUNC:
		return CREATE_ALWAYS;
	case O_CREAT | O_EXCL:
	case O_CREAT | O_TRUNC | O_EXCL:
		return CREATE_NEW;
	}
	return 0;
}

file_descriptor_t file_open(const char *filename, int flags, int access) {
	HANDLE              res;
	SECURITY_ATTRIBUTES inherit = { sizeof(SECURITY_ATTRIBUTES), NULL, (flags & O_NOINHERIT) ? FALSE : TRUE };
	wchar_t name_wide_char[1024];
	MultiByteToWideChar(CP_OEMCP, 0, filename, -1, name_wide_char, sizeof(name_wide_char) / sizeof(WCHAR));
	if ((
		res = CreateFileW(
			name_wide_char,
			(flags & O_RDWR) ? (GENERIC_WRITE | GENERIC_READ) : ((flags & O_WRONLY) ? GENERIC_WRITE : GENERIC_READ),
			(FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE),
			&inherit,
			_file_get_wflags_by_uflags(flags),
			FILE_ATTRIBUTE_NORMAL |
			((flags & O_RANDOM) ? FILE_FLAG_RANDOM_ACCESS : 0) |
			((flags & O_SEQUENTIAL) ? FILE_FLAG_SEQUENTIAL_SCAN : 0) |
			((flags & _O_SHORT_LIVED  /*_O_SHORT_LIVED*/) ? FILE_ATTRIBUTE_TEMPORARY : 0) |
			((flags & O_TEMPORARY) ? FILE_FLAG_DELETE_ON_CLOSE : 0) /*|
			((flags & O_DSYNC) ? FILE_FLAG_WRITE_THROUGH : 0)	*/ |
			((flags & O_NONBLOCK) ? FILE_FLAG_OVERLAPPED : 0),
			NULL
		)
		) == INVALID_HANDLE_VALUE || res == NULL) {
		errno = ____windows_errno();
		return INVALID_FD;
	}
	return (file_descriptor_t)res;
}

int file_is_exist(const char* filename) {
	WIN32_FILE_ATTRIBUTE_DATA info;
	wchar_t name_wide_char[1024];
	MultiByteToWideChar(CP_OEMCP, 0, filename, -1, name_wide_char, sizeof(name_wide_char) / sizeof(WCHAR));
	return GetFileAttributesExW(name_wide_char, GetFileExInfoStandard, &info) == TRUE;
}

int file_read(file_descriptor_t fd, void* dest_buf, size_t size_buf) {
	DWORD readed = 0;
	if (ReadFile(fd, dest_buf, size_buf, &readed, NULL))
		return readed;
	errno = ____windows_errno();
	return -1;
}

int file_write(file_descriptor_t fd, const void* src_buf, size_t size_buf) {
	DWORD written = 0;
	if (WriteFile(fd, src_buf, size_buf, &written, NULL))
		return written;
	errno = ____windows_errno();
	return -1;
}

int file_tell(file_descriptor_t fd) {
	return file_seek(fd, 0, SEEK_CUR);
}

int file_seek(file_descriptor_t fd, int Offset, int Flag) {
	int s = FILE_CURRENT;
	switch (Flag) {
	case SEEK_CUR:s = FILE_CURRENT; break;
	case SEEK_END:s = FILE_END;break;
	case SEEK_SET:s = FILE_BEGIN; break;
	}
	DWORD res = SetFilePointer(fd, Offset, NULL, s);
	if (res == INVALID_SET_FILE_POINTER) {
		errno = ____windows_errno();
		return -1;
	}
	return res;
}

int pipe_create(file_descriptor_t* rd_pipe, file_descriptor_t* wr_pipe, int rd_flags, int wr_flags) {

	DWORD Proc = GetCurrentProcessId();
	int CurSerNum, t;
	static int PipeSerialNumber = 0;
	wchar_t pipe_namew[512];
	char pipe_namea[512];
	do {
		t = util_atomic_load(&PipeSerialNumber);
		CurSerNum = t + 1;
	} while (util_atomic_cmpxchg(&PipeSerialNumber, CurSerNum, t) != t);

	snprintf(pipe_namea, sizeof(pipe_namea) - 1, "\\\\.\\Pipe\\anon_pipe_%u_%u", (unsigned)Proc, (unsigned)CurSerNum);

	static const size_t nSize = 4096;
	
	rd_flags |= O_RDONLY;

	MultiByteToWideChar(CP_OEMCP, 0, pipe_namea, -1, pipe_namew, sizeof(pipe_namew) / sizeof(WCHAR));

	SECURITY_ATTRIBUTES InheritAttr = { sizeof(SECURITY_ATTRIBUTES), NULL, (rd_flags & O_NOINHERIT) ? FALSE : TRUE };
	HANDLE rd_hndl = CreateNamedPipeW(
		pipe_namew,
		((rd_flags & O_RDWR) ? PIPE_ACCESS_DUPLEX : ((rd_flags & O_WRONLY) ? PIPE_ACCESS_OUTBOUND : PIPE_ACCESS_INBOUND)) |
		((O_NONBLOCK & rd_flags) ? FILE_FLAG_OVERLAPPED : 0),

		((O_TEXT & rd_flags) ? (PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE) : 0) |
		((O_BINARY & rd_flags) ? (PIPE_TYPE_BYTE | PIPE_READMODE_BYTE) : 0) |
		/*((LQ_O_NONBLOCK & Flags) ? PIPE_NOWAIT : */PIPE_WAIT/*)*/,
		1,
		nSize,
		nSize,
		120 * 1000,
		&InheritAttr
	);
	if (rd_hndl == INVALID_HANDLE_VALUE) {
		errno = ____windows_errno();
		return 0;
	}
	file_descriptor_t wr_fd = file_open(pipe_namea, wr_flags | O_WRONLY, 0666);
	if (wr_fd == INVALID_FD) {
		errno = ____windows_errno();
		CloseHandle(rd_hndl);
		return 0;
	}
	*rd_pipe = rd_hndl;
	*wr_pipe = wr_fd;
	return 1;
}


static WCHAR* quote_cmd_arg(const WCHAR *source, WCHAR *target, int target_size) {
	int len = wcslen(source);
	WCHAR* max_target = target + target_size - 1;
	int i;
	int last_source;
	int quote_hit;
	WCHAR* start;

	if (target_size < 1)
		return target;
	if (target_size == 1)
		goto lbl_out;
	if (len == 0) {
		/* Need double quotation for empty argument */
		*(target++) = L'"';
		if (target >= max_target)
			goto lbl_out;
		*(target++) = L'"';
		goto lbl_out;
	}

	if (NULL == wcspbrk(source, L" \t\"")) {
		/* No quotation needed */
		len = (len < (target_size - 1)) ? len : (target_size - 1);
		wcsncpy(target, source, len);
		target += len;
		goto lbl_out;
	}

	if (NULL == wcspbrk(source, L"\"\\")) {
		/*
		* No embedded double quotes or backlashes, so I can just wrap
		* quote marks around the whole thing.
		*/
		*(target++) = L'"';
		if (target >= max_target)
			goto lbl_out;
		len = (len < (target_size - 2)) ? len : (target_size - 2);
		wcsncpy(target, source, len);
		target += len;
		if (target >= max_target)
			goto lbl_out;
		*(target++) = L'"';
		goto lbl_out;
	}

	/*
	* Expected input/output:
	*   input : hello"world
	*   output: "hello\"world"
	*   input : hello""world
	*   output: "hello\"\"world"
	*   input : hello\world
	*   output: hello\world
	*   input : hello\\world
	*   output: hello\\world
	*   input : hello\"world
	*   output: "hello\\\"world"
	*   input : hello\\"world
	*   output: "hello\\\\\"world"
	*   input : hello world\
	*   output: "hello world\\"
	*/

	*(target++) = L'"';
	if (target >= max_target)
		goto lbl_out;

	start = target;
	quote_hit = 1;
	last_source = len;
	for (i = len; i > 0; i--) {
		*(target++) = source[i - 1];
		if (target >= max_target) {
			quote_hit = 1;
			last_source--;
			i = last_source;
			target = start;
			continue;
		}
		if (quote_hit && source[i - 1] == L'\\') {
			*(target++) = L'\\';
			if (target >= max_target) {
				quote_hit = 1;
				last_source--;
				i = last_source;
				target = start;
				continue;
			}
		}
		else if (source[i - 1] == L'"') {
			quote_hit = 1;
			*(target++) = L'\\';
			if (target >= max_target) {
				quote_hit = 1;
				last_source--;
				i = last_source;
				target = start;
				continue;
			}
		}
		else {
			quote_hit = 0;
		}
	}
	*target = L'\0';
	wcsrev(start);
	if (target >= max_target)
		goto lbl_out;
	*(target++) = L'"';
lbl_out:
	*target = L'\0';
	return target;
}


int process_create(
	const char* FileName,
	char* const Argv[],
	char* const Envp[],
	const char* WorkingDir,
	file_descriptor_t StdIn,
	file_descriptor_t StdOut,
	file_descriptor_t StdErr,
	file_descriptor_t* EventKill,
	int IsOwnerGroup
) {
	STARTUPINFOW siStartInfo = { sizeof(STARTUPINFOW), 0 };
	PROCESS_INFORMATION processInfo = { 0 };
	wchar_t buf[4096];
	wchar_t command_line[4096];
	wchar_t enviroment[4096];
	wchar_t* written_pos;
	int i, j;

	siStartInfo.hStdInput = (StdIn == INVALID_FD) ? GetStdHandle(STD_INPUT_HANDLE) : (HANDLE)StdIn;
	siStartInfo.hStdError = (StdErr == INVALID_FD) ? GetStdHandle(STD_ERROR_HANDLE) : (HANDLE)StdErr;
	siStartInfo.hStdOutput = (StdOut == INVALID_FD) ? GetStdHandle(STD_OUTPUT_HANDLE) : (HANDLE)StdOut;
	siStartInfo.dwFlags |= STARTF_USESTDHANDLES;

	MultiByteToWideChar(CP_OEMCP, 0, FileName, -1, buf, sizeof(buf) / sizeof(buf[0]));


	if (buf[0] != L'\"') {
		command_line[0] = L'\"';
		command_line[1] = L'\0';
		i = 1;
	}
	else {
		command_line[0] = L'\0';
		i = 0;
	}
	for (j = 0; ; i++, j++) {
		if (i >= ((sizeof(command_line) / sizeof(command_line[0])) - 2))
			goto lbl_err_no_mem;
		command_line[i] = buf[j];
		if (buf[j] == L'\0')
			break;
	}
	command_line[(sizeof(command_line) / sizeof(command_line[0])) - 1] = L'\0';
	if (buf[0] != L'\"') {
		if (i >= ((sizeof(command_line) / sizeof(command_line[0])) - 2))
			goto lbl_err_no_mem;
		command_line[i++] = L'\"';
		command_line[i] = L'\0';
	}
	if (Argv != NULL) {
		/* https://daviddeley.com/autohotkey/parameters/parameters.htm */
		for (j = 0; Argv[j] != NULL; j++) {
			if (i >= ((sizeof(command_line) / sizeof(command_line[0])) - 1))
				goto lbl_err_no_mem;
			command_line[i++] = L' ';
			MultiByteToWideChar(CP_OEMCP, 0, Argv[j], -1, buf, sizeof(buf) / sizeof(buf[0]));
			written_pos = quote_cmd_arg(buf, command_line + i, (sizeof(command_line) / sizeof(command_line[0])) - i);
			if (written_pos != NULL)
				i = written_pos - command_line;
		}
		if (i >= (sizeof(command_line) / sizeof(command_line[0])))
			goto lbl_err_no_mem;
		command_line[i] = L'\0';
	}
	if (Envp != NULL) {
		wchar_t*w = enviroment;
		for (j = 0; Envp[j] != NULL; j++) {
			MultiByteToWideChar(CP_OEMCP, 0, Envp[j], -1, buf, sizeof(buf) / sizeof(buf[0]));
			wcsncpy(w, buf, (sizeof(enviroment) / sizeof(enviroment[0])) - (w - ((wchar_t*)enviroment)));
			enviroment[(sizeof(enviroment) / sizeof(enviroment[0])) - 1] = L'\0';
			w += (wcslen(w) + 1);
			if ((w - ((wchar_t*)enviroment)) >= ((sizeof(enviroment) / sizeof(enviroment[0])) - 2))
				goto lbl_err_no_mem;
		}
		w[0] = L'\0';
		w[1] = L'\0';
	}

	if (WorkingDir != NULL) {
		MultiByteToWideChar(CP_OEMCP, 0, WorkingDir, -1, buf, (sizeof(buf) / sizeof(buf[0])) - 1);
	}

	if (
		CreateProcessW(
			NULL,
			(LPWSTR)command_line,
			NULL,
			NULL,
			TRUE,
			CREATE_UNICODE_ENVIRONMENT | (IsOwnerGroup ? CREATE_NEW_PROCESS_GROUP : 0),
			(Envp != NULL) ? (LPVOID)enviroment : NULL,
			(WorkingDir != NULL) ? buf : NULL,
			&siStartInfo,
			&processInfo
		) == FALSE
		) {
		//errno = ____windows_errno();
		return -1;
	}

	if (EventKill == NULL) {
		CloseHandle(processInfo.hProcess);
	}
	else {
		SetHandleInformation(processInfo.hProcess, HANDLE_FLAG_INHERIT, 1);
		*EventKill = (file_descriptor_t)processInfo.hProcess;
	}
	CloseHandle(processInfo.hThread);
	return processInfo.dwProcessId;

lbl_err_no_mem:
	errno = ENOMEM;
	SetLastError(ERROR_NOT_ENOUGH_MEMORY);
	return -1;
}


int process_kill(int pid) {
	HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, pid);
	if (h != NULL && h != INVALID_HANDLE_VALUE) {
		TerminateProcess(h, 0);
		CloseHandle(h);
		return 1;
	}
	errno = ____windows_errno();
	return 0;
}

#else

int get_last_error() {
	return errno;
}

file_descriptor_t event_create() {
	int Res = eventfd(0, 0);
	if (Res == -1)
		return -1;
	fcntl(Res, F_SETFL, fcntl(Res, F_GETFL, 0) | O_NONBLOCK);
	return (file_descriptor_t)Res;
}

int event_reset(file_descriptor_t fd) {
	eventfd_t r[20];
	return (read(fd, &r, sizeof(r)) > 0) ? 1 : 0;
}

int event_set(file_descriptor_t fd) {
	eventfd_t r = 1;
	return (write(fd, &r, sizeof(r)) > 0) ? 1 : 0;
}

int event_is_set(file_descriptor_t fd, int wait_time_millisec) {
	struct pollfd f;
	f.fd = fd;
	f.events = POLLIN;
	f.revents = 0;
	int res = poll(&f, 1, wait_time_millisec);
	if (res == 1)
		return (f.revents & POLLIN)?1:-1;
	return res;
}

void fd_close(file_descriptor_t fd) {
	close(fd);
}

int fd_set_inherit(file_descriptor_t fd, int IsInherit) {
	int Val = fcntl(fd, F_GETFD);
	if (Val < 0)
		return -1;
	return fcntl(fd, F_SETFD, (IsInherit) ? (Val & ~(FD_CLOEXEC)) : (Val | FD_CLOEXEC));
}

typedef struct _thread_data {
	void(*proc)(void*);
	void* data;
} _thread_data;

static void* _start_thread_proc(void* thread_data) {
	_thread_data*td = (_thread_data*)thread_data;
	void(*proc)(void*) = td->proc;
	void* data = td->data;
	free(td);
	proc(data);
	return NULL;
}

int thread_create(void(*proc)(void*), void*proc_data) {
	pthread_attr_t attr;
	pthread_t thread_id = 0;
	_thread_data*td = (_thread_data*)malloc(sizeof(_thread_data));
	td->proc = proc;
	td->data = proc_data;
	//pthread_create memory leak
	//https://stackoverflow.com/questions/75006198/pthread-create-memory-leak-in-valgrind
	pthread_attr_init(&attr);
	pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED); //pthread_detach(thread_id);
	int err = pthread_create(&thread_id, &attr, _start_thread_proc, td);
	pthread_attr_destroy(&attr);
	if (err != 0) {
		free(td);
		return -1;
	}
	return thread_id;
}

void thread_exit_current() {
	pthread_exit(0);
}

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

int sock_count_pending_data(int fd) {
	int res = 0;
	if (ioctl(fd, FIONREAD, &res) < 0)
		return -1;
	return res;
}

void sleep_millisec(unsigned int millisec) {
	usleep(millisec * 1000);
}

long long time_millisec() {
	struct timeval time;
	gettimeofday(&time, NULL);
	return ((long long)(time.tv_sec)) * 1000ll + (((long long)time.tv_usec) / 1000ll);
}

void* mutex_init() {
	void* mutex = malloc(sizeof(pthread_mutex_t));
	pthread_mutex_init((pthread_mutex_t*)mutex, NULL);
	return mutex;
}

void mutex_lock(void*mutex) {
	pthread_mutex_lock((pthread_mutex_t*)mutex);
}

void mutex_unlock(void*mutex) {
	pthread_mutex_unlock((pthread_mutex_t*)mutex);
}

void mutex_close(void*mutex) {
	pthread_mutex_destroy((pthread_mutex_t*)mutex);
	free(mutex);
}

int util_atomic_cmpxchg(int volatile * dest, int new_val, int old_val) {
	int expected = old_val;
	__atomic_compare_exchange_n(dest, &expected, new_val, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE);
	return expected;
	//int expected = old_val;
	//atomic_compare_exchange_strong(dest, &expected, new_val);
	//return expected;
}

file_descriptor_t file_open(const char *filename, int flags, int access) {
	return open(filename, flags, access);
}

int file_tell(file_descriptor_t fd) {
	return lseek64(fd, 0, SEEK_CUR);
}

int file_seek(file_descriptor_t fd, int offset, int flag) {
	return lseek64(fd, offset, flag);
}

int file_read(file_descriptor_t fd, void* dest_buf, size_t size_buf) {
	return read(fd, dest_buf, size_buf);
}

int file_write(file_descriptor_t fd, const void* src_buf, size_t size_buf) {
	return write(fd, src_buf, size_buf);
}

int file_is_exist(const char* filename) {
	return access(filename, F_OK) == 0;
}

int pipe_create(file_descriptor_t* rd_pipe, file_descriptor_t* wr_pipe, int rd_flags, int wr_flags) {
	int pipe_fd[2];
	if (pipe(pipe_fd) == -1)
		return 0;
	if (rd_flags & O_NONBLOCK)
		fcntl(pipe_fd[0], F_SETFL, fcntl(pipe_fd[0], F_GETFL, 0) | O_NONBLOCK);
	if (rd_flags & O_NOINHERIT)
		fcntl(pipe_fd[0], F_SETFD, fcntl(pipe_fd[0], F_GETFD) | FD_CLOEXEC);

	if (wr_flags & O_NONBLOCK)
		fcntl(pipe_fd[1], F_SETFL, fcntl(pipe_fd[1], F_GETFL, 0) | O_NONBLOCK);
	if (wr_flags & O_NOINHERIT)
		fcntl(pipe_fd[1], F_SETFD, fcntl(pipe_fd[1], F_GETFD) | FD_CLOEXEC);
	*rd_pipe = pipe_fd[0];
	*wr_pipe = pipe_fd[1];
	return 1;
}

static void __sig_handler(int Sig) {
	int Stat;
	int Pid = waitpid(-1, &Stat, 0);
}

static int __process_init() {
	struct sigaction Act = { 0 };
	Act.sa_handler = __sig_handler;
	sigemptyset(&Act.sa_mask);
	sigaddset(&Act.sa_mask, SIGCHLD);

	sigaction(SIGCHLD, &Act, NULL);
	return 0;
}

int process_create
(
	const char* FileName,
	char* const Argv[],
	char* const Envp[],
	const char* WorkingDir,
	file_descriptor_t StdIn,
	file_descriptor_t StdOut,
	file_descriptor_t StdErr,
	file_descriptor_t* EventKill,
	int IsOwnerGroup
) {
	int EventParent = -1, EventChild = -1;
	pid_t Pid;
	int TestPipe[2];
	int64_t Err = 0;

	static volatile int _init = __process_init();

	if (EventKill != NULL) {

		int PipeFd[2];
		if (pipe(PipeFd) == -1)
			goto lblErr;
		fcntl(PipeFd[0], F_SETFL, fcntl(PipeFd[0], F_GETFL, 0) | O_NONBLOCK);
		fcntl(PipeFd[1], F_SETFL, fcntl(PipeFd[1], F_GETFL, 0) | O_NONBLOCK);
		EventParent = PipeFd[0];
		EventChild = PipeFd[1];
	}

	pipe(TestPipe);
	fcntl(TestPipe[1], F_SETFD, fcntl(TestPipe[1], F_GETFD) | FD_CLOEXEC);
	Pid = fork();
	if (Pid == 0) {
		pid_t ThisPid = getpid();
		close(TestPipe[0]);
		errno = 0;
		setsid();
		if (IsOwnerGroup)
			setpgid(ThisPid, ThisPid);


		if (StdIn != -1) {
			if (dup2(StdIn, STDIN_FILENO) == -1) {
				Err = errno;
				write(TestPipe[1], &Err, sizeof(Err));
				return -1;
			}
		}
		if (StdOut != -1) {
			if (dup2(StdOut, STDOUT_FILENO) == -1) {
				Err = errno;
				write(TestPipe[1], &Err, sizeof(Err));
				return -1;
			}
		}
		if (StdErr != -1) {
			if (dup2(StdErr, STDERR_FILENO) == -1) {
				Err = errno;
				write(TestPipe[1], &Err, sizeof(Err));
				return -1;
			}
		}
		if (EventParent != -1)
			close(EventParent);

		if (WorkingDir != NULL)
			chdir(WorkingDir);

		size_t argv_size = 0;
		if (Argv != NULL) {
			for (; Argv[argv_size] != NULL; argv_size++);
		}
		char** argv2 = malloc(sizeof(char*) * (argv_size + 3));
		argv2[0] = FileName;
		if (Argv != NULL) {
			int i = 0;
			for (; Argv[i] != NULL; i++)
				argv2[i + 1] = Argv[i];
		}
		argv2[argv_size + 1] = NULL;

		int r = (Envp == NULL) ? execvp(FileName, argv2) : execve(FileName, argv2, Envp);
		Err = errno;
		write(TestPipe[1], &Err, sizeof(Err));
		exit(r);
	} else if (Pid > 0) {
		close(TestPipe[1]);
		if (read(TestPipe[0], &Err, sizeof(Err)) > 0) // Wait error from forket process
			goto lblErr2;
		//If not have error
		close(TestPipe[0]);
		if (EventChild != -1) {
			close(EventChild);
			*EventKill = EventParent;
		}
	} else {
		close(TestPipe[1]);
	lblErr2:
		close(TestPipe[0]);
		if (EventParent != -1) {
			close(EventParent);
			close(EventChild);
		}
	lblErr:
		if (Err != 0)
			errno = Err;
		return -1;
	}
	return Pid;
}

int process_kill(int pid) {
	return kill(pid, SIGTERM);
}

#endif



static void* printf_mutex = NULL;

void __utils_init() {
	printf_mutex = mutex_init();
}

int locked_printf(FILE* output, char* format, ...) {
	va_list va;
	va_start(va, format);
	mutex_lock(printf_mutex);
	int res = vfprintf(output, format, va);
	fflush(output);
	mutex_unlock(printf_mutex);
	va_end(va);
	return res;
}

int util_atomic_load(int volatile * src) {
	return util_atomic_cmpxchg(src, 0, 0);
}

int util_atomic_store(int volatile * dst, int new_val) {
	for (register int v = util_atomic_cmpxchg(dst, 0, 0), v2; (v2 = util_atomic_cmpxchg(dst, new_val, v)) != v; v = v2);
	return new_val;
}

void util_atomic_lock_init(int volatile * cond_var) {
	util_atomic_store(cond_var, 1);
}

void util_atomic_lock_read(int volatile * cond_var) {
	for (register int v; ((v = util_atomic_load(cond_var)) == 0) || (util_atomic_cmpxchg(cond_var, v + 1, v) != v); );
}

void util_atomic_unlock_read(int volatile * cond_var) {
	for (register int v = util_atomic_load(cond_var), v2; (v2 = util_atomic_cmpxchg(cond_var, v - 1, v)) != v; v = v2);
}

void util_atomic_lock_write(int volatile * cond_var) {
	while (util_atomic_cmpxchg(cond_var, 0, 1) != 1);
}

void util_atomic_unlock_write(int volatile * cond_var) {
	util_atomic_store(cond_var, 1);
}


int util_memsearch(char *buf, int buf_len, char *mem, int mem_len) {
	int i, matched;
	if (mem_len > buf_len)
		return -1;

	matched = 0;
	for (i = 0; i < buf_len; i++) {
		if (buf[i] == mem[matched]) {
			if (++matched == mem_len)
				return i + 1;
		} else {
			i -= matched;
			matched = 0;
		}
	}

	return -1;
}

int util_memsearch_back(char *buf, int buf_len, char *mem, int mem_len) {
	int i, matched;

	if (mem_len > buf_len)
		return -1;

	matched = mem_len - 1;
	if (matched < 0)
		return -1;

	for (i = buf_len - 1; i >= 0; i--) {
		if (buf[i] == mem[matched]) {
			if (--matched < 0)
				return i + mem_len;
		} else {
			i += (mem_len - matched - 1);
			matched = mem_len - 1;
		}
	}

	return -1;
}

int str_to_sockaddr(const char* str, void* dest_sockaddr) {
	struct sockaddr_in* addr4 = (struct sockaddr_in*)dest_sockaddr;
	struct sockaddr_in6* addr6 = (struct sockaddr_in6*)dest_sockaddr;
	if (inet_pton(AF_INET, str, &addr4->sin_addr) > 0) {
		addr4->sin_family = AF_INET;
		return 0;
	} else if (inet_pton(AF_INET6, str, &addr6->sin6_addr) > 0) {
		addr6->sin6_family = AF_INET6;
		return 0;
	}
	return -1;
}


int sockaddr_to_str(void* source_sockaddr, char* dest_str, int dest_str_len) {
	struct sockaddr_in* addr4 = (struct sockaddr_in*)source_sockaddr;
	struct sockaddr_in6* addr6 = (struct sockaddr_in6*)source_sockaddr;
	return
		(
			inet_ntop(
				addr4->sin_family,
				(addr4->sin_family == AF_INET6) ? (void*)&addr6->sin6_addr : (void*)&addr4->sin_addr,
				dest_str,
				dest_str_len
			) != NULL
		) ? 0 : -1;
}

/*----------fast alloc----------*/
/* Use stack list for unused memory regions */
struct fast_alloc_hte_t;
typedef struct fast_alloc_hte_t fast_alloc_hte_t;

struct fast_alloc_hte_t {
	fast_alloc_hte_t* next;
	void* stack_first;
	size_t size;
	int stack_count;
};

struct fast_alloc_hta_t;
typedef struct fast_alloc_hta_t fast_alloc_hta_t;

struct fast_alloc_hta_t {
	fast_alloc_hte_t* list;
	int lock;
};

#define FA_HASH_TABLE_SIZE 256

static int fa_max_stack_count = 128;
static int fa_clear_lock = 1;

static fast_alloc_hta_t fa_hash_table[FA_HASH_TABLE_SIZE] = {
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },
	{ NULL, 1 },{ NULL, 1 },{ NULL, 1 },{ NULL, 1 }
};

#define fa_get_hash_by_size(_size, _dest) do{\
	if(sizeof(_size) == 8){\
		(_dest) = (0xffll & (_size)) + \
				  ((0xff00ll & (_size)) >> 8) + \
				  ((0xff0000ll & (_size)) >> 16) + \
				  ((0xff000000ll & (_size)) >> 24) + \
				  ((0xff00000000ll & (_size)) >> 32) + \
				  ((0xff0000000000ll & (_size)) >> 40) + \
				  ((0xff000000000000ll & (_size)) >> 48) + \
				  ((0xff00000000000000ll & (_size)) >> 56); \
	} else {\
		(_dest) = (0xffl & (_size)) + \
				  ((0xff00l & (_size)) >> 8) + \
			      ((0xff0000l & (_size)) >> 16) + \
			      ((0xff000000l & (_size)) >> 24); \
	}\
  }while(0)

#if defined(_WIN32) || defined(_WIN64)
# define fa_sys_alloc(size) HeapAlloc(GetProcessHeap(), 0, (size))
# define fa_sys_free(pointer) HeapFree(GetProcessHeap(), 0, (pointer))
#else
# define fa_sys_alloc(size) malloc(size)
# define fa_sys_free(pointer) free(pointer)
#endif

void* fastalloc_alloc(size_t size) {
	size_t hash;
	void* res;
	fast_alloc_hte_t* i;
	fast_alloc_hta_t* te;

	if (size < sizeof(void*))
		size = sizeof(void*);

	fa_get_hash_by_size(size, hash);
	hash = hash & 0xff;
	
	te = &(fa_hash_table[hash]);
	util_atomic_lock_write(&te->lock);
	for (i = te->list; i; i = i->next) {
		if (i->size == size) {
			if (i->stack_first) {
				res = i->stack_first;
				i->stack_first = *((void**)res);
				i->stack_count--;
				util_atomic_unlock_write(&te->lock);
				return res;
			} else {
				break;
			}
		}
	}
	util_atomic_unlock_write(&te->lock);
	return fa_sys_alloc(size);
}

void fastalloc_free(size_t size, void* ptr) {
	size_t hash;
	void* res;
	fast_alloc_hte_t* i;
	fast_alloc_hta_t* te;

	if (size < sizeof(void*))
		size = sizeof(void*);

	fa_get_hash_by_size(size, hash);
	hash = hash & 0xff;

	te = &(fa_hash_table[hash]);

	util_atomic_lock_write(&te->lock);
	for (i = te->list; i; i = i->next) {
		if (i->size == size) {
			if (i->stack_count >= fa_max_stack_count) {
				util_atomic_unlock_write(&te->lock);
				fa_sys_free(ptr);
				return;
			}
			i->stack_count++;
			*((void**)ptr) = i->stack_first;
			i->stack_first = ptr;
			util_atomic_unlock_write(&te->lock);

			return;
		}
	}
	i = fa_sys_alloc(sizeof(*i));
	i->next = te->list;
	te->list = i;
	i->size = size;
	i->stack_count = 1;
	i->stack_first = ptr;
	*((void**)ptr) = NULL;
	util_atomic_unlock_write(&te->lock);

}

void* fastalloc_realloc(size_t old_size, void* old_ptr, size_t new_size) {
	void* new_region;

	if (new_size == 0) {
		if(old_size || old_ptr)
			fastalloc_free(old_size, old_ptr);
		return NULL;
	}
	if (old_size == 0 || old_ptr == NULL)
		return fastalloc_alloc(new_size);

	if (old_size == new_size)
		return old_ptr;

	new_region = fastalloc_alloc(new_size);
	if (!new_region)
		return NULL;
	memcpy(new_region, old_ptr, (new_size < old_size) ? new_size : old_size);
	fastalloc_free(old_size, old_ptr);
	return new_region;
}

void* fastalloc_calloc(size_t size) {
	void* res;
	res = fastalloc_alloc(size);
	if (res)
		memset(res, 0, size);
	return res;
}

void* fastalloc_alloc16(size_t size) {
	return fastalloc_alloc(size | 0x0f);
}

void* fastalloc_calloc16(size_t size) {
	return fastalloc_calloc(size | 0x0f);
}

void fastalloc_free16(size_t size, void* ptr) {
	fastalloc_free(size | 0x0f, ptr);
}

void* fastalloc_realloc16(size_t old_size, void* old_ptr, size_t new_size) {
	void* new_region;

	if (new_size == 0) {
		if (old_size || old_ptr)
			fastalloc_free(old_size | 0x0f, old_ptr);
		return NULL;
	}
	if (old_size == 0 || old_ptr == NULL)
		return fastalloc_alloc(new_size | 0x0f);

	if ((old_size | 0x0f) == (new_size | 0x0f))
		return old_ptr;

	new_region = fastalloc_alloc(new_size | 0x0f);
	if (!new_region)
		return NULL;
	memcpy(new_region, old_ptr, (new_size < old_size) ? new_size : old_size);
	fastalloc_free(old_size | 0x0f, old_ptr);
	return new_region;
}

char* fastalloc_strdup16(const char* src_str) {
	size_t len = 0;
	char* res;


	while (src_str[len++]);
	res = (char*)fastalloc_alloc16(len);
	if (res)
		memcpy(res, src_str, len);
	return res;
}

void fastalloc_strfree16(char* str) {
	size_t len = 0;

	while (str[len++]);
	fastalloc_free16(len, str);
}

void fastalloc_set_stack_size(int count) {
	fast_alloc_hta_t* te;
	fast_alloc_hte_t** j, *k;
	int i;
	void* mem;
	util_atomic_lock_write(&fa_clear_lock);

	if (count > fa_max_stack_count) {
		fa_max_stack_count = count;
		util_atomic_unlock_write(&fa_clear_lock);

		return;
	}
	fa_max_stack_count = count;
	for (i = 0; i < FA_HASH_TABLE_SIZE; i++) {
		te = &(fa_hash_table[i]);
		util_atomic_lock_write(&te->lock);
		for (j = &te->list; *j; ) {
			k = *j;
			while (k->stack_count > count) {
				mem = k->stack_first;
				k->stack_first = *((void**)k->stack_first);
				fa_sys_free(mem);
				k->stack_count--;
			}
			if (k->stack_count == 0) {
				*j = k->next;
				fa_sys_free(k);
			} else {
				j = &k->next;
			}
		}
		util_atomic_unlock_write(&te->lock);
	}
	util_atomic_unlock_write(&fa_clear_lock);
}

int fastalloc_get_stack_size() {
	int res;
	util_atomic_lock_write(&fa_clear_lock);
	res = fa_max_stack_count;
	util_atomic_unlock_write(&fa_clear_lock);
	return res;
}

/* remove all memory regions from stack */
void fastalloc_reset() {
	fast_alloc_hta_t* te;
	fast_alloc_hte_t* j, *k;
	int i;
	void* mem;

	util_atomic_lock_write(&fa_clear_lock);

	for (i = 0; i < FA_HASH_TABLE_SIZE; i++) {
		te = &(fa_hash_table[i]);
		util_atomic_lock_write(&te->lock);
		for (j = te->list; j; ) {
			while (mem = j->stack_first) {
				j->stack_first = *((void**)mem);
				fa_sys_free(mem);
			}
			k = j;
			j = j->next;
			fa_sys_free(k);
		}
		te->list = NULL;
		util_atomic_unlock_write(&te->lock);
	}
	util_atomic_unlock_write(&fa_clear_lock);
}

