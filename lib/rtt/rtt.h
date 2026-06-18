#ifndef RTT_H
#define RTT_H

#include <stddef.h>

// Minimal SEGGER-RTT compatible up channel (target -> host).
//
// The control block carries the "SEGGER RTT" signature that the host-side
// debugger (probe-rs, the backend OnMCU attaches) scans for in RAM. Once
// found, the host drains the up buffer and prints channel 0 as plain text.
//
// Only blocking, single up channel transmit is implemented; that is all the
// examples need. The block is statically initialised, so it is valid from the
// moment .data is copied and no runtime init is required.

// Write up to len bytes to the up channel. With the block-if-full policy this
// returns once all bytes are queued; the host pointer is read on every pass.
size_t rtt_write(const void *data, size_t len);

// Convenience wrapper for NUL-terminated strings.
size_t rtt_write_str(const char *s);

#endif // RTT_H
