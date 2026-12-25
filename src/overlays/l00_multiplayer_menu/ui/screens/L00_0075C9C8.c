#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0[10][16];
    u8 fA0[10][8];
    u8 fF0[10];
    u8 fFA[10];
    u8 f104[10];
    u8 f10E[10];
} Type1;

extern s32 mp_lobby_slot_is_local(s32 arg0, s32 arg1, s32 *arg2);
extern void func_L00_007700A8(u8 *, s32, u8 *, s32, s32, s32, u8 *);
extern u8 *mp_session;
extern Type1 *match_setup;

/* when the helper succeeds, mark entry arg1 of the table with state 6 and report it to func_L00_007700A8 */
void func_L00_0075C9C8(s32 arg0, s32 arg1) {
    s32 buf;
    u8 *first;
    Type1 *tbl;

    if (mp_lobby_slot_is_local(arg0, arg1, &buf) != 0) {
        first = *(u8 **)(mp_session + 0x48);
        match_setup->f10E[arg1] = 6;
        tbl = match_setup;
        func_L00_007700A8(first, arg1, tbl->f0[arg1], tbl->fF0[arg1], tbl->fFA[arg1], tbl->f10E[arg1],
                          tbl->fA0[arg1]);
    }
}
