#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"
/* The byte member is an object-representation view of the existing opaque region. */
union Type4Region20 {
    u8 bytes[0x208];
    struct {
        u8 opaque20[8];
        s32 f28;
        u8 opaque2C[8];
        s32 f34;
        u8 opaque38[0xA0];
        s32 fD8;
        u8 fDC;
        u8 opaqueDD[0x20];
        u8 fFD, fFE;
        u8 opaqueFF[0x1D];
        s32 f11C;
        u8 f120;
        u8 opaque121[3];
        s32 f124, f128;
        u8 opaque12c[0xEC];
        u32 f218;
        u8 opaque21c[0xC];
    } words;
};
typedef struct OnlineSession {
    s32 f0;
    u8 opaque04[8];
    u32 fC;
    s32 f10, f14;
    u8 opaque18[4];
    s32 f1C;
    union Type4Region20 region20;
    s32 f228;
    u8 pad22C[0x258 - 0x22C];
    s32 f258, f25C;
    u8 f260;
    u8 pad261[0x2D5 - 0x261];
    u8 f2D5, f2D6;
    u8 pad2D7[0x6A0 - 0x2D7];
    s32 f6A0[10];
    u8 pad6C8;
    u8 f6C9[16];
    u8 pad6D9[0x120];
    u8 slotState[10];
    u8 slotNames[10][16];
    u8 slotTeams[10];
} OnlineSession;
typedef char Type4RegionSizeCheck[(sizeof(union Type4Region20) == 0x208) ? 1 : -1];
typedef char Type4ViewSizeCheck[(sizeof(OnlineSession) == 0x8B0) ? 1 : -1];
extern OnlineSession online_session_state;

typedef struct {
    OnlineSession prefix;
    u8 pad[0x15F0 - sizeof(OnlineSession)];
    s16 thresholds[10];
} ProfileThresholdView;

/* Returns the skill level, 1 to 10, for a rating: the first of ten thresholds above it, else 10. */
s32 mp_skill_level(f32 rating)
{
    const ProfileThresholdView *profile = (const ProfileThresholdView *)&online_session_state;
    const s16 *threshold = profile->thresholds;
    s32 i;

    for (i = 0; i < 10; i++, threshold++) {
        if (rating < (f32)*threshold) {
            return i + 1;
        }
    }

    return 10;
}

/* Lower bound of a profile threshold bucket: 0 for bucket 1, otherwise the preceding threshold. */
f32 mp_skill_level_floor(s32 level)
{
    if (level == 1) {
        return 0.0f;
    }
    return (f32)((const ProfileThresholdView *)&online_session_state)->thresholds[level - 2];
}
