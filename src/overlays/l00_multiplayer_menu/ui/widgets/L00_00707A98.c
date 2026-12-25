/* cflags: -mvu0-use-vf0-vf10 */
#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0xF0];
    u8 kind[0x14];
    u8 slot[0xA];
} Session;

typedef struct {
    u8 pad00[0x10];
    s32 local;
} Settings;

typedef struct {
    s32 pad0;
    s32 first;
    s32 pad8;
    s32 second;
} Pack;

extern Session *match_setup;
extern s32 *hero_count_ptr;
typedef struct {
    s32 top;
    s32 pad4[2];
    s32 next;
} Heap;

extern Heap D_0023FFAC;
u8 *D_002209C0 = 0;
extern Settings online_session_state;
extern s32 D_004B4A80[];
extern Pack *D_004D6F10[22];
extern Pack *D_004D6F68[22];
extern s32 D_001DFBF0[10];
extern s32 D_001DFC18[10];

extern s32 func_00469C40(u8 *, s32);

/* Takes each slot's pending pack and unpacks its two parts one after the other, noting where each was put. */
void func_L00_00707A98(void) {
    s32 next = D_0023FFAC.next;
    s32 i;

    for (i = 0; i < 10; i++) {
        Pack *pack = 0;
        s32 kind = match_setup->kind[i];

        if (match_setup->slot[i] == online_session_state.local && *hero_count_ptr == 1) {
            if (D_004B4A80[kind] != 0x251C) {
                pack = D_004D6F10[kind];
                D_004D6F10[kind] = 0;
            }
        } else if (match_setup->slot[i] != 0xFF) {
            pack = D_004D6F68[kind];
            D_004D6F68[kind] = 0;
        }
        if (pack == 0) {
            D_001DFBF0[i] = 0;
            D_001DFC18[i] = 0;
        } else {
            s32 size, second;

            size = func_00469C40(D_002209C0 + pack->first, next);
            D_001DFBF0[i] = next;
            second = (next + size + 0x3F) & 0xFFFFFFC0;
            size = func_00469C40(D_002209C0 + pack->second, second);
            D_001DFC18[i] = second;
            next = (second + size + 0x3F) & 0xFFFFFFC0;
        }
    }
}
