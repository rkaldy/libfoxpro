/*
 * libfoxpro – Foxpro table reader library
 * 
 * Copyright (c) 2009, Robert Káldy <robert@param antonio.cz>
 * All rights reserved.
 * 
 * This software may be modified and distributed under the terms
 * of the BSD license.  See the LICENSE.txt file for details.
 */

#include "common.h"

#ifdef __cplusplus
extern "C" {
#else
#include <stdbool.h>
#endif


// Memo file handle
typedef struct {
    int block_size;
    int block_count;
    FILE* file;
} dbf_memo_t;


/**
 * Opens the memo (.fpt) file tied to @p tablename.
 *
 * @param tablename Table name without extension.
 * @param dir Directory with the table assets; must end with a slash
 *            (NULL uses the current working directory).
 *
 * @return Memo handle or NULL on error.
 */
dbf_memo_t* dbf_open_memo(const char* tablename, const char* dir);


/**
 * Closes the memo file and frees the handle returned by dbf_open_memo().
 *
 * @param memo Memo handle.
 */
void dbf_close_memo(dbf_memo_t* memo);


/**
 * Reads a memo field starting at @p pos.
 * At most @p buf_len bytes are copied into @p buf. When @p binary is false,
 * trailing spaces are trimmed automatically.
 *
 * @param memo Memo handle.
 * @param pos Memo offset within the file.
 * @param binary Set to true to keep the data verbatim.
 * @param buf Destination buffer.
 * @param buf_len Destination buffer length in bytes.
 *
 * @return Number of bytes read or -1 on error.
 */
int dbf_get_memo_field(dbf_memo_t* memo, int pos, bool binary, char* buf, size_t buf_len);


#ifdef __cplusplus
}
#endif
