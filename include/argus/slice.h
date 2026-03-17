#ifndef ARGUS_SLICE_H
#define ARGUS_SLICE_H

#include <stddef.h>
#include <stdint.h>
#include "file.h"

typedef struct {
    const uint8_t *ptr;
    size_t         len;
} argus_slice_t;

argus_slice_t argus_slice(const uint8_t *ptr, size_t len);
argus_slice_t argus_slice_file(const argus_file_t *f, size_t offset, size_t len);
argus_slice_t argus_slice_sub(argus_slice_t s, size_t offset, size_t len);

#endif
