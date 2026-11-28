#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tx.h"

static const unsigned char payload[] = {0x37, 0x00, 0xc2, 0x49, 0xab, 0x95};

struct endpoint {
    const int *events;
    size_t event_count;
    size_t calls;
    size_t position;
    size_t *cursor;
    int unexpected;
};

static int observe_write(void *device, const unsigned char *bytes, size_t size)
{
    struct endpoint *ep = device;
    size_t remaining = sizeof(payload) - ep->position;
    int result;

    if (++ep->calls > 64 || size == 0 || size > remaining ||
        *ep->cursor != ep->position ||
        memcmp(bytes, payload + ep->position, size) != 0) {
        ep->unexpected = 1;
        return -EIO;
    }
    result = ep->calls <= ep->event_count ? ep->events[ep->calls - 1] : INT_MAX;
    if (result > 0) {
        if ((size_t)result > size)
            result = (int)size;
        ep->position += (size_t)result;
    }
    return result;
}

/* Each positive event is the device's current capacity. After the last
 * scripted event the sink accepts everything that the caller offers. */
static int trial(size_t start, const int *events, size_t count, int first_rc,
                 size_t first_pos, int resume)
{
    size_t cursor = start;
    struct endpoint ep = {events, count, 0, start, &cursor, 0};
    int result = tx_flush(payload, sizeof(payload), &cursor, observe_write, &ep);

    if (result != first_rc || cursor != first_pos || ep.position != first_pos ||
        ep.unexpected)
        return 0;
    if (resume) {
        result = tx_flush(payload, sizeof(payload), &cursor, observe_write, &ep);
        return result == 0 && cursor == sizeof(payload) && ep.position == cursor &&
               !ep.unexpected;
    }
    return 1;
}

static int no_device_call(void *device, const unsigned char *bytes, size_t size)
{
    int *count = device;
    (void)bytes;
    (void)size;
    ++*count;
    return -EIO;
}

static int already_done(size_t len)
{
    size_t cursor = len;
    int calls = 0;
    int result = tx_flush(payload, len, &cursor, no_device_call, &calls);

    return result == 0 && cursor == len && calls == 0;
}

static int check(int group)
{
    static const int short_writes[] = {1, 1, 1};
    static const int again[] = {1, -EAGAIN};
    static const int interrupted[] = {-EINTR, 1, -EINTR, -EINTR};
    static const int stalled[] = {1, 0};
    static const int fatal[] = {1, -ENOSPC};

    switch (group) {
    case 1:
        return trial(0, short_writes, 3, 0, sizeof(payload), 0) &&
               trial(3, short_writes, 3, 0, sizeof(payload), 0);
    case 2:
        return trial(2, again, 2, -EAGAIN, 3, 1) &&
               trial(0, &again[1], 1, -EAGAIN, 0, 1);
    case 3:
        return trial(1, interrupted, 4, 0, sizeof(payload), 0) &&
               trial(4, stalled, 2, -EIO, 5, 0) &&
               trial(0, fatal, 2, -ENOSPC, 1, 0);
    case 4:
        return already_done(0) && already_done(sizeof(payload));
    default:
        return 0;
    }
}

int main(int argc, char **argv)
{
    int group = argc == 2 ? atoi(argv[1]) : 0;
    int passed = check(group);

    printf("A01 G%d %s\n", group, passed ? "PASS" : "FAIL");
    return passed ? EXIT_SUCCESS : EXIT_FAILURE;
}
