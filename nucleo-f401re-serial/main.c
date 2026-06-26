#include <stdint.h>

#include "semihosting.h"

// Serial-only example for the NUCLEO-F401RE: log a greeting over USART2, then
// signal success to the host via ARM semihosting so the run exits 0. No RTT is
// used; OnMCU captures the board's serial output with `--logging serial`.
//
// USART2 is wired to the ST-LINK virtual COM port: PA2 (TX), PA3 (RX).

// HSI is the default system clock out of reset: 16 MHz. With no prescalers the
// APB1 peripheral clock feeding USART2 is also 16 MHz.
#define CPU_HZ 16000000u
#define BAUD   115200u

// RCC.
#define RCC_BASE             0x40023800u
#define RCC_AHB1ENR          (*(volatile uint32_t *)(RCC_BASE + 0x30u))
#define RCC_APB1ENR          (*(volatile uint32_t *)(RCC_BASE + 0x40u))
#define RCC_AHB1ENR_GPIOAEN  (1u << 0)
#define RCC_APB1ENR_USART2EN (1u << 17)

// GPIOA.
#define GPIOA_BASE  0x40020000u
#define GPIOA_MODER (*(volatile uint32_t *)(GPIOA_BASE + 0x00u))
#define GPIOA_AFRL  (*(volatile uint32_t *)(GPIOA_BASE + 0x20u))

// USART2.
#define USART2_BASE  0x40004400u
#define USART2_SR    (*(volatile uint32_t *)(USART2_BASE + 0x00u))
#define USART2_DR    (*(volatile uint32_t *)(USART2_BASE + 0x04u))
#define USART2_BRR   (*(volatile uint32_t *)(USART2_BASE + 0x08u))
#define USART2_CR1   (*(volatile uint32_t *)(USART2_BASE + 0x0Cu))
#define USART_SR_TXE (1u << 7)
#define USART_SR_TC  (1u << 6)
#define USART_CR1_UE (1u << 13)
#define USART_CR1_TE (1u << 3)

// SysTick registers (Cortex-M4 core peripheral).
#define SYST_CSR (*(volatile uint32_t *)0xE000E010u)
#define SYST_RVR (*(volatile uint32_t *)0xE000E014u)
#define SYST_CVR (*(volatile uint32_t *)0xE000E018u)
#define SYST_CSR_COUNTFLAG (1u << 16)

static const char GREETING[] = "hello from NUCLEO-F401RE over USART2\r\n";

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

static void usart2_init(void)
{
    RCC_AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC_APB1ENR |= RCC_APB1ENR_USART2EN;

    // PA2, PA3 -> alternate function mode (0b10), AF7 (USART2).
    GPIOA_MODER &= ~((3u << (2 * 2)) | (3u << (3 * 2)));
    GPIOA_MODER |= ((2u << (2 * 2)) | (2u << (3 * 2)));
    GPIOA_AFRL &= ~((0xFu << (2 * 4)) | (0xFu << (3 * 4)));
    GPIOA_AFRL |= ((7u << (2 * 4)) | (7u << (3 * 4)));

    // 115200 8N1, oversampling by 16: BRR is PCLK1/baud in 12.4 fixed point,
    // which equals round(PCLK1 / baud).
    USART2_BRR = (CPU_HZ + BAUD / 2u) / BAUD;
    USART2_CR1 = USART_CR1_UE | USART_CR1_TE;
}

static void usart2_write(const char *s, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++) {
        while ((USART2_SR & USART_SR_TXE) == 0u) {
        }
        USART2_DR = (uint32_t)(uint8_t)s[i];
    }
    while ((USART2_SR & USART_SR_TC) == 0u) {
    }
}

int main(void)
{
    usart2_init();

    usart2_write(GREETING, sizeof(GREETING) - 1u);
    delay_ms(100); // let the ST-LINK USB-serial bridge drain before exit

    sys_exit(0);
}
