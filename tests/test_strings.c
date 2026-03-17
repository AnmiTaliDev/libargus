#include "helpers.h"
#include "argus/strings.h"

int main(void)
{
    static const uint8_t buf[] = {
        'h','e','l','l','o', 0x00,
        'w','o','r','l','d', 0x00,
        0x01, 0x02,
        'a','b','c','d','e','f',
    };

    size_t count = 0;
    argus_string_t *strs = argus_strings_extract(buf, sizeof(buf), 4, ARGUS_STRINGS_ASCII, &count);
    CHECK(strs != NULL, "extract returns non-NULL");
    CHECK(count == 3, "extract finds 3 strings (hello, world, abcdef)");
    int found_hello = 0, found_world = 0, found_abc = 0;
    for (size_t i = 0; i < count; i++) {
        if (strcmp(strs[i].str, "hello") == 0) found_hello = 1;
        if (strcmp(strs[i].str, "world") == 0) found_world = 1;
        if (strcmp(strs[i].str, "abcdef") == 0) found_abc = 1;
    }
    CHECK(found_hello, "found 'hello'");
    CHECK(found_world, "found 'world'");
    CHECK(found_abc, "found 'abcdef'");

    size_t cnt2 = 0;
    argus_string_t *short_filter = argus_strings_extract(buf, sizeof(buf), 6, ARGUS_STRINGS_ASCII, &cnt2);
    CHECK(short_filter != NULL, "extract with min_len=6 non-NULL");
    CHECK(cnt2 == 1, "only 'abcdef' passes min_len=6");
    CHECK(strcmp(short_filter[0].str, "abcdef") == 0, "correct string with min_len=6");
    argus_strings_free(short_filter, cnt2);

    static const uint8_t utf8_buf[] = {
        0x00,
        0xC3, 0xA9,
        'c','o','d','e',
        0xFF,
        't','e','s','t',
    };
    size_t ucnt = 0;
    argus_string_t *ustrs = argus_strings_extract(utf8_buf, sizeof(utf8_buf), 4, ARGUS_STRINGS_UTF8, &ucnt);
    CHECK(ustrs != NULL, "UTF-8 extract non-NULL");
    CHECK(ucnt >= 1, "UTF-8 extract finds at least 1 string");
    argus_strings_free(ustrs, ucnt);

    size_t fcnt = 0;
    argus_string_t **found = argus_strings_find(strs, count, "ell", &fcnt);
    CHECK(found != NULL, "strings_find non-NULL");
    CHECK(fcnt == 1, "strings_find finds 1 match for 'ell'");
    CHECK(found && strcmp(found[0]->str, "hello") == 0, "strings_find found correct string");
    free(found);

    size_t fcnt2 = 0;
    argus_string_t **nf = argus_strings_find(strs, count, "xyz", &fcnt2);
    CHECK(nf == NULL, "strings_find returns NULL for no match");
    CHECK(fcnt2 == 0, "strings_find count=0 for no match");

    argus_strings_free(strs, count);

    size_t c3 = 0;
    CHECK(argus_strings_extract(NULL, 10, 4, 0, &c3) == NULL, "NULL buf returns NULL");

    DONE();
}
