/* cflags: -G16 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 w[13];
} Blk34;

typedef struct {
    u8 b[0x90];
} Blk90;

typedef struct {
    s32 f0;
    u8 a[11];
    u8 b[11];
    u8 pad1A[2];
    Blk90 c;
} PostBuf;

extern char *libc_strncpy(char *, char *, s32);
extern void net_upload_skill_record(void *, s32);
extern s32 mp_account_login(u8 *, char *, char *);
extern s32 mp_account_logout(u8 *, s32);
extern s32 mp_session_disconnect(void *);
extern s32 mp_session_connect_world(void *, void *, s32);
extern u8 *mp_player_lookup_account_info(void *, s32);
extern void mp_news_clear_license(void *);
extern void mp_skill_apply_disconnect_penalty(void);
extern s32 mp_ladder_read_stats(void *, s32, s32, s32 *);
extern s32 mp_stats_mode_block_index(s32);
extern s32 func_L00_0076CE28(s32, s32, s32, s32, s32, s32, s32);
extern void mp_profile_settings_apply_reply(void);

extern u8 *mp_session;
typedef struct {
    u8 pad0[0x34];
    s32 f34;
    u8 pad38[0xFE - 0x38];
    char account_name[0xF];
    char password[0x10];
    u8 f11D;
    u8 pad11E[0x12C - 0x11E];
    u8 f12C;
    u8 pad12D[0x144 - 0x12D];
    u8 f144;
    u8 pad145[0x160 - 0x145];
    Blk34 skill_record;
} OnlineSession;
extern OnlineSession online_session_state;
extern Blk90 net_default_skill_level_thresholds;
extern s32 mp_cached_stats_first_id;
extern s32 mp_cached_stats_second_id;
static u8 s_b[11] = { 0x00, 0x00, 0x32, 0x00, 0x01, 0x05, 0x02, 0x03, 0x04, 0x02, 0x02 };
static u8 s_a[11] = { 0x80, 0x80, 0x80, 0xC0, 0x40, 0xC0, 0x80, 0x80, 0x80, 0x40, 0xC0 };
extern PostBuf mp_profile_settings_buffer;
extern u8 mp_profile_settings_password[];
extern Blk90 mp_profile_settings_skill_thresholds;
extern char str_post_score_11101001_post[];

static inline void copy90(Blk90 *src, Blk90 *dst) { *dst = *src; }

/* Signs in: logs in (logging out and retrying when the status is -0x3E5), stores the name and
   password in the network state, fills the player's ladder stats and starts loading the saved
   settings. Returns 1 on success. */
s32 mp_account_sign_in(u8 *account, char *username, char *password) {
    char name[0x20];
    s32 stats[0x64];
    u8 *lobby;
    void *session_key;
    u8 *record;
    s32 i;
    s32 a3;

    lobby = mp_session;
    session_key = *(void **)(lobby + 0x64);
    libc_strncpy(name, username, 0x20);
    name[0x1F] = 0;
    if (mp_account_login(account, name, password) == 0) {
        if (*(s32 *)(account + 0x68) == -0x3DF) {
            mp_account_logout(account, 0);
            *(s32 *)(lobby + 0x10) = 1;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 1;
            }
            return 0;
        }
        if (*(s32 *)(account + 0x68) != -0x3E5) {
            return 0;
        }
        if (mp_account_logout(account, 0) != 0) {
            if (mp_account_login(account, name, password) == 0) {
                return 0;
            }
        } else {
            *(s32 *)(lobby + 0x10) = 1;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 1;
            }
            return 0;
        }
    }
    if (mp_session_disconnect(session_key) == 0) {
        return 0;
    }
    if (mp_session_connect_world(session_key, (account[0x2C] == 0 && account[0x2D] == 0) ? (void *)(account + 0x78) : NULL, 0) == 0) {
        return 0;
    }
    libc_strncpy((char *)(account + 4), name, 0x20);
    account[0x23] = 0;
    libc_strncpy(online_session_state.account_name, name, 0x20);
    online_session_state.f11D = 0;
    libc_strncpy(online_session_state.password, password, 0x20);
    online_session_state.f12C = 0;
    online_session_state.f144 = 0;
    record = mp_player_lookup_account_info(*(void **)(lobby + 0x5C), online_session_state.f34);
    if (record != NULL) {
        *(Blk34 *)((u8 *)&online_session_state + 0x160) = *(Blk34 *)(record + 0x48);
    }
    *(s32 *)(lobby + 0x10) = 0;
    *(s32 *)(lobby + 0x14) = 0;
    mp_news_clear_license(*(void **)(mp_session + 0x68));
    mp_cached_stats_first_id = -1;
    mp_cached_stats_second_id = -1;
    mp_skill_apply_disconnect_penalty();
    if (mp_ladder_read_stats(*(void **)(lobby + 0x50), online_session_state.f34, 0, stats) != 0) {
        for (i = 0; i < 5; i++) {
            online_session_state.skill_record.w[i + 1] = stats[mp_stats_mode_block_index(i)];
        }
        online_session_state.skill_record.w[6] = stats[2];
        net_upload_skill_record(&online_session_state.skill_record, 1);
    }
    a3 = *(s32 *)(mp_session + 0x40);
    mp_profile_settings_buffer.f0 = -1;
    {
        u8 *dst = mp_profile_settings_buffer.a;
        u8 *src = s_a;
        s32 n = 10;
        do {
            *dst++ = *src++;
        } while (--n != -1);
    }
    {
        u8 *dst = mp_profile_settings_password;
        u8 *src = s_b;
        s32 n = 10;
        do {
            *dst++ = *src++;
        } while (--n != -1);
    }
    copy90(&net_default_skill_level_thresholds, &mp_profile_settings_skill_thresholds);
    func_L00_0076CE28(a3, (s32)str_post_score_11101001_post, -1, (s32)&mp_profile_settings_buffer, 0x1000, (s32)mp_profile_settings_apply_reply, 0);
    return 1;
}
