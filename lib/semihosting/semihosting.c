#include "semihosting.h"

#include <stdint.h>

// Semihosting operations (see the ARM semihosting spec).
#define SYS_EXIT_EXTENDED 0x20
#define ADP_STOPPED_APPLICATION_EXIT 0x20026u

// Issue a semihosting call: operation in r0, parameter block in r1, trapped by
// `bkpt 0xAB`. The host inspects the registers and resumes the core.
static int semihost_call(int op, void *arg)
{
    register int r0 __asm("r0") = op;
    register void *r1 __asm("r1") = arg;
    __asm volatile("bkpt 0xAB" : "+r"(r0) : "r"(r1) : "memory");
    return r0;
}

void sys_exit(int code)
{
    // SYS_EXIT_EXTENDED takes a two-word block {reason, subcode}; the subcode
    // carries the exit status, which plain SYS_EXIT cannot pass on 32-bit.
    uint32_t block[2] = {ADP_STOPPED_APPLICATION_EXIT, (uint32_t)code};
    semihost_call(SYS_EXIT_EXTENDED, block);

    // The host normally tears the session down above; loop if it does not.
    for (;;) {
    }
}
