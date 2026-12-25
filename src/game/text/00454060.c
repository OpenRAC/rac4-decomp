/* cflags: */
/* C from the PAL source src/pal/game/text/00454878.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s16 x;
    s16 y;
} Size16;

typedef struct {
    u8 count0;
    u8 count1;
    u8 pad02[0x2E];
    u8 f30[0x10];
    u8 f40[0x10];
    Size16 f50[0x10];
    s32 f90[0x10];
    s32 fD0[0x10];
} Type1;

s32 D_0021ECDC = 0;
s32 D_0021ECE0 = 0;
s32 D_0021ECE4 = 0;
s32 D_0021ECE8 = 0;
extern u32 frame_counter;
extern s32 current_level;
extern u8 D_0021EE18;
extern s32 font_current;
extern Type1 *D_0021DE98;
extern s32 D_003D7C80[];
extern s32 D_003D7BC0[];

extern int upload_palette(int a1, int a2);
extern s32 func_00449120(s32, s32, s32, s32);
extern void func_00454350(s32);

/* Rebuild the per-slot handle tables when the frame counter changed or a refresh is pending. */
void func_00454060(void) {
    s32 i;
    s32 j;

    if (D_0021ECE0 == frame_counter && D_0021ECE4 != 0 && D_0021ECE8 != 0 && D_0021ECDC == 0) {
        return;
    }
    D_0021ECE0 = frame_counter;
    D_0021ECDC = 0;
    for (i = 0; i < 3; i++) {
        if (current_level >= 0 && D_0021EE18 == 0 && i == 2) {
            continue;
        }
        for (j = 0; j < (&D_0021DE98)[i]->count0; j++) {
            Type1 *p = (&D_0021DE98)[i];
            D_003D7C80[i * 16 + j] = upload_palette((s32)p + p->f90[j], p->f30[j]);
        }
        for (j = 0; j < (&D_0021DE98)[i]->count1; j++) {
            Type1 *p = (&D_0021DE98)[i];
            D_003D7BC0[i * 16 + j] = func_00449120((s32)p + p->fD0[j], p->f50[j].x - 1, p->f50[j].y - 1,
                                             p->f40[j] == 0x14 ? 2 : 0);
        }
    }
    func_00454350(font_current);
}
