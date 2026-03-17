#ifndef ARGUS_SIGNATURE_H
#define ARGUS_SIGNATURE_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    const char    *name;
    const uint8_t *magic;
    size_t         magic_len;
    size_t         offset;
} argus_sig_t;

typedef struct {
    size_t             file_offset;
    const argus_sig_t *sig;
} argus_sig_match_t;

const argus_sig_t  *argus_detect(const uint8_t *buf, size_t len);
argus_sig_match_t  *argus_scan_signatures(const uint8_t *buf, size_t len,
                                           size_t *out_count);
const argus_sig_t  *argus_sig_table(size_t *out_count);

#endif
