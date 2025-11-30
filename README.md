# libfoxpro

Low-level, zero-dependency Foxpro dBASE 3.x table reader for C/C++ applications.

`libfoxpro` exposes the full record layout (DBF+CDX+FPT) so you can extract legacy business data and migrate it to modern systems.

I wrote this library in 2009 when I needed to convert data from an ancient legacy database. Don't know how it works with different Foxpro versions, use at your own risk :-)


## Table of contents

1. [Getting started](#getting-started)
2. [Usage example](#usage-example)
3. [Working with indices](#working-with-indices)
4. [Error handling](#error-handling)
5. [License](#license)

## Getting started

### Build on Linux/macOS

The build is intentionally minimal—no autotools, just a focused `Makefile`.

```bash
make                # builds libfoxpro.so in the repo root
sudo make install   # installs to /usr/local/lib and /usr/local/include by default
```

Tweak the install prefix through `PREFIX=/opt/libfoxpro make install`. You can also toggle debug vs. optimized builds by switching the `DFLAGS` variable inside `Makefile`.

### Build on Windows

Prebuilt DLLs + import libraries live in `build.win32/` and `build.win64/`. To rebuild them yourself using MinGW-w64:

```bash
make -f Makefile.win32   # 32-bit DLL + import library
make -f Makefile.win64   # 64-bit DLL + import library
```

The Windows makefiles statically link the runtime by default so the DLLs stay portable. Drop the produced `libfoxpro.dll` next to your executable and add `foxpro.h` to your include path.

### Link the library

```bash
gcc -I/usr/local/include examples/migrate.c -lfoxpro -o migrate
```

Because the library is fully self-contained, you can also vendor the sources directly into embedded environments if needed.

## Usage example

The public header `foxpro.h` documents each entry point. The snippet below demonstrates a common migration pattern—select columns, skip deleted rows, and export memo data:

```c
#include <stdio.h>
#include <string.h>
#include "foxpro.h"

int main(void) {
    dbf_handle_t customers = dbf_open("CUSTOMER", "./data/");
    if (!customers) {
        fprintf(stderr, "Failed to open table: %s\n", dbf_last_error_desc());
        return 1;
    }

    int name_col = dbf_get_col_id(customers, "NAME");
    int notes_col = dbf_get_col_id(customers, "NOTES");

    DBF_FOR_ALL(customers) {
        char name[64] = {0};
        char notes[1024] = {0};

        dbf_read(customers, name_col, name, sizeof(name));
        dbf_read(customers, notes_col, notes, sizeof(notes));

        printf("Customer: %s\n", name);
        if (strlen(notes)) {
            printf("  Notes: %s\n", notes);
        }
    } DBF_END_FOR;

    dbf_close(customers);
    return 0;
}
```


## Working with indices

`libfoxpro` can seek directly inside compound index (`.cdx`) files and exposes the functionality via:

- `dbf_get_index_count()` / `dbf_idx_get_index_id()` to inspect and select the right index.
- `dbf_find(id, /*use_index=*/true, value)` to perform an index-assisted lookup.
- `dbf_find_next()` to continue the traversal without recomputing the query.
- `DBF_FOR_ALL_FOUND(dbf, id, true, "ABC") { ... } DBF_END_FOR_FOUND(dbf);` to wrap the pattern in a macro and produce idiomatic, readable loops.

When `use_index` is `false`, `dbf_find()` automatically switches to a full table scan, so you can keep one code path regardless of how complete the legacy database files are.

Memo fields (`FIELD_MEMO`) are handled via `dbf_read()` under the hood, but you can call into `dbf_get_memo_field()` directly if you already have the memo position—for example when streaming very large binary attachments.

## Error handling

Every I/O operation updates two thread-local globals:

```c
int   dbf_last_error(void);      // Machine-readable error code (see foxpro.h)
char* dbf_last_error_desc(void); // Short, printable description
```

## License

BSD-licensed. See [`LICENSE.txt`](LICENSE.txt) for the full text.
