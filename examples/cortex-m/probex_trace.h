#ifndef PROBEX_TRACE_H
#define PROBEX_TRACE_H
#include <stdint.h>
/* One producer, little-endian, in debugger-visible coherent RAM.
   Set PROBEX_TRACE_KIB to 4, 8, 16 or 32 before including this file. */
#ifndef PROBEX_TRACE_KIB
#define PROBEX_TRACE_KIB 16u
#endif
#define PROBEX_TRACE_MAGIC 0x31525850u
#define PROBEX_TRACE_SLOTS (PROBEX_TRACE_KIB*64u-1u)
typedef struct { uint32_t seq,address,value,pc; } ProbeXRecord;
typedef struct {
    uint32_t magic,bytes,committed,reserved;
    ProbeXRecord slots[PROBEX_TRACE_SLOTS];
} ProbeXTrace;
#define PROBEX_TRACE_INIT {PROBEX_TRACE_MAGIC, sizeof(ProbeXTrace), 0, 0, {{0,0,0,0}}}
/* Record an application write. Pass zero when no exact PC is available. */
static inline void probex_trace_write(volatile ProbeXTrace *t, const volatile uint32_t *address,
                                      uint32_t value, uint32_t pc) {
    uint32_t n=t->committed;
    volatile ProbeXRecord *r=&t->slots[n%PROBEX_TRACE_SLOTS];
    r->seq=0;
    r->address=(uint32_t)(uintptr_t)address;
    r->value=value;
    r->pc=pc;
    r->seq=n+1u;
    t->committed=n+1u;
}
#endif
