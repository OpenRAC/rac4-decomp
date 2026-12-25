#include "common.h"
#include "names/game.h"

typedef struct Guber Guber;
typedef struct {
    u8 pad[8];
    void (*init)(Guber *);
} GuberClass;
struct Guber {
    s32 uid;
    s32 owner;
    s32 state;
    Guber *next;
    Guber *prev;
    GuberClass *vt;
};

typedef struct { Guber *used[7]; Guber *free[7]; } Lists;
extern Lists D_00343EA0;
extern u8 *D_00343ED8[];
extern s32 D_004B49E0[];
extern s32 D_002233A0;
extern s32 guber_make_id(s32, s32, s32);
extern void func_00511450(Guber *, s32);

/* Take a guber of the given type off its free list, put it on the used list, give it a new UID
   and run its init. A creator of -1 means this console; when this console is the owner it is
   also added to the owned records. Returns 0 when the pool is full. */
Guber *func_L00_006AA1F0(s32 type, s32 creator, s32 owner)
{
    Guber **free_head;
    Guber **used_head;
    Guber *guber;
    Guber *next;

    if (creator == -1) {
        creator = D_002233A0;
    }
    free_head = &D_00343EA0.free[type];
    used_head = &D_00343EA0.used[type];
    guber = *free_head;
    if (guber != 0) {
        next = guber->next;
        *free_head = next;
        next->prev = 0;
        guber->prev = 0;
        guber->next = *used_head;
        if (*used_head != 0) {
            (*used_head)->prev = guber;
        }
        *used_head = guber;
        guber->uid = guber_make_id(type, creator, ((u8 *)guber - D_00343ED8[type]) / D_004B49E0[type]);
        guber->state = 1;
        guber->owner = owner;
        guber->vt->init(guber);
        if (D_002233A0 != -1 && owner == D_002233A0) {
            func_00511450(guber, 1);
        }
        return guber;
    }
    return 0;
}
