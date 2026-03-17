#include <stdlib.h>
#include <string.h>
#include "argus/signature.h"

static const uint8_t magic_elf[]       = { 0x7F, 0x45, 0x4C, 0x46 };
static const uint8_t magic_png[]       = { 0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A };
static const uint8_t magic_jpeg[]      = { 0xFF, 0xD8, 0xFF };
static const uint8_t magic_gif87[]     = { 0x47, 0x49, 0x46, 0x38, 0x37, 0x61 };
static const uint8_t magic_gif89[]     = { 0x47, 0x49, 0x46, 0x38, 0x39, 0x61 };
static const uint8_t magic_pdf[]       = { 0x25, 0x50, 0x44, 0x46 };
static const uint8_t magic_zip[]       = { 0x50, 0x4B, 0x03, 0x04 };
static const uint8_t magic_zip_empty[] = { 0x50, 0x4B, 0x05, 0x06 };
static const uint8_t magic_mz[]        = { 0x4D, 0x5A };
static const uint8_t magic_bmp[]       = { 0x42, 0x4D };
static const uint8_t magic_mp3[]       = { 0x49, 0x44, 0x33 };
static const uint8_t magic_ogg[]       = { 0x4F, 0x67, 0x67, 0x53 };
static const uint8_t magic_flac[]      = { 0x66, 0x4C, 0x61, 0x43 };
static const uint8_t magic_mp4[]       = { 0x66, 0x74, 0x79, 0x70 };
static const uint8_t magic_mkv[]       = { 0x1A, 0x45, 0xDF, 0xA3 };
static const uint8_t magic_7z[]        = { 0x37, 0x7A, 0xBC, 0xAF, 0x27, 0x1C };
static const uint8_t magic_rar4[]      = { 0x52, 0x61, 0x72, 0x21, 0x1A, 0x07, 0x00 };
static const uint8_t magic_rar5[]      = { 0x52, 0x61, 0x72, 0x21, 0x1A, 0x07, 0x01, 0x00 };
static const uint8_t magic_tar[]       = { 0x75, 0x73, 0x74, 0x61, 0x72 };
static const uint8_t magic_gzip[]      = { 0x1F, 0x8B };
static const uint8_t magic_bzip2[]     = { 0x42, 0x5A, 0x68 };
static const uint8_t magic_xz[]        = { 0xFD, 0x37, 0x7A, 0x58, 0x5A, 0x00 };
static const uint8_t magic_zstd[]      = { 0x28, 0xB5, 0x2F, 0xFD };
static const uint8_t magic_lz4[]       = { 0x04, 0x22, 0x4D, 0x18 };
static const uint8_t magic_lzma[]      = { 0x5D, 0x00, 0x00 };
static const uint8_t magic_lzo[]       = { 0x89, 0x4C, 0x5A, 0x4F };
static const uint8_t magic_sqlite[]    = { 0x53, 0x51, 0x4C, 0x69, 0x74, 0x65, 0x20,
                                            0x66, 0x6F, 0x72, 0x6D, 0x61, 0x74, 0x20,
                                            0x33, 0x00 };
static const uint8_t magic_class[]     = { 0xCA, 0xFE, 0xBA, 0xBE };
static const uint8_t magic_dex[]       = { 0x64, 0x65, 0x78, 0x0A };
static const uint8_t magic_wasm[]      = { 0x00, 0x61, 0x73, 0x6D };
static const uint8_t magic_iso[]       = { 0x43, 0x44, 0x30, 0x30, 0x31 };
static const uint8_t magic_tiff_le[]   = { 0x49, 0x49, 0x2A, 0x00 };
static const uint8_t magic_tiff_be[]   = { 0x4D, 0x4D, 0x00, 0x2A };
static const uint8_t magic_webp[]      = { 0x57, 0x45, 0x42, 0x50 };
static const uint8_t magic_psd[]       = { 0x38, 0x42, 0x50, 0x53 };
static const uint8_t magic_ico[]       = { 0x00, 0x00, 0x01, 0x00 };
static const uint8_t magic_midi[]      = { 0x4D, 0x54, 0x68, 0x64 };
static const uint8_t magic_macho32le[] = { 0xCE, 0xFA, 0xED, 0xFE };
static const uint8_t magic_macho64le[] = { 0xCF, 0xFA, 0xED, 0xFE };
static const uint8_t magic_macho32be[] = { 0xFE, 0xED, 0xFA, 0xCE };
static const uint8_t magic_macho64be[] = { 0xFE, 0xED, 0xFA, 0xCF };
static const uint8_t magic_ar[]        = { 0x21, 0x3C, 0x61, 0x72, 0x63, 0x68, 0x3E, 0x0A };
static const uint8_t magic_rtf[]       = { 0x7B, 0x5C, 0x72, 0x74, 0x66 };
static const uint8_t magic_ps[]        = { 0x25, 0x21, 0x50, 0x53 };
static const uint8_t magic_swf[]       = { 0x46, 0x57, 0x53 };
static const uint8_t magic_swfc[]      = { 0x43, 0x57, 0x53 };
static const uint8_t magic_swfz[]      = { 0x5A, 0x57, 0x53 };
static const uint8_t magic_lnk[]       = { 0x4C, 0x00, 0x00, 0x00, 0x01, 0x14, 0x02, 0x00 };
static const uint8_t magic_cfb[]       = { 0xD0, 0xCF, 0x11, 0xE0, 0xA1, 0xB1, 0x1A, 0xE1 };
static const uint8_t magic_ttf[]       = { 0x00, 0x01, 0x00, 0x00 };
static const uint8_t magic_otf[]       = { 0x4F, 0x54, 0x54, 0x4F };
static const uint8_t magic_woff[]      = { 0x77, 0x4F, 0x46, 0x46 };
static const uint8_t magic_woff2[]     = { 0x77, 0x4F, 0x46, 0x32 };
static const uint8_t magic_lua[]       = { 0x1B, 0x4C, 0x75, 0x61 };
static const uint8_t magic_pcap[]      = { 0xD4, 0xC3, 0xB2, 0xA1 };
static const uint8_t magic_pcap_be[]   = { 0xA1, 0xB2, 0xC3, 0xD4 };
static const uint8_t magic_pcapng[]    = { 0x0A, 0x0D, 0x0D, 0x0A };

#define SIG(name, magic, off) { name, magic, sizeof(magic), off }

static const argus_sig_t sig_table[] = {
    SIG("ELF",           magic_elf,       0),
    SIG("PNG",           magic_png,       0),
    SIG("JPEG",          magic_jpeg,      0),
    SIG("GIF87a",        magic_gif87,     0),
    SIG("GIF89a",        magic_gif89,     0),
    SIG("PDF",           magic_pdf,       0),
    SIG("ZIP",           magic_zip,       0),
    SIG("ZIP-empty",     magic_zip_empty, 0),
    SIG("PE/MZ",         magic_mz,        0),
    SIG("BMP",           magic_bmp,       0),
    SIG("MP3-ID3",       magic_mp3,       0),
    SIG("OGG",           magic_ogg,       0),
    SIG("FLAC",          magic_flac,      0),
    SIG("MP4",           magic_mp4,       4),
    SIG("MKV/EBML",      magic_mkv,       0),
    SIG("7-Zip",         magic_7z,        0),
    SIG("RAR4",          magic_rar4,      0),
    SIG("RAR5",          magic_rar5,      0),
    SIG("TAR",           magic_tar,       257),
    SIG("GZIP",          magic_gzip,      0),
    SIG("BZIP2",         magic_bzip2,     0),
    SIG("XZ",            magic_xz,        0),
    SIG("Zstandard",     magic_zstd,      0),
    SIG("LZ4",           magic_lz4,       0),
    SIG("LZMA",          magic_lzma,      0),
    SIG("LZO",           magic_lzo,       0),
    SIG("SQLite3",       magic_sqlite,    0),
    SIG("Java-class",    magic_class,     0),
    SIG("DEX",           magic_dex,       0),
    SIG("WebAssembly",   magic_wasm,      0),
    SIG("ISO-9660",      magic_iso,       32769),
    SIG("TIFF-LE",       magic_tiff_le,   0),
    SIG("TIFF-BE",       magic_tiff_be,   0),
    SIG("WebP",          magic_webp,      8),
    SIG("PSD",           magic_psd,       0),
    SIG("ICO",           magic_ico,       0),
    SIG("MIDI",          magic_midi,      0),
    SIG("Mach-O-32LE",   magic_macho32le, 0),
    SIG("Mach-O-64LE",   magic_macho64le, 0),
    SIG("Mach-O-32BE",   magic_macho32be, 0),
    SIG("Mach-O-64BE",   magic_macho64be, 0),
    SIG("AR",            magic_ar,        0),
    SIG("RTF",           magic_rtf,       0),
    SIG("PostScript",    magic_ps,        0),
    SIG("SWF",           magic_swf,       0),
    SIG("SWF-compressed",magic_swfc,      0),
    SIG("SWF-zlib",      magic_swfz,      0),
    SIG("LNK",           magic_lnk,       0),
    SIG("MSI/CFB",       magic_cfb,       0),
    SIG("TrueType",      magic_ttf,       0),
    SIG("OpenType",      magic_otf,       0),
    SIG("WOFF",          magic_woff,      0),
    SIG("WOFF2",         magic_woff2,     0),
    SIG("Lua-bytecode",  magic_lua,       0),
    SIG("PCAP",          magic_pcap,      0),
    SIG("PCAP-BE",       magic_pcap_be,   0),
    SIG("PCAPNG",        magic_pcapng,    0),
};

#define SIG_TABLE_SIZE (sizeof(sig_table) / sizeof(sig_table[0]))

const argus_sig_t *argus_sig_table(size_t *out_count)
{
    if (out_count)
        *out_count = SIG_TABLE_SIZE;
    return sig_table;
}

const argus_sig_t *argus_detect(const uint8_t *buf, size_t len)
{
    if (!buf || len == 0)
        return NULL;

    const argus_sig_t *best = NULL;
    for (size_t i = 0; i < SIG_TABLE_SIZE; i++) {
        const argus_sig_t *s = &sig_table[i];
        size_t end = s->offset + s->magic_len;
        if (end > len)
            continue;
        if (memcmp(buf + s->offset, s->magic, s->magic_len) != 0)
            continue;
        if (!best || s->magic_len > best->magic_len)
            best = s;
    }
    return best;
}

argus_sig_match_t *argus_scan_signatures(const uint8_t *buf, size_t len,
                                          size_t *out_count)
{
    if (!buf || len == 0 || !out_count)
        return NULL;

    size_t cap = 16;
    size_t count = 0;
    argus_sig_match_t *matches = malloc(cap * sizeof(*matches));
    if (!matches)
        return NULL;

    for (size_t pos = 0; pos < len; pos++) {
        for (size_t i = 0; i < SIG_TABLE_SIZE; i++) {
            const argus_sig_t *s = &sig_table[i];
            if (pos < s->offset)
                continue;
            size_t file_base = pos - s->offset;
            size_t end = file_base + s->offset + s->magic_len;
            if (end > len)
                continue;
            if (memcmp(buf + file_base + s->offset, s->magic, s->magic_len) != 0)
                continue;

            if (count == cap) {
                cap *= 2;
                argus_sig_match_t *tmp = realloc(matches, cap * sizeof(*matches));
                if (!tmp) {
                    free(matches);
                    return NULL;
                }
                matches = tmp;
            }
            matches[count].file_offset = file_base;
            matches[count].sig = s;
            count++;
        }
    }

    *out_count = count;
    if (count == 0) {
        free(matches);
        return NULL;
    }
    return matches;
}
