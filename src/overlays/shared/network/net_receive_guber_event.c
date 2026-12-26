#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void *func_L00_006EC270(void);
extern void func_L00_005BCBF0(void *, void *, s32);
extern s32 local_client_index[];
// Compare the global key with the argument; on a new key allocate a record, init it, and return field+0xC.
s32 net_receive_guber_event(s32 unused0, s32 unused1, s32 key, u32 *desc) {
    void *p;
    s32 s2 = ((desc[0] >> 4) & 0x3F) + 0xC;
    if (local_client_index[0] != key) {
        p = func_L00_006EC270();
        func_L00_005BCBF0(p, desc, s2);
        *(s32 *)((u8 *)p + 0x50) = -1;
    }
    return s2;
}
