#include "common.h"
#include "names/levels.h"

extern void func_L00_005BCBF0(void *, s32, s32);
extern void net_apply_score_message(void *);

// Decode a 0x4E8-byte message and process it. Returns the message size.
s32 net_receive_match_scores(s32 unused0, s32 unused1, s32 unused2, void *data) {
    u8 buffer[0x4E8];
    func_L00_005BCBF0(buffer, (s32)data, 0x4E8);
    net_apply_score_message(buffer);
    return 0x4E8;
}
