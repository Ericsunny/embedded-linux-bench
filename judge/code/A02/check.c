#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sample.h"

static int matches(const uint8_t *scan, size_t size, unsigned int channel, int expected)
{
    int result = 6701;
    return sample_raw(scan, size, channel, &result) == 0 && result == expected;
}

static int all_x(void)
{
    uint8_t scan[16] = {0};
    int x;

    for (x = -2048; x < 2048; ++x) {
        unsigned int raw = (unsigned int)(x < 0 ? x + 4096 : x);
        scan[0] = (uint8_t)(raw >> 4);
        scan[1] = (uint8_t)((raw << 4) | (raw % 16u));
        if (!matches(scan, sizeof(scan), 0, x))
            return 0;
    }
    return 1;
}

static int all_y(void)
{
    uint8_t scan[16] = {0};
    unsigned int y;

    for (y = 0; y < 1024; ++y) {
        unsigned int encoded = (y << 2) | ((y % 16u) << 12) | (y % 4u);
        scan[2] = (uint8_t)encoded;
        scan[3] = (uint8_t)(encoded >> 8);
        if (!matches(scan, sizeof(scan), 1, (int)y))
            return 0;
    }
    return 1;
}

static int layout(void)
{
    uint8_t storage[40];
    const uint8_t prefix[] = {0xff, 0x0b, 0x14, 0xfc};
    size_t offset;

    for (offset = 0; offset < 8; ++offset) {
        memset(storage, (int)(0xee - offset), sizeof(storage));
        memcpy(storage + offset, prefix, sizeof(prefix));
        if (!matches(storage + offset, sizeof(storage) - offset, 0, -16) ||
            !matches(storage + offset, sizeof(storage) - offset, 1, 773))
            return 0;
    }
    return 1;
}

static int rejected(const uint8_t *scan, size_t size, unsigned int channel)
{
    int result = 6701;
    return sample_raw(scan, size, channel, &result) == -EINVAL && result == 6701;
}

static int invalid(void)
{
    uint8_t scan[16] = {0};
    size_t size;

    for (size = 0; size < sizeof(scan); ++size) {
        if (!rejected(scan, size, 0) || !rejected(scan, size, 1))
            return 0;
    }
    return rejected(NULL, sizeof(scan), 0) && rejected(scan, sizeof(scan), 2) &&
           sample_raw(scan, sizeof(scan), 1, NULL) == -EINVAL;
}

int main(int argc, char **argv)
{
    int group = argc == 2 ? atoi(argv[1]) : 0;
    int passed = 0;

    switch (group) {
    case 1: passed = all_x(); break;
    case 2: passed = all_y(); break;
    case 3: passed = layout(); break;
    case 4: passed = invalid(); break;
    }
    printf("A02 G%d %s\n", group, passed ? "PASS" : "FAIL");
    return passed ? EXIT_SUCCESS : EXIT_FAILURE;
}
