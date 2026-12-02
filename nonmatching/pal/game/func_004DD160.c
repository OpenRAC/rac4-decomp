/* Not matching yet: SIZE ours 204 / disc 200. The list pointer is initialized when all entries are disabled. Register saves and list address scheduling differ. */
/* cflags: @ee296 -O2 -G8 */
/* Reproduce with python tools/check_func.py --version pal func_004DD160 nonmatching/pal/game/func_004DD160.c --diff */
#include "common.h"

typedef struct {
    u8 enabled;
    u8 pad[0x23];
} Entry;

typedef struct {
    u8 pad[0x50];
    s32 count;
    s32 selection;
} List;

typedef struct {
    s32 mode;
    u32 flags;
    u8 pad8[0xDC];
    List list;
    u8 tail[0x2C];
} State;

extern State D_00322FC8[];
extern Entry D_00323130[];
extern void func_004A1EA8(List *);
extern void func_004A1F78(List *, s32);
extern void func_004A2178(List *, Entry *, s32);
extern void func_004DD228(void);
extern s32 func_004DD738(void);
extern s32 func_00506BB8(void);

void func_004DD160(void) {
    State *state;
    List *list;
    s32 i;

    state = D_00322FC8 + func_00506BB8();
    func_004DD228();
    func_004A1EA8(&state->list);
    for (i = 0; i < 9; i++) {
        list = &state->list;
        if (D_00323130[i].enabled) {
            func_004A2178(list, &D_00323130[i], -1);
        }
    }
    if (list->count > 0) {
        func_004A1F78(list, func_004DD738());
    }
    state->flags = (state->flags | 2) & ~1;
}
