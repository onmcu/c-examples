#include <stdint.h>

#include "rtt.h"
#include "semihosting.h"

#define COUNT_TO 10u

// FSRCO drives SYSCLK out of reset on Series 2: 20 MHz, no PLL/clock setup.
#define CPU_HZ 20000000u

// SysTick registers (Cortex-M33 core peripheral).
#define SYST_CSR (*(volatile uint32_t *)0xE000E010u)
#define SYST_RVR (*(volatile uint32_t *)0xE000E014u)
#define SYST_CVR (*(volatile uint32_t *)0xE000E018u)
#define SYST_CSR_COUNTFLAG (1u << 16)

static void delay_ms(uint32_t ms)
{
    SYST_RVR = (CPU_HZ / 1000u) - 1u;
    SYST_CVR = 0u;
    SYST_CSR = 0x5u; // enable, processor clock, no exception
    for (uint32_t i = 0; i < ms; i++) {
        while ((SYST_CSR & SYST_CSR_COUNTFLAG) == 0u) {
        }
    }
    SYST_CSR = 0u;
}

static void print_count(uint32_t n)
{
    char digits[10];
    char *p = digits + sizeof(digits);
    if (n == 0u) {
        *--p = '0';
    } else {
        for (; n > 0u; n /= 10u) {
            *--p = (char)('0' + (n % 10u));
        }
    }
    rtt_write_str("count = ");
    rtt_write(p, (size_t)((digits + sizeof(digits)) - p));
    rtt_write_str("\n");
}

int main(void)
{
    rtt_write_str("counting up to 10 over RTT\n");

    for (uint32_t n = 0; n <= COUNT_TO; n++) {
        print_count(n);
        delay_ms(500);
    }

    rtt_write_str("done, signalling success\n");
    sys_exit(0);
}
