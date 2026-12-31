# Instruction history and sampling

## MCXN947 CPU0

Select **Trace → On-chip ETB / ETM instruction history**. Run from a halted core, stop near the event and use **Ctrl+T** in Disassembly. The 2 KiB on-chip buffer retains only a short window. A missing synchronization point or overflow can leave no usable history. Keep the executable and symbols matched to target memory.

## SWO and PC sampling

Check the trace clock, pin mux, probe support and actual baud. On MCXN947, check the PORT0 clock before using PIO0_2. The plug-in does not turn on a gated port for inspection. PC sampling shows where time was spent. It cannot reconstruct every executed branch. Simultaneous sources may share bandwidth.

## RP2350 Core 0

Select **Trace → On-chip DMA / ETM instruction history** over USB/SWD. Reserve an aligned 4, 8, 16 or 32 KiB SRAM ring in the linker map. Use hardware breakpoints. Run from a halted core, stop and press Ctrl+T. Keep code unchanged while tracing.

Instructions are decoded using OpenCSD v1.4.1 from actual executable target bytes after halt, so code must remain unchanged during the run (including peer-core/DMA changes). A physical hardware FIFO/ring overflow, invalid instruction address or discontinuity invalidates the capture; the terminal M-profile DebugHalt discard is accepted only if its preferred return PC matches the actual halted PC. The history holds the latest 8192 decoded PCs; the raw host capture is bounded to 8 MiB per Go. Short runs are recommended until continuous ETM throughput has been characterized. Debug entry/exit inside a Go, trace gaps and self-modifying code are not qualified. No full instruction history is claimed for ITM/SWO.
