/*
 * Optional Linux/x86-64 measurement tool for hosts without hardware counters.
 * Build only for the experiment (see doc/small-input-performance.rst).
 * Single-step one warmed Python call in its current thread. Linux suspends
 * single-stepping while the SIGTRAP handler runs. The counter therefore
 * includes the interpreter, native extension and C library, but not the
 * handler or kernel. This code is never built or imported by the library.
 */
#define _GNU_SOURCE
#include <Python.h>
#include <signal.h>
#include <stdint.h>
#include <ucontext.h>

static volatile uint64_t count;
static void *volatile stop_address;

static void on_step(int signal_number, siginfo_t *info, void *context)
{
    ucontext_t *cpu = context;
    (void)signal_number;
    (void)info;
    ++count;
    if ((void *)cpu->uc_mcontext.gregs[REG_RIP] == stop_address)
        cpu->uc_mcontext.gregs[REG_EFL] &= ~0x100;
}

uint64_t instructions(PyObject *function, PyObject *args)
{
    struct sigaction action = {0}, previous;
    action.sa_sigaction = on_step;
    action.sa_flags = SA_SIGINFO;
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGTRAP, &action, &previous))
        return 0;
    count = 0;
    __asm__ volatile ("leaq 1f(%%rip), %%rax\n\t"
                      "movq %%rax, %0\n\t"
                      "pushfq\n\t"
                      "orq $256, (%%rsp)\n\t"
                      "popfq"
                      : "=m"(stop_address) : : "rax", "memory", "cc");
    PyObject *result = PyObject_CallObject(function, args);
    __asm__ volatile ("1:" : : : "memory");
    sigaction(SIGTRAP, &previous, NULL);
    Py_XDECREF(result);
    return count;
}
