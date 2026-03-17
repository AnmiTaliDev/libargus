#include "helpers.h"
#include "argus/pattern.h"

int main(void)
{
    argus_pattern_t p;

    CHECK(argus_pattern_parse("4D 5A", &p) == 0, "parse exact pattern");
    CHECK(p.len == 2, "parsed pattern len=2");
    CHECK(p.bytes[0] == 0x4D && p.bytes[1] == 0x5A, "parsed bytes correct");
    argus_pattern_free(&p);

    CHECK(argus_pattern_parse("?? 45 ??", &p) == 0, "parse wildcard pattern");
    CHECK(p.len == 3, "wildcard pattern len=3");
    CHECK(p.bytes[0] == ARGUS_WILDCARD, "first byte is wildcard");
    CHECK(p.bytes[1] == 0x45, "second byte is 0x45");
    CHECK(p.bytes[2] == ARGUS_WILDCARD, "third byte is wildcard");
    argus_pattern_free(&p);

    CHECK(argus_pattern_parse("ZZ", &p) == -1, "parse invalid hex fails");
    CHECK(argus_pattern_parse("", &p) == -1, "parse empty string fails");

    static const uint8_t hay[] = {
        0x00, 0x01, 0x4D, 0x5A, 0x00, 0x00, 0xFF, 0x4D, 0x5A, 0xFF
    };
    size_t count = 0;
    size_t *offsets = argus_search(hay, sizeof(hay), "4D 5A", &count);
    CHECK(offsets != NULL, "search finds matches");
    CHECK(count == 2, "search finds 2 occurrences");
    CHECK(offsets[0] == 2, "first match at offset 2");
    CHECK(offsets[1] == 7, "second match at offset 7");
    free(offsets);

    count = 0;
    size_t *none = argus_search(hay, sizeof(hay), "AA BB CC", &count);
    CHECK(none == NULL, "search no match returns NULL");
    CHECK(count == 0, "search no match count=0");

    count = 0;
    size_t *wc = argus_search(hay, sizeof(hay), "?? 5A", &count);
    CHECK(wc != NULL, "wildcard search non-NULL");
    CHECK(count >= 2, "wildcard search finds >= 2 matches");
    free(wc);

    count = 0;
    size_t *single = argus_search(hay, sizeof(hay), "FF ?? FF", &count);
    CHECK(single == NULL || count == 0, "pattern not in haystack");
    free(single);

    static const uint8_t rep[] = { 0xAB, 0xAB, 0xAB, 0xAB };
    count = 0;
    size_t *reps = argus_search(rep, sizeof(rep), "AB AB", &count);
    CHECK(reps != NULL, "overlapping-area search");
    CHECK(count >= 1, "overlapping-area finds matches");
    free(reps);

    DONE();
}
