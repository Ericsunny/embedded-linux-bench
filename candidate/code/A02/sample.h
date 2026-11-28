#ifndef ELB_SAMPLE_H
#define ELB_SAMPLE_H

#include <stddef.h>
#include <stdint.h>

int sample_raw(const uint8_t *scan, size_t n, unsigned int channel, int *out);

#endif
