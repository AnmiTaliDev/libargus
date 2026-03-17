#include <stdlib.h>
#include <string.h>
#include "argus/strings.h"

static int is_printable_ascii(uint8_t b)
{
    return b >= 0x20 && b <= 0x7E;
}

static int utf8_seq_len(uint8_t b)
{
    if ((b & 0x80) == 0x00) return 1;
    if ((b & 0xE0) == 0xC0) return 2;
    if ((b & 0xF0) == 0xE0) return 3;
    if ((b & 0xF8) == 0xF0) return 4;
    return -1;
}

static int utf8_validate(const uint8_t *p, size_t available, size_t *consumed, uint32_t *cp)
{
    int slen = utf8_seq_len(p[0]);
    if (slen < 0 || (size_t)slen > available)
        return 0;

    uint32_t codepoint;
    if (slen == 1) {
        codepoint = p[0];
    } else if (slen == 2) {
        if ((p[1] & 0xC0) != 0x80) return 0;
        codepoint = ((uint32_t)(p[0] & 0x1F) << 6) | (p[1] & 0x3F);
        if (codepoint < 0x80) return 0;
    } else if (slen == 3) {
        if ((p[1] & 0xC0) != 0x80 || (p[2] & 0xC0) != 0x80) return 0;
        codepoint = ((uint32_t)(p[0] & 0x0F) << 12)
                  | ((uint32_t)(p[1] & 0x3F) <<  6)
                  | (p[2] & 0x3F);
        if (codepoint < 0x0800) return 0;
        if (codepoint >= 0xD800 && codepoint <= 0xDFFF) return 0;
    } else {
        if ((p[1] & 0xC0) != 0x80 || (p[2] & 0xC0) != 0x80 || (p[3] & 0xC0) != 0x80) return 0;
        codepoint = ((uint32_t)(p[0] & 0x07) << 18)
                  | ((uint32_t)(p[1] & 0x3F) << 12)
                  | ((uint32_t)(p[2] & 0x3F) <<  6)
                  | (p[3] & 0x3F);
        if (codepoint < 0x10000 || codepoint > 0x10FFFF) return 0;
    }

    if (codepoint < 0x20 || (codepoint >= 0x7F && codepoint <= 0x9F))
        return 0;

    *consumed = (size_t)slen;
    *cp = codepoint;
    return 1;
}

static argus_string_t *emit(argus_string_t *arr, size_t *count, size_t *cap,
                             const uint8_t *buf, size_t start, size_t end)
{
    size_t slen = end - start;
    if (*count == *cap) {
        *cap *= 2;
        argus_string_t *tmp = realloc(arr, *cap * sizeof(*arr));
        if (!tmp) return arr;
        arr = tmp;
    }
    char *s = malloc(slen + 1);
    if (!s) return arr;
    memcpy(s, buf + start, slen);
    s[slen] = '\0';
    arr[*count].offset = start;
    arr[*count].len    = slen;
    arr[*count].str    = s;
    (*count)++;
    return arr;
}

argus_string_t *argus_strings_extract(const uint8_t *buf, size_t len,
                                       size_t min_len, int flags,
                                       size_t *out_count)
{
    if (!buf || len == 0 || !out_count)
        return NULL;
    if (min_len == 0)
        min_len = 4;

    size_t cap = 16;
    size_t count = 0;
    argus_string_t *arr = malloc(cap * sizeof(*arr));
    if (!arr)
        return NULL;

    size_t i = 0;
    size_t run_start = 0;
    size_t run_len = 0;

    while (i < len) {
        if (flags & ARGUS_STRINGS_UTF8) {
            uint32_t cp;
            size_t consumed;
            if (utf8_validate(buf + i, len - i, &consumed, &cp)) {
                if (run_len == 0)
                    run_start = i;
                run_len += consumed;
                i += consumed;
                continue;
            }
        } else {
            if (is_printable_ascii(buf[i])) {
                if (run_len == 0)
                    run_start = i;
                run_len++;
                i++;
                continue;
            }
        }

        if (run_len >= min_len)
            arr = emit(arr, &count, &cap, buf, run_start, run_start + run_len);
        run_len = 0;
        i++;
    }

    if (run_len >= min_len)
        arr = emit(arr, &count, &cap, buf, run_start, run_start + run_len);

    *out_count = count;
    if (count == 0) {
        free(arr);
        return NULL;
    }
    return arr;
}

argus_string_t **argus_strings_find(const argus_string_t *strings, size_t count,
                                     const char *needle, size_t *out_count)
{
    if (!strings || count == 0 || !needle || !out_count)
        return NULL;

    size_t cap = 16;
    size_t found = 0;
    argus_string_t **results = malloc(cap * sizeof(*results));
    if (!results)
        return NULL;

    for (size_t i = 0; i < count; i++) {
        if (!strstr(strings[i].str, needle))
            continue;
        if (found == cap) {
            cap *= 2;
            argus_string_t **tmp = realloc(results, cap * sizeof(*results));
            if (!tmp) { free(results); return NULL; }
            results = tmp;
        }
        results[found++] = (argus_string_t *)&strings[i];
    }

    *out_count = found;
    if (found == 0) {
        free(results);
        return NULL;
    }
    return results;
}

void argus_strings_free(argus_string_t *strings, size_t count)
{
    if (!strings)
        return;
    for (size_t i = 0; i < count; i++)
        free(strings[i].str);
    free(strings);
}
