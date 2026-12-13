/* PAL SCES_532.85 near miss. BYTES 21/420 (10 words differ).
 * First differing words at +0x4C, +0x50, +0x54, +0x58.
 * Review the control flow and delay slots.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0077B790 nonmatching/pal/l00_multiplayer_menu/func_L00_0077B790.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type1;

typedef struct {
    u8 pad00[8];
    u32 count;
} Type2;

typedef struct {
    u8 pad00[4];
    s32 f4;
    Type2 *f8;
    u32 fC;
} Type3;

typedef struct {
    char text[0x98];
    s32 f98;
} Type4;

extern s32 func_0011D9A8(void *, const char *, ...);
extern const char D_L00_004C18C0[];
extern Type1 *func_L00_0077AA88(Type2 *, u32);
extern Type1 *func_L00_0077AA20(Type2 *);
extern void func_L00_0077AA58(Type2 *, Type1 *);
extern s32 func_L00_0077A488(Type1 *, Type4 *);

void func_L00_0077B790(void *unused, Type4 *message, void *unused2, Type3 *state)
{
    s32 first;
    s32 second;
    s32 third;
    u32 found;

    if (message != NULL) {
        if ((func_0011D9A8(message, D_L00_004C18C0, &first, &second, &third) ^ 3) == 0) {
            u32 i = 0;
            Type1 *entry;

            found = 0;

            for (i = 0; !found && i < state->f8->count; i++) {
                    entry = func_L00_0077AA88(state->f8, i);
                    if (entry != NULL) {
                        s32 flags = entry->f0;
                        if (flags != 0 && entry->f4 == first && entry->f8 == second && entry->fC == third) {
                            s32 previous = entry->f10;
                            s32 value = message->f98;

                            if (previous != value) {
                                entry->f10 = value;
                                entry->f0 = flags | 2;
                            }
                            entry->f14 = 0;
                            found = 1;
                        }
                    }

            }
            if (!found) {
                Type1 *slot = func_L00_0077AA20(state->f8);
                if (slot != NULL) {
                    func_L00_0077A488(slot, message);
                }
            }
        }
    } else {
        found = 0;

        if (state->f8->count != 0) {
            do {
                Type1 *entry = func_L00_0077AA88(state->f8, found);

                if (entry != NULL && entry->f0 != 0 && entry->f14 != 0) {
                    func_L00_0077AA58(state->f8, entry);
                }
                found++;
            } while (found < state->f8->count);
        }
        state->f4 = 6;
        state->fC = 0xFFFFFFFFU;
    }
}
