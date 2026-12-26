# ProbeX debug examples

[中文](README.zh-CN.md)

Use an existing Cortex-M test project with board startup, clocks and a periodic task. The example leaves SysTick configuration to the project.

1. Add px_demo.c and include px_demo.h at the call site. Call px_init() once after board setup. Call px_tick() from one task every 100 ms.
2. Build without extra defines. On page 11, add px_count, px_step and px_phase to Watch. Change px_step from 1 to 4. The count still increments by 1 and the phase repeats every 16 calls.
3. Add px_phase to Logic Analyzer and set the range to 0 through 63. For the conditional breakpoint on page 13, restore px_step to 1 and reinitialize the phase.
4. Follow page 17 to add Event Recorder and define PX_USE_EVR=1. If the application or RTX already starts the recorder, also define PX_EVR_EXTERNAL_INIT=1. Enable events at EventLevelOp.
5. Each tick records event 1 from component 0xA0 with the count and phase as arguments. If the project already uses this component ID, choose a free ID in px_demo.c.

## Semihosting

Add px_hello.c to a debug build only. Declare void px_hello(void); and call it once after connecting the debugger. Remove the call and file for standalone use. Without a debugger, BKPT 0xAB can cause a fault.

## Application writes (page 28)

Keep `application_trace.c` and `probex_trace.h` together. Add the C file to your project, declare `void motor_update(uint32_t rpm)` and call it from one task. Use the address and size of `trace_buffer` in the linker map to configure Trace. SWO hardware trace needs neither file.

The captures in the guide come from separate test firmware. These examples do not include board startup code or a linker script.
