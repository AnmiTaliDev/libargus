#define _POSIX_C_SOURCE 200809L
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include "argus/file.h"

argus_file_t *argus_file_open(const char *path, int flags)
{
    int oflags = (flags & ARGUS_FILE_RDWR) ? O_RDWR : O_RDONLY;
    int fd = open(path, oflags);
    if (fd < 0)
        return NULL;

    struct stat st;
    if (fstat(fd, &st) < 0) {
        close(fd);
        return NULL;
    }

    argus_file_t *f = malloc(sizeof(*f));
    if (!f) {
        close(fd);
        return NULL;
    }

    f->fd    = fd;
    f->flags = flags;
    f->size  = (size_t)st.st_size;
    f->data  = NULL;

    if (f->size > 0) {
        int prot = PROT_READ;
        int mflags = MAP_PRIVATE;
        if (flags & ARGUS_FILE_RDWR) {
            prot   |= PROT_WRITE;
            mflags  = MAP_SHARED;
        }
        f->data = mmap(NULL, f->size, prot, mflags, fd, 0);
        if (f->data == MAP_FAILED) {
            f->data = NULL;
            close(fd);
            free(f);
            return NULL;
        }
    }

    return f;
}

void argus_file_close(argus_file_t *f)
{
    if (!f)
        return;
    if (f->data)
        munmap(f->data, f->size);
    if (f->fd >= 0)
        close(f->fd);
    free(f);
}

int argus_file_resize(argus_file_t *f, size_t new_size)
{
    if (!f || !(f->flags & ARGUS_FILE_RDWR))
        return -1;

    if (f->data) {
        msync(f->data, f->size, MS_SYNC);
        munmap(f->data, f->size);
        f->data = NULL;
    }

    if (ftruncate(f->fd, (off_t)new_size) < 0)
        return -1;

    f->size = new_size;

    if (new_size > 0) {
        f->data = mmap(NULL, new_size, PROT_READ | PROT_WRITE, MAP_SHARED, f->fd, 0);
        if (f->data == MAP_FAILED) {
            f->data = NULL;
            return -1;
        }
    }

    return 0;
}
