#ifndef SEMIHOSTING_H
#define SEMIHOSTING_H

// ARM semihosting helpers. The debugger OnMCU attaches services the trap, so
// these talk to the host rather than to peripherals.

// Terminate the run and report an exit code to the host. The debugger ends the
// session with this code (0 = success). Never returns.
void sys_exit(int code) __attribute__((noreturn));

#endif // SEMIHOSTING_H
