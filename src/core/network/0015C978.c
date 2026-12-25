#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 w[7]; } Head;
typedef struct { s32 w[0x100]; } Body;
typedef struct { u8 f0; u8 pad[3]; Head h; Body b; } Slot;
typedef struct { u8 pad0[0x8D8]; Slot s[3]; } S;

extern void libc_memset(void *, s32, s32);
extern S online_session_state[];
extern u8 D_0017327C[];

// Moves each table slot's record, data block and flag down one slot, then clears the two work buffers.
void func_0015C978(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        *(Head *)((u8 *)&online_session_state->s[0].h + i * 0x420) = *(Head *)((u8 *)&online_session_state->s[1].h + i * 0x420);
        *(Body *)((u8 *)&online_session_state->s[0].b + i * 0x420) = *(Body *)((u8 *)&online_session_state->s[1].b + i * 0x420);
        online_session_state->s[i].f0 = online_session_state->s[i + 1].f0;
    }
    libc_memset(D_0017327C, 0, 0x1C);
    libc_memset(D_0017327C + 0x1C, 0, 0x400);
    D_0017327C[-4] = 0;
}
