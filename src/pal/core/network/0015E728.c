#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad[0xAD0 - 0x8];
} Slot;

typedef struct {
    u8 pad0[0x195];
    u8 f195;
    u8 pad1[0x258 - 0x196];
    s32 f258;
    u8 pad2[0x484 - 0x25C];
    s32 f484;
    s32 f488;
    s32 f48C;
    u8 pad3[0x640 - 0x490];
    s32 f640;
} Profile;

extern void *libc_memset(void *, s32, s32);
extern u8 func_0015C770(void);
extern Profile online_session_state;
extern Slot D_01F31380[];
extern u8 D_00212570[];
u8 *D_0021DFE8__pal = 0;
s8 *D_0021E078__pal = 0;
s32 D_0021E074__pal = 0;

/* Reset profile state, clear the shared buffer and reset all ten slots. */
void func_0015E728(void)
{
    s32 i;

    if (func_0015C770() == 0) {
        D_0021DFE8__pal = 0;
        online_session_state.f258 = 0;
        D_0021E078__pal = 0;
    }
    libc_memset(D_00212570, 0, 0x1C4);
    i = 9;
    do {
        D_01F31380[i].f4 = 0;
    } while (--i >= 0);
    D_0021E074__pal = 0;
    online_session_state.f48C = 0;
    online_session_state.f484 = 0;
    online_session_state.f195 = 0;
    online_session_state.f640 = 0;
}
