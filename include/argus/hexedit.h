#ifndef ARGUS_HEXEDIT_H
#define ARGUS_HEXEDIT_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "file.h"

void argus_hexdump(FILE *stream, const uint8_t *buf, size_t len,
                   size_t base_offset, int width);
int  argus_byte_read(const argus_file_t *f, size_t offset);
int  argus_byte_write(argus_file_t *f, size_t offset, uint8_t value);
int  argus_bytes_write(argus_file_t *f, size_t offset,
                       const uint8_t *data, size_t len);

#endif
