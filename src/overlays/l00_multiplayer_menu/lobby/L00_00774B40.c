#include "common.h"
#include "names/level_00.h"
extern u8 *mp_session;

/* Calls the lobby callback at +0x28, if set. */
void func_L00_00774B40(void) {
    void (*callback)(void)=*(void(**)(void))(mp_session+0x28); if(callback)callback();
}
