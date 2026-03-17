#include "helpers.h"
#include "argus/slice.h"

int main(void)
{
    uint8_t buf[] = { 0x01, 0x02, 0x03, 0x04, 0x05 };

    argus_slice_t s = argus_slice(buf, sizeof(buf));
    CHECK(s.ptr == buf, "slice ptr");
    CHECK(s.len == 5, "slice len");

    argus_slice_t sub = argus_slice_sub(s, 1, 3);
    CHECK(sub.ptr == buf + 1, "sub-slice ptr");
    CHECK(sub.len == 3, "sub-slice len");
    CHECK(sub.ptr[0] == 0x02, "sub-slice first byte");

    argus_slice_t oob = argus_slice_sub(s, 10, 3);
    CHECK(oob.len == 0, "sub-slice out-of-bounds → len 0");

    argus_slice_t clamped = argus_slice_sub(s, 3, 100);
    CHECK(clamped.len == 2, "sub-slice clamped to end");

    argus_file_t fake = { buf, sizeof(buf), -1, 0 };
    argus_slice_t fs = argus_slice_file(&fake, 2, 2);
    CHECK(fs.ptr == buf + 2, "slice_file ptr");
    CHECK(fs.len == 2, "slice_file len");

    argus_slice_t fs_oob = argus_slice_file(&fake, 20, 2);
    CHECK(fs_oob.len == 0, "slice_file out-of-bounds");

    argus_slice_t fs_clamp = argus_slice_file(&fake, 3, 100);
    CHECK(fs_clamp.len == 2, "slice_file clamped");

    DONE();
}
