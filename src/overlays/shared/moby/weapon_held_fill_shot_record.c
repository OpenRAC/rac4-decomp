/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[3];
    u8 type;
    u8 pad4[8];
    s32 target_uid;
    f32 mark_position[3];
    f32 direction[3];
} WeaponShotRecord;

typedef struct {
    u8 pad0[0x20];
    vu0_q direction;
} AimHolder;

typedef struct {
    u8 pad0[0x88];
    AimHolder *aim_holder;
    f32 f8C;
    void *marked_moby;
    f32 f94;
} HeldWeaponVars;

typedef struct {
    u8 pad0[0xAC];
    HeldWeaponVars *pvars;
    u8 padB0[0x20];
    vu0_q fD0;
} Moby;

extern s32 guber_uid_none;
extern s32 moby_guber_uid(void *);
extern s32 homing_rocket_slot_reserve(void);

/* Fills the record of a weapon in hand: its direction, its sound and the place of its mark. */
void weapon_held_fill_shot_record(Moby *moby, WeaponShotRecord *record) {
    if (record->type == 8) {
        HeldWeaponVars *vars = moby->pvars;
        vu0_q dir;
        f32 height;
        vu0_q zw;

        if (vars->aim_holder != NULL) {
            dir = vars->aim_holder->direction;
        } else {
            dir = vu0_scale_xyz(moby->fD0, vu0_const_x(0xBF800000));
        }
        vec_unpack(record->direction, dir);
        if (vars->marked_moby != NULL) {
            record->target_uid = moby_guber_uid(vars->marked_moby);
            height = homing_rocket_slot_reserve();
            zw = vu0_load_z(vars->f94);
            vec_unpack(record->mark_position, vu0_join(vu0_pair_mixed(vars->f8C, height), zw));
        } else {
            record->target_uid = guber_uid_none;
        }
    }
}
