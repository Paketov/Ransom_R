#pragma once

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <fcntl.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) || defined(_WIN64)
#	define _THREAD_LOCAL_STORAGE __declspec(thread)
#else
//#	define _THREAD_LOCAL_STORAGE _Thread_local
#	define _THREAD_LOCAL_STORAGE thread_local
#endif

#if defined(_WIN32) || defined(_WIN64)
	typedef void *file_descriptor_t;
#	define INVALID_FD ((file_descriptor_t)INVALID_HANDLE_VALUE)
	int ____windows_errno();
#else
	typedef int file_descriptor_t;
#	define INVALID_FD ((file_descriptor_t)-1)
#endif

	void __utils_init();

	int get_last_error();

	file_descriptor_t event_create();

	int event_reset(file_descriptor_t fd);

	int event_set(file_descriptor_t fd);

	int event_is_set(file_descriptor_t fd, int wait_time_millisec);

	void fd_close(file_descriptor_t fd);

	int fd_set_inherit(file_descriptor_t fd, int IsInherit);

	int sock_switch_non_block(int Fd, int is_non_block);

	int sock_is_would_block();

	int sock_count_pending_data(int fd);

	int thread_create(void(*proc)(void*), void*proc_data);

	void thread_exit_current();

	int util_memsearch(char *buf, int buf_len, char *mem, int mem_len);

	int util_memsearch_back(char *buf, int buf_len, char *mem, int mem_len);


	void sleep_millisec(unsigned int millisec);

	long long time_millisec();


	void* mutex_init();

	void mutex_lock(void*mutex);

	void mutex_unlock(void*mutex);

	void mutex_close(void*mutex);


	int util_atomic_cmpxchg(int volatile * dest, int new_val, int old_val);

	int util_atomic_load(int volatile * src);

	int util_atomic_store(int volatile * dst, int new_val);


	void util_atomic_lock_init(int volatile * cond_var);

	void util_atomic_lock_read(int volatile * cond_var);

	void util_atomic_unlock_read(int volatile * cond_var);

	void util_atomic_lock_write(int volatile * cond_var);

	void util_atomic_unlock_write(int volatile * cond_var);


	/* use fd_close() for close opened file descriptor */
	file_descriptor_t file_open(const char *filename, int flags, int access);

	int file_is_exist(const char* filename);

	int file_tell(file_descriptor_t Fd);

	int file_seek(file_descriptor_t Fd, int Offset, int Flag);

	int file_read(file_descriptor_t fd, void* dest_buf, size_t size_buf);

	int file_write(file_descriptor_t fd, const void* src_buf, size_t size_buf);

	int pipe_create(file_descriptor_t* rd_pipe, file_descriptor_t* wr_pipe, int rd_flags, int wr_flags);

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
	);

	int process_kill(int pid);

	int locked_printf(FILE* output, char* format, ...);

	int str_to_sockaddr(const char* str, void* dest_sockaddr);

	int sockaddr_to_str(void* source_sockaddr, char* dest_str, int dest_str_len);


	/* begin fastalloc */
	/* Use stack list for unused memory regions */
	void* fastalloc_alloc(size_t size);

	void fastalloc_free(size_t size, void* ptr);

	void* fastalloc_realloc(size_t old_size, void* old_ptr, size_t new_size);

	void* fastalloc_calloc(size_t size);

	void* fastalloc_alloc16(size_t size);

	void* fastalloc_calloc16(size_t size);

	void fastalloc_free16(size_t size, void* ptr);

	void* fastalloc_realloc16(size_t old_size, void* old_ptr, size_t new_size);

	char* fastalloc_strdup16(const char* src_str);

	void fastalloc_strfree16(char* str);

	void fastalloc_set_stack_size(int count);

	int fastalloc_get_stack_size();

	/* remove all memory regions from stack */
	void fastalloc_reset();

	/* end fastalloc */


#ifndef O_NONBLOCK
#define O_NONBLOCK 0x10000000
#endif

#ifndef O_NOINHERIT
#define O_NOINHERIT 0x08000000
#endif

#ifndef O_BINARY
#define O_BINARY 0
#endif

#ifdef __cplusplus
}
#endif