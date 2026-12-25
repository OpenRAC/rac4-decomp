/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;
} Tag;

typedef struct {
    s32 count;
    s32 closed;
} Caster;

typedef struct {
    u8 pad0[0x150];
    u16 width;
    u16 height;
} Display;

extern u32 *display_list_cursor;
extern u64 D_00171480[];
extern u8 D_003D9CC0[];
extern u8 display_settings[];
extern s32 D_00221BE0[2];
extern u8 D_0021DE31;
extern u8 D_00221CA0[8];
s32 D_0021FC98 = 0x7F8080FF;
extern s32 D_0021FC9C;

extern void func_004DCCB8(void);
extern void func_004DCE90(s32, s32);
extern void func_004DDAF8(void);
extern void func_004DDBB8(Caster *);
extern s32 func_004DD820(u8 *);
extern vu0_q func_004DDA50(u8 *, s32);
extern void func_004DD9F0(u8 *, s32);
extern s32 func_00453CB0(vu0_q *, f32);
extern s32 func_004DDD70(s32);
extern void func_004DDE28(s32);
extern void func_004DDC68(s32);
extern void func_004DDFE8(s32);
extern void func_004DDF90(void);
extern void func_004DE210(s32, s32, s32, s32);
extern void func_004DE3B0(s32, s32, s32);
extern void func_004DE0D0(s32, s32, void *, s32);

/* Writes the size of the packet into its opening tag, or drops the tag when nothing followed it. */
static __inline__ void end_packet(u32 *start) {
    s32 n = ((display_list_cursor - start) >> 2) - 1;

    if (n > 0) {
        start[0] = 0x10000000 | n;
        start[2] = 0;
        start[3] = n | 0x50000000;
    } else {
        display_list_cursor = start;
    }
}

/* Draws the shadow volumes of each caster's shapes into the packet, after setting up the draw
   area and the screen offset. */
void func_004DD150(u8 *next, s32 a1, s32 a2, s32 first, s32 last) {
    u32 *tag;
    s32 front, back;
    Caster *caster;
    s32 i;
    s32 n;
    s32 closed;
    f32 x, y;

    if (first != 0) {
        func_004DCCB8();
    }
    caster = (Caster *)next;
    display_list_cursor[0] = 0x30000007;
    display_list_cursor[1] = (u32)D_00171480;
    display_list_cursor[2] = 0x13000000;
    display_list_cursor[3] = 0x50000007;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x30000003;
    display_list_cursor[1] = (u32)D_003D9CC0;
    display_list_cursor[2] = 0x13000000;
    display_list_cursor[3] = 0x50000003;
    x = ((s16)((Display *)display_settings)->width >> 1) - 2047.5f;
    y = ((s16)((Display *)display_settings)->height >> 1) - 2047.5f;
    display_list_cursor += 4;
    tag = display_list_cursor;
    *(vu0_q *)D_00221BE0 = vu0_set_xy(*(vu0_q *)D_00221BE0, vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0)));
    display_list_cursor += 4;
    if (D_0021DE31 != 0) {
        front = 0;
        back = 1;
    } else {
        front = 1;
        back = 0;
    }
    func_004DDAF8();
    while (caster->count != 0) {
        next += 0x30;
        func_004DDBB8(caster);
        for (i = 0; i < caster->count; i++) {
            closed = caster->closed;
            n = func_004DD820(next);
            next += 0x30;
            if (n < 4) {
                continue;
            }
            if (closed != 0) {
                vu0_q point = func_004DDA50(D_00221CA0, n);
                s32 side = func_00453CB0(&point, 1.0e20f);

                if (side == -1) {
                    continue;
                }
                if (side == 1) {
                    closed = 0;
                }
            } else {
                func_004DD9F0(D_00221CA0, n);
            }
            if (closed != 0) {
                s32 mask = func_004DDD70(n);

                if (mask & 0xC00) {
                    continue;
                }
                if ((mask & 0x3C0) && !(mask & 0x20)) {
                    continue;
                }
                closed = mask & 0x3F;
                if (closed == 0) {
                    func_004DDE28(n);
                }
            } else {
                func_004DDC68(n);
            }
            if (closed != 0) {
                s32 flag;

                n--;
                flag = last == 0;
                func_004DDFE8(n);
                func_004DE210(front, n, D_0021FC98, flag);
                if (closed & 0x20) {
                    func_004DE3B0(D_0021FC98, n, flag);
                }
                func_004DE210(back, n, D_0021FC9C, flag);
            } else {
                func_004DDF90();
                n--;
                func_004DE0D0(front, n, D_0021FC98, last == 0);
                func_004DE0D0(back, n, D_0021FC9C, last == 0);
            }
        }
        caster = (Caster *)next;
    }
    end_packet(tag);
    func_004DCE90(a1, a2);
}
