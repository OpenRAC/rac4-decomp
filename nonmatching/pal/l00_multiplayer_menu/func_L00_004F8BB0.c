/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL SCES_532.85 near miss. BYTES 0/472 after relocation masking. Link unverified.
 * The 468-byte object ends after the return delay slot. The 472-byte catalogue entry has one more word of 0xCDCDCDCD fill. Check the boundary and all 26 relocation targets, especially the unresolved D_004AC340, before promotion.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_004F8BB0 nonmatching/pal/l00_multiplayer_menu/func_L00_004F8BB0.c --diff
 */
#include "common.h"
typedef struct {
    u64 id;
    u8 pad[128];
    void *data[16];
    s32 flags[16];
    u8 rest[128];
    s32 top, bottom;
} State;
typedef struct {
    u8 pad[8];
    void *table;
} Record;
extern Record *func_L00_00517D08(void);
extern u64 func_L00_004FB0B0(void);
extern int func_L00_004FAFC0(int, int, char *, int);
extern void *func_L00_004F8D88(u32 (*)(State *), int (*)(State *, State *));
extern State *func_L00_004F90E0(void *, State *);
extern State *func_L00_004FB1D8(int);
extern State *func_L00_004F8F38(void *, State *);
extern void func_L00_0051A2C8(u8 *);
extern char D_004AC340[];
extern State D_004668E0;
extern u32 func_L00_004F8B80(State *);
extern int func_L00_004F8B98(State *, State *);
State *func_L00_004F8BB0(void) {
    State key, *state = NULL, *old;
    Record *r = func_L00_00517D08();
    u64 id = func_L00_004FB0B0();
    int i;
    func_L00_004FAFC0(5, 1, D_004AC340, 686);
    if (!r->table) {
        func_L00_004FAFC0(6, 1, D_004AC340, 693);
        func_L00_004FAFC0(9, 1, D_004AC340, 694);
        if (!r->table) {
            r->table = func_L00_004F8D88(func_L00_004F8B80, func_L00_004F8B98);
            func_L00_004FAFC0(10, 1, D_004AC340, 700);
            if (!r->table)
                return &D_004668E0;
        } else
            func_L00_004FAFC0(10, 1, D_004AC340, 713);
    } else {
        key.id = id;
        state = func_L00_004F90E0(r->table, &key);
        func_L00_004FAFC0(6, 1, D_004AC340, 724);
    }
    if (!state) {
        state = func_L00_004FB1D8(sizeof(State));
        if (!state)
            return &D_004668E0;
        state->id = id;
        state->bottom = state->top = 0;
        for (i = 0; i < 16; i++) {
            state->data[i] = NULL;
            state->flags[i] = 0;
        }
        func_L00_004FAFC0(9, 1, D_004AC340, 746);
        old = func_L00_004F8F38(r->table, state);
        func_L00_004FAFC0(10, 1, D_004AC340, 753);
        if (old)
            func_L00_0051A2C8((u8 *)old);
    }
    return state;
}
