/* A small model of a two-call graphics API, independent of any Android tree. */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

struct layer { unsigned id; bool changed; };

/* A null destination asks for the required length. A real destination
 * reports the written length and a separate truncation flag. */
static bool collect(const struct layer *src, size_t n, unsigned *dst,
                    size_t *count)
{
    const size_t capacity = dst ? *count : 0;
    size_t total = 0, written = 0;
    for (size_t i = 0; i < n; ++i) {
        if (!src[i].changed)
            continue;
        ++total;
        if (dst && written < capacity)
            dst[written++] = src[i].id;
    }
    *count = dst ? written : total;
    return dst && written < total;
}

int main(void)
{
    struct layer frame[] = {{12,true},{15,true},{18,true},{24,true},{32,true}};
    unsigned out[5] = {0};
    size_t n = 0;
    assert(!collect(frame, 5, NULL, &n) && n == 5);
    const size_t reserved = n;
    frame[1].changed = frame[3].changed = false;
    assert(!collect(frame, 5, out, &n));
    assert(n == 3 && out[0] == 12 && out[1] == 18 && out[2] == 32);
    printf("If capacity is sent (%zu):", reserved);
    for (size_t i = 0; i < reserved; ++i) printf(" %u", out[i]);
    printf("\nUsing written length (%zu):", n);
    for (size_t i = 0; i < n; ++i) printf(" %u", out[i]);
    puts("");
    n = 1;
    out[1] = 999;
    assert(collect(frame, 5, out, &n) && n == 1 && out[1] == 999);
    n = 0;
    assert(collect(frame, 5, out, &n) && !n);
    n = 5;
    assert(!collect(frame, 0, out, &n) && !n);
    puts("PASS: shrink, truncation, zero capacity and empty frame");
}
