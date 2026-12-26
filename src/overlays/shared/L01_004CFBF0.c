#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x180];
    s32 entry_ids[2];
} Type2;

typedef struct {
    u8 pad0[0x658];
    Type2 *f658;
} Type1;

extern s32 func_004CA868(void *);
extern void capture_point_send_event8(s32 arg0, s32 arg1, s32 arg2);
extern u8 *moby_array;
extern Type1 match_state_short[];

/* Activates up to two 0x2075 entries indexed by `match_state_short`->f658->f180 and initializes their state bytes. */
s32 func_L01_004CFBF0(void)
{
    s32 ret;
    s32 i;
    s32 idx;
    u8 *obj;

    ret = 0;
    if (match_state_short[0].f658 != 0) {
        for (i = 0; i < 2; i++) {
            idx = match_state_short[0].f658->entry_ids[i];
            if (idx != -1) {
                obj = moby_array + (idx << 8);
                if (obj != 0 && *(s16 *)(obj + 0xBC) == 0x2075) {
                    if (func_004CA868(obj) == 0) {
                        capture_point_send_event8((s32)obj, 1, i);
                        *(u8 *)(obj + 0x2E7) = 1;
                        *(u8 *)(obj + 0x2E6) = i;
                        *(u8 *)(obj + 0x2E5) = i;
                        *(u8 *)(obj + 0x2E4) = i;
                    }
                    ret = 1;
                }
            }
        }
    }
    return ret;
}
