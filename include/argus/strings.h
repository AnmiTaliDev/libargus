#ifndef ARGUS_STRINGS_H
#define ARGUS_STRINGS_H

#include <stddef.h>
#include <stdint.h>

#define ARGUS_STRINGS_ASCII 0
#define ARGUS_STRINGS_UTF8  (1 << 0)

typedef struct {
    size_t  offset;
    size_t  len;
    char   *str;
} argus_string_t;

argus_string_t  *argus_strings_extract(const uint8_t *buf, size_t len,
                                        size_t min_len, int flags,
                                        size_t *out_count);
argus_string_t **argus_strings_find(const argus_string_t *strings, size_t count,
                                     const char *needle, size_t *out_count);
void             argus_strings_free(argus_string_t *strings, size_t count);

#endif
