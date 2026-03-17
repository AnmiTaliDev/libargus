#define _POSIX_C_SOURCE 200809L
#include "helpers.h"
#include "argus/file.h"
#include "argus/signature.h"

int main(void)
{
    argus_file_t *f = argus_file_open("/bin/ls", ARGUS_FILE_RDONLY);
    CHECK(f != NULL, "open /bin/ls RDONLY");
    if (f) {
        CHECK(f->size > 0, "/bin/ls size > 0");
        CHECK(f->data != NULL, "/bin/ls data != NULL");
        CHECK(f->data[0] == 0x7F, "/bin/ls first byte is 0x7F (ELF)");

        const argus_sig_t *sig = argus_detect(f->data, f->size);
        CHECK(sig != NULL, "argus_detect on /bin/ls not NULL");
        CHECK(sig && strcmp(sig->name, "ELF") == 0, "argus_detect /bin/ls = ELF");
        argus_file_close(f);
    }

    CHECK(argus_file_open("/nonexistent_file_xyz_abc", ARGUS_FILE_RDONLY) == NULL,
          "open nonexistent returns NULL");

    argus_file_close(NULL);

    static const uint8_t init_data[] = { 0x11, 0x22, 0x33, 0x44, 0x55 };
    char tmp[] = "/tmp/argus_file_XXXXXX";
    CHECK(create_temp_file(tmp, init_data, sizeof(init_data)) == 0, "create temp file");

    argus_file_t *rw = argus_file_open(tmp, ARGUS_FILE_RDWR);
    CHECK(rw != NULL, "open temp RDWR");
    if (rw) {
        CHECK(rw->size == 5, "RDWR file size = 5");
        CHECK(rw->data[0] == 0x11, "RDWR data[0] = 0x11");
        CHECK(rw->flags & ARGUS_FILE_RDWR, "RDWR flags set");

        rw->data[0] = 0xAB;
        CHECK(rw->data[0] == 0xAB, "write through mmap");

        CHECK(argus_file_resize(rw, 10) == 0, "resize to 10 bytes");
        CHECK(rw->size == 10, "size after resize = 10");
        CHECK(rw->data[0] == 0xAB, "data[0] preserved after resize");
        CHECK(rw->data[5] == 0x00, "new bytes are zero after resize");

        CHECK(argus_file_resize(rw, 3) == 0, "resize down to 3 bytes");
        CHECK(rw->size == 3, "size after shrink = 3");

        argus_file_close(rw);
    }

    unlink(tmp);

    char tmp2[] = "/tmp/argus_empty_XXXXXX";
    CHECK(create_temp_file(tmp2, NULL, 0) == 0, "create empty temp file");
    argus_file_t *empty = argus_file_open(tmp2, ARGUS_FILE_RDONLY);
    CHECK(empty != NULL, "open empty file");
    if (empty) {
        CHECK(empty->size == 0, "empty file size = 0");
        CHECK(empty->data == NULL, "empty file data = NULL");
        argus_file_close(empty);
    }
    unlink(tmp2);

    DONE();
}
