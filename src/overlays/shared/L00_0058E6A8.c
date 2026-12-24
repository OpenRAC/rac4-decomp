/* cflags: @divpad */
#include "common.h"

typedef struct {
    u8 pad00[0x10];
    u32 flags;
    f32 speed;
    u8 pad18[4];
    f32 side;
    u8 pad20[4];
    f32 pitch;
} StickState;

typedef struct {
    u8 pad00[0x100];
    f32 x;
    f32 y;
} StickInput;

typedef struct {
    u8 pad00[0x134];
    StickInput *input;
    u8 pad138[0x470 - 0x138];
} CameraHero;

typedef struct {
    u8 pad00[0x70];
    u8 *state;
    u8 pad74[0x20];
    s32 slot;
} LookCamera;

typedef struct {
    u8 pad00[0x402];
    s16 locked;
    u8 pad404[0x2F10 - 0x404];
    s32 profile;
} LookHero;

typedef struct {
    u8 pad00[0xA8];
    u8 pad[10];
} Settings;

typedef struct {
    u16 count;
    u8 pad02[2];
    u32 time;
    u32 mask;
} LookStat;

typedef struct {
    u8 pad00[0x90];
    LookStat look;
} StatBlock;

extern Settings D_00171D38;
extern s32 D_00171E00[][10];
extern s32 D_00171E78[][10];
extern CameraHero D_0022CBD0[];
extern StatBlock D_001F76C8;
extern f32 D_0021E2D0[];
typedef struct {
    s32 value;
} Mode;

extern Mode D_0021E6B4;
s32 D_00221F8C = 0;
s32 D_00221F90 = 0;
extern u32 D_0021DA70;
extern s32 D_0021DE10;
extern LookHero *func_00510BE8(s32);

static inline void count_look_input(void) {
    LookStat *stat;
    s32 bit;
    u32 now;

    if (D_001F76C8.look.count < 0xFFFF) {
        D_001F76C8.look.count++;
    }
    stat = &D_001F76C8.look;
    now = D_0021DA70;
    if (stat->time < now) {
        stat->time = now;
    }
    bit = (D_0021DE10 - 1) % 20;
    D_00221F90 = 1;
    stat->mask = stat->mask | (1 << bit) | 0x80000000;
}

/* Read this player's look stick into x and y, applying the invert options, the lock and the stored turn speed. */
void func_L00_0058E6A8(LookCamera *camera, f32 *x, f32 *y) {
    StickState *q = (StickState *)(camera->state + 0x1E0);
    CameraHero *entry = &D_0022CBD0[camera->slot];
    LookHero *hero = func_00510BE8(camera->slot);
    s32 idx = hero->profile;
    f32 f, turn;

    if ((q->flags & 1) || hero->locked != 0) {
        *x = 0;
    } else {
        *x = entry->input->x;
        if (D_00171E78[D_00171D38.pad[idx]][idx] == 0) {
            *x = -*x;
        }
    }
    if (*x == 0) {
        if (D_0021E6B4.value == 0) {
            D_00221F8C = 0;
            D_00221F90 = 0;
        }
        turn = q->side;
        if (turn != 0) {
            *x = turn;
        }
    } else {
        turn = D_0021E2D0[camera->slot];
        q->speed = turn;
        if (D_0021E6B4.value == 0) {
            D_00221F8C++;
            if (D_00221F90 == 0 && D_00221F8C >= 0x10) {
                count_look_input();
            }
        }
    }
    if ((q->flags & 2) || hero->locked != 0) {
        *y = 0;
        if (*y == 0) {
            *y = q->pitch / 0.6981317f;
        }
    } else {
        f = entry->input->y;
        *y = -f;
        if (D_00171E00[D_00171D38.pad[idx]][idx] == 0) {
            *y = f;
        }
        if (*y == 0) {
            *y = q->pitch / 0.6981317f;
        }
    }
}
