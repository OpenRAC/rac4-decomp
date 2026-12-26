#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 b[11];
} Name_0076A0C8;

typedef struct {
    u8 b[0x90];
} Block_0076A0C8;

typedef struct {
    Name_0076A0C8 a;
    Name_0076A0C8 b;
    u8 pad16[2];
    Block_0076A0C8 c;
} Src_0076A0C8;

typedef struct {
    u8 _p0[0x167C];
    s16 relay_messages_enabled;
    u8 _p167E;
    u8 buddy_lists_enabled;
} Profile_1721E0;

extern Src_0076A0C8 mp_profile_settings_record;
extern Name_0076A0C8 net_account_name[];
extern Block_0076A0C8 D_001737D0;
extern Profile_1721E0 online_session_state_pal;
extern s32 D_001695DC[];
u8 D_0021E021 = 0;

/* Copies the record at `mp_profile_settings_record` (two 11-byte arrays and a 0x90-byte block) into the profile
   globals and sets two values from the network state. */
void mp_profile_settings_apply_reply(void) {
    net_account_name[0] = mp_profile_settings_record.a;
    net_account_name[-1] = mp_profile_settings_record.b;
    D_001737D0 = mp_profile_settings_record.c;
    D_001695DC[0] = online_session_state_pal.relay_messages_enabled;
    D_0021E021 = online_session_state_pal.buddy_lists_enabled != 0;
}
