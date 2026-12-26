#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct GameSettings {
    u8 pad0[0xA8];
    u8 camera_modes[0x10];
} GameSettings;
extern GameSettings game_settings;
extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern u128 walker_get_gun_origin(void *);
extern void ridden_vehicle_set_collision(void *, s32);
extern void camera_first_person_update(void *, void *, u128 *, void *, u128 *, s32, s32, f32);
extern u8 *walker_seat_aim_update(void *, u8 *, u8 *, void *, void *, void *, void *, s32);

/* Reads the aim input of the driver and gunner of a walker into its aim angles. Returns button
   bits (0x84 and 0x228 masks) for firing. */
s32 walker_read_aim_input(void *moby, u8 *vars) {
    u8 *p = *(u8 **)(vars + 0x2E0);
    u8 *driver = *(u8 **)(p + 0x2B8);
    u8 *gunner = *(u8 **)(p + 0x2BC);
    s32 buttons = 0;
    u8 *r;

    if (driver != 0 && *(s16 *)(driver + 0x3BA) == 0) {
        u8 *c = *(u8 **)(driver + 0x2F00);
        u128 m = walker_get_gun_origin(moby);
        u8 k = game_settings.camera_modes[*(s32 *)(driver + 0x2F10)];

        if (k == 0) {
            *(u16 *)(vars + 0x260) |= 8;
        } else {
            *(u16 *)(vars + 0x260) &= ~8;
        }
        ridden_vehicle_set_collision(moby, 0);
        camera_first_person_update(vars + 0x180, c, &m, *(u8 **)(vars + 0x2E0) + 0x250, &m, k, 0, 1.0f);
        ridden_vehicle_set_collision(moby, 1);
        *(f32 *)(vars + 0x2FC) = *(f32 *)(vars + 0x1E0);
        *(f32 *)(vars + 0x2F8) = *(f32 *)(vars + 0x1C0);
        buttons = *(s32 *)(c + 0x1A0) & 0x228;
        if (D_0021E8A4 == 0 && coop_campaign_active == 0) {
            *(f32 *)(vars + 0x324) = *(f32 *)(vars + 0x2F8);
            *(f32 *)(vars + 0x328) = *(f32 *)(vars + 0x2FC);
            *(f32 *)(vars + 0x32C) = *(f32 *)(vars + 0x300);
            *(f32 *)(vars + 0x330) = *(f32 *)(vars + 0x304);
            buttons |= *(s32 *)(c + 0x1A0) & 0x84;
        } else if (gunner == 0) {
            *(f32 *)(vars + 0x324) = *(f32 *)(vars + 0x2F8);
            *(f32 *)(vars + 0x32C) = *(f32 *)(vars + 0x300);
            *(f32 *)(vars + 0x328) = 0.0f;
            *(f32 *)(vars + 0x330) = 0.0f;
        }
    }
    if (gunner != 0) {
        r = walker_seat_aim_update(moby, vars, gunner, vars + 0x324, vars + 0x32C, vars + 0x328, vars + 0x330, 0);
        if (*(s16 *)(gunner + 0x3BA) != 0) {
            return buttons;
        }
        if (*(s32 *)(r + 0x1A0) & 0x28) {
            buttons |= 0x84;
        }
    }
    return buttons;
}
