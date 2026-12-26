/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiters;
    u32 attributes;
    void *option;
} SemaphoreParams;

extern s32 str_sce_kernel_delay_thread;
extern s32 create_sema(SemaphoreParams *);
extern s32 delete_sema(s32);
extern s32 wait_sema(s32);
extern s32 timer_usec_to_bus_clock(s32, s32);
extern s32 set_alarm(s32, void (*)(void), s32);
extern void alarm_signal_sema_handler(void);

/* Queues a callback with the given argument and waits for its semaphore, when interrupts are on. */
s32 kernel_delay_thread(s32 value)
{
    SemaphoreParams params;
    s32 semaphore;
    s32 result;

    if ((CpuGetStatus() & 0x10000) == 0) {
        return 0x80008008;
    }
    params.maximum = 1;
    params.option = &str_sce_kernel_delay_thread;
    params.initial = 0;
    semaphore = create_sema(&params);
    if (semaphore < 0) {
        return 0x80008003;
    }
    result = set_alarm(timer_usec_to_bus_clock(0, value), alarm_signal_sema_handler, semaphore);
    if (result < 0) {
        delete_sema(semaphore);
        return result;
    }
    wait_sema(semaphore);
    delete_sema(semaphore);
    return 0;
}
