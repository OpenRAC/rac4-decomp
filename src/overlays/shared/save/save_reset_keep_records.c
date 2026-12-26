#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x12];
    s16 f12;
    u8 pad14[0x21 - 0x14];
    u8 f21;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
    u8 f26;
    u8 pad27[0x36 - 0x27];
    s16 f36;
} PlayerProgress;

typedef struct {
    u8 pad0[0x1E4];
    s32 f1E4;
} MemcardState;

typedef struct {
    u8 pad0[0xA];
    u8 fA;
    u8 padB;
} Entry;

typedef struct {
    Entry e[64];
    u8 pad300[4];
} Record;

extern u8 weapon_inventories_short[];
extern PlayerProgress player_progress_short[];
extern u8 D_171B80[];
extern u8 level_challenge_flags_short[];
extern u8 omega_mod_unlock_flags_short[];
extern u8 unlock_flags_short[];
extern u8 vendor_vehicle_unlocked_flags_short[];
extern u8 hero_stats_short[];
extern u8 match_win_loss_record_short[];
extern u8 moby_class_counts_short[];
extern Record level_progress_short[];
extern MemcardState memcard_state_short[];
extern u8 D_0021DAF1;

extern void func_L00_005BCBF0(void *, void *, s32);
extern void func_L00_005D73F8(void);

/* Resets the game's saved progress to its defaults while keeping the listed option and profile
   blocks, and afterwards keeps the higher of each old and new per-level record. */
void save_reset_keep_records(void) {
    u8 saved_block0[0x12B0];
    u8 save1[0x3C];
    u8 save2[0x28];
    u8 save3[9];
    u8 save4[0x14];
    u8 save5[0x11];
    u8 save6[0x3C];
    u8 save7[0x540];
    u8 save8[8];
    u8 save9[0xF0];
    s32 counts[15][64];
    u8 saved;
    s32 flag;
    s32 i;
    s32 j;
    s32 m;
    s32 next;
    s32 next2;
    s32 k;

    player_progress_short[0].f26++;
    player_progress_short[0].f21 = 0;
    player_progress_short[0].f22 = 0;
    player_progress_short[0].f23 = 0;
    player_progress_short[0].f24 = 0;
    player_progress_short[0].f25 = 0;
    player_progress_short[0].f12 = 0;
    player_progress_short[0].f36 = 0;

    k = 31;
    while (--k != -1) {
    }

    saved = D_0021DAF1;
    func_L00_005BCBF0(saved_block0, weapon_inventories_short, 0x12B0);
    func_L00_005BCBF0(save1, player_progress_short, 0x3C);
    func_L00_005BCBF0(save2, D_171B80, 0x28);
    func_L00_005BCBF0(save6, level_challenge_flags_short, 0x3C);
    func_L00_005BCBF0(save3, omega_mod_unlock_flags_short, 9);
    func_L00_005BCBF0(save4, unlock_flags_short, 0x14);
    func_L00_005BCBF0(save5, vendor_vehicle_unlocked_flags_short, 0x11);
    func_L00_005BCBF0(save7, hero_stats_short, 0x540);
    func_L00_005BCBF0(save8, match_win_loss_record_short, 8);
    func_L00_005BCBF0(save9, moby_class_counts_short, 0xF0);

    for (i = 1; i < 16; i = next) {
        s32 n = i - 1;

        next = i + 1;

        for (j = 0; j < 64; j++) {
            Entry *e = (Entry *)((n % 20) * sizeof(Record) + j * sizeof(Entry) + (u32)level_progress_short);

            counts[n][j] = e->fA - 1;
        }
    }

    flag = memcard_state_short[0].f1E4 != 0;
    func_L00_005D73F8();
    memcard_state_short[0].f1E4 = flag;

    func_L00_005BCBF0(weapon_inventories_short, saved_block0, 0x12B0);
    func_L00_005BCBF0(player_progress_short, save1, 0x3C);
    func_L00_005BCBF0(D_171B80, save2, 0x28);
    func_L00_005BCBF0(level_challenge_flags_short, save6, 0x3C);
    func_L00_005BCBF0(omega_mod_unlock_flags_short, save3, 9);
    func_L00_005BCBF0(unlock_flags_short, save4, 0x14);
    func_L00_005BCBF0(vendor_vehicle_unlocked_flags_short, save5, 0x11);
    D_0021DAF1 = saved;
    func_L00_005BCBF0(hero_stats_short, save7, 0x540);
    func_L00_005BCBF0(match_win_loss_record_short, save8, 8);
    func_L00_005BCBF0(moby_class_counts_short, save9, 0xF0);

    for (i = 1; i < 16; i = next2) {
        s32 n = i - 1;

        next2 = i + 1;

        for (m = 0; m < 64; m++) {
            s32 v = counts[n][m] + 1;
            Entry *e = (Entry *)((n % 20) * sizeof(Record) + m * sizeof(Entry) + (u32)level_progress_short);

            if (e->fA < v) {
                e->fA = v;
            }
        }
    }
}
