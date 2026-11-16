#pragma once

#include <stdint.h>
#include "telnet.h"
#include "utils.h"

#ifdef __cplusplus
extern "C" {
#endif

	extern int count_ssh_ports;
	extern uint16_t* ssh_ports;

	extern int count_telnet_ports;
	extern uint16_t* telnet_ports;

	extern int count_ssh_idents;
	extern char** ssh_idents;

	extern int count_auth;
	extern scanner_auth* auths;

	extern int is_result_numeric_ip;
	extern int is_print_mes_not_brut;
	extern int is_print_id_by_user;

	extern char* target_address;

	extern int is_have_target_address;

	int nonblock_stdin_ready_to_gets();
	int nonblock_stdin_gets(char* dest, int dest_len);
	int nonblock_stdin_eof();

	int nonblock_printf(const char *fmt, ...);
	void nonblock_puts(char* str);
	void nonblock_stdout_flush();
	int stdout_fifo_len();

#ifdef __cplusplus
}
#endif