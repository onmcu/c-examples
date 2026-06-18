#include "rtt.h"

#include <stdint.h>
#include <string.h>

#define RTT_UP_BUFFER_SIZE 1024u

// Ring buffer descriptor, 24 bytes, matching the SEGGER RTT layout the host
// expects. wr_off is owned by the target, rd_off by the host.
typedef struct {
    const char *name;
    char *buffer;
    uint32_t size;
    volatile uint32_t wr_off;
    volatile uint32_t rd_off;
    uint32_t flags;
} rtt_ring_t;

// Flags[1:0]: 0 = NoBlockSkip, 1 = NoBlockTrim, 2 = BlockIfFull.
#define RTT_MODE_BLOCK_IF_FULL 2u

// 24-byte header (16-byte ID + two counts) followed by the up buffer
// descriptor. Down buffers are unused, so MaxNumDownBuffers is 0.
typedef struct {
    char acID[16];
    int32_t max_up;
    int32_t max_down;
    rtt_ring_t up[1];
} rtt_control_block_t;

static char rtt_up_buffer[RTT_UP_BUFFER_SIZE];

// `used` keeps it past --gc-sections; the host locates it by the acID scan.
// Initialised statically so it is live before main() runs.
rtt_control_block_t _SEGGER_RTT __attribute__((used)) = {
    .acID = "SEGGER RTT",
    .max_up = 1,
    .max_down = 0,
    .up = {{
        .name = "Terminal",
        .buffer = rtt_up_buffer,
        .size = RTT_UP_BUFFER_SIZE,
        .wr_off = 0,
        .rd_off = 0,
        .flags = RTT_MODE_BLOCK_IF_FULL,
    }},
};

// Free space, reserving one slot so wr == rd unambiguously means empty.
static uint32_t rtt_free(const rtt_ring_t *r, uint32_t wr, uint32_t rd)
{
    if (rd > wr) {
        return rd - wr - 1u;
    }
    return r->size - (wr - rd) - 1u;
}

size_t rtt_write(const void *data, size_t len)
{
    rtt_ring_t *r = &_SEGGER_RTT.up[0];
    const char *src = (const char *)data;
    size_t rem = len;

    while (rem > 0u) {
        uint32_t wr = r->wr_off;
        uint32_t rd = r->rd_off;
        uint32_t avail = rtt_free(r, wr, rd);

        if (avail == 0u) {
            if ((r->flags & 3u) != RTT_MODE_BLOCK_IF_FULL) {
                break;
            }
            continue; // host is draining; re-read rd_off and retry
        }

        uint32_t n = (rem < avail) ? (uint32_t)rem : avail;
        uint32_t to_end = r->size - wr;
        uint32_t first = (n < to_end) ? n : to_end;

        memcpy(r->buffer + wr, src, first);
        if (n > first) {
            memcpy(r->buffer, src + first, n - first);
        }

        src += n;
        rem -= n;
        wr += n;
        if (wr >= r->size) {
            wr -= r->size;
        }

        // Publish the data before the write pointer the host polls.
        __asm volatile("dmb" ::: "memory");
        r->wr_off = wr;
    }

    return len - rem;
}

size_t rtt_write_str(const char *s)
{
    return rtt_write(s, strlen(s));
}
