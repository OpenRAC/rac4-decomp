#include "common.h"
#include "names/game.h"

extern void gui_object_retain(s32 *arg0);
extern s32 gui_object_release(s32 *arg0);

/* Removes the child at the index from a group, shifting the later children down and keeping
   reference counts right. Returns 1 when the index was valid. */
s32 gui_group_remove_at(s32 *group, s32 index) {
    s32 result;
    s32 i;
    s32 next;
    s32 *p;
    s32 *q;

    result = 0;
    if (index >= 0 && index < group[0x7A]) {
        p = (s32 *)(index * 4 + (s32)group);
        p += 0x10;
        if (*p != 0) {
            gui_object_release((s32 *)*p);
        }
        *p = 0;
        if (index < 0x67) {
            i = index;
            if (i < group[0x7A] - 1) {
                do {
                    q = &group[i + 0x11];
                    next = *q;
                    if (q[-1] != 0) {
                        gui_object_release((s32 *)q[-1]);
                    }
                    q[-1] = next;
                    if (next != 0) {
                        gui_object_retain((s32 *)next);
                    }
                    i++;
                } while (i < group[0x7A] - 1);
            }
            p = (s32 *)(group[0x7A] * 4 + (s32)group);
            p += 0xF;
            if (*p != 0) {
                gui_object_release((s32 *)*p);
            }
            *p = 0;
        }
        result = 1;
        group[0x7A]--;
    }
    return result;
}
