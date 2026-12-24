/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q corner[4];
    u32 color[4];
    f32 uv[4][2];
    u64 registers[4];
} Quad;
typedef struct {
    u8 prefix[0x10];
    u64 value;
    u8 tail[8];
} Texture;
typedef struct {
    u8 prefix[0x10];
    u64 key;
    u8 pad18[8];
    u64 key20;
    u8 pad28[8];
} Blend;

extern u8 D_00239540[];
extern Texture D_003D7B00[];
extern Blend D_003D7770[];
extern void func_0044BFA8(Quad *, vu0_q *, s32);
extern void func_0044D668(void *, u64);
extern void func_0044DE80(void *, s32, u64, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D6D0(void *, s32);
extern void func_0044D9E8(void *, s32, const void *, const void *, const void *, s32, s32);

/* Draws a textured quad: picks the known texture and blend settings, or sends its own, then the corners, turned by the matrix if there is one. */
void func_0044DB58(void *list, Quad *quad, vu0_q *matrix, s32 flags) {
    s32 texture;
    s32 i;

    if (!D_00239540[0]) {
        func_0044BFA8(quad, matrix, flags);
        return;
    }
    func_0044D668(list, quad->registers[1]);
    texture = 0;
    for (i = 1; i < 5; i++) {
        if (quad->registers[0] == D_003D7B00[i].value) {
            texture = i;
            break;
        }
    }
    if (i == 5) {
        func_0044DE80(list, 8, quad->registers[0], 0);
        texture = 0;
    }
    for (i = 0; i < 15; i++) {
        Blend *blend = &D_003D7770[i];
        if (*(u8 *)&quad->registers[3] == *(u8 *)&blend->key) {
            func_0044D2B8(list, i, texture, 1);
            break;
        }
    }
    if (i == 15) {
        func_0044DE80(list, 0x42, quad->registers[3], 0);
        func_0044D6D0(list, texture);
    }
    if (matrix) {
        vu0_q corners[4];
        vu0_q *from, *to;
        /* A countdown that does nothing; the disc has it too. */
        s32 left = 3;

        do {
            left--;
        } while (left != -1);
        from = quad->corner;
        to = corners;
        for (i = 0; i < 4; i++) {
            vu0_q corner[1];
            corner[0] = vu0_turn4(*from++, matrix);
            *to++ = corner[0];
        }
        func_0044D9E8(list, 4, corners, quad->color, quad->uv, 1, 1);
    } else {
        func_0044D9E8(list, 4, quad, quad->color, quad->uv, 1, 1);
    }
}
