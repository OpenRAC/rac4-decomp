/* cflags: */
/* C from the PAL source src/pal/game/0042BB38.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x9B];
    s16 fBC;
} Owner;

typedef void (*Callback)(u8 *);

typedef struct {
    u8 *object;
    u32 color;
    s32 f8;
    f32 fraction;
    Callback callback;
    u8 tail[12];
} Entry;

extern Owner *D_0021F284;
extern s32 D_002211C8;
extern Entry D_00227A20[];
extern u8 *func_0046C1F0(s32 classId, s32 flags);
extern void func_0046BDD0(void *);
extern void func_004709A8(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);

/* Makes sure the 0xC41 owner object exists, flags obj, then queues it in D_00227A20 (64 entries max);
 * when the owner cannot be created or the queue is full, hands obj to callback (or func_0046BDD0). */
void func_0042B7D8(u8 *obj, s32 arg1, Callback callback, f32 fraction)
{
    Owner *owner = D_0021F284;
    u8 *created;
    s32 r, g, b;
    s32 n;

    if (owner == 0 || owner->fBC != 0xC41 || owner->f20 == 0xFE || owner->f20 == 0xFD) {
        created = func_0046C1F0(0xC41, 0x80);
        D_002211C8 = 0;
        D_0021F284 = (Owner *)created;
        if (created != 0) {
            created[0x30] = 0xFF;
        } else if (callback != 0) {
            callback(obj);
        } else {
            func_0046BDD0(obj);
        }
    }
    *(s32 *)(obj + 0x98) = 0;
    *(s32 *)(obj + 0x48) = 0;
    *(u16 *)(obj + 0x34) |= 2;
    if (D_002211C8 < 0x40) {
        func_004709A8(obj, &r, &g, &b);
        n = D_002211C8;
        D_00227A20[n].object = obj;
        D_00227A20[n].color = (b << 16) | (g << 8) | r;
        D_00227A20[n].f8 = arg1;
        D_00227A20[n].fraction = fraction;
        D_00227A20[n].callback = callback;
        D_002211C8 = n + 1;
    } else if (callback != 0) {
        callback(obj);
    } else {
        func_0046BDD0(obj);
    }
}
