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



#define	MSG_NOSIGNAL 0

#define poll WSAPoll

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


#include "main.h"
#include "utils.h"
#include "ssh.h"
#include "telnet.h"
#include "cmd_handlers.h"


int max_conn_count = 256;

static int consume_iacs(scanner_connection *conn);
static int consume_user_prompt(scanner_connection *conn);
static int consume_pass_prompt(scanner_connection *conn);
static int consume_any_prompt(scanner_connection *conn);
static int consume_enter_login(scanner_connection *conn);
static int consume_enter_password(scanner_connection *conn);
static int can_consume(scanner_connection *conn, uint8_t *ptr, int amount);

int parse_task(char* s, cmd_task** dest_ssh_task, cmd_task** dest_telnet_task);
static int get_count_conn_with_same_id_port_ip(scanner_connection** conntbl, int count_conn, scanner_connection* conn);
static void print_message_when_fail(scanner_connection** conntbl, int count_conn, scanner_connection* conn);

int conn_write(scanner_connection* conn, const void* buf, int len) {
	int written = 0;
	if ((len > 0) && (len > (sizeof(conn->wrbuf) - conn->wrbuf_sz))) {
		if (conn_write(conn, NULL, 0) < 0) //trying flush buff
			return -1;
		if ((len > (sizeof(conn->wrbuf) - conn->wrbuf_sz)) && (conn->wrbuf_sz == 0)) { //if data gr then buf
			written = send(conn->fd, (const char*)buf, len, MSG_NOSIGNAL);
			if (written > 0) {
				buf = ((char*)buf) + written;
				len -= written;
			}
		} else if (len > (sizeof(conn->wrbuf) - conn->wrbuf_sz)) {
			return -1;
		}
	}
	if (len > 0) {
		memcpy(conn->wrbuf + conn->wrbuf_sz, buf, len);
		conn->wrbuf_sz += len;
	}

	if (conn->wrbuf_sz > 0) {
		written = send(conn->fd, (const char*)conn->wrbuf, conn->wrbuf_sz, MSG_NOSIGNAL);
		if (written > 0) {
			conn->wrbuf_sz -= written;
			memmove(conn->wrbuf, conn->wrbuf + written, conn->wrbuf_sz);
		}
	}
	return written;
}

#define conn_remove_elem(index) do {\
					if(is_print_mes_not_brut && !conntbl[index]->is_complited) print_message_when_fail(conntbl, count_conn, conntbl[index]);\
					if(conntbl[index]->cmd_handlers != NULL)\
						((cmd_handlers_t*)conntbl[index]->cmd_handlers)->close_handler(conntbl[index]);\
					if(conn_is_ssh(conntbl[index]))ssh_end_session(conntbl[index]);\
					count_conn--;\
					if(conntbl[index]->fd != -1)\
						closesocket(conntbl[index]->fd);\
					if(conntbl[index]->hostname != NULL)\
						fastalloc_strfree16(conntbl[index]->hostname);\
					if(conntbl[index]->id_by_user != NULL)\
						fastalloc_strfree16(conntbl[index]->id_by_user);\
					if(conntbl[index]->login != NULL)\
						fastalloc_strfree16(conntbl[index]->login);\
					if(conntbl[index]->pass != NULL)\
						fastalloc_strfree16(conntbl[index]->pass);\
					delete_cmd_args(conntbl[index]->args, conntbl[index]->args_count);\
					memcpy(polldata +(index), polldata + count_conn, sizeof(struct pollfd));\
					fastalloc_free(sizeof(*(conntbl[index])),conntbl[index]);\
					conntbl[index] = conntbl[count_conn];\
					} while(0)

#define conn_remove_elem_when_complite(index) do {\
					if(conntbl[index]->cmd_handlers != NULL)\
						((cmd_handlers_t*)conntbl[index]->cmd_handlers)->close_handler(conntbl[index]);\
					if(conn_is_ssh(conntbl[index]))ssh_end_session(conntbl[index]);\
					count_conn--;\
					if(conntbl[index]->fd != -1)\
						closesocket(conntbl[index]->fd);\
					if(conntbl[index]->hostname != NULL)\
						fastalloc_strfree16(conntbl[index]->hostname);\
					if(conntbl[index]->id_by_user != NULL)\
						fastalloc_strfree16(conntbl[index]->id_by_user);\
					if(conntbl[index]->login != NULL)\
						fastalloc_strfree16(conntbl[index]->login);\
					if(conntbl[index]->pass != NULL)\
						fastalloc_strfree16(conntbl[index]->pass);\
					delete_cmd_args(conntbl[index]->args, conntbl[index]->args_count);\
					memcpy(polldata +(index), polldata + count_conn, sizeof(struct pollfd));\
					fastalloc_free(sizeof(*(conntbl[index])),conntbl[index]);\
					conntbl[index] = conntbl[count_conn];\
					} while(0)


static int get_count_conn_with_same_id_port_ip(scanner_connection** conntbl, int count_conn, scanner_connection* conn) {
	unsigned int id = conn->id;
	int result_count = 0;
	for (unsigned int i = 0; i < count_conn; i++) {
		if (
			(conntbl[i]->id == id) &&
			(conntbl[i]->addr6.sin6_port == conn->addr6.sin6_port) &&
			(conntbl[i]->addr6.sin6_family == conn->addr6.sin6_family) &&
			(
				(conn->addr6.sin6_family == AF_INET6) ?
				(memcmp(&conn->addr6.sin6_addr, &conntbl[i]->addr6.sin6_addr, sizeof(conn->addr6.sin6_addr)) == 0) :
				(memcmp(&conn->addr4.sin_addr, &conntbl[i]->addr4.sin_addr, sizeof(conn->addr4.sin_addr)) == 0)
			)
		) {
			result_count++;
		}
	}
	return result_count;
}

static void print_message_when_fail(scanner_connection** conntbl, int count_conn, scanner_connection* conn) {
	int c = get_count_conn_with_same_id_port_ip(conntbl, count_conn, conn);
	if (c == 1) {
		char buf[256];
		if (conn->hostname == NULL)
			sockaddr_to_str(&conn->addr4, buf, sizeof(buf));
		if (conn->id_by_user == NULL) {
			nonblock_printf(
				"failed %s %i\n",
				(conn->hostname == NULL) ? buf : conn->hostname,
				(int)htons(conn->addr4.sin_port)
			);
		} else {
			nonblock_printf(
				"failed %s %i %s\n",
				(conn->hostname == NULL) ? buf : conn->hostname,
				(int)htons(conn->addr4.sin_port),
				conn->id_by_user
			);
		}
	}
}

static void print_message_when_found(scanner_connection* conn) {
	//char buf[256];
	//if (conn->hostname == NULL)
	//	sockaddr_to_str(&conn->addr4, buf, sizeof(buf));

	//if (conn->id_by_user == NULL) {
	//	nonblock_printf(
	//		"%s %i %s:%s\n",
	//		(conn->hostname == NULL) ? buf : conn->hostname,
	//		(int)htons(conn->addr4.sin_port),
	//		auths[conn->index_auth].username,
	//		auths[conn->index_auth].password
	//	);
	//} else {
	//	nonblock_printf(
	//		"%s %i %s:%s %s\n",
	//		(conn->hostname == NULL) ? buf : conn->hostname,
	//		(int)htons(conn->addr4.sin_port),
	//		auths[conn->index_auth].username,
	//		auths[conn->index_auth].password,
	//		conn->id_by_user
	//	);
	//}
}

static void setup_connection(scanner_connection *conn, struct pollfd* connfd){
	if (conn->fd != -1)
		closesocket(conn->fd);
	if ((connfd->fd = conn->fd = socket(conn->addr4.sin_family, SOCK_STREAM, 0)) == -1) {
		conn->state = SC_CLOSED;
		return;
	}

	conn->rdbuf_pos = 0;
	conn->wrbuf_sz = 0;
	conn->rdbuf[0] = '\0';
	conn->wrbuf[0] = '\0';

	sock_switch_non_block(conn->fd, 1);
	//fcntl(conn->fd, F_SETFL, O_NONBLOCK | fcntl(conn->fd, F_GETFL, 0));

	conn->start_work = conn->last_recv = time(NULL);
	conn->state = SC_CONNECTING;
	connect(
		conn->fd, 
		(struct sockaddr *)&conn->addr4, 
		(conn->addr4.sin_family == AF_INET6)?sizeof(struct sockaddr_in6):sizeof(struct sockaddr_in)
	);

	connfd->events = POLLOUT;
	connfd->revents = 0;
}

int telnet_ssh_main_loop() {
	cmd_task* ssh_task = NULL;
	cmd_task* telnet_task = NULL;
	int count_conn = 0;
	int count_tbl = 0;
	scanner_connection* conn = NULL;
	scanner_connection** conntbl = NULL;
	time_t timeout;
	time_t cur_time;
	int consumed;
	struct pollfd* pll;
	struct pollfd* polldata = NULL;
	char stdin_buf[8192];

	while (1) {
		int poll_res;
		if (count_conn > 0) {
			poll_res = poll(polldata, count_conn, 100);
		} else {
			sleep_millisec(100);
			poll_res = 0;
		}
		if (
			(
				nonblock_stdin_eof() ||
				(is_have_target_address && (target_address == NULL))
			) && 
			(count_conn <= 0)
		) { //Is adress from programm argument has been processed
				nonblock_stdout_flush();
				exit(0);
		}
		if (
			(count_conn < max_conn_count) &&
			((is_have_target_address)? (target_address != NULL): nonblock_stdin_ready_to_gets()) &&
			(stdout_fifo_len() < 4)
		) {

			if (ssh_task != NULL) {
				delete_cmd_task(ssh_task);
				ssh_task = NULL;
			}
			if (telnet_task != NULL) {
				delete_cmd_task(telnet_task);
				telnet_task = NULL;
			}
			if (target_address != NULL) {
				parse_task(target_address, &ssh_task, &telnet_task);
				target_address = NULL;
			} else {
				nonblock_stdin_gets(stdin_buf, sizeof(stdin_buf));
				parse_task(stdin_buf, &ssh_task, &telnet_task);
			}


			//if ((ssh_task != NULL) && (ssh_task->count_ports > 0)) {
			//	ssh_process_task(ssh_task);
			//}
			
			if ((telnet_task != NULL) && (telnet_task->login != NULL) && (telnet_task->pass != NULL) && (telnet_task->count_ports > 0)) {
				if (count_tbl < (count_conn + telnet_task->count_ports)) {
					conntbl = (scanner_connection**)fastalloc_realloc16(sizeof(scanner_connection*) * count_conn, conntbl, sizeof(scanner_connection*) * (count_conn + telnet_task->count_ports));
					polldata = (struct pollfd*)fastalloc_realloc16(sizeof(struct pollfd) * count_conn, polldata, sizeof(struct pollfd) *  (count_conn + telnet_task->count_ports));
					count_tbl = count_conn + telnet_task->count_ports;
				}
				for (int i = 0; i < telnet_task->count_ports; i++) {
						int index = count_conn + i;
						conntbl[index] = (scanner_connection*)fastalloc_calloc(sizeof(scanner_connection));

						conntbl[index]->state = SC_CLOSED;
						conntbl[index]->fd = -1;
						conntbl[index]->last_recv_wait_time = send_recv_waiting_time;
						conntbl[index]->max_live_time_ses = max_live_time_session;

						memcpy(&(conntbl[index]->addr6), &(telnet_task->addr6), sizeof(telnet_task->addr6));
						conntbl[index]->addr6.sin6_port = htons(telnet_task->ports[i]);

						conntbl[index]->login = fastalloc_strdup16(telnet_task->login);
						conntbl[index]->pass = fastalloc_strdup16(telnet_task->pass);

						if (telnet_task->hostname != NULL)
							conntbl[index]->hostname = fastalloc_strdup16(telnet_task->hostname);
						else
							conntbl[index]->hostname = NULL;

						conntbl[index]->id = telnet_task->id;
						if (telnet_task->id_by_user != NULL)
							conntbl[index]->id_by_user = fastalloc_strdup16(telnet_task->id_by_user);

						if (telnet_task->count_ports == 1) {
							conntbl[index]->args = telnet_task->args;
							conntbl[index]->args_count = telnet_task->args_count;
							telnet_task->args = NULL;
							telnet_task->args_count = 0;
						} else {
							conntbl[index]->args = dup_cmd_args(telnet_task->args, conntbl[index]->args_count = telnet_task->args_count);
						}
						
						{
							char buf[32];
							snprintf(buf, sizeof(buf) - 1, "%i", (int)telnet_task->ports[i]);
							cmd_args_set(conntbl[index]->args, conntbl[index]->args_count, "__port", buf);
						}
						cmd_args_set(conntbl[index]->args, conntbl[index]->args_count, "__is_ssh", "0");
						conntbl[index]->cmd_handlers = &cmd_handlers;

						setup_connection(conntbl[index], polldata + index);
						((cmd_handlers_t*)conntbl[index]->cmd_handlers)->open_handler(conntbl[index]);
				}
				count_conn += telnet_task->count_ports;
			}

			if ((ssh_task != NULL) && (ssh_task->login != NULL) && (ssh_task->pass != NULL) && (ssh_task->count_ports > 0)) {
				if (count_tbl < (count_conn + ssh_task->count_ports)) {
					conntbl = (scanner_connection**)fastalloc_realloc16(sizeof(scanner_connection*) * count_conn, conntbl, sizeof(scanner_connection*) * (count_conn + ssh_task->count_ports));
					polldata = (struct pollfd*)fastalloc_realloc16(sizeof(struct pollfd) * count_conn, polldata, sizeof(struct pollfd) * (count_conn + ssh_task->count_ports));
					count_tbl = count_conn + ssh_task->count_ports;
				}
				for (int i = 0; i < ssh_task->count_ports; i++) {
						int index = count_conn + i;
						conntbl[index] = (scanner_connection*)fastalloc_calloc(sizeof(scanner_connection));

						conntbl[index]->state = SC_CLOSED;
						conntbl[index]->fd = -1;
						conntbl[index]->last_recv_wait_time = send_recv_waiting_time;
						conntbl[index]->max_live_time_ses = max_live_time_session;
						memcpy(&(conntbl[index]->addr6), &(ssh_task->addr6), sizeof(ssh_task->addr6));
						conntbl[index]->addr6.sin6_port = htons(ssh_task->ports[i]);

						conntbl[index]->login = fastalloc_strdup16(ssh_task->login);
						conntbl[index]->pass = fastalloc_strdup16(ssh_task->pass);

						if (ssh_task->hostname != NULL)
							conntbl[index]->hostname = fastalloc_strdup16(ssh_task->hostname);
						else
							conntbl[index]->hostname = NULL;

						conntbl[index]->id = ssh_task->id;
						if (ssh_task->id_by_user != NULL)
							conntbl[index]->id_by_user = fastalloc_strdup16(ssh_task->id_by_user);

						if (ssh_task->count_ports == 1) {
							conntbl[index]->args = ssh_task->args;
							conntbl[index]->args_count = ssh_task->args_count;
							ssh_task->args = NULL;
							ssh_task->args_count = 0;
						} else {
							conntbl[index]->args = dup_cmd_args(ssh_task->args, conntbl[index]->args_count = ssh_task->args_count);
						}
						
						{
							char buf[32];
							snprintf(buf, sizeof(buf) - 1, "%i", (int)ssh_task->ports[i]);
							cmd_args_set(conntbl[index]->args, conntbl[index]->args_count, "__port", buf);
						}

						cmd_args_set(conntbl[index]->args, conntbl[index]->args_count, "__is_ssh", "1");

						conntbl[index]->cmd_handlers = &cmd_handlers;
						setup_connection(conntbl[index], polldata + index);
						if (conntbl[index]->fd != -1)
							ssh_start_session(conntbl[index], polldata + index);
						((cmd_handlers_t*)conntbl[index]->cmd_handlers)->open_handler(conntbl[index]);
				}
				count_conn += ssh_task->count_ports;
			}
			
		}

		cur_time = time(NULL);

		for (int i = 0; i < count_conn; i++) {
			conn = conntbl[i];
			pll = polldata + i;
			if (!conn_is_ssh(conn)) {
				if (pll->revents & POLLIN) {
					int res = recv(pll->fd, conn->rdbuf + conn->rdbuf_pos, sizeof(conn->rdbuf) - conn->rdbuf_pos, MSG_NOSIGNAL);
					if (res > 0) {
						conn->rdbuf_pos += res;
						if (conn->rdbuf_pos < sizeof(conn->rdbuf))
							conn->rdbuf[conn->rdbuf_pos] = '\0';
						conn->last_recv = cur_time;
					} else if (res == 0) {
						//https://stackoverflow.com/questions/74627334/no-pollhup-event-when-poll-on-tcp-socket-and-remote-closed
						//https://comp.unix.programmer.narkive.com/T2jqK1dP/can-poll-2-detect-a-closed-socket
						//SOL_SOCKET SO_KEEPALIVE
						pll->revents |= POLLHUP;
					}
				}
				if ((conn->wrbuf_sz > 0) || (conn->state == SC_CONNECTING))
					pll->events |= POLLOUT;
				else
					pll->events &= (~POLLOUT);

				if (pll->revents & POLLOUT) {
					if (conn->state == SC_CONNECTING) {
						conn->state = SC_HANDLE_IACS;
						pll->events |= POLLIN;
					}

					int res = conn_write(conn, NULL, 0); //flush conn->wrbuf

					if (res > 0)
						conn->last_recv = cur_time;
				}
			} else {
				if ((pll->revents & (POLLIN | POLLOUT)) || (((cmd_handlers_t*)conn->cmd_handlers)->read_handler(conn, NULL, 1) > 0)) {
					int res = ssh_process_session(conn, pll);
					if (res == JMPRET_EXIT) {
						pll->revents |= POLLHUP;
					} /*else if (res == JMPRET_LOGIN_PASS_FOUND) {
						print_message_when_found(conn);
						union {
							struct sockaddr_in6 addr6;
							struct sockaddr_in addr4;
						} addr;
						memcpy(&addr, &conn->addr6, sizeof(conn->addr6));
						unsigned int temp_id = conn->id;
						for (int j = 0; j < count_conn; j++) {
							if (
								(conntbl[j]->addr6.sin6_port == addr.addr6.sin6_port) &&
								(conntbl[j]->addr6.sin6_family == addr.addr6.sin6_family) &&
								(
									(addr.addr6.sin6_family == AF_INET6) ?
									(memcmp(&addr.addr6.sin6_addr, &conntbl[j]->addr6.sin6_addr, sizeof(addr.addr6.sin6_addr)) == 0) :
									(memcmp(&addr.addr4.sin_addr, &conntbl[j]->addr4.sin_addr, sizeof(addr.addr4.sin_addr)) == 0)
								) &&
								(!is_print_mes_not_brut || (temp_id == conntbl[j]->id))
							) {
								conn_remove_elem_when_complite(j);
								if (j <= i)
									i--;
								j--;
							}
						}
						continue;
					}*/ else if (res == JMPRET_LOGIN_PASS_WRONG) {
						conn_remove_elem(i);
						i--;
						continue;
					}
				}
			}
			if ((cur_time - conn->start_work) > conn->max_live_time_ses)
				goto lbl_close_conn;
			timeout = ((conn->state > SC_CONNECTING) ? conn->last_recv_wait_time : 5);
			if (
				((cur_time - conn->last_recv) > timeout) || 
				(pll->revents & (POLLHUP | POLLNVAL | POLLERR))
			) {
				if (conn->fd != -1) {
					closesocket(conn->fd);
					conn->fd = -1;
				}

				if (conn->state > SC_HANDLE_IACS) {
					if (++(conn->tries) == 1) {
						conn->tries = 0;
						conn->state = SC_CLOSED;
					} else {
						if (!conn_is_ssh(conn)) {
							((cmd_handlers_t*)conn->cmd_handlers)->close_handler(conn);
							setup_connection(conn, pll);
							((cmd_handlers_t*)conn->cmd_handlers)->open_handler(conn);
						} else {
							((cmd_handlers_t*)conn->cmd_handlers)->close_handler(conn);
							ssh_end_session(conn);
							setup_connection(conn, pll);
							if (conn->fd != -1)
								ssh_start_session(conn, pll);
							((cmd_handlers_t*)conn->cmd_handlers)->open_handler(conn);
						}
					}
				} else {
					conn->tries = 0;
					conn->state = SC_CLOSED;
				}

				if (conn->state == SC_CLOSED) {
lbl_close_conn:
					conn_remove_elem(i);
					i--;
				}
				continue;
			}
		}

		for (int i = 0; i < count_conn; i++) {
			conn = conntbl[i];
			pll = polldata + i;
			if (conn_is_ssh(conn))
				continue;
			int is_break = 0;
			while (1) {
				consumed = 0;
				switch (conn->state)
				{
				case SC_HANDLE_IACS:
					if ((consumed = consume_iacs(conn)) > 0) {
						conn->state = SC_WAITING_USERNAME;
					} else if (consume_enter_login(conn) > 0) {
						conn->state = SC_WAITING_USERNAME;
					} else if (consume_enter_password(conn) > 0) {
						conn->state = SC_WAITING_PASSWORD;
					} else if (consume_any_prompt(conn) > 0) {
						conn->state = SC_WAITING_ENABLE_RESP;
					}
					break;
				case SC_WAITING_USERNAME:
					if ((consumed = consume_enter_login(conn)) > 0) {
						conn_write_to_buf(conn, conn->login, strlen(conn->login));
						conn_write_to_buf(conn, "\r\n", 2);
						conn_flush_buf(conn);
						conn->state = SC_WAITING_PASSWORD;
					} else if (consume_enter_password(conn) > 0) {
						conn->state = SC_WAITING_PASSWORD;
					} else if (consume_any_prompt(conn) > 0) {
						conn->state = SC_WAITING_ENABLE_RESP;
					} else if(conn->rdbuf_pos > 0) {
						conn->state = SC_HANDLE_IACS;
					}
					break;
				case SC_WAITING_PASSWORD:
					if (consume_enter_login(conn) > 0) {
						goto lbl_get_new_login_pass;
					} else if ((consumed = consume_enter_password(conn)) > 0) {
						conn_write_to_buf(conn, conn->pass, strlen(conn->pass));
						conn_write_to_buf(conn, "\r\n", 2);
						conn_flush_buf(conn);
						conn->state = SC_WAITING_PASSWD_RESP;
					} else if (consume_any_prompt(conn) > 0) {
						conn->state = SC_WAITING_ENABLE_RESP;
					}
					break;
				case SC_WAITING_PASSWD_RESP:

					if (consume_enter_login(conn) > 0) {
lbl_get_new_login_pass:
						conn_remove_elem(i);
						i--;
						goto lbl_continue2;
					} else if (consume_enter_password(conn) > 0) {
lbl_get_new_login_pass2:
						conn_remove_elem(i);
						i--;
						goto lbl_continue2;
					} else if ((consumed = consume_any_prompt(conn)) > 0) {
						conn_write_to_buf(conn, "\r\n", 2);
						conn_flush_buf(conn);
						conn->state = SC_WAITING_ENABLE_RESP;
					} else if(conn->rdbuf_pos >= sizeof(conn->rdbuf)) {
						conn->rdbuf_pos -= 10;
						memmove(conn->rdbuf, conn->rdbuf + 10, conn->rdbuf_pos);
					}
					break;
				case SC_WAITING_ENABLE_RESP:
					if (consume_enter_login(conn) > 0) {
						goto lbl_get_new_login_pass;
					} else if (consume_enter_password(conn) > 0) {
						goto lbl_get_new_login_pass2;
					} else if(consume_any_prompt(conn) > 0) {
						conn->state = SC_WAITING_SYSTEM_RESP;
						

						//print_message_when_found(conn);
						//union {
						//	struct sockaddr_in6 addr6;
						//	struct sockaddr_in addr4;
						//} addr;
						//memcpy(&addr, &conn->addr6, sizeof(conn->addr6));
						//unsigned int temp_id = conn->id;
						//for (int j = 0; j < count_conn; j++) {
						//	if (
						//		(conntbl[j]->addr6.sin6_port == addr.addr6.sin6_port) &&
						//		(conntbl[j]->addr6.sin6_family == addr.addr6.sin6_family) &&
						//		(
						//		(addr.addr6.sin6_family == AF_INET6) ?
						//			(memcmp(&addr.addr6.sin6_addr, &conntbl[j]->addr6.sin6_addr, sizeof(addr.addr6.sin6_addr)) == 0) :
						//			(memcmp(&addr.addr4.sin_addr, &conntbl[j]->addr4.sin_addr, sizeof(addr.addr4.sin_addr)) == 0)
						//			) &&
						//			(!is_print_mes_not_brut || (temp_id == conntbl[j]->id))
						//		) {
						//		conn_remove_elem_when_complite(j);
						//		if (j <= i)
						//			i--;
						//		j--;
						//	}
						//}
						//goto lbl_continue2;
					}
					break;
				case SC_WAITING_SYSTEM_RESP:
					if (conn->rdbuf_pos > 0) {
						int res = ((cmd_handlers_t*)conn->cmd_handlers)->write_handler(conn, conn->rdbuf, conn->rdbuf_pos);
						if (res <= 0) {
							if (res < 0 && errno != EINTR) {
								conn_remove_elem(i);
								i--;
								goto lbl_continue2;
							}
						} else {
							consumed = res;
						}
					}

					if (conn->wrbuf_sz < sizeof(conn->wrbuf)) {
						int res = ((cmd_handlers_t*)conn->cmd_handlers)->read_handler(conn, conn->wrbuf + conn->wrbuf_sz, sizeof(conn->wrbuf) - conn->wrbuf_sz);
						if (res <= 0) {
							if (res == 0 || errno != EINTR) {
								conn_remove_elem(i);
								i--;
								goto lbl_continue2;
							}
						} else {
							conn->wrbuf_sz += res;
							conn_flush_buf(conn);
						}
					}
					if (conn->wrbuf_sz > 0)
						pll->events |= POLLOUT;
					is_break = 1;
					break;
				default:
					consumed = 0;
					break;
				}
				if (consumed == 0) {
					break;
				} else {
					if (consumed > conn->rdbuf_pos)
						consumed = conn->rdbuf_pos;

					conn->rdbuf_pos -= consumed;
					memmove(conn->rdbuf, conn->rdbuf + consumed, conn->rdbuf_pos);
					if(conn->rdbuf_pos < sizeof(conn->rdbuf))
						conn->rdbuf[conn->rdbuf_pos] = '\0';
					if (is_break)
						break;
				}
			}
		lbl_continue2:;
		}
	}

	return 1;
}


static int consume_iacs(struct scanner_connection *conn) {
	int consumed = 0;
	uint8_t *ptr = (uint8_t*)conn->rdbuf;

	while (consumed < conn->rdbuf_pos) {
		int i;

		if (*ptr != 0xff) {
			break;
		} else if (*ptr == 0xff) {
			if (!can_consume(conn, ptr, 1))
				break;
			if (ptr[1] == 0xff) {
				ptr += 2;
				consumed += 2;
				continue;
			} else if (ptr[1] == 0xfd) {
				static const uint8_t tmp1[3] = { 255, 251, 31 };
				static const uint8_t tmp2[9] = { 255, 250, 31, 0, 80/*width*/, 0, 24, 255, 240 };

				if (!can_consume(conn, ptr, 2))
					break;
				if (ptr[2] != 31)
					goto iac_wont;

				ptr += 3;
				consumed += 3;
				conn_write_to_buf(conn, tmp1, 3);
				conn_write_to_buf(conn, tmp2, 9);
				conn_flush_buf(conn);
			} else {
iac_wont:
				if (!can_consume(conn, ptr, 2))
					break;

				for (i = 0; i < 3; i++) {
					if (ptr[i] == 0xfd)
						ptr[i] = 0xfc;
					else if (ptr[i] == 0xfb)
						ptr[i] = 0xfd;
				}
				conn_write_to_buf(conn, ptr, 3);
				conn_flush_buf(conn);
				ptr += 3;
				consumed += 3;
			}
		}
	}
	//conn_flush_buf(conn);

	return consumed;
}

static int consume_enter_login(scanner_connection *conn) {
	int tmp, i;
	if (
		((tmp = util_memsearch_back(conn->rdbuf, conn->rdbuf_pos, "login", 5)) != -1) ||
		((tmp = util_memsearch_back(conn->rdbuf, conn->rdbuf_pos, "Login", 5)) != -1) ||
		((tmp = util_memsearch_back(conn->rdbuf, conn->rdbuf_pos, "enter", 5)) != -1) ||
		((tmp = util_memsearch_back(conn->rdbuf, conn->rdbuf_pos, "Enter", 5)) != -1)
	) {

		for (i = tmp; i < conn->rdbuf_pos; i++) {
			if ((conn->rdbuf[i] == ' ') || (conn->rdbuf[i] == '\t'))
				continue;
			if (conn->rdbuf[i] == ':')
				tmp = i + 1;
			break;
		}
		if ((conn->rdbuf_pos - tmp) > 7)
			return 0;
		return tmp;
	}
	return 0;
}

static int consume_enter_password(scanner_connection *conn) {
	int tmp, i;
	if (
		((tmp = util_memsearch_back(conn->rdbuf, conn->rdbuf_pos, "password", 8)) != -1) ||
		((tmp = util_memsearch_back(conn->rdbuf, conn->rdbuf_pos, "Password", 8)) != -1)
	) {
		for (i = tmp; i < conn->rdbuf_pos; i++) {
			if ((conn->rdbuf[i] == ' ') || (conn->rdbuf[i] == '\t'))
				continue;
			if (conn->rdbuf[i] == ':')
				tmp = i + 1;
			break;
		}
		if ((conn->rdbuf_pos - tmp) > 7)
			return 0;
		return tmp;
	}
	return 0;
}

static int consume_any_prompt(scanner_connection *conn) {
	int i, prompt_ending = -1;

	for (i = conn->rdbuf_pos - 1; i >= 0; i--) {
		char p = conn->rdbuf[i];
		if (/*conn->rdbuf[i] == ':' ||*/ p == '>' || p == '$' || p == '#' || p == '%') {
			prompt_ending = i + 1;
			break;
		} else if (p == ' ' || p == '\t') {
			continue;
		}
		break;
	}

	if (prompt_ending == -1)
		return 0;
	else
		return prompt_ending;
}


static int can_consume(struct scanner_connection *conn, uint8_t *ptr, int amount) {
	uint8_t *end = ((uint8_t*)conn->rdbuf) + conn->rdbuf_pos;
	return ptr + amount < end;
}

cmd_task* new_cmd_task() {
	return (cmd_task*)fastalloc_calloc(sizeof(cmd_task));
}

void delete_cmd_task(cmd_task* bt) {
	if (bt->ports != NULL)
		fastalloc_free16(bt->count_ports * sizeof(bt->ports[0]), bt->ports);
	if (bt->hostname != NULL)
		fastalloc_strfree16(bt->hostname);
	if (bt->id_by_user != NULL)
		fastalloc_strfree16(bt->id_by_user);
	if (bt->login != NULL)
		fastalloc_strfree16(bt->login);
	if (bt->pass != NULL)
		fastalloc_strfree16(bt->pass);
	if (bt->args != NULL)
		delete_cmd_args(bt->args, bt->args_count);
	fastalloc_free(sizeof(*bt), bt);
}

void delete_cmd_args(cmd_arg_t* args, int count_args) {
	for (int i = 0; i < count_args; i++) {
		if (args[i].name != NULL)
			fastalloc_strfree16(args[i].name);
		if (args[i].val != NULL)
			fastalloc_strfree16(args[i].val);
	}
	if(args != NULL)
		fastalloc_free16(count_args * sizeof(cmd_arg_t), args);
}

cmd_arg_t* dup_cmd_args(cmd_arg_t* src_args, int count_args) {
	cmd_arg_t* res = fastalloc_alloc16(count_args * sizeof(cmd_arg_t));
	memset(res, 0, count_args * sizeof(cmd_arg_t));
	for (int i = 0; i < count_args; i++) {
		if (src_args[i].name != NULL)
			res[i].name = fastalloc_strdup16(src_args[i].name);
		if (src_args[i].val != NULL)
			res[i].val = fastalloc_strdup16(src_args[i].val);
	}
	return res;
}

static unsigned int task_id = 1;

int parse_task(char* s, cmd_task** dest_ssh_task, cmd_task** dest_telnet_task) {
	int is_increment_id = 0;
	struct addrinfo hi = { 0 }, *ah = NULL, *i;
	char* c = s, *m = s + strlen(s);
	char* start_host, *end_host,
		*start_port, *end_port, 
		*start_login, *end_login,
		*start_password, *end_password, 
		*start_arg_name, *end_arg_name,
		*start_arg_val, *end_arg_val;

	cmd_arg_t* args = NULL;
	int count_args = 0;

	*dest_ssh_task = NULL;
	*dest_telnet_task = NULL;


	for (; (c < m) && ((*c == ' ') || (*c == '\t')); c++);
	start_host = c;
	for (; (c < m) && ((*c != ' ') && (*c != '\t') && (*c != '\r') && (*c != '\n')); c++);
	end_host = c;
	
	for (; (c < m) && ((*c == ' ') || (*c == '\t')); c++);
	start_port = c;
	for (; (c < m) && ((*c != ' ') && (*c != '\t') && (*c != '\r') && (*c != '\n')); c++);
	end_port = c;

	for (; (c < m) && ((*c == ' ') || (*c == '\t')); c++);
	start_login = c;
	for (; (c < m) && ((*c != ' ') && (*c != '\t') && (*c != '\r') && (*c != '\n') && (*c != ':')); c++);
	end_login = c;

	for (; (c < m) && ((*c == ' ') || (*c == '\t') || (*c == ':')); c++);
	start_password = c;
	for (; (c < m) && ((*c != ' ') && (*c != '\t') && (*c != '\r') && (*c != '\n') && (*c != ':')); c++);
	end_password = c;
	//192.168.1.1 23 login:password arg1=ff arg2 arg3 = " 1234 dd" arg4
	for (; c < m;) {
		for (; (c < m) && ((*c == ' ') || (*c == '\t')); c++);
		if (((c + 1) >= m) && ((*c == '\r') || (*c == '\n') || (*c == '\0')))
			break;
		start_arg_name = c;
		for (; (c < m) && ((*c != '=') && (*c != ' ') && (*c != '\t') && (*c != '\r') && (*c != '\n')); c++);
		end_arg_name = c;
		for (; (c < m) && ((*c == ' ') || (*c == '\t')); c++);
		if (*c == '=') {
			c++;
			if (read_file_path_from_string(c, m - c, &start_arg_val, &end_arg_val)) {
				c = end_arg_val + 1;
				*end_arg_val = *end_arg_name = '\0';
				cmd_args_set(args, count_args, start_arg_name, start_arg_val);
			}
		} else {
			*end_arg_name = '\0';
			cmd_args_set(args, count_args, start_arg_name, "");
		}
	}



	//if (is_print_id_by_user) {
	//	for (; (c < m) && ((*c == ' ') || (*c == '\t')); c++);
	//	start_id_by_user = c;
	//	for (; (c < m) && ((*c != ' ') && (*c != '\t') && (*c != '\r') && (*c != '\n')); c++);
	//	end_id_by_user = c;
	//	*end_id_by_user = '\0';
	//}

	*end_port = *end_host = *end_login = *end_password = '\0';

	if (*start_port == '\0')
		start_port = "0";
	if (*start_host == '\0' || *start_login == '\0' || *start_password == '\0') {
		delete_cmd_args(args, count_args);
		return 0;
	}

	if (strcmp(start_host, "failed") == 0) {
		delete_cmd_args(args, count_args);
		return 0;
	}


	cmd_task* new_ssh_task = new_cmd_task();
	cmd_task* new_telnet_task = new_cmd_task();



	hi.ai_family = AF_UNSPEC;
	hi.ai_socktype = SOCK_STREAM; // SOCK_STREAM;
	hi.ai_protocol = IPPROTO_TCP; // IPPROTO_TCP;
	hi.ai_flags = 0;//AI_ALL;

	if (getaddrinfo(start_host, start_port, &hi, &ah) != 0) {
		delete_cmd_task(new_telnet_task);
		delete_cmd_task(new_ssh_task);
		delete_cmd_args(args, count_args);
		return 0;
	}

	for (i = ah; i != NULL; i = i->ai_next) {
		memcpy(&(new_ssh_task->addr4), i->ai_addr, i->ai_addrlen);
		memcpy(&(new_telnet_task->addr4), i->ai_addr, i->ai_addrlen);
		break;
	}
	if (i == NULL) {
		if (ah != NULL)
			freeaddrinfo(ah);
		delete_cmd_task(new_telnet_task);
		delete_cmd_task(new_ssh_task);
		delete_cmd_args(args, count_args);
		return 0;
	}
	if (ah != NULL)
		freeaddrinfo(ah);


	//int source_ip1 = -1, source_ip2 = -1, source_ip3 = -1, source_ip4 = -1, source_port = -1;
	//int res = sscanf(
	//	s,
	//	"%i.%i.%i.%i %i",
	//	&source_ip1,
	//	&source_ip2,
	//	&source_ip3,
	//	&source_ip4,
	//	&source_port //Source port
	//);
	//if (res < 4) {
	//	delete_cmd_task(new_telnet_task);
	//	delete_cmd_task(new_ssh_task);
	//	return 0;
	//}

	//new_ssh_task->addr = new_telnet_task->addr = INET_ADDR(source_ip1, source_ip2, source_ip3, source_ip4);
	uint16_t dest_port = htons(new_ssh_task->addr4.sin_port);
	for (int i = 0; i < count_telnet_ports; i++) {
		if (((int)telnet_ports[i]) == dest_port) {
			new_telnet_task->ports = (uint16_t*)fastalloc_realloc16(sizeof(new_telnet_task->ports[0]) * new_telnet_task->count_ports, new_telnet_task->ports, sizeof(new_telnet_task->ports[0]) * (new_telnet_task->count_ports + 1));
			new_telnet_task->ports[new_telnet_task->count_ports] = dest_port;
			new_telnet_task->count_ports++;
		}
	}
	for (int i = 0; i < count_ssh_ports; i++) {
		if (((int)ssh_ports[i]) == dest_port) {
			new_ssh_task->ports = (uint16_t*)fastalloc_realloc16(sizeof(new_ssh_task->ports[0]) * new_ssh_task->count_ports, new_ssh_task->ports, sizeof(new_ssh_task->ports[0]) * (new_ssh_task->count_ports + 1));
			new_ssh_task->ports[new_ssh_task->count_ports] = dest_port;
			new_ssh_task->count_ports++;
		}
	}

	if ((new_telnet_task->count_ports <= 0) && (new_ssh_task->count_ports <= 0)) {
		new_telnet_task->count_ports = count_telnet_ports;
		new_telnet_task->ports = (uint16_t*)fastalloc_realloc16(0, NULL, sizeof(telnet_ports[0]) * count_telnet_ports);
		memcpy(new_telnet_task->ports, telnet_ports, sizeof(telnet_ports[0]) * count_telnet_ports);

		new_ssh_task->count_ports = count_ssh_ports;
		new_ssh_task->ports = (uint16_t*)fastalloc_realloc16(0, NULL, sizeof(ssh_ports[0]) * count_ssh_ports);
		memcpy(new_ssh_task->ports, ssh_ports, sizeof(ssh_ports[0]) * count_ssh_ports);
	}

	if (!is_result_numeric_ip)
		new_telnet_task->hostname = fastalloc_strdup16(start_host);
	else
		new_telnet_task->hostname = NULL;

	if (!is_result_numeric_ip)
		new_ssh_task->hostname = fastalloc_strdup16(start_host);
	else
		new_ssh_task->hostname = NULL;

	cmd_args_set(args, count_args, "__login", start_login);
	cmd_args_set(args, count_args, "__pass", start_password);
	{
		char buf[256];
		if (new_ssh_task->hostname == NULL) {
			sockaddr_to_str(&new_ssh_task->addr4, buf, sizeof(buf));
			cmd_args_set(args, count_args, "__host", buf); //remote host address
		} else {
			cmd_args_set(args, count_args, "__host", new_ssh_task->hostname); //remote host address
		}
	}

	if (is_print_id_by_user) {
		for (int i = 0; i < count_args; i++) {
			if (strcmp(args[i].name, "id") == 0) {
				new_telnet_task->id_by_user = fastalloc_strdup16(args[i].val);
				new_ssh_task->id_by_user = fastalloc_strdup16(args[i].val);
			}
		}
	}
#if	defined(_WIN32)	|| defined(_WIN64)
	cmd_args_set(args, count_args, "__is_win32", "1");
#else
	cmd_args_set(args, count_args, "__is_win32", "0");
#endif
	if (new_telnet_task->count_ports > 0) {
		*dest_telnet_task = new_telnet_task;
		new_telnet_task->id = task_id;
		new_telnet_task->login = fastalloc_strdup16(start_login);
		new_telnet_task->pass = fastalloc_strdup16(start_password);
		is_increment_id = 1;
	} else {
		delete_cmd_task(new_telnet_task);
	}

	if (new_ssh_task->count_ports > 0) {
		*dest_ssh_task = new_ssh_task;
		new_ssh_task->login = fastalloc_strdup16(start_login);
		new_ssh_task->pass = fastalloc_strdup16(start_password);
		new_ssh_task->id = task_id;
		is_increment_id = 1;
	} else {
		delete_cmd_task(new_ssh_task);
	}

	if(is_increment_id)
		task_id++;

	if (*dest_ssh_task != NULL && *dest_telnet_task != NULL) {
		(*dest_telnet_task)->args = args;
		(*dest_ssh_task)->args_count = (*dest_telnet_task)->args_count = count_args;
		(*dest_ssh_task)->args = dup_cmd_args(args, count_args);
	} else if (*dest_telnet_task != NULL) {
		(*dest_telnet_task)->args = args;
		(*dest_telnet_task)->args_count = count_args;
	} else if (*dest_ssh_task != NULL) {
		(*dest_ssh_task)->args = args;
		(*dest_ssh_task)->args_count = count_args;
	} else {
		delete_cmd_args(args, count_args);
	}

	return 1;
}

