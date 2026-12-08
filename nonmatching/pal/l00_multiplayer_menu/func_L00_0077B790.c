/* PAL SCES_532.85 near miss.
 * BYTES 30/420 (27 words differ). The state and found/index registers are exchanged, and two epilogue
 * branches use different delay-slot forms. All seven relocations match.
 * Merges a parsed three-part key into the pool or cleans up stale entries at the end of the stream. The
 * allocator and indexed getter use existing canonical source symbols. The PAL three-item format is at L00
 * 004C18C0.
 * Run python3 tools/check_func.py --version pal func_L00_0077B790
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0077B790.c --diff.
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
extern void *func_L00_007756B0(Type2 *, u32);
extern void *func_L00_00775648(Type2 *);
extern void func_L00_00775680(u8 *, u8 *);
extern s32 func_L00_007750B0(s32 *, u8 *);

/* Apply one record to the pool or clear stale records at the end of the stream. */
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

            if (state->f8->count != 0) {
                do {
                    entry = func_L00_007756B0(state->f8, i);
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
                    i++;
                    if (found) {
                        return;
                    }
                } while (i < state->f8->count);
            }
            if (!found) {
                void *slot = func_L00_00775648(state->f8);
                if (slot != NULL) {
                    func_L00_007750B0(slot, (u8 *)message);
                }
            }
        }
    } else {
        found = 0;

        if (state->f8->count != 0) {
            do {
                Type1 *entry = func_L00_007756B0(state->f8, found);

                if (entry != NULL && entry->f0 != 0 && entry->f14 != 0) {
                    func_L00_00775680((u8 *)state->f8, (u8 *)entry);
                }
                found++;
            } while (found < state->f8->count);
        }
        state->f4 = 6;
        state->fC = 0xFFFFFFFFU;
    }
}

/* December 8 PAL follow-up.
 * BYTES 30/420 (27 words differ).
 * No new compilation. The retained trials tie on opposite state and found-counter registers,
 * and two likely epilogue branches. Verify parser initialization of all three success words
 * and the pool interfaces before another allocation experiment.
 */

/* Reproduce: python3 tools/check_func.py --version pal func_L00_0077B790 nonmatching/pal/l00_multiplayer_menu/func_L00_0077B790.c --diff */
