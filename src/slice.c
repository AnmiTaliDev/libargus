#include "argus/slice.h"

argus_slice_t argus_slice(const uint8_t *ptr, size_t len)
{
    argus_slice_t s = { ptr, len };
    return s;
}

argus_slice_t argus_slice_file(const argus_file_t *f, size_t offset, size_t len)
{
    argus_slice_t s = { NULL, 0 };
    if (!f || !f->data || offset >= f->size)
        return s;
    if (offset + len > f->size)
        len = f->size - offset;
    s.ptr = f->data + offset;
    s.len = len;
    return s;
}

argus_slice_t argus_slice_sub(argus_slice_t s, size_t offset, size_t len)
{
    argus_slice_t r = { NULL, 0 };
    if (!s.ptr || offset >= s.len)
        return r;
    if (offset + len > s.len)
        len = s.len - offset;
    r.ptr = s.ptr + offset;
    r.len = len;
    return r;
}
