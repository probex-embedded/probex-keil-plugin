#include <stdint.h>

/* Writable RAM variables for Watch, Memory, and breakpoint tests. */
volatile uint32_t g_signature = 0x50525831u;
volatile uint32_t g_counter;
volatile uint32_t g_step = 1u;
volatile uint32_t g_checksum;
volatile uint32_t g_buffer[16];

__attribute__((noinline)) void debug_step(void)
{
    uint32_t next = g_counter + g_step;
    g_counter = next;
    g_buffer[next & 15u] = next ^ g_signature;
    g_checksum ^= g_buffer[next & 15u];
}

int main(void)
{
    for (;;) {
        debug_step();
        for (volatile uint32_t delay = 0; delay < 20000u; ++delay)
            __asm volatile ("nop");
    }
}
