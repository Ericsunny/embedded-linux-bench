#include <errno.h>
#include "sample.h"

int sample_raw(const uint8_t *scan, size_t n, unsigned int channel, int *out)
{
    if (!scan || !out || n < 4 || channel > 1)
        return -EINVAL;
    *out = scan[2 * channel] | (scan[2 * channel + 1] << 8);
    return 0;
}
