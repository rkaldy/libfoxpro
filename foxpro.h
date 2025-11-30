/*
 * libfoxpro – Foxpro dBASE 3.x table reader library
 * 
 * Copyright (c) 2009, Robert Káldy <robert@param antonio.cz>
 * All rights reserved.
 * 
 * This software may be modified and distributed under the terms
 * of the BSD license.  See the LICENSE.txt file for details.
 */

#ifndef FOXPRO_H
#define FOXPRO_H


#ifdef __cplusplus
extern "C" {
#else
#include <stdbool.h>
#endif


// Error codes
#define ERR_DBF_FILENAME_TOO_LONG   101
#define ERR_DBF_FILE_NOT_FOUND		102
#define ERR_DBF_BAD_VERSION			103
#define ERR_DBF_BAD_FORMAT			104
#define ERR_DBF_INVALID_RECORD_ID   105
#define ERR_DBF_INVALID_FIELD_ID	106
#define ERR_DBF_INVALID_FIELD_TYPE  107
#define ERR_DBF_NO_RECORD_SELECTED  108
#define ERR_DBF_RECORD_DELETED		109
#define ERR_DBF_READ_ERROR			110
#define ERR_DBF_READ_EOF			111
#define ERR_DBF_BAD_INDEX_TYPE		120
#define ERR_DBF_FIND_NEXT			121
#define ERR_DBF_INVALID_INDEX_ID	122
#define ERR_DBF_NO_INDEX			123


typedef enum {
	FIELD_CHAR,
	FIELD_CURRENCY,
	FIELD_NUMERIC,
	FIELD_FLOAT,
	FIELD_DATE,
	FIELD_DATETIME,
	FIELD_DOUBLE,
	FIELD_INTEGER,
	FIELD_BOOLEAN,
	FIELD_MEMO,
	FIELD_GENERAL,
	FIELD_PICTURE,
	FIELD_ERROR = -1
} col_type_t;


typedef struct dbf_file_t* dbf_handle_t;


/**
 * Returns the most recent libfoxpro error code.
 *
 * @return One of the ERR_DBF_* constants defined below.
 */
int dbf_last_error(void);

/**
 * Returns a human-readable description of the last error.
 *
 * @return Pointer to an internal buffer (not thread-safe).
 */
char* dbf_last_error_desc(void);

/**
 * Opens the table, memo, and index files associated with @p tablename.
 *
 * @param tablename Table name without extension.
 * @param dir Directory containing the files; must end with a slash.
 *            Pass NULL to use the current working directory.
 *
 * @return New table handle or NULL on error.
 */
dbf_handle_t dbf_open(const char* tablename, const char* dir);

/**
 * Closes the table, memo, and index files tied to @p dbf.
 *
 * @param dbf Table handle created by dbf_open().
 */
void dbf_close(dbf_handle_t dbf);

/**
 * Returns the table name.
 *
 * @param dbf Table handle.
 */
const char* dbf_get_name(dbf_handle_t dbf);

/**
 * Returns the total row count (deleted rows included).
 *
 * @param dbf Table handle.
 */
int dbf_get_row_count(dbf_handle_t dbf);

/**
 * Returns the number of columns in the table definition.
 *
 * @param dbf Table handle.
 */
int dbf_get_col_count(dbf_handle_t dbf);

/**
 * Returns the number of indexes exposed by the compound index file.
 *
 * @param dbf Table handle.
 */
int dbf_get_index_count(dbf_handle_t dbf);

/**
 * Returns the zero-based cursor position.
 *
 * @param dbf Table handle.
 */
int dbf_get_pos(dbf_handle_t dbf);

/**
 * Seeks the cursor to a specific row.
 *
 * @param dbf Table handle.
 * @param pos Zero-based row number.
 *
 * @return 0 on success, -1 on error.
 */
int dbf_seek(dbf_handle_t dbf, int pos);

/**
 * Reports whether the current row is flagged as deleted.
 *
 * @param dbf Table handle.
 *
 * @return true if the row is marked deleted, false otherwise.
 */
bool dbf_is_deleted(dbf_handle_t dbf);

/**
 * Returns the column ID matching @p col_name.
 *
 * @param dbf Table handle.
 * @param col_name Column name (case-insensitive).
 *
 * @return Column ID or -1 if not found.
 */
int dbf_get_col_id(dbf_handle_t dbf, const char* col_name);

/**
 * Returns the name of the column identified by @p col_id.
 *
 * @param dbf Table handle.
 * @param col_id Zero-based column index.
 *
 * @return Column name or NULL if @p col_id is out of range.
 */
const char* dbf_get_col_name(dbf_handle_t dbf, int col_id);

/**
 * Returns the column type.
 *
 * @param dbf Table handle.
 * @param col_id Zero-based column index.
 *
 * @return Column type or FIELD_ERROR if @p col_id is invalid.
 */
col_type_t dbf_get_col_type(dbf_handle_t dbf, int col_id);

/**
 * Reads the raw bytes of the current row's field into @p buf.
 * If the column is not marked binary, the data is null-terminated.
 * Prefer dbf_read_* helpers for typed access.
 *
 * @param dbf Table handle.
 * @param col_id Zero-based column index.
 * @param buf Output buffer.
 * @param buf_len Length of @p buf in bytes.
 *
 * @return Number of bytes copied or -1 on error.
 */
int dbf_read(dbf_handle_t dbf, int col_id, char* buf, size_t buf_len);

/**
 * Reads a 32-bit integer from the field referenced by @p col_id.
 *
 * @param dbf Table handle.
 * @param col_id Zero-based column index.
 * @param value Output pointer.
 *
 * @return Number of bytes read or -1 on error.
 */
int dbf_read_int(dbf_handle_t dbf, int col_id, int* value);

/**
 * Reads a double-precision value from the field referenced by @p col_id.
 *
 * @param dbf Table handle.
 * @param col_id Zero-based column index.
 * @param value Output pointer.
 *
 * @return Number of bytes read or -1 on error.
 */
int dbf_read_double(dbf_handle_t dbf, int col_id, double* value);

/**
 * Reads a logical (boolean) value from the field referenced by @p col_id.
 *
 * @param dbf Table handle.
 * @param col_id Zero-based column index.
 * @param value Output pointer.
 *
 * @return Number of bytes read or -1 on error.
 */
int dbf_read_bool(dbf_handle_t dbf, int col_id, bool* value);


/**
 * Returns the ID of the index named @p index_name.
 *
 * @param dbf Table handle.
 * @param index_name Index name (case-insensitive).
 *
 * @return Index ID or -1 if not found.
 */
int dbf_get_index_id(dbf_handle_t dbf, const char* index_name);

/**
 * Returns the name of the index identified by @p index_id.
 *
 * @param dbf Table handle.
 * @param index_id Zero-based index identifier.
 *
 * @return Index name or NULL if @p index_id is out of range.
 */
const char* dbf_get_index_name(dbf_handle_t dbf, int index_id);

/**
 * Returns the expression used to build an index key.
 *
 * @param dbf Table handle.
 * @param index_id Zero-based index identifier.
 *
 * @return Indexed expression or NULL if @p index_id is invalid.
 */
const char* dbf_get_index_expr(dbf_handle_t dbf, int index_id);

/**
 * Searches for the first occurrence of @p value.
 * When @p use_index is true, @p id refers to an index ID; otherwise it refers
 * to a column ID and a full table scan is performed. On success the cursor
 * points to the matching row, otherwise it is set to -1.
 *
 * @param dbf Table handle.
 * @param id Column ID or index ID (both zero-based).
 * @param use_index If true, interprets @p id as an index ID.
 * @param value Value to search for.
 *
 * @return 1 if found, 0 if not found, -1 on error.
 */
int dbf_find(dbf_handle_t dbf, int id, bool use_index, const void* value);

/**
 * Continues a search started with dbf_find().
 * Moves the cursor to the next matching row or to -1 when no additional matches exist.
 *
 * @param dbf Table handle.
 *
 * @return 1 if found, 0 if no more matches, -1 on error.
 */
int dbf_find_next(dbf_handle_t dbf);

/**
 * Iterates over each non-deleted row in a table.
 *
 * Usage:
 *     DBF_FOR_ALL(dbf) {
 *         // read columns
 *     } DBF_END_FOR;
 */
#define DBF_FOR_ALL(dbf)													\
	do {																	\
		for (int rowid = 0; rowid < dbf_get_row_count(dbf); rowid++) {		\
			dbf_seek(dbf, rowid);											\
			if (dbf_is_deleted(dbf)) continue;								\

#define DBF_END_FOR }} while (0)


/**
 * Iterates over all rows matching a specific key.
 * Mirrors dbf_find() parameters: @p id references a column unless @p use_index
 * is true, in which case it references an index.
 *
 * Usage:
 *     DBF_FOR_ALL_FOUND(dbf, id, true, key) {
 *         // read columns
 *     } DBF_END_FOR_FOUND(dbf);
 */
#define DBF_FOR_ALL_FOUND(dbf, id, use_index, key)							\
	do {																	\
		int found = dbf_find(dbf, id, use_index, key);						\
		while (found) {														

#define DBF_END_FOR_FOUND(dbf)												\
			found = dbf_find_next(dbf);										\
		}																	\
	} while (0)


#ifdef __cplusplus
}
#endif

#endif  // FOXPRO_H
