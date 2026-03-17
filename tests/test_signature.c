#include "helpers.h"
#include "argus/signature.h"

int main(void)
{
    size_t table_count = 0;
    const argus_sig_t *tbl = argus_sig_table(&table_count);
    CHECK(tbl != NULL, "sig_table not NULL");
    CHECK(table_count >= 50, "sig_table has >= 50 entries");

    static const uint8_t elf_buf[] = {
        0x7F, 0x45, 0x4C, 0x46, 0x02, 0x01, 0x01, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    };
    const argus_sig_t *elf = argus_detect(elf_buf, sizeof(elf_buf));
    CHECK(elf != NULL, "detect ELF not NULL");
    CHECK(elf && strcmp(elf->name, "ELF") == 0, "detect ELF name");

    static const uint8_t png_buf[] = {
        0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A,
        0x00, 0x00, 0x00, 0x0D,
    };
    const argus_sig_t *png = argus_detect(png_buf, sizeof(png_buf));
    CHECK(png != NULL, "detect PNG not NULL");
    CHECK(png && strcmp(png->name, "PNG") == 0, "detect PNG name");

    static const uint8_t zip_buf[] = { 0x50, 0x4B, 0x03, 0x04, 0x14, 0x00 };
    const argus_sig_t *zip = argus_detect(zip_buf, sizeof(zip_buf));
    CHECK(zip != NULL, "detect ZIP not NULL");
    CHECK(zip && strcmp(zip->name, "ZIP") == 0, "detect ZIP name");

    static const uint8_t mp4_buf[] = {
        0x00, 0x00, 0x00, 0x20, 0x66, 0x74, 0x79, 0x70,
        0x69, 0x73, 0x6F, 0x6D,
    };
    const argus_sig_t *mp4 = argus_detect(mp4_buf, sizeof(mp4_buf));
    CHECK(mp4 != NULL, "detect MP4 not NULL");
    CHECK(mp4 && strcmp(mp4->name, "MP4") == 0, "detect MP4 name");

    static const uint8_t pdf_buf[] = { 0x25, 0x50, 0x44, 0x46, 0x2D, 0x31 };
    const argus_sig_t *pdf = argus_detect(pdf_buf, sizeof(pdf_buf));
    CHECK(pdf != NULL, "detect PDF not NULL");
    CHECK(pdf && strcmp(pdf->name, "PDF") == 0, "detect PDF name");

    static const uint8_t unk_buf[] = { 0xDE, 0xAD, 0xBE, 0xEF };
    const argus_sig_t *unk = argus_detect(unk_buf, sizeof(unk_buf));
    CHECK(unk == NULL, "detect unknown returns NULL");

    CHECK(argus_detect(NULL, 4) == NULL, "detect NULL buf returns NULL");
    CHECK(argus_detect(elf_buf, 0) == NULL, "detect zero len returns NULL");

    uint8_t embedded[64] = {0};
    embedded[0] = 0x7F; embedded[1] = 0x45; embedded[2] = 0x4C; embedded[3] = 0x46;
    embedded[32] = 0x50; embedded[33] = 0x4B; embedded[34] = 0x03; embedded[35] = 0x04;
    size_t match_count = 0;
    argus_sig_match_t *matches = argus_scan_signatures(embedded, sizeof(embedded), &match_count);
    CHECK(matches != NULL, "scan_signatures non-NULL for known data");
    CHECK(match_count >= 2, "scan_signatures finds at least 2 matches");
    int found_elf = 0, found_zip = 0;
    for (size_t i = 0; i < match_count; i++) {
        if (strcmp(matches[i].sig->name, "ELF") == 0 && matches[i].file_offset == 0) found_elf = 1;
        if (strcmp(matches[i].sig->name, "ZIP") == 0 && matches[i].file_offset == 32) found_zip = 1;
    }
    CHECK(found_elf, "scan_signatures found ELF at offset 0");
    CHECK(found_zip, "scan_signatures found ZIP at offset 32");
    free(matches);

    DONE();
}
