#ifndef PX_DEMO_H
#define PX_DEMO_H
#include <stdint.h>

extern volatile uint32_t px_count, px_step, px_phase, px_events_ok;

void px_init(void);
void px_tick(void);

#endif
