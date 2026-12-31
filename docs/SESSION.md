# ProbeX Session

## Compare the cores

1. Select the project processor in the device pack. Confirm the access port and debug permissions for each core. Connecting to a device does not automatically boot a powered-down peer.
2. In ProbeX Session, the left column belongs to the project and the right column to the peer. Halt both cores for a stable comparison. Choose **Read both** or click a column heading to refresh only that core. The reads happen sequentially.
3. Choose **Registers + stack** for the selected core. A running peer stays Running when you select **Peer PC**. Halt it explicitly for a register snapshot. A stack pointer outside declared RAM suppresses the stack read.

## Choose who controls execution

Use **Linked** to coordinate the cores. Use **Independent** to keep a peer halted while the project runs. Verify its PC again after stopping the project. For two source views use separate projects, one per processor, with the same probe and SWD frequency. Only one project should download firmware. Use **Attach and Keep Running** in the other.

## Recover a session

Check power, link speed and access permissions before reconnecting. If a peripheral read fails, check its clock and security attribution. A clean disconnect does not mean the failed access succeeded. After an uncertain write, inspect the device state before deciding whether another write is appropriate.

### After a SWD memory fault

Version 0.3.1 fixes duplicate recovery after a managed SWD memory fault. The debugger reports the original error and never replays the failed transfer during recovery.

On disconnect, the debugger restores the saved security view in the memory access port’s Control/Status Word (CSW) and checks it by reading it back. If verification fails, treat the port state as unknown. Check the connection and debug permissions before reconnecting.

After a failed write, check the target state before trying again. Restoring the access port cannot undo a write that reached the device.
