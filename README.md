# libargus

A C library for binary file analysis and hex manipulation.

## Building

Requires a C11 compiler, Meson ≥ 0.54, and libm.

```sh
meson setup build
ninja -C build
```

To disable the static library:

```sh
meson setup build -Dstatic=false
```

Install:

```sh
ninja -C build install
```

Headers are installed under `<prefix>/include/argus/`, libraries under `<prefix>/lib/`.
A pkg-config file `argus.pc` is generated.

## Usage

Include the umbrella header or individual module headers:

```c
#include <argus/argus.h>
```

Link with:

```sh
cc myfile.c $(pkg-config --cflags --libs argus)
```

## API overview

### File I/O

```c
argus_file_t *f = argus_file_open("firmware.bin", ARGUS_FILE_RDONLY);
// f->data  — pointer to mapped bytes
// f->size  — file size
argus_file_close(f);

argus_file_t *rw = argus_file_open("patch.bin", ARGUS_FILE_RDWR);
argus_file_resize(rw, new_size);
argus_file_close(rw);
```

### Slices

```c
argus_slice_t s   = argus_slice_file(f, offset, len);
argus_slice_t sub = argus_slice_sub(s, 4, 16);
```

### Endianness

```c
uint32_t val = argus_read_u32_le(f->data + 0x10);
uint16_t be  = argus_read_u16_be(f->data + 0x20);
uint32_t swapped = argus_bswap32(val);
```

### Entropy

```c
double h = argus_entropy(f->data, f->size);

size_t count;
argus_entropy_result_t *scan = argus_entropy_scan(f->data, f->size, 256, 64, &count);
for (size_t i = 0; i < count; i++)
    printf("%08zx  %.4f\n", scan[i].offset, scan[i].value);
free(scan);
```

### Signature detection

```c
const argus_sig_t *sig = argus_detect(f->data, f->size);
if (sig)
    printf("detected: %s\n", sig->name);

size_t n;
argus_sig_match_t *hits = argus_scan_signatures(f->data, f->size, &n);
for (size_t i = 0; i < n; i++)
    printf("%08zx  %s\n", hits[i].file_offset, hits[i].sig->name);
free(hits);
```

### Pattern search

```c
size_t count;
size_t *offsets = argus_search(f->data, f->size, "4D 5A ?? ?? 00 00", &count);
for (size_t i = 0; i < count; i++)
    printf("match at %08zx\n", offsets[i]);
free(offsets);
```

### String extraction

```c
size_t count;
argus_string_t *strs = argus_strings_extract(f->data, f->size, 6, ARGUS_STRINGS_UTF8, &count);
for (size_t i = 0; i < count; i++)
    printf("%08zx  %s\n", strs[i].offset, strs[i].str);

size_t found;
argus_string_t **matches = argus_strings_find(strs, count, "http", &found);
free(matches);

argus_strings_free(strs, count);
```

### Hex dump and editing

```c
argus_hexdump(stdout, f->data, 256, 0, 16);

int byte = argus_byte_read(f, 0x10);

argus_file_t *rw = argus_file_open("target.bin", ARGUS_FILE_RDWR);
argus_byte_write(rw, 0x10, 0x90);

uint8_t patch[] = { 0x90, 0x90, 0x90 };
argus_bytes_write(rw, 0x40, patch, sizeof(patch));
argus_file_close(rw);
```

## Running tests

```sh
meson test -C build
```

## Memory contract

| Function | Free with |
|---|---|
| `argus_entropy_scan` | `free()` |
| `argus_scan_signatures` | `free()` |
| `argus_pattern_search` / `argus_search` | `free()` |
| `argus_strings_extract` | `argus_strings_free(arr, count)` |
| `argus_strings_find` | `free()` (inner structs are not owned) |
| `argus_pattern_t.bytes` | `argus_pattern_free(&p)` |

## License

LGPL-3.0-or-later. See [LICENSE](LICENSE).
