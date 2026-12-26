#include <stdint.h>

extern int main(void);
extern uint32_t load_rw __asm("Load$$RW_IRAM1$$Base");
extern uint32_t image_rw __asm("Image$$RW_IRAM1$$Base");
extern uint32_t image_zi __asm("Image$$RW_IRAM1$$ZI$$Base");
extern uint32_t image_zi_limit __asm("Image$$RW_IRAM1$$ZI$$Limit");

__attribute__((noreturn)) void Reset_Handler(void);
__attribute__((noreturn)) static void Default_Handler(void);

__attribute__((used, section("RESET"), aligned(512)))
const uintptr_t vector_table[76] = {
    [0] = 0x20010000u,
    [1] = (uintptr_t)Reset_Handler,
    [2 ... 75] = (uintptr_t)Default_Handler,
};

void Reset_Handler(void)
{
    *(volatile uint32_t *)0xE000ED08u = (uint32_t)(uintptr_t)vector_table;
    __asm volatile ("dsb\nisb" ::: "memory");

    const uint32_t *src = &load_rw;
    for (volatile uint32_t *dst = &image_rw; dst < &image_zi; )
        *dst++ = *src++;
    for (volatile uint32_t *dst = &image_zi; dst < &image_zi_limit; )
        *dst++ = 0u;

    (void)main();
    for (;;) { __asm volatile ("nop"); }
}

static void Default_Handler(void)
{
    for (;;) { __asm volatile ("nop"); }
}

// Arm linker emits a reference to __main when a C main is present.
// This freestanding image supplies startup itself instead of the C library.
__attribute__((noreturn)) void __main(void)
{
    Reset_Handler();
}
