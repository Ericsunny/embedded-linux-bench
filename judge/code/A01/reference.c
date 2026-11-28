#include <errno.h>
#include "tx.h"

int tx_flush(const unsigned char *frame, size_t len, size_t *sent,
             tx_write_fn write_some, void *device)
{
    while (*sent < len) {
        int result = write_some(device, frame + *sent, len - *sent);

        if (result > 0) {
            *sent += (size_t)result;
        } else if (result != -EINTR) {
            return result == 0 ? -EIO : result;
        }
    }
    return 0;
}
