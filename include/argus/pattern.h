#ifndef ARGUS_PATTERN_H
#define ARGUS_PATTERN_H

#include <stddef.h>
#include <stdint.h>

#define ARGUS_WILDCARD 0x100

typedef struct {
    int   *bytes;
    size_t len;
} argus_pattern_t;

int     argus_pattern_parse(const char *hex_str, argus_pattern_t *out);
void    argus_pattern_free(argus_pattern_t *p);
size_t *argus_pattern_search(const uint8_t *haystack, size_t haystack_len,
                              const argus_pattern_t *pattern,
                              size_t *out_count);
size_t *argus_search(const uint8_t *haystack, size_t haystack_len,
                     const char *hex_str, size_t *out_count);

#endif
