/* Cortex-M, Arm Compiler 6 or GNU Arm. Debug-only SYS_WRITE0.
 * Call only while a semihosting debugger is attached. */
void px_hello(void)
{
    static const char msg[] = "ProbeX OK\n";
    register unsigned int op __asm("r0") = 4u;
    register const char *arg __asm("r1") = msg;
    __asm volatile("bkpt 0xab" : "+r"(op), "+r"(arg) : : "memory");
}
