#include "px_demo.h"

/* Define PX_USE_EVR=1 only after adding the Event Recorder component. */
#if defined(PX_USE_EVR) && PX_USE_EVR
#include "EventRecorder.h"
#endif

volatile uint32_t px_count;
volatile uint32_t px_step = 1;
volatile uint32_t px_phase;
volatile uint32_t px_events_ok;

void px_init(void)
{
    px_count = 0;
    px_step = 1;
    px_phase = 0;
    px_events_ok = 0;
#if defined(PX_USE_EVR) && PX_USE_EVR
    /* Use PX_EVR_EXTERNAL_INIT=1 if the application or RTX initializes EVR. */
#if !defined(PX_EVR_EXTERNAL_INIT) || !PX_EVR_EXTERNAL_INIT
    px_events_ok = EventRecorderInitialize(EventRecordAll, 1);
#endif
#endif
}

/* Call every 100 ms from a single task or main loop in a test project. */
void px_tick(void)
{
    const uint32_t n = px_count + 1u;
    px_count = n;
    px_phase = (px_phase + px_step) & 63u;
#if defined(PX_USE_EVR) && PX_USE_EVR
    px_events_ok = EventRecord2(EventID(EventLevelOp, 0xA0, 1), n, px_phase);
#endif
}
