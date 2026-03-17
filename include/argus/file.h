#ifndef ARGUS_FILE_H
#define ARGUS_FILE_H

#include <stddef.h>
#include <stdint.h>

#define ARGUS_FILE_RDONLY 0
#define ARGUS_FILE_RDWR   (1 << 0)

typedef struct {
    uint8_t *data;
    size_t   size;
    int      fd;
    int      flags;
} argus_file_t;

argus_file_t *argus_file_open(const char *path, int flags);
void          argus_file_close(argus_file_t *f);
int           argus_file_resize(argus_file_t *f, size_t new_size);

#endif
