#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct sampler {
    int bias;
    int count;
    int sum;
};

static void load_calibration(struct sampler *s, int bias)
{
    s->bias = bias;
}

static void begin_batch(struct sampler *s)
{
    memset(s, 0, sizeof(*s));
}

static void take_sample(struct sampler *s, int raw)
{
    s->sum += raw - s->bias;
    ++s->count;
}

int main(int argc, char **argv)
{
    struct sampler state = {0};
    const int readings[] = {300, 314};
    char *end;
    long bias;
    size_t i;

    if (argc != 2)
        return 2;
    bias = strtol(argv[1], &end, 10);
    if (!*argv[1] || *end || bias < -100 || bias > 100)
        return 2;

    load_calibration(&state, (int)bias);
    for (i = 0; i < sizeof(readings) / sizeof(readings[0]); ++i) {
        begin_batch(&state);
        take_sample(&state, readings[i]);
        printf("batch=%u count=%d sum=%d\n", (unsigned int)i + 1,
               state.count, state.sum);
    }
    return 0;
}
