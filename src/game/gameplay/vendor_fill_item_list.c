/* cflags: -mvu0-use-vf0-vf14 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 kind;
    s32 id;
    s32 cost;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 affordable;
} Row;

typedef struct {
    u8 pad0[0x26E4];
    void *inventory;
} Hero;

typedef struct {
    s32 money;
    u8 pad4[0x18 - 4];
    s32 owned;
    u8 pad1C[0x36 - 0x1C];
    s16 f36;
} Save;

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s32 cost;
} Vehicle;

typedef struct {
    u8 pad0[6];
    s16 f6;
    s16 f8;
    s16 fA;
    u8 padC[0x29 - 0xC];
    u8 f29;
    u8 pad2A;
    u8 f2B;
    u8 pad2C[0x36 - 0x2C];
    u16 f36;
    u8 pad38[0x50 - 0x38];
    s32 price;
    u8 pad54[0x58 - 0x54];
    u16 ammo_price;
    u8 pad5A[0x64 - 0x5A];
    s32 upgrade_price;
    u8 pad68[0xB0 - 0x68];
} __attribute__((aligned(16))) Weapon;

typedef struct {
    u8 pad0[0x1C];
    u16 f1C;
    s16 f1E;
    s16 f20;
    u8 pad22[0x2A - 0x22];
    s16 f2A;
    s16 f2C;
    u8 pad2E[2];
    s32 cost;
    s32 f34;
} Armor;

typedef struct {
    u8 pad0[0x14];
    u16 f14;
    u8 pad16[2];
    s16 f18;
    u8 pad1A[0x22 - 0x1A];
    s16 f22;
    s16 f24;
    u8 pad26[0x30 - 0x26];
    s32 cost;
    s32 f34;
} Upgrade;

extern Hero *D_0021EDB8;
extern Save player_progress;
extern const s32 vendor_mission_row_costs[];
extern const s32 D_003D2D70[];
extern const s32 D_003D2DB0[];
extern const s32 vendor_mission_row_ids[];
extern const s32 D_003D2E30[];
extern const s32 D_003D2E60[];
extern const s32 vendor_bot_skin_costs[];
extern s32 D_003DB1C0[];
extern s32 D_003DB1E0[];
extern s32 vendor_bot_part_costs[];
extern s32 vendor_weapon_ammo_row_text_ids[];
extern s32 vendor_weapon_ammo_row_maxed_text_ids[];
extern s32 D_003DB2C0[];
extern s32 D_003DB310[];
extern Weapon weapon_defs[];

extern s32 game_is_challenge_mode(void);
extern Vehicle *squad_item_get_def(u32);
extern s32 squad_item_is_owned(s32);
extern s32 bot_skin_is_unlocked(u32);
extern s32 bot_model_part_is_unlocked(u32);
extern s32 func_004E6F98(void);
extern s32 vendor_weapon_is_unlocked(s32);
extern s32 vendor_omega_mod_is_unlocked(s32);
extern s32 vendor_vehicle_item_is_unlocked(s32);
extern s32 vendor_unlock_progress_get(void);
extern s32 mission_points_unspent(void);
extern s32 weapon_get_level(void *, s32);
extern s32 weapon_get_next_level(void *, s32);
extern s32 weapon_get_ammo(void *, s32);
extern s32 weapon_get_max_ammo(void *, s32);
extern s32 weapon_is_ammoless(s32);
extern Weapon *weapon_def_get(s32, s32);
extern s32 weapon_is_owned(void *, s32);
extern Armor *alpha_mod_def_get(s32);
extern Upgrade *omega_mod_def_get(s32);
extern s32 omega_mod_is_owned(void *, s32);

/* Whether a mission has not been bought yet. */
static __inline__ s32 is_new(s32 id) {
    return ((player_progress.owned >> id) & 1) == 0;
}

/* Whether a vehicle part is for sale. */
static __inline__ s32 part_for_sale(s32 i) {
    /* FAKEMATCH: every arm sets sale again, so the 0 leaves no code; loop.c counts its insn, and without it the loop over the parts is
     * one insn too short and the constant 4 is moved out of it. */
    s32 sale = 0;

    if (i == 0 || i == 4) {
        sale = 1;
    } else if (i == 1 || i == 5) {
        sale = vendor_weapon_is_unlocked(4);
    } else if (i == 2 || i == 6) {
        sale = vendor_weapon_is_unlocked(9);
    } else if (i == 7) {
        sale = vendor_weapon_is_unlocked(10);
    } else if (i == 3) {
        sale = vendor_unlock_progress_get() >= 4;
    } else {
        sale = game_is_challenge_mode();
    }
    return sale;
}

/* Whether a robot part is for sale. */
static __inline__ s32 robot_part_for_sale(s32 i) {
    if (i == 0) {
        return vendor_weapon_is_unlocked(9);
    } else if (i == 1) {
        return vendor_weapon_is_unlocked(10);
    } else if (i == 2) {
        return vendor_unlock_progress_get() >= 4;
    } else if (i == 3) {
        return vendor_weapon_is_unlocked(4);
    } else if (i == 4) {
        return 1;
    }
    return 0;
}

/* Fills the list of a vendor: missions, vehicles and their parts, or ammunition, weapons, armour and upgrades. Returns the number of rows. */
s32 vendor_fill_item_list(void *rows, s32 max, s32 vehicles, s32 missions) {
    void *inventory = D_0021EDB8->inventory;
    s32 count = 0;
    s32 first;
    Row *row = rows;

    if (missions) {
        s32 i;
        s32 j;

        row->kind = 12;
        row->id = vendor_mission_row_ids[0];
        row->cost = 0;
        row->f0C = D_003D2DB0[row->id];
        row->f10 = -1;
        row->f14 = D_003D2D70[row->id];
        row->f18 = -1;
        row->f1C = -1;
        row->affordable = 1;
        row++;
        count++;
        if (count >= max) {
            return 1;
        }
        for (i = 0; i < 4; i++) {
            if (game_is_challenge_mode() || player_progress.f36 >= i + 1 || ((player_progress.owned >> (i + 1)) & 1) || func_004E6F98()) {
                row->kind = 12;
                row->id = vendor_mission_row_ids[i + 1];
                row->cost = 0;
                row->f0C = D_003D2DB0[row->id];
                row->f10 = -1;
                row->f14 = D_003D2D70[row->id];
                row->f18 = -1;
                row->f1C = -1;
                row->affordable = 1;
                row++;
                count++;
                if (count >= max) {
                    return count;
                }
            }
        }
        for (j = 0; j < 11; j++) {
            row->kind = 12;
            row->id = vendor_mission_row_ids[j + 5];
            row->cost = is_new(row->id) && !func_004E6F98() ? vendor_mission_row_costs[j + 5] : 0;
            row->f0C = D_003D2DB0[j + 5];
            row->f10 = -1;
            row->f14 = D_003D2D70[j + 5];
            row->f18 = -1;
            row->f1C = -1;
            row->affordable = mission_points_unspent() >= row->cost;
            row++;
            count++;
            if (count >= max) {
                return count;
            }
        }
        return count;
    }
    first = 1;
    if (vehicles) {
        s32 i;

        if (count + 1 >= max) {
            return 0;
        }
        for (i = 1; i < 10; i++) {
            if (!squad_item_is_owned(i) && vendor_vehicle_item_is_unlocked(i) && squad_item_get_def(i)->cost > 0) {
                Vehicle *vehicle;

                if (first) {
                    first = 0;
                    row->kind = 0;
                    row->id = 8;
                    row->f14 = 12501;
                    row++;
                    count++;
                }
                vehicle = squad_item_get_def(i);
                row->kind = 8;
                row->id = i;
                row->cost = vehicle->cost;
                row->f0C = vehicle->f4;
                row->f10 = vehicle->f0;
                row->f14 = vehicle->f2;
                row->f18 = vehicle->f8;
                row->f1C = vehicle->f6;
                row->affordable = player_progress.money >= row->cost;
                row++;
                count++;
                if (count >= max) {
                    return count;
                }
            }
        }
        first = 1;
        if (count + 1 >= max) {
            return count;
        }
        for (i = 10; i < 17; i++) {
            if (!squad_item_is_owned(i) && vendor_vehicle_item_is_unlocked(i) && squad_item_get_def(i)->cost > 0 && (i == 10 || squad_item_is_owned(i - 1))) {
                Vehicle *vehicle;

                if (first) {
                    first = 0;
                    row->kind = 0;
                    row->id = 9;
                    row->f14 = 12505;
                    row++;
                    count++;
                }
                vehicle = squad_item_get_def(i);
                row->kind = 9;
                row->id = i;
                row->cost = vehicle->cost;
                row->f0C = vehicle->f4;
                row->f10 = vehicle->f0;
                row->f14 = vehicle->f2;
                row->f18 = vehicle->f8;
                row->f1C = vehicle->f6;
                row->affordable = player_progress.money >= row->cost;
                row++;
                count++;
                if (count >= max) {
                    return count;
                }
            }
        }
        first = 1;
        if (count + 1 >= max) {
            return count;
        }
        for (i = 0; i < 11; i++) {
            if (part_for_sale(i)) {
                if (first) {
                    first = 0;
                    row->kind = 0;
                    row->id = 10;
                    row->f14 = 12506;
                    row++;
                    count++;
                }
                row->kind = 10;
                row->id = i;
                row->cost = bot_skin_is_unlocked(i) ? 0 : vendor_bot_skin_costs[i];
                row->f0C = D_003D2E60[i];
                row->f14 = row->f10 = D_003D2E30[i];
                row->f18 = -1;
                row->f1C = -1;
                row->affordable = player_progress.money >= row->cost;
                row++;
                count++;
                if (count >= max) {
                    return count;
                }
            }
        }
        first = 1;
        if (count + 1 >= max) {
            return count;
        }
        for (i = 0; i < 8; i++) {
            if (robot_part_for_sale(i)) {
                if (first) {
                    first = 0;
                    row->kind = 0;
                    row->id = 11;
                    row->f14 = 12507;
                    row++;
                    count++;
                }
                row->kind = 11;
                row->id = i;
                row->cost = bot_model_part_is_unlocked(i) ? 0 : vendor_bot_part_costs[i];
                row->f0C = D_003DB1E0[i];
                row->f10 = D_003DB1C0[i];
                row->f14 = D_003DB1C0[i];
                row->f18 = -1;
                row->f1C = -1;
                row->affordable = player_progress.money >= row->cost;
                row++;
                count++;
                if (count >= max) {
                    return count;
                }
            }
        }
        return count;
    } else {
        s32 total;
        Row *all;
        s32 i;
        s32 j;

        if (count + 2 >= max) {
            return 0;
        }
        total = 0;
        all = 0;
        for (i = 0; i < 20; i++) {
            if (weapon_is_owned(inventory, i) && !weapon_is_ammoless(i) && weapon_get_ammo(inventory, i) < weapon_get_max_ammo(inventory, i)) {
                s32 need;
                s32 icon;

                if (first) {
                    first = 0;
                    row->kind = 0;
                    row->id = 1;
                    row->f14 = 12500;
                    row++;
                    count++;
                    all = row;
                    row->kind = 1;
                    row->id = -1;
                    row->f0C = 4954;
                    row->f14 = 3056;
                    row->f10 = 3056;
                    row->f18 = 30091;
                    row->f1C = -1;
                    row++;
                    count++;
                }
                need = weapon_get_max_ammo(inventory, i) - weapon_get_ammo(inventory, i);
                icon = -1;
                switch (i) {
                case 2:
                    icon = 39;
                    break;
                case 3:
                    icon = 43;
                    break;
                case 7:
                    icon = 36;
                    break;
                case 6:
                    icon = 40;
                    break;
                case 8:
                    icon = 37;
                    break;
                case 9:
                    icon = 41;
                    break;
                case 5:
                    icon = 44;
                    break;
                case 15:
                    icon = 38;
                    break;
                case 4:
                    icon = 42;
                    break;
                case 10:
                    icon = 35;
                    break;
                }
                row->kind = 1;
                row->id = i;
                row->cost = need * weapon_defs[i].ammo_price;
                row->f0C = 0;
                row->f14 = weapon_get_level(inventory, i) >= 9 ? vendor_weapon_ammo_row_maxed_text_ids[i] : vendor_weapon_ammo_row_text_ids[i];
                row->f10 = weapon_defs[i].f6;
                row->f18 = weapon_defs[i].f36;
                row->f1C = icon;
                row->affordable = player_progress.money >= row->cost;
                total += row->cost;
                row++;
                count++;
                if (count >= max) {
                    return count;
                }
            }
        }
        if (all != 0) {
            all->f0C = 0;
            all->f1C = 45;
            all->cost = total;
            all->affordable = player_progress.money >= all->cost;
        }
        first = 1;
        if (count + 1 >= max) {
            return count;
        }
        for (i = 0; i < 20; i++) {
            if (!weapon_is_owned(inventory, i) && weapon_defs[i].price && vendor_weapon_is_unlocked(i)) {
                if (first) {
                    first = 0;
                    row->kind = 0;
                    row->id = 2;
                    row->f14 = 12501;
                    row++;
                    count++;
                }
                row->kind = 2;
                row->id = i;
                row->cost = weapon_defs[i].price;
                row->f0C = weapon_defs[i].fA;
                row->f10 = weapon_defs[i].f6;
                row->f14 = weapon_defs[i].f8;
                row->f18 = weapon_defs[i].f36;
                row->f1C = weapon_defs[i].f29;
                row->affordable = player_progress.money >= row->cost;
                row++;
                count++;
                if (count >= max) {
                    return count;
                }
            }
        }
        if (game_is_challenge_mode()) {
            for (i = 0; i < 20; i++) {
                if (weapon_is_owned(inventory, i) && weapon_defs[i].upgrade_price && weapon_get_level(inventory, i) == 9) {
                    if (first) {
                        first = 0;
                        row->kind = 0;
                        row->id = 3;
                        row->f14 = 13207;
                        row++;
                        count++;
                    }
                    row->kind = 3;
                    row->id = i;
                    row->cost = weapon_defs[i].upgrade_price;
                    row->f0C = weapon_defs[i].fA;
                    row->f10 = D_003DB310[i];
                    row->f14 = D_003DB2C0[i];
                    row->f18 = weapon_defs[i].f36;
                    row->f1C = weapon_defs[i].f2B;
                    row->affordable = player_progress.money >= row->cost;
                    row++;
                    count++;
                    if (count >= max) {
                        return count;
                    }
                }
            }
        }
        if (count + 1 >= max) {
            return count;
        }
        if (weapon_get_level(inventory, 1) < vendor_unlock_progress_get()) {
            Weapon weapon;
            s32 level;
            s32 price;
            s32 text;

            row->kind = 0;
            row->id = 7;
            row->f14 = 12504;
            row++;
            count++;
            level = weapon_get_next_level(inventory, 1);
            weapon = *weapon_def_get(1, 0);
            price = weapon.price;
            text = 13233;
            switch (level) {
            case 1:
                price = 16000;
                text = 13234;
                break;
            case 2:
                price = 24000;
                text = 13235;
                break;
            case 3:
                price = 32000;
                text = 13236;
                break;
            case 4:
                price = 40000;
                text = 13237;
                break;
            case 5:
                price = 60000;
                text = 13238;
                break;
            case 6:
                price = 75000;
                text = 13239;
                break;
            case 7:
                price = 100000;
                text = 13240;
                break;
            }
            row->kind = 7;
            row->id = 1;
            row->cost = price;
            row->f0C = text;
            row->f14 = 1124;
            row->f10 = 1124;
            row->f18 = weapon.f36;
            row->f1C = 29;
            row->affordable = player_progress.money >= row->cost;
            row++;
            count++;
            if (count >= max) {
                return count;
            }
        }
        first = 1;
        if (count + 1 >= max) {
            return count;
        }
        if (game_is_challenge_mode()) {
            for (i = 0; i < 9; i++) {
                Armor armor = *alpha_mod_def_get(i);

                if (armor.cost) {
                    if (first) {
                        first = 0;
                        row->kind = 0;
                        row->id = 4;
                        row->f14 = 12502;
                        row++;
                        count++;
                    }
                    row->kind = 4;
                    row->id = i;
                    row->cost = armor.cost;
                    row->f0C = armor.f2A;
                    row->f14 = armor.f20;
                    row->f10 = armor.f1E;
                    row->f18 = armor.f1C;
                    row->f1C = armor.f2C;
                    row->affordable = player_progress.money >= row->cost;
                    row++;
                    count++;
                    if (count >= max) {
                        return count;
                    }
                }
            }
        }
        first = 1;
        if (count + 1 >= max) {
            return count;
        }
        for (j = 0; j < 9; j++) {
            Upgrade upgrade = *omega_mod_def_get(j);

            if (upgrade.cost && vendor_omega_mod_is_unlocked(j) && !omega_mod_is_owned(inventory, j)) {
                if (first) {
                    first = 0;
                    row->kind = 0;
                    row->id = 5;
                    row->f14 = 12503;
                    row++;
                    count++;
                }
                row->kind = 5;
                row->id = j;
                row->cost = upgrade.cost;
                row->f0C = upgrade.f22;
                row->f14 = upgrade.f18;
                row->f18 = upgrade.f14;
                row->f1C = upgrade.f24;
                row->affordable = player_progress.money >= row->cost;
                row++;
                count++;
                if (count >= max) {
                    return count;
                }
            }
        }
    }
    return count;
}
