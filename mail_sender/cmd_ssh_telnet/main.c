/*
* TELNET/SSH brutforce tools
* Solodov A. N. (hotSAN, SANshine)
* 2025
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
#include <errno.h>


#include "ssh.h"
#include "main.h"
#include "utils.h"
#include "telnet.h"
#include "cmd_handlers.h"




typedef union conn_addr_t {
	//struct sockaddr         addr;
	struct sockaddr_in      inet4;
	struct sockaddr_in6     inet6;
} conn_addr_t;

static void stdin_read_worker(void* data);
static void stdout_write_worker(void* data);


int count_ssh_ports = 0;
uint16_t* ssh_ports = NULL;

int count_telnet_ports = 0;
uint16_t* telnet_ports = NULL;

int count_ssh_idents = 0;
char** ssh_idents = NULL;

int is_result_numeric_ip = 0;

int is_print_mes_not_brut = 0;

int is_print_id_by_user = 0;

char* target_address = NULL;

int is_have_target_address = 0;


int send_recv_waiting_time = 60 * 1; //1 minute 
int max_live_time_session = 60 * 60 * 24 * 1; //1 day 

int is_debug_cmds = 0;

static int stdin_buf_len = 8192;
static char* stdin_buf = NULL;
static file_descriptor_t have_stdin_event = INVALID_FD;
static file_descriptor_t continue_read_stdin = INVALID_FD;
static int is_stdin_eof = 0;

typedef struct stdout_list_t {
	struct stdout_list_t* next;
	char text[1];
} stdout_list_t;

static stdout_list_t* last_stdout = NULL, *first_stdout = NULL;
static volatile int stdout_list_locker;
static volatile int count_in_stdout_fifo = 0;
static file_descriptor_t have_stdout_event = INVALID_FD;



// -r -l "hello:world" -pt 23 -pt 2323 -ps 22 -ps 2222 -et 9 -es 9 -a 192.168.1.1 -n -c "C:\Users\I\Documents\Visual Studio 2015\Projects\BrutTelnet\pass.txt"
int main(int argc, char* argv[]) {

	srand(time(NULL));

	util_atomic_lock_init(&stdout_list_locker);

#if defined(_WIN32) || defined(_WIN64)
	__init_wsa();
#endif
	__utils_init();
	__ssh_init();

	//conn_addr_t target_addr;
	
	int is_recive_ip_port_from_stdin = 0;

	if (argc <= 1) {
lbl_help:
		printf(
			"Usage: <program name> [option1 ... option n]\n"
			"TELNET/SSH command sender.\n"
			" Options:\n"
			" -a <ip port login:pass> target ip address\n"
			" -ps <port> target SSH port\n"
			" -pt <port> target TELNET port\n"
			" -r Brut target recived ip,port from stdin (format \"1.2.3.4 22 login:pass arg1=arg1_value\")\n"
			" -m <count> maximum count telnet and ssh connections(default 256)\n"
			" -n print result numeric IP instead hostname\n"
			" -s print message when SSH/TELNET script not complited\n"
			" -b use id from command line(id=value) for print fail or success(used with -s)\n"
			" -i <ident string> use SSH identification\n"
			" -v <sec> wait recv/send seconds and close conn if time over\n"
			" -g <sec> max time(in seconds) live connection\n"
			" -f <command file> command file for send commands to SSH/TELNET\n"
			" -p <command string> command string for send commands \n"
			" -d debug commands (show terminal output in console)\n"
			" -h Show this help\n"
			"\n"
			" Example: cmd_ssh_telnet -r -s -pt 23 -pt 2323 -ps 22 -ps 2222 -n -f ./cmds.txt\n"
			" Example2: cmd_ssh_telnet -s -pt 23 -pt 2323 -ps 22 -ps 2222 -n -a \"192.168.1.10 22 login:pass\" -f ./cmds.txt\n\n"
		);
		return 1;
	}

	for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-ps") == 0) {
			i++;
			if (i >= argc) {
				printf("Invalid argument (SSH port)\n");
				goto lbl_help;
			}

			ssh_ports = (uint16_t*)realloc(ssh_ports, sizeof(ssh_ports[0]) * (count_ssh_ports + 2));
			int p = atoi(argv[i]);
			if((p <= 0) || (p > 0xffff)) {
				printf("Invalid argument (SSH port)\n");
				goto lbl_help;
			}
			ssh_ports[count_ssh_ports] = p;
			count_ssh_ports++;
		} else if (strcmp(argv[i], "-pt") == 0) {
			i++;
			if (i >= argc) {
				printf("Invalid argument (telnet port)\n");
				goto lbl_help;
			}

			telnet_ports = (uint16_t*)realloc(telnet_ports, sizeof(telnet_ports[0]) * (count_telnet_ports + 2));
			int p = atoi(argv[i]);
			if ((p <= 0) || (p > 0xffff)) {
				printf("Invalid argument (telnet port)\n");
				goto lbl_help;
			}
			telnet_ports[count_telnet_ports] = p;
			count_telnet_ports++;
		} else if (strcmp(argv[i], "-a") == 0) {
			i++;
			if (i >= argc) {
				printf("Invalid argument (ip address)\n");
				goto lbl_help;
			}
			//if (str_to_sockaddr(argv[i], &target_addr) == -1) {
			//	printf("Invalid argument (ip address)\n");
			//	goto lbl_help;
			//}

			target_address = argv[i];
			is_have_target_address = 1;
		} else if (strcmp(argv[i], "-f") == 0) {
			i++;
			if (i >= argc) {
				printf("Invalid argument (command file)\n");
				goto lbl_help;
			}
			if (cmd_read_command_file(argv[i], NULL) == 0) {
				printf("Invalid argument (command file (%s))\n", argv[i]);
				goto lbl_help;
			}
		} else if (strcmp(argv[i], "-p") == 0) {
			i++;
			if (i >= argc) {
				printf("Invalid argument (command string)\n");
				goto lbl_help;
			}
			if (cmd_read_command_file(NULL, argv[i]) == 0) {
				printf("Invalid argument (command string (%s))\n", argv[i]);
				goto lbl_help;
			}
		}
		else if (strcmp(argv[i], "-r") == 0) {
			is_recive_ip_port_from_stdin = 1;
		} else if (strcmp(argv[i], "-m") == 0) {
			i++;
			if (i >= argc) {
				printf("Invalid argument (maximum telnet and ssh connections)\n");
				goto lbl_help;
			}
			max_conn_count = atoi(argv[i]);
			if ((max_conn_count <= 0) || (max_conn_count > 6000)) {
				printf("Invalid argument (maximum telnet and ssh connections)\n");
				goto lbl_help;
			}
		} else if (strcmp(argv[i], "-n") == 0) {
			is_result_numeric_ip = 1;
		} else if (strcmp(argv[i], "-s") == 0) {
			is_print_mes_not_brut = 1;
		} else if (strcmp(argv[i], "-b") == 0) {
			is_print_id_by_user = 1;
		} else if (strcmp(argv[i], "-i") == 0) {
			i++;
			if (i >= argc) {
				printf("Invalid argument (identification for SSH)\n");
				goto lbl_help;
			}

			ssh_idents = (char**)realloc(ssh_idents, sizeof(ssh_idents[0]) * (count_ssh_idents + 2));
			ssh_idents[count_ssh_idents] = malloc(strlen(argv[i]) + 4);
			strcpy(ssh_idents[count_ssh_idents], argv[i]);
			int l = strlen(argv[i]);
			ssh_idents[count_ssh_idents][((SCANNER_WRBUF_SIZE - 4) < l) ? (SCANNER_WRBUF_SIZE - 4) : l] = '\0';
			count_ssh_idents++;
		} else if (strcmp(argv[i], "-v") == 0) {
			i++;
			if (i >= argc) {
				printf("Invalid argument (recv/send waiting time)\n");
				goto lbl_help;
			}
			send_recv_waiting_time = atoi(argv[i]);
			if ((send_recv_waiting_time <= 1) || (send_recv_waiting_time > (60 * 60 * 24 * 1))) {
				printf("Invalid argument (recv/send waiting time)\n");
				goto lbl_help;
			}
		} else if (strcmp(argv[i], "-g") == 0) {
			i++;
			if (i >= argc) {
				printf("Invalid argument (max time live connection)\n");
				goto lbl_help;
			}
			max_live_time_session = atoi(argv[i]);
			if ((max_live_time_session <= 1) || (max_live_time_session > (60 * 60 * 24 * 20))) { //if greather then 20 days
				printf("Invalid argument (max time live connection)\n");
				goto lbl_help;
			}
		} else if (strcmp(argv[i], "-d") == 0) {
			is_debug_cmds = 1;
		} else if (strcmp(argv[i], "-h") == 0) {
			goto lbl_help;
		}
	}

	if((count_ssh_ports <= 0) && (count_telnet_ports <= 0)) {
		printf("Invalid argument (not have SSH and telnet ports, \"-ps\" and \"-pt\" arguments)\n");
		goto lbl_help;
	}


	if (is_recive_ip_port_from_stdin) {
		is_have_target_address = 0;
		target_address = NULL;
		stdin_buf = (char*)malloc(stdin_buf_len);
		have_stdin_event = event_create();
		continue_read_stdin = event_create();
		have_stdout_event = event_create();
		thread_create(stdin_read_worker, NULL);
		thread_create(stdout_write_worker, NULL);
		telnet_ssh_main_loop();
		/* Not reached */
		return 0;
	}

	if (target_address == NULL) {
		printf("Invalid argument (not have address)\n");
		goto lbl_help;
	}

	/* Brut address from programm argument*/

	stdin_buf = (char*)malloc(stdin_buf_len);
	have_stdin_event = event_create();
	continue_read_stdin = event_create();
	have_stdout_event = event_create();
	thread_create(stdout_write_worker, NULL);

	telnet_ssh_main_loop();

	return 0;
}

int nonblock_stdin_gets(char* dest, int dest_len) {
	int l;
	if (event_is_set(have_stdin_event, 0) == 1) {
		if (dest_len <= 0) {
			l = dest_len;
		} else {
			for (l = 0; stdin_buf[l] != '\0'; l++);
			if (l > dest_len)
				l = dest_len - 1;
			memcpy(dest, stdin_buf, l);
			dest[l] = '\0';
		}
		event_reset(have_stdin_event);
		event_set(continue_read_stdin);
		return l;
	}
	return -1;
}

int nonblock_stdin_eof() {
	return util_atomic_load(&is_stdin_eof);
}

int nonblock_stdin_ready_to_gets() {
	return event_is_set(have_stdin_event, 0) == 1;
}


static void stdin_read_worker(void* data) {
	while (1) {
		if (fgets(stdin_buf, stdin_buf_len - 1, stdin) == NULL) {
			//Is have eof
			util_atomic_store(&is_stdin_eof, 1);
			stdin_buf[0] = '\0';
			sleep_millisec(200);
			continue;
		}
		stdin_buf[stdin_buf_len - 1] = '\0';
		event_set(have_stdin_event);
		event_is_set(continue_read_stdin, 0x7fffffff);
		event_reset(continue_read_stdin);
	}
}


int nonblock_printf(const char *fmt, ...) {
	va_list args;
	char buf[8192];
	int len;
	va_start(args, fmt);
	len = vsnprintf(buf, sizeof(buf), fmt, args);
	nonblock_puts(buf);
	va_end(args);
	return len;
}

void nonblock_puts(char* str) {
	size_t len = 0;
	for (; str[len] != '\0'; len++);
	stdout_list_t* new_str = malloc(sizeof(stdout_list_t) + len + 2);
	memcpy(new_str->text, str, len + 1);
	new_str->next = NULL;

	util_atomic_lock_write(&stdout_list_locker);
	if (last_stdout != NULL)
		last_stdout->next = new_str;
	last_stdout = new_str;
	if (first_stdout == NULL)
		first_stdout = new_str;
	count_in_stdout_fifo++;
	util_atomic_unlock_write(&stdout_list_locker);

	event_set(have_stdout_event);
}

void nonblock_stdout_flush() {
	while (util_atomic_load(&count_in_stdout_fifo) > 0)
		sleep_millisec(20);
}

int stdout_fifo_len() {
	return util_atomic_load(&count_in_stdout_fifo);
}

static void stdout_write_worker(void* data) {
	stdout_list_t* cur_out = NULL;

	while (1) {
		util_atomic_lock_write(&stdout_list_locker);
		if ((cur_out = first_stdout) != NULL) {
			if ((first_stdout = first_stdout->next) == NULL)
				last_stdout = NULL;
			count_in_stdout_fifo--;
		}
		util_atomic_unlock_write(&stdout_list_locker);
		if (cur_out != NULL) {
			printf("%s", cur_out->text);
			free(cur_out);
			fflush(stdout);
		} else {
			event_is_set(have_stdout_event, 0x7fffffff);
			event_reset(have_stdout_event);
		}
	}
}
