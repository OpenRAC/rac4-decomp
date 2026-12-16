/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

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

extern Table D_1BCC28;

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

extern Thread D_001B9580;
extern u8 D_001B98C0[];
extern u8 D_002259FF[];
extern char D_001A4528[];
extern void func_00153C30(void *);
extern s32 func_00126A90(void);
extern s32 func_00126BA0(Semaphore *);
extern void func_0011D5D8(char *);
extern s32 func_001269A0(Thread *);
extern s32 func_00127AD0(s32, void *);
extern s32 func_00126A30(s32, s32);

/* Set up the worker and temporarily change the calling thread priority. */
void func_00154070__pal(s32 priority)
{
    Semaphore sem;
    s32 caller = func_00126A90();
    s32 id;
    s32 old;

    D_001B9580.entry = func_00153C30;
    D_001B9580.priority = priority;
    D_001B9580.stackSize = 0x1800;
    D_001B9580.stack = D_001B98C0;
    D_001B9580.gp = D_002259FF;
    sem.maximum = 1;
    sem.initial = 0;
    D_1BCC28.ready = func_00126BA0(&sem);
    if (D_1BCC28.ready == -1) {
        func_0011D5D8(D_001A4528);
        for (;;) {}
    }
    id = func_001269A0(&D_001B9580);
    D_1BCC28.thread = id;
    if (id > 0)
        func_00127AD0(id, NULL);
    old = func_00126A30(caller, 30);
    func_00126A30(caller, old);
}
