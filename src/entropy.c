#include <stdlib.h>
#include <math.h>
#include "argus/entropy.h"

double argus_entropy(const uint8_t *buf, size_t len)
{
    if (!buf || len == 0)
        return 0.0;

    size_t freq[256] = {0};
    for (size_t i = 0; i < len; i++)
        freq[buf[i]]++;

    double h = 0.0;
    double n = (double)len;
    for (int i = 0; i < 256; i++) {
        if (freq[i] == 0)
            continue;
        double p = freq[i] / n;
        h -= p * log2(p);
    }
    return h;
}

argus_entropy_result_t *argus_entropy_scan(const uint8_t *buf, size_t len,
                                            size_t window, size_t step,
                                            size_t *out_count)
{
    if (!buf || len == 0 || window == 0 || step == 0 || !out_count)
        return NULL;
    if (window > len) {
        *out_count = 0;
        return NULL;
    }

    size_t count = (len - window) / step + 1;
    argus_entropy_result_t *results = malloc(count * sizeof(*results));
    if (!results)
        return NULL;

    for (size_t i = 0; i < count; i++) {
        size_t off = i * step;
        results[i].offset = off;
        results[i].len    = window;
        results[i].value  = argus_entropy(buf + off, window);
    }

    *out_count = count;
    return results;
}
