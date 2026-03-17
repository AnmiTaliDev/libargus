#include "helpers.h"
#include "argus/endian.h"

int main(void)
{
    CHECK(argus_bswap16(0x1234) == 0x3412, "bswap16");
    CHECK(argus_bswap32(0x12345678) == 0x78563412, "bswap32");
    CHECK(argus_bswap64(UINT64_C(0x0102030405060708)) == UINT64_C(0x0807060504030201), "bswap64");

    uint8_t b2[] = { 0x34, 0x12 };
    CHECK(argus_read_u16_le(b2) == 0x1234, "read_u16_le");
    CHECK(argus_read_u16_be(b2) == 0x3412, "read_u16_be");

    uint8_t b4[] = { 0x78, 0x56, 0x34, 0x12 };
    CHECK(argus_read_u32_le(b4) == 0x12345678, "read_u32_le");
    CHECK(argus_read_u32_be(b4) == 0x78563412, "read_u32_be");

    uint8_t b8[] = { 0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01 };
    CHECK(argus_read_u64_le(b8) == UINT64_C(0x0102030405060708), "read_u64_le");
    CHECK(argus_read_u64_be(b8) == UINT64_C(0x0807060504030201), "read_u64_be");

    DONE();
}
