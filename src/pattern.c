#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "argus/pattern.h"

static int hex_nibble(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

int argus_pattern_parse(const char *hex_str, argus_pattern_t *out)
{
    if (!hex_str || !out)
        return -1;

    size_t cap = 16;
    int *bytes = malloc(cap * sizeof(int));
    if (!bytes)
        return -1;

    size_t len = 0;
    const char *p = hex_str;
    while (*p) {
        while (*p == ' ' || *p == '\t')
            p++;
        if (!*p)
            break;

        int val;
        if (p[0] == '?' && p[1] == '?') {
            val = ARGUS_WILDCARD;
            p += 2;
        } else {
            int hi = hex_nibble(p[0]);
            int lo = hex_nibble(p[1]);
            if (hi < 0 || lo < 0) {
                free(bytes);
                return -1;
            }
            val = (hi << 4) | lo;
            p += 2;
        }

        if (len == cap) {
            cap *= 2;
            int *tmp = realloc(bytes, cap * sizeof(int));
            if (!tmp) {
                free(bytes);
                return -1;
            }
            bytes = tmp;
        }
        bytes[len++] = val;
    }

    if (len == 0) {
        free(bytes);
        return -1;
    }

    out->bytes = bytes;
    out->len   = len;
    return 0;
}

void argus_pattern_free(argus_pattern_t *p)
{
    if (p) {
        free(p->bytes);
        p->bytes = NULL;
        p->len   = 0;
    }
}

size_t *argus_pattern_search(const uint8_t *haystack, size_t hlen,
                              const argus_pattern_t *pattern,
                              size_t *out_count)
{
    if (!haystack || !pattern || !pattern->bytes || pattern->len == 0 || !out_count)
        return NULL;
    if (hlen < pattern->len) {
        *out_count = 0;
        return NULL;
    }

    size_t plen = pattern->len;

    int all_wild = 1;
    for (size_t i = 0; i < plen; i++) {
        if (pattern->bytes[i] != ARGUS_WILDCARD) {
            all_wild = 0;
            break;
        }
    }

    size_t cap = 16;
    size_t count = 0;
    size_t *results = malloc(cap * sizeof(size_t));
    if (!results)
        return NULL;

    if (all_wild) {
        for (size_t i = 0; i <= hlen - plen; i++) {
            if (count == cap) {
                cap *= 2;
                size_t *tmp = realloc(results, cap * sizeof(size_t));
                if (!tmp) { free(results); return NULL; }
                results = tmp;
            }
            results[count++] = i;
        }
        *out_count = count;
        return results;
    }

    size_t shift[256];
    for (size_t i = 0; i < 256; i++)
        shift[i] = plen;
    for (size_t i = 0; i < plen - 1; i++) {
        if (pattern->bytes[i] != ARGUS_WILDCARD)
            shift[pattern->bytes[i]] = plen - 1 - i;
    }

    size_t pos = 0;
    while (pos <= hlen - plen) {
        int match = 1;
        for (size_t j = 0; j < plen; j++) {
            if (pattern->bytes[j] == ARGUS_WILDCARD)
                continue;
            if (haystack[pos + j] != (uint8_t)pattern->bytes[j]) {
                match = 0;
                break;
            }
        }

        if (match) {
            if (count == cap) {
                cap *= 2;
                size_t *tmp = realloc(results, cap * sizeof(size_t));
                if (!tmp) { free(results); return NULL; }
                results = tmp;
            }
            results[count++] = pos;
            pos++;
        } else {
            size_t s = shift[haystack[pos + plen - 1]];
            pos += (s == 0) ? 1 : s;
        }
    }

    *out_count = count;
    if (count == 0) {
        free(results);
        return NULL;
    }
    return results;
}

size_t *argus_search(const uint8_t *haystack, size_t hlen,
                     const char *hex_str, size_t *out_count)
{
    argus_pattern_t pat;
    if (argus_pattern_parse(hex_str, &pat) < 0)
        return NULL;
    size_t *res = argus_pattern_search(haystack, hlen, &pat, out_count);
    argus_pattern_free(&pat);
    return res;
}
