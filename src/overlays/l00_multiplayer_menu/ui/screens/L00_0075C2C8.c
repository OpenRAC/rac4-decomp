#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/resident_data.h"

typedef struct {
    u8 names[10][16];
    u8 padA0[0xFA - 0xA0];
    u8 teams[10];
    u8 ids[10];
    u8 pad10E[0x1A4 - 0x10E];
    s16 level;
    u8 f1A6;
    u8 pad1A7;
    u8 f1A8;
    u8 mode;
} Game;

typedef struct {
    u8 pad00[0x1E];
    s8 f1E;
    u8 pad1F[0x22 - 0x1F];
    s8 f22;
} Rules;

typedef struct {
    u8 pad00[0x60];
    s32 players;
} Ui;

typedef struct {
    u8 pad00[0x50];
    void *handle;
} Session;

typedef struct {
    u8 pad00[0x10];
    s32 id;
    u8 pad14[0x34 - 0x14];
    s32 f34;
    u8 pad38[0x140 - 0x38];
    s32 f140;
} Config;

typedef struct {
    u8 pad000[0x2A0];
    s32 second;
} Screen;

typedef struct {
    s32 f00[10];
    s32 kind;
    s32 f2C[89];
} Info;

/* The options of the eight profiles. */
typedef struct {
    s32 f000[8];
    s32 f020[8];
    s32 f040[8];
    s32 f060[8];
    s32 f080[8];
    s32 f0A0[8];
    s32 f0C0[8];
    s32 f0E0[8];
    s32 f100[8];
    u8 f120[8];
    u8 f128[8];
    s32 used[4];
} Profiles;

/* The options of the local players. */
typedef struct {
    s32 f00[4];
    s32 f10[4];
    s32 f20[4];
    s32 f30[4];
    s32 f40[4];
    s32 f50[4];
    s32 f60[4];
    s32 f70[4];
    s32 f80[4];
    u8 f90[12];
    u8 f9C[8];
} Options;

extern void libc_memset(void *, s32, u32);
extern void func_0045CA60(s32, s32, s32);
extern void func_00161AE8(void);
extern void func_00161A98(s32);
extern void func_00162760(s32);
extern void func_L00_00707A98(void);
extern void func_L00_0075C110(Screen *);
extern s32 func_L00_00772480(void *, s32, Info *);
extern s32 func_L00_00772630(void *, s32, s32, Info *);

extern s32 control_layout[];
extern Options D_00171D50;
extern Config online_session_state;
extern Profiles D_001DFAB0;
extern s32 D_0021DB4C;
extern s32 *hero_count_ptr;
extern Game *match_setup;
extern Rules *match_rules;
extern Ui *mp_menu_manager;
extern Session *mp_session;

/* One option of a profile. */
static inline s32 at(s32 *table, s32 i)
{
    return table[i];
}

/* The byte of a table for one team. */
static inline u8 *slot_of(u8 *table, s32 i)
{
    return table + i;
}

/* Start the game that the staging screen shows: hand the profiles of the local players over, enter the level, start the
 * checksum of the players' names and tell the server when the game counts: at least two players in two teams, and no
 * machine with players in both. */
void func_L00_0075C2C8(Screen *screen)
{
    s32 slots[4];
    u8 seen[10];
    s32 valid;
    s32 players;
    s32 teams;
    s32 m;
    s32 n;
    s32 level;
    s32 count;
    s32 place;
    s32 i;
    s32 j;
    s32 k;

    if (match_setup != 0) {
        func_L00_00707A98();
        func_L00_0075C110(screen);
        match_setup->f1A8 = match_setup->f1A6;
        level = match_setup->level;
        if (*hero_count_ptr >= 2 && level < 0x3C) {
            level += 0x14;
        }
        func_00161AE8();
        func_00161A98(0);
        if (!((match_setup->mode == 2 && (match_rules->f1E == 0 || match_rules->f22 == 0)) || match_setup->mode == 3 || match_setup->mode == 4)) {
            func_00162760(0);
        }
        count = mp_menu_manager->players;
        slots[0] = 0;
        if (count >= 2) {
            slots[1] = screen->second;
        }
        place = 0;
        for (i = 0; i < count; i++) {
            s32 slot = slots[i];
            s32 number;

            number = -1;
            for (j = 0; j < 10; j++) {
                if (match_setup->ids[j] == online_session_state.id) {
                    number++;
                    if (number == i) {
                        place = j;
                        break;
                    }
                }
            }
            D_00171D50.f00[i] = D_001DFAB0.f000[slot];
            D_00171D50.f10[i] = at(D_001DFAB0.f020, slot);
            D_00171D50.f20[i] = at(D_001DFAB0.f040, slot);
            D_00171D50.f30[i] = at(D_001DFAB0.f060, slot);
            D_00171D50.f40[i] = at(D_001DFAB0.f080, slot);
            D_00171D50.f50[i] = at(D_001DFAB0.f0A0, slot);
            D_00171D50.f60[i] = at(D_001DFAB0.f0C0, slot);
            D_00171D50.f70[i] = at(D_001DFAB0.f0E0, slot);
            D_00171D50.f80[i] = at(D_001DFAB0.f100, slot);
            D_00171D50.f90[place] = D_001DFAB0.f120[slot];
            control_layout[place] = D_001DFAB0.f120[slot];
            D_00171D50.f9C[slot] = D_001DFAB0.f128[slot];
            D_001DFAB0.used[i] = slot;
        }
        func_0045CA60(level, 0, -1);
        online_session_state.f140 = 0;
        D_0021DB4C = -1;
        for (k = 0; k < 16 && match_setup != 0; k++) {
            D_0021DB4C ^= ((u8 *)match_setup)[k];
            for (j = 7; j >= 0; j--) {
                D_0021DB4C = (D_0021DB4C & 1) ? (D_0021DB4C >> 1) ^ 0xEDB88320 : D_0021DB4C >> 1;
            }
        }
        valid = 1;
        players = 0;
        teams = 0;
        libc_memset(seen, 0, 10);
        for (m = 0; m < 10; m++) {
            if (match_setup->names[m][0] != 0) {
                s32 team = match_setup->teams[m];
                s32 id;

                players++;
                if (*slot_of(seen, team) == 0) {
                    *slot_of(seen, team) = 1;
                    teams++;
                }
                id = match_setup->ids[m];
                for (n = m + 1; n < 10; n++) {
                    if (match_setup->names[n][0] != 0 && match_setup->ids[n] == id && match_setup->teams[n] != team) {
                        valid = 0;
                        break;
                    }
                }
            }
        }
        if (valid == 0 || players == 1 || teams == 1) {
            valid = 0;
        }
        if (valid) {
            Info info;
            void *handle = mp_session->handle;

            if (func_L00_00772630(handle, online_session_state.f34, 0, &info) != 0) {
                info.kind = match_setup->mode + 0x100;
                func_L00_00772480(handle, 0, &info);
            }
        }
    }
}
