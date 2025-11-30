/*
 * libfoxpro – Foxpro dBASE 3.x table reader library
 * 
 * Copyright (c) 2009, Robert Káldy <robert@param antonio.cz>
 * All rights reserved.
 * 
 * This software may be modified and distributed under the terms
 * of the BSD license.  See the LICENSE.txt file for details.
 */

#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#else
#include <stdbool.h>
#endif


#define DBF_PATH_MAX	256
#define BUFSIZE			1024

#define OK				0
#define TRUE			1
#define FALSE			0
#define ERROR			-1


// Error wrapper. If the inner statement returns ERROR, interrupt the current function and return ERROR too
#define EW(stmt)		if ((stmt) == ERROR) return ERROR
#define EWP(stmt, type)	if ((int)(stmt) == ERROR) return (type)ERROR

#define MIN(a, b) (((a) < (b)) ? (a) : (b))


// Column description
typedef struct {
	char name[11];
	char type;
	int offset;
	int size;
	int decimals;
	bool binary;
} column_t;


typedef enum { TABLEFILE, INDEXFILE, MEMOFILE } file_type_t;


// Last error description
extern int dbf_errno;
extern char dbf_errdesc[];


/**
 * Converts @p str to uppercase (ASCII range only).
 *
 * @param str Null-terminated buffer modified in place.
 */
void strtoupper(char* str);


/**
 * Converts @p str to lowercase (ASCII range only).
 *
 * @param str Null-terminated buffer modified in place.
 */
void strtolower(char* str);


/**
 * Trims trailing spaces and appends '\0' after the final non-space character.
 * The buffer does not need to contain a terminating null byte.
 *
 * @param str Character buffer to modify.
 * @param len Number of bytes available.
 *
 * @return Length of the trimmed string.
 */
int trim(char* str, int len);


/**
 * Updates dbf_errno and dbf_errdesc with a formatted message.
 *
 * @param code Error code.
 * @param dbf Optional table handle for context.
 * @param fmtdesc printf-style format string (optional).
 */
void set_error(int code, dbf_handle_t dbf, const char* fmtdesc, ...);


/**
 * fread() wrapper with consistent error handling.
 *
 * @param buf Output buffer.
 * @param size Number of bytes to read.
 * @param file Input file handle.
 *
 * @return 0 on success, -1 on error (dbf_errno/dbf_errdesc updated).
 */
int sfread(void* buf, int size, FILE* file);


/**
 * Opens tablename.[dbf|cdx|fpt] from @p dir using case-insensitive lookup.
 *
 * @param tablename Table name without extension.
 * @param dir Directory to search (NULL uses current working directory).
 * @param filetype TABLEFILE, INDEXFILE, or MEMOFILE selector.
 *
 * @return File handle or NULL on error.
 */
FILE* dbf_open_file(const char* tablename, const char* dir, file_type_t filetype);


#ifdef __cplusplus
}
#endif

#endif  // COMMON_H
