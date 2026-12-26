#include "probex_trace.h"

volatile ProbeXTrace trace_buffer = PROBEX_TRACE_INIT;
volatile uint32_t motor_speed;

void motor_update(uint32_t rpm) {
    motor_speed = rpm;
    probex_trace_write(&trace_buffer, &motor_speed, rpm, 0);
}
