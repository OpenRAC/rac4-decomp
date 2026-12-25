#include "common.h"
#include "names/resident_data.h"

/* Calls the optional hook D_21DBEC, then clears the record at record when its id does not match the current table entry. */
extern void (*D_21DBEC)();
extern u8 online_session_state[];
extern s32 func_0015C748(void);
extern u8 func_0015C770(void);

/* Calls the optional handler at D_21DBEC, then empties a player's record (id set to -1) unless
   its id is one that is still current. */
void func_0015EF88(void *record) {
    s32 id;
    u8 *state;

    if (D_21DBEC != NULL) {
        D_21DBEC();
    }
    id = *(s32 *)record;
    state = online_session_state;
    if ((*(s32 *)(state + 0x10) != id || *(s32 *)(state + 0x258) == 0) && (func_0015C770() == 0 || func_0015C748() != *(s32 *)record)) {
        *(s16 *)((u8 *)record + 0x8) = 0;
        *(s16 *)((u8 *)record + 0xA) = 0;
        *(s32 *)record = -1;
        *(s16 *)((u8 *)record + 0xE) = 0;
    }
}
