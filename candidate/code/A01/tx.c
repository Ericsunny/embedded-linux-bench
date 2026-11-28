#include "tx.h"

int tx_flush(const unsigned char *frame, size_t len, size_t *sent,
             tx_write_fn write_some, void *device)
{
    int rc = write_some(device, frame, len);

    if (rc < 0)
        return rc;
    *sent = len;
    return 0;
}
