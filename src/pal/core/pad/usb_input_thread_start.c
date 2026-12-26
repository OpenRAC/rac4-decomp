/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[4];
    s16 id;
    u8 pad6[0xA];
    s32 error;
    u8 pad14[8];
    s32 state;
    u8 pad20[4];
    u16 read;
    u16 write;
    u8 queue[0xA0];
    u8 bits[0x10];
    u8 padD8[0x38];
} SlotA;

typedef struct {
    u8 pad0[4];
    s16 id;
    u8 pad6[0xA];
    s32 error;
    u8 pad14[8];
    s32 state;
    u8 pad20[0x48];
} SlotB;

typedef struct {
    u8 pad00[0x28];
    s32 ready;
    s32 lock;
    s32 thread;
    u8 pad34[0xC];
    s32 countA;
    s32 countB;
    u8 pad48[0x1C];
    s32 changedA;
    s32 changedB;
    u8 pad6C[0x1C];
    SlotA a[4];
    SlotB b[4];
} Table;

extern Table usb_input_state;

typedef struct {
    s32 attr;
    void (*entry)(void *);
    void *stack;
    s32 stackSize;
    void *gp;
    s32 priority;
} Thread;

typedef struct {
    u32 options;
    s32 maximum;
    s32 initial;
    u8 padC[0x14];
} Semaphore;

extern Thread usb_input_thread_params;
extern u8 usb_input_thread_stack[];
extern u8 program_global_pointer[];
extern char str_lgkbmlib_create_sema_error_creating_rpc[];
extern void usb_input_thread(void *);
extern s32 get_thread_id(void);
extern s32 create_sema(Semaphore *);
extern void libc_printf(char *);
extern s32 create_thread(Thread *);
extern s32 start_thread_clean_context(s32, void *);
extern s32 change_thread_priority(s32, s32);

/* Set up the worker and temporarily change the calling thread priority. */
void usb_input_thread_start(s32 priority)
{
    Semaphore sem;
    s32 caller = get_thread_id();
    s32 id;
    s32 old;

    usb_input_thread_params.entry = usb_input_thread;
    usb_input_thread_params.priority = priority;
    usb_input_thread_params.stackSize = 0x1800;
    usb_input_thread_params.stack = usb_input_thread_stack;
    usb_input_thread_params.gp = program_global_pointer;
    sem.maximum = 1;
    sem.initial = 0;
    usb_input_state.ready = create_sema(&sem);
    if (usb_input_state.ready == -1) {
        libc_printf(str_lgkbmlib_create_sema_error_creating_rpc);
        for (;;) {}
    }
    id = create_thread(&usb_input_thread_params);
    usb_input_state.thread = id;
    if (id > 0)
        start_thread_clean_context(id, NULL);
    old = change_thread_priority(caller, 30);
    change_thread_priority(caller, old);
}
