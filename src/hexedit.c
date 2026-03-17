#include <string.h>
#include "argus/hexedit.h"

void argus_hexdump(FILE *stream, const uint8_t *buf, size_t len,
                   size_t base_offset, int width)
{
    if (!stream || !buf || len == 0)
        return;
    if (width <= 0)
        width = 16;

    for (size_t i = 0; i < len; i += (size_t)width) {
        size_t row = len - i < (size_t)width ? len - i : (size_t)width;

        fprintf(stream, "%08zx  ", base_offset + i);

        for (size_t j = 0; j < (size_t)width; j++) {
            if (j < row)
                fprintf(stream, "%02x ", buf[i + j]);
            else
                fprintf(stream, "   ");
            if (j == 7)
                fprintf(stream, " ");
        }

        fprintf(stream, " |");
        for (size_t j = 0; j < row; j++) {
            uint8_t b = buf[i + j];
            fprintf(stream, "%c", (b >= 0x20 && b <= 0x7E) ? (char)b : '.');
        }
        fprintf(stream, "|\n");
    }
}

int argus_byte_read(const argus_file_t *f, size_t offset)
{
    if (!f || !f->data || offset >= f->size)
        return -1;
    return f->data[offset];
}

int argus_byte_write(argus_file_t *f, size_t offset, uint8_t value)
{
    if (!f || !(f->flags & ARGUS_FILE_RDWR) || !f->data || offset >= f->size)
        return -1;
    f->data[offset] = value;
    return 0;
}

int argus_bytes_write(argus_file_t *f, size_t offset,
                      const uint8_t *data, size_t len)
{
    if (!f || !(f->flags & ARGUS_FILE_RDWR) || !f->data || !data)
        return -1;
    if (offset + len > f->size)
        return -1;
    memcpy(f->data + offset, data, len);
    return 0;
}
