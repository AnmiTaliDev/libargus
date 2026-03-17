#define _POSIX_C_SOURCE 200809L
#include "helpers.h"
#include "argus/hexedit.h"
#include "argus/file.h"

int main(void)
{
    static const uint8_t data[] = {
        0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x49, 0x4A, 0x4B, 0x4C,
    };

    char tmpname[] = "/tmp/argus_hexedit_XXXXXX";
    CHECK(create_temp_file(tmpname, data, sizeof(data)) == 0, "created temp file");

    FILE *out = tmpfile();
    CHECK(out != NULL, "tmpfile for hexdump output");
    argus_hexdump(out, data, sizeof(data), 0, 16);
    long sz = ftell(out);
    CHECK(sz > 0, "hexdump wrote some output");
    fclose(out);

    FILE *out8 = tmpfile();
    CHECK(out8 != NULL, "tmpfile for hexdump width=8");
    argus_hexdump(out8, data, sizeof(data), 0x100, 8);
    long sz8 = ftell(out8);
    CHECK(sz8 > 0, "hexdump width=8 wrote output");
    fclose(out8);

    uint8_t rbuf[] = { 0xAA, 0xBB, 0xCC };
    argus_file_t fake_ro = { rbuf, sizeof(rbuf), -1, ARGUS_FILE_RDONLY };
    CHECK(argus_byte_read(&fake_ro, 0) == 0xAA, "byte_read index 0");
    CHECK(argus_byte_read(&fake_ro, 2) == 0xCC, "byte_read index 2");
    CHECK(argus_byte_read(&fake_ro, 3) == -1, "byte_read out-of-bounds → -1");
    CHECK(argus_byte_read(NULL, 0) == -1, "byte_read NULL → -1");

    CHECK(argus_byte_write(&fake_ro, 0, 0x11) == -1, "byte_write on RDONLY fails");

    argus_file_t *rw = argus_file_open(tmpname, ARGUS_FILE_RDWR);
    CHECK(rw != NULL, "open temp file RDWR");
    if (rw) {
        CHECK(argus_byte_read(rw, 0) == 0x41, "byte_read first byte = 'A'");
        CHECK(argus_byte_write(rw, 0, 0xFF) == 0, "byte_write succeeds");
        CHECK(argus_byte_read(rw, 0) == 0xFF, "byte_read after write = 0xFF");

        uint8_t patch[] = { 0x01, 0x02, 0x03 };
        CHECK(argus_bytes_write(rw, 1, patch, 3) == 0, "bytes_write succeeds");
        CHECK(argus_byte_read(rw, 1) == 0x01, "byte 1 after patch");
        CHECK(argus_byte_read(rw, 3) == 0x03, "byte 3 after patch");

        CHECK(argus_bytes_write(rw, 18, patch, 10) == -1, "bytes_write beyond end fails");
        argus_file_close(rw);
    }

    unlink(tmpname);
    DONE();
}
