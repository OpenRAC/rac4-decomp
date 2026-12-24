/* cflags: -G8 */
#include "common.h"

typedef struct {
    u8 pad0[0x34];
    s32 *f34;
} Session;

typedef struct {
    char names[0x10E / 0x10][0x10];
    u8 pad100[0xE];
    u8 state[0x66];
    s32 ids[1];
} Lobby;

extern Session *D_002233A4;
extern s32 D_003B1738[];
extern Lobby *D_0021DFE8;
extern s32 D_00220D14;
extern s32 func_0045E038(s32);
extern s32 func_0011D920(char *, char *, ...);
extern s32 func_L00_0070C328(s32);
extern s32 func_L00_00719A28(s32, s32, s32, s32, s32, s32, s32, f32);
extern void func_0015F3B8(s32);

static inline u8 is_owner(void) {
    struct { u8 result; } p = {0};
    s32 id = *D_002233A4->f34;
    if (id != -1)
        p.result = id == D_003B1738[0];
    return p.result;
}

static inline s32 has_player(s32 slot) {
    s32 id = D_0021DFE8->ids[slot];
    return (id == -1 ? D_003B1738[0] : func_L00_0070C328(id)) != -1;
}

/* Asks to confirm an action on a lobby slot and applies it when confirmed. */
void func_L00_0075B798(s32 unused, s32 slot) {
    char buf[0x100];
    s32 ctx;

    if ((u8)is_owner() && has_player(slot)) {
        func_0011D920(buf, (char *)func_0045E038(0x3100), D_0021DFE8->names[slot]);
    } else {
        func_0011D920(buf, (char *)func_0045E038(0x3101), D_0021DFE8->names[slot]);
    }
    ctx = D_00220D14;
    if (func_L00_00719A28(ctx, func_0045E038(0x3102), (s32)buf, 3, 0, 0, 0, 0.6f) == 1) {
        D_0021DFE8->state[slot] = 5;
        func_0015F3B8(D_0021DFE8->ids[slot]);
    }
}
