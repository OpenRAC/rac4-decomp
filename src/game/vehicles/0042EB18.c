/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Player *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*f4C)(Player *);
} PlayerMethods;

struct Player {
    u8 pad0[0x14];
    PlayerMethods *f14;
    u8 pad18[0xA0 - 0x18];
    vu0_q fA0;
    vu0_q fB0;
    u8 padC0[0x204 - 0xC0];
    f32 f204;
    u8 pad208[0x408 - 0x208];
    s16 f408;
    s16 f40A;
    u8 pad40C[0x2662 - 0x40C];
    u8 f2662;
    u8 pad2663[0x266D - 0x2663];
    u8 f266D;
    u8 pad266E[0x2DF0 - 0x266E];
    s32 f2DF0;
    u8 pad2DF4[0x2E20 - 0x2DF4];
    f32 f2E20;
    u8 pad2E24[0x2EF0 - 0x2E24];
    void *f2EF0;
    u8 pad2EF4[0x2F24 - 0x2EF4];
    f32 f2F24;
    u8 pad2F28[0x2FB0 - 0x2F28];
    f32 f2FB0;
    s32 f2FB4;
};

typedef struct {
    u8 pad0[0x2B4];
    s32 f2B4;
    s32 f2B8;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    Vars *fAC;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x1C - 0x11];
    Moby *f1C;
} Sound;

typedef struct {
    u8 pad0[0x3C];
    u8 f3C;
} Object;

extern Sound *sound_from_handle(s16);
extern void moby_delete(void *);
extern f32 collision_sweep_sphere(vu0_q, vu0_q, s32, void *, f32);
extern Object *func_00476690(void *);
extern void func_00496E78(s32, u32, s32);
extern void sound_stop_handle(s32);
extern void func_00519958(Player *, s32);
extern void hero_reset_inventory(Player *);
extern void hero_teleport(Player *, void *, void *, s32, s32, s32, s32, s32);
extern Player *hero_list[];
extern vu0_q D_00239770;

/* Free the player who sits in this vehicle: stop its sound, put him where he fits and give him back his controls, then delete the vehicle. */
void func_0042EB18(Moby *moby, s32 respawn)
{
    Vars *vars = moby->fAC;
    Player *player = hero_list[vars->f2B4];
    Sound *sound = sound_from_handle(vars->f2B8);

    if (sound && moby == sound->f1C && sound->f10) {
        sound_stop_handle(vars->f2B8);
        vars->f2B8 = -1;
    }
    if (player) {
        if (player->f266D)
            func_00496E78(player->f14->f4C(player), 1, 1);
        player->f2DF0 = 0;
        if (player->f266D) {
            vu0_q low = moby->f10;
            vu0_q high = moby->f10;

            low = vu0_sub_z(low, vu0_const_x(0x3F000000));
            high = vu0_add_z(high, vu0_const_x(0x40000000));
            if (collision_sweep_sphere(high, low, 0x10000, moby, player->f204) < 1.0f)
                moby->f10 = D_00239770;
            player->fA0 = moby->f10;
            player->fB0 = moby->fF0;
        }
        if (respawn) {
            Object *object;

            hero_reset_inventory(player);
            player->f2E20 = player->f2F24;
            object = func_00476690(player->f2EF0);
            if (object)
                object->f3C = 1;
            if (player->f266D)
                hero_teleport(player, &moby->f10, &moby->fF0, 0, 1, 1, 0, 1);
        } else {
            player->f14->f3C(player, 0x76, 0, 1, 0);
            func_00519958(player, 0);
            if (player->f266D)
                player->f2662 = 1;
            else
                player->f2662 = 2;
            player->f408 = 0;
            player->f2FB4 = 0;
            player->f40A = 0;
            player->f2FB0 = 1.0f;
        }
    }
    moby_delete(moby);
}
