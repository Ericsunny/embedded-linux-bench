#ifndef ELB_TX_H
#define ELB_TX_H

#include <stddef.h>

typedef int (*tx_write_fn)(void *device, const unsigned char *bytes, size_t size);

int tx_flush(const unsigned char *frame, size_t len, size_t *sent,
             tx_write_fn write_some, void *device);

#endif
