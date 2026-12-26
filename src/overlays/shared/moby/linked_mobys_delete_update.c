#include "common.h"
#include "names/level_06.h"
#include "names/levels.h"

extern void func_L00_005DD4A0(void *);
extern s32 moby_array_short;
extern s32 moby_group_last_index_short;
extern s32 moby_group_lists_short[];

/* Deletes up to three mobys named in the vars, then every moby of one named group, and finally
   the moby itself. */
void linked_mobys_delete_update(u8 *moby) {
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
            func_L00_005DD4A0((void *)(moby_array_short + (*slot << 8)));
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
            cursor = (u8 *)moby_group_lists_short[group];
            if ((group & 0xFF) != 0xFF && moby_group_last_index_short >= group && cursor != NULL) {
                do {
                    if (*(s16 *)(cursor - 2) < 0 && cursor != (u8 *)moby_group_lists_short[*(s32 *)((u8 *)r + off)]) {
                        break;
                    }
                    member = moby_array_short + ((*(u16 *)cursor & 0x7FFF) << 8);
                    if (member == 0) {
                        break;
                    }
                    cursor += 2;
                    func_L00_005DD4A0((void *)member);
                    off = off2;
                    r = row;
                    group = *(s32 *)((u8 *)r + off);
                    if ((group & 0xFF) == 0xFF || moby_group_last_index_short < group) {
                        break;
                    }
                } while (cursor != NULL);
            }
        }
        i = j;
    } while (i <= 0);
    func_L00_005DD4A0(moby);
}
