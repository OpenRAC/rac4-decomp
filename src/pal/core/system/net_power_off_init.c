/* C adapted from OpenRAC/rac3-decomp func_00195280. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiting;
    s32 field10;
    s32 option;
} SemaphoreConfig;

typedef struct {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gp;
    s32 priority;
    u8 pad18[0x30 - 0x18];
} ThreadConfig;

extern s32 net_power_off_main_thread_id;
extern s32 D_0021E00C;
extern s32 net_power_off_semaphore;
extern s32 net_power_off_thread_id;
extern u8 net_power_off_thread_stack[];
extern u8 program_global_pointer[] __attribute__((section(".sdata")));
extern void net_power_off_thread(void);
extern void net_power_off_callback(void);
extern s32 get_thread_id(void);
extern s32 create_sema(SemaphoreConfig *);
extern s32 change_thread_priority(s32, s32);
extern s32 create_thread(ThreadConfig *);
extern s32 start_thread_clean_context(s32, s32);
extern s32 cd_set_power_handler(void (*)(void), s32);

/* Creates a semaphore and a thread running `net_power_off_thread`, raises the caller to priority 2,
   starts the thread and registers `net_power_off_callback` with the semaphore as a callback. */
void net_power_off_init(void) {
    ThreadConfig thread;
    SemaphoreConfig sema;

    net_power_off_main_thread_id = get_thread_id();
    sema.maximum = 1;
    sema.initial = 0;
    sema.option = 0;
    net_power_off_semaphore = create_sema(&sema);
    change_thread_priority(get_thread_id(), 2);
    thread.stackSize = 0x2000;
    thread.entry = net_power_off_thread;
    thread.gp = program_global_pointer;
    thread.stack = net_power_off_thread_stack;
    thread.priority = 1;
    net_power_off_thread_id = create_thread(&thread);
    start_thread_clean_context(net_power_off_thread_id, net_power_off_semaphore);
    D_0021E00C = net_power_off_semaphore;
    cd_set_power_handler(net_power_off_callback, net_power_off_semaphore);
}
