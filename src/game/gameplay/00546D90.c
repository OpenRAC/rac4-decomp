/* cflags: @divpad -Wa,-mips4 */
#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern Type4 online_session_state;

typedef struct {
    s32 start;
    s32 end;
    s32 item;
    f32 acc;
} Slot005482D8;

extern u8 *hero_list[10];
extern Slot005482D8 D_00355180[];
extern s32 func_0053F550(void *);
extern void hero_heal(void *, f32);
extern s32 weapon_get_max_ammo(void *inventory, s32 item);
extern void weapon_add_ammo(void *inventory, s32 item, s32 n);

/* While a living hero earns hill time, gives him health and part of a weapon's ammo back for
   every whole second. */
void func_00546D90(s32 player) {
    u8 *hero = hero_list[player];
    s32 weapon;
    s32 seconds;
    s32 ammo;
    f32 f;
    f32 a;
    f32 b;

    if (hero == NULL || hero[0x266D] == 0) {
        return;
    }
    weapon = *(s32 *)(hero + 0x2318);
    a = (f32)(s32)(online_session_state.region20.words.f218 - D_00355180[player].start) / 1000.0f;
    b = (f32)(D_00355180[player].end - D_00355180[player].start) / 1000.0f;
    seconds = (s32)a - (s32)b;
    if (weapon != D_00355180[player].item) {
        D_00355180[player].item = weapon;
        D_00355180[player].acc = 0;
    }
    if (seconds <= 0) {
        return;
    }
    if (*(f32 *)(hero + 0x2E20) <= 0.0f) {
        return;
    }
    {
        s32 t = *(s32 *)(hero + 0x25CC);
        if (t == 0x39 || t == 0x68 || t == 0x6A || t == 0x76 || t == 0x7A || t == 0x7B || t == 0x7E
            || t == 0x7F || t == 0x94 || t == 0x99) {
            return;
        }
    }
    if (func_0053F550(hero) != 0) {
        return;
    }
    f = seconds;
    hero_heal(hero, f + f);
    D_00355180[player].acc += weapon_get_max_ammo(*(void **)(hero + 0x26E4), weapon) * 0.05f * f;
    ammo = D_00355180[player].acc;
    if (ammo != 0) {
        weapon_add_ammo(*(void **)(hero + 0x26E4), weapon, ammo);
        D_00355180[player].acc -= ammo;
    }
}
