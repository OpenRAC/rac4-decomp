#include "common.h"

extern void func_L00_005DD4A0(void *);
extern s32 D_222614;
extern s32 D_222660;
extern s32 D_288A20[];

/* Deletes up to three mobys named in the vars, then every moby of one named group, and finally
   the moby itself. */
void func_L06_004C4460(u8 *moby) {
    s32 *vars;
    s32 *slot;
    s32 n;
    s32 *row;
    s32 *r;
    s32 off;
    s32 off2;
    s32 i;
    s32 j;
    s32 group;
    u8 *cursor;
    s32 member;

    vars = *(s32 **)(moby + 0xAC);
    slot = vars;
    n = 2;
    do {
        if (*slot != -1) {
            func_L00_005DD4A0((void *)(D_222614 + (*slot << 8)));
        }
        n--;
        slot++;
    } while (n >= 0);

    row = vars + 3;
    i = 0;
    do {
        r = vars + 3;
        off = i << 2;
        off2 = off;
        j = i + 1;
        group = *(s32 *)((u8 *)r + off);
        if (group != -1) {
            cursor = (u8 *)D_288A20[group];
            if ((group & 0xFF) != 0xFF && D_222660 >= group && cursor != NULL) {
                do {
                    if (*(s16 *)(cursor - 2) < 0 && cursor != (u8 *)D_288A20[*(s32 *)((u8 *)r + off)]) {
                        break;
                    }
                    member = D_222614 + ((*(u16 *)cursor & 0x7FFF) << 8);
                    if (member == 0) {
                        break;
                    }
                    cursor += 2;
                    func_L00_005DD4A0((void *)member);
                    off = off2;
                    r = row;
                    group = *(s32 *)((u8 *)r + off);
                    if ((group & 0xFF) == 0xFF || D_222660 < group) {
                        break;
                    }
                } while (cursor != NULL);
            }
        }
        i = j;
    } while (i <= 0);
    func_L00_005DD4A0(moby);
}
