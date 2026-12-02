/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. BYTES 4/300. The two saved registers holding fields 0x94 and 0xF8 are exchanged on load and restore.
 * Compare with: python tools/check_func.py --version pal func_L00_004FE948 nonmatching/pal/l00_multiplayer_menu/func_L00_004FE948.c --diff
 */
#include "pal/menu_connection.h"

typedef struct MenuResetState {
    u8 pad00[0x94];
    void *f94;
    s32 f98;
    u8 pad9C[0x10];
    void *fAC;
    void *fB0;
    u8 padB4[4];
    s32 fB8;
    s32 fBC;
    u8 padC0[8];
    void *fC8;
    u8 padCC[0x2C];
    void *fF8;
    void *fFC;
    u8 pad100[0x14];
    s32 f114;
    s32 f118;
    s32 f11C;
    s32 f120;
    u8 pad124[0x74];
} MenuResetState;

typedef struct {
    s32 type;
    u8 pad04[0x48];
    s32 f4C;
    u8 pad50[4];
    MenuResetState *f54;
} MenuResetConnection;

extern void func_L00_004FB228(void *memory);
extern void func_L00_004FEA78(MenuResetConnection *connection);
extern void *func_0011A518(void *dest, s32 value, u32 size);
extern void func_L00_00501168(MenuResetConnection *connection);

/* Wipe the 0x198 state, preserve a few fields, then drop the session request. */
void func_L00_004FE948(MenuResetConnection *connection)
{
    MenuResetState *state = connection->f54;
    void *savedC8;
    void *saved94;
    void *savedAC;
    s32 saved98;
    void *savedB0;
    void *savedF8;
    void *savedFC;

    savedC8 = state->fC8;
    savedAC = state->fAC;
    saved98 = state->f98;
    savedB0 = state->fB0;
    savedF8 = state->fF8;
    savedFC = state->fFC;
    saved94 = state->f94;

    if (savedC8 != NULL) {
        func_L00_004FB228(savedC8);
        connection->f54->fC8 = NULL;
    }
    func_L00_004FEA78(connection);
    func_0011A518(connection->f54, 0, 0x198);
    connection->f54->f98 = saved98;
    connection->f54->fB0 = savedB0;
    connection->f54->f94 = saved94;
    connection->f54->fAC = savedAC;
    connection->f54->fF8 = savedF8;
    connection->f54->fFC = savedFC;
    state = connection->f54;
    if (state->f94 != NULL) {
        func_0011A518(state->f94, 0, state->f98);
    }
    func_L00_00501168(connection);
    connection->f4C = 0;
    connection->f54->f114 = 0;
    connection->f54->f118 = 0;
    connection->f54->f11C = 0;
    connection->f54->f120 = 0;
    connection->type = 0x300;
    connection->f54->fB8 = 0;
    connection->f54->fBC = 0;
}
