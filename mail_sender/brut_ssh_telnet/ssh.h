#pragma once

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

#include "telnet.h"

#ifdef __cplusplus
extern "C" {
#endif

#define JMPRET_EXIT 1
#define JMPRET_LOGIN_PASS_FOUND 2
#define JMPRET_LOGIN_PASS_WRONG 3

	typedef enum ssh_connstate_t {
		SSC_INIT,
		SSC_WRITE_VERSION_STRING,
		SSC_READ_IDENTIFICATION,
		SSC_SEND_MSG_KEXINIT,
		SSC_MAIN_LOOP
	} ssh_connstate_t;

	void __ssh_init();
	//int ssh_get_count_running_threads();
	//void ssh_process_task(brut_task* ssh_task);
	int ssh_start_session(scanner_connection* conn, struct pollfd*pfd);
	int ssh_process_session(scanner_connection* conn, struct pollfd*pfd);
	void ssh_end_session(scanner_connection* conn);
#ifdef __cplusplus
}
#endif