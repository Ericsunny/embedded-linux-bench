#include <errno.h>
#include "sample.h"

int sample_raw(const uint8_t *scan, size_t n, unsigned int channel, int *out)
{
    unsigned int word;

    if (!scan || !out || n < 16 || channel > 1)
        return -EINVAL;
    if (channel == 0) {
        word = ((unsigned int)scan[0] << 8) | scan[1];
        *out = (int)(word >> 4);
        if (*out >= 2048)
            *out -= 4096;
    } else {
        word = ((unsigned int)scan[3] << 8) | scan[2];
        *out = (int)((word >> 2) & 0x3ffu);
    }
    return 0;
}
