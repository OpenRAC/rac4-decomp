/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

typedef struct {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiters;
    u32 attributes;
    void *option;
} SemaphoreParams;

extern s32 D_00192D90;
extern s32 func_00126BA0(SemaphoreParams *);
extern s32 func_00126BB0(s32);
extern s32 func_00126BE0(s32);
extern s32 timer_usec_to_bus_clock(s32, s32);
extern s32 func_0012E978(s32, void (*)(void), s32);
extern void func_00127C48(void);

/* Queues a callback with the given argument and waits for its semaphore, when interrupts are on. */
s32 func_00127A08(s32 value)
{
    SemaphoreParams params;
    s32 semaphore;
    s32 result;

    if ((CpuGetStatus() & 0x10000) == 0) {
        return 0x80008008;
    }
    params.maximum = 1;
    params.option = &D_00192D90;
    params.initial = 0;
    semaphore = func_00126BA0(&params);
    if (semaphore < 0) {
        return 0x80008003;
    }
    result = func_0012E978(timer_usec_to_bus_clock(0, value), func_00127C48, semaphore);
    if (result < 0) {
        func_00126BB0(semaphore);
        return result;
    }
    func_00126BE0(semaphore);
    func_00126BB0(semaphore);
    return 0;
}
