#pragma once
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int _tests_run = 0;
static int _tests_failed = 0;

#define CHECK(cond, msg) do { \
    _tests_run++; \
    if (!(cond)) { \
        fprintf(stderr, "FAIL [%s:%d] %s\n", __FILE__, __LINE__, msg); \
        _tests_failed++; \
    } \
} while (0)

#define DONE() do { \
    fprintf(stderr, "%d/%d tests passed\n", _tests_run - _tests_failed, _tests_run); \
    return _tests_failed ? 1 : 0; \
} while (0)

static inline int create_temp_file(char *tmpl, const void *data, size_t len)
{
    int fd = mkstemp(tmpl);
    if (fd < 0) return -1;
    if (data && len > 0) {
        if (write(fd, data, len) != (ssize_t)len) {
            close(fd);
            unlink(tmpl);
            return -1;
        }
    }
    close(fd);
    return 0;
}
