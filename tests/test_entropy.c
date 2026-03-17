#include "helpers.h"
#include "argus/entropy.h"
#include <math.h>

int main(void)
{
    uint8_t zeros[256] = {0};
    double h0 = argus_entropy(zeros, sizeof(zeros));
    CHECK(h0 == 0.0, "entropy of all zeros is 0.0");

    uint8_t uniform[256];
    for (int i = 0; i < 256; i++) uniform[i] = (uint8_t)i;
    double h8 = argus_entropy(uniform, sizeof(uniform));
    CHECK(fabs(h8 - 8.0) < 1e-9, "entropy of uniform 256 is 8.0");

    CHECK(argus_entropy(NULL, 10) == 0.0, "entropy of NULL is 0.0");
    CHECK(argus_entropy(zeros, 0) == 0.0, "entropy of len=0 is 0.0");

    uint8_t mixed[64];
    for (int i = 0; i < 64; i++) mixed[i] = (uint8_t)(i % 16);
    double hm = argus_entropy(mixed, sizeof(mixed));
    CHECK(hm > 0.0 && hm <= 8.0, "entropy of mixed is in (0, 8]");

    size_t count = 0;
    argus_entropy_result_t *scan = argus_entropy_scan(uniform, 256, 64, 32, &count);
    CHECK(scan != NULL, "entropy_scan returns non-NULL");
    CHECK(count == (256 - 64) / 32 + 1, "entropy_scan count is correct");
    for (size_t i = 0; i < count; i++)
        CHECK(scan[i].value >= 0.0 && scan[i].value <= 8.0, "entropy_scan values in range");
    free(scan);

    size_t c2 = 99;
    argus_entropy_result_t *s2 = argus_entropy_scan(NULL, 256, 64, 32, &c2);
    CHECK(s2 == NULL, "entropy_scan NULL buf returns NULL");

    DONE();
}
