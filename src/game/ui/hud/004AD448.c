#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_001634A8(s32 repeat);
extern u32 func_00163808(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern s32 func_004964C8(void);
extern void *image_unpacker_get(s32 arg0);
extern s32 func_004A2D90(void *arg0, s32 arg1, s32 arg2);
extern s32 is_online_game;
extern s32 D_0021EDD8;

typedef struct {
    s32 f0;
    s32 f4;
} Pair;

typedef struct {
    u8 pad0[0xB444];
    s32 fB444;
    u8 padB448[0xB8C8 - 0xB448];
    Pair aB8C8[20];
    u8 padB968[0xC330 - 0xB968];
    Pair aC330[20];
} Type1;

typedef struct {
    u64 f0;
    u64 f8;
} __attribute__((packed)) Type2;

extern Type2 D_003D9138[];
extern Type1 D_1C2040[];
extern s32 D_308B60[];
extern Type2 D_308B70[];

/* Picks the map picture for a level number and variant, reads it from disc and hands it to the
   unpacker; does nothing when it is already loaded. */
void func_004AD448(s32 level, s32 variant) {
    Type1 *b;
    void *unpacker;
    s32 image;
    s32 m;
    s32 t;
    s32 entry;

    m = level % 20;
    if (m == 5 && variant == 1) {
        image = 9;
    } else if (m == 1 && is_online_game == 0 && D_0021EDD8 == m) {
        image = 0xC;
    } else {
        t = variant == 1;
        if (m != 14) {
            t = 0;
        }
        image = 3;
        if (t == 0) {
            image = m;
        }
    }
    if (image != D_308B60[1]) {
        D_308B60[1] = image;
        entry = (image - 1) % 20;
        if (image > 0) {
            b = D_1C2040;
            if ((b->aB8C8[entry].f4 << 11) <= 0x20800) {
                if (is_online_game != 1) {
                    func_001634A8(1);
                    func_00163808(0, func_004964C8(), b->aB8C8[entry].f0 + b->fB444, b->aB8C8[entry].f4, 0, 0, 0);
                } else {
                    func_001634A8(1);
                    func_00163808(0, func_004964C8(), b->aC330[entry].f0 + b->fB444, b->aC330[entry].f4, 0, 0, 0);
                }
                D_308B70[0] = D_003D9138[entry];
                unpacker = image_unpacker_get(0);
                func_004A2D90(unpacker, func_004964C8(), 0);
                return;
            }
        }
        unpacker = image_unpacker_get(0);
        func_004A2D90(unpacker, 0, 0);
        D_308B70[0] = D_003D9138[0];
    }
}
