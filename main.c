#include "clock.h"
#include <stdint.h>

#define TARGET_ADDRESS 0x20001000
#define SRAM_BASE 0x20000000
#define SRAM_BITBAND 0x22000000

int main(void)
{
    initSystemClockTo40Mhz();
    _delay_cycles(3);

    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (0 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (1 * 4))) = 0;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (2 * 4))) = 0;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (3 * 4))) = 0;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (4 * 4))) = 0;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (5 * 4))) = 0;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (6 * 4))) = 0;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (7 * 4))) = 0;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (8 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (9 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (10 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (11 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (12 * 4))) = 0;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (13 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (14 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (15 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (16 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (17 * 4))) = 0;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (18 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (19 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (20 * 4))) = 0;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (21 * 4))) = 0;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (22 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (23 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (24 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (25 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (26 * 4))) = 0;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (27 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (28 * 4))) = 0;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (29 * 4))) = 1;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (30 * 4))) = 0;
    *((volatile uint32_t*) (SRAM_BITBAND + (0x1000 * 32) + (31 * 4))) = 1;

    // Tests to see if 0xABCDEF01 is written to the SRAM address 0x20001000
    volatile int x = 0;
    if (*(volatile uint32_t*) TARGET_ADDRESS == 0xABCDEF01)
    {
        x = 1;
    }

    volatile uint32_t myVar = 0;
    volatile uint32_t value = 0xeeaabbcc;
    volatile uint32_t address = (uint32_t) &myVar;

    for (int i = 0; i < 32; i++)
    {
        *((volatile uint32_t*) (SRAM_BITBAND + (address - SRAM_BASE) * 32
                + i * 4)) = (value >> i) & 1;
    }

    // Tests to see if 0xeeaabbcc is written to the SRAM address of myVar (&myVar)
    volatile int y = 0;
    if (*(volatile uint32_t*) address == 0xeeaabbcc)
    {
        y = 1;
    }

    return 0;
}
