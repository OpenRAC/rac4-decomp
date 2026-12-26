#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 b[11];
} Name_007650B8;

typedef struct {
    u8 b[0x90];
} Block_007650B8;

typedef struct {
    Name_007650B8 a;
    Name_007650B8 b;
    u8 pad16[2];
    Block_007650B8 c;
} Src_0076A0C8;

typedef struct {
    u8 _p0[0x167C];
    s16 relay_messages_enabled;
    u8 _p167E;
    u8 buddy_lists_enabled;
} Profile_172160;

extern Src_0076A0C8 mp_profile_settings_record;
extern Name_007650B8 net_account_name[];
extern Block_007650B8 D_173750;
extern Profile_172160 online_session_state_short;
extern s32 D_16955C[];
extern u8 D_0021DF99;

/* Copies the record at `mp_profile_settings_record` (two 11-byte arrays and a 0x90-byte block) into the profile
   globals and sets two values from the network state. */
void mp_profile_settings_apply_reply(void) {
    net_account_name[0] = mp_profile_settings_record.a;
    net_account_name[-1] = mp_profile_settings_record.b;
    D_173750 = mp_profile_settings_record.c;
    D_16955C[0] = online_session_state_short.relay_messages_enabled;
    D_0021DF99 = online_session_state_short.buddy_lists_enabled != 0;
}
