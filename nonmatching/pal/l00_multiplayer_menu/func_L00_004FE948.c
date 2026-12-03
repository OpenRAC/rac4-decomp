/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. BYTES 4/300. The two saved registers holding fields 0x94 and 0xF8 are exchanged on load and restore.
 * Compare with: python tools/check_func.py --version pal func_L00_004FE948 nonmatching/pal/l00_multiplayer_menu/func_L00_004FE948.c --diff
 */
#include "pal/menu_connection.h"

extern void func_L00_004FB228(void *memory);
extern void func_L00_004FEA78(PalMenuConnection *connection);
extern void *func_0011A518(void *dest, s32 value, u32 size);
extern void func_L00_00501168(PalMenuConnection *connection);

/* Wipe the 0x198 state, preserve a few fields, then drop the session request. */
void func_L00_004FE948(PalMenuConnection *connection)
{
    PalMenuConnectionState *state = connection->state;
    void *savedC8;
    u8 *saved94;
    void *savedAC;
    s32 saved98;
    s32 savedB0;
    PalMenuBufferHandle *savedF8;
    PalMenuBufferHandle *savedFC;

    savedC8 = *(void **)((u8 *)state + 0xC8);
    savedAC = state->fAC;
    saved98 = state->f98;
    savedB0 = state->fB0;
    savedF8 = state->fF8;
    savedFC = state->fFC;
    saved94 = state->f94;

    if (savedC8 != NULL) {
        func_L00_004FB228(savedC8);
        *(void **)((u8 *)connection->state + 0xC8) = NULL;
    }
    func_L00_004FEA78(connection);
    func_0011A518(connection->state, 0, 0x198);
    connection->state->f98 = saved98;
    connection->state->fB0 = savedB0;
    connection->state->f94 = saved94;
    connection->state->fAC = savedAC;
    connection->state->fF8 = savedF8;
    connection->state->fFC = savedFC;
    state = connection->state;
    if (state->f94 != NULL) {
        func_0011A518(state->f94, 0, state->f98);
    }
    func_L00_00501168(connection);
    connection->f4C = 0;
    connection->state->f114 = 0;
    connection->state->f118 = 0;
    connection->state->f11C = 0;
    connection->state->f120 = 0;
    connection->type = 0x300;
    connection->state->fB4.available = 0;
    connection->state->fB4.offset = 0;
}
