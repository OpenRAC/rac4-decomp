#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x180];
    s32 entry_ids[2];
} Type2;

typedef struct {
    u8 pad0[0x658];
    Type2 *f658;
} Type1;

typedef struct {
    u8 pad0[0xBC];
    s16 class_id;
    u8 padBE[0x226];
    u8 f2E4;
    u8 f2E5;
    u8 f2E6;
    u8 f2E7;
} Moby;

extern Type1 D_0038EAC0;
extern u8 *moby_array;
extern s32 capture_point_event8_pending(s32 arg0);
extern void capture_point_send_event8(s32 arg0, s32 arg1, s32 arg2);

/* For both slots of D_0038EAC0.f658, finds the moby of type 0x2075 they name; for each one that
 * capture_point_event8_pending returns 0, calls `capture_point_send_event8` and stores the slot index in it.
 * Returns 1 when such a moby was found. */
s32 func_L01_004D1B18(void)
{
    s32 found = 0;
    s32 i;
    s32 id;
    Moby *m;

    if (D_0038EAC0.f658 != NULL) {
        for (i = 0; i < 2; i++) {
            id = D_0038EAC0.f658->entry_ids[i];
            if (id == -1) {
                continue;
            }
            m = (Moby *)(moby_array + (id << 8));
            if (m == NULL || m->class_id != 0x2075) {
                continue;
            }
            if (capture_point_event8_pending((s32)m) == 0) {
                capture_point_send_event8((s32)m, 1, i);
                m->f2E7 = 1;
                m->f2E6 = i;
                m->f2E5 = i;
                m->f2E4 = i;
            }
            found = 1;
        }
    }
    return found;
}
