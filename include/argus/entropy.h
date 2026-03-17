#ifndef ARGUS_ENTROPY_H
#define ARGUS_ENTROPY_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    size_t offset;
    size_t len;
    double value;
} argus_entropy_result_t;

double                  argus_entropy(const uint8_t *buf, size_t len);
argus_entropy_result_t *argus_entropy_scan(const uint8_t *buf, size_t len,
                                            size_t window, size_t step,
                                            size_t *out_count);

#endif
