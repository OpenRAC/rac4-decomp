#include "common.h"
#include "names/levels.h"

extern s64 hero_weapon_is_usable(u8 *p);
extern s32 effect_detach_owner_forward(s32 a0, s32 a1);
void func_0061E468(s32 a0, s32 a1);
s32 func_0061E488(s32 a0);
s32 func_007021F8(s32 a0, void *a1);
f32 func_L00_005BD0D0(f32 a0, f32 a1);
s32 func_L00_006CBA30(void *a0, s32 a1, s32 a2, void *a3);
void func_L00_007021B8(s32 a0, s32 a1, void *a2);

typedef s32 (*VFn)(u8 *);

/* While the hero uses weapon 11 facing a class 0x206B object within 45 degrees, links him to it
   once the trigger conditions hold; otherwise undoes a link made earlier. */
void hero_update_weapon_11_link(u8 *hero)
{
    s64 buf[10];
    s32 player_record;
    s32 input;
    s32 trigger;
    s32 ready;
    s32 linked;
    s32 v1;
    u8 *target;
    u8 *old_target;

    if (hero != 0 && *(s32 *)(hero + 0x2318) == 0xB) {
        player_record = *(s32 *)(hero + 0x26E4);
        target = *(u8 **)(hero + 0x2EC);
        input = func_L00_006CBA30(hero, 0, 1, buf);
        if (target != 0 && *(s16 *)(target + 0xBC) == 0x206B
            && func_L00_005BD0D0(*(f32 *)(hero + 0xB8), *(f32 *)(target + 0xF8)) < 0.7853982f) {
            ready = 0;
            if (((s64 (*)(u8 *, s32))hero_weapon_is_usable)(hero, 0) != 0) {
                ready = *(s32 *)(hero + 0x2310) >= 0x17;
            }
            trigger = 0;
            if (input == 8 || input == 4) {
                trigger = 1;
            }
            linked = func_007021F8(player_record, target);
            if (ready != 0 || trigger != 0) {
                if (linked == 0) {
                    func_L00_007021B8(player_record, *(s32 *)(hero + 0x22F0), target);
                    func_0061E468(((VFn)*(s32 *)(*(s32 *)(hero + 0x14) + 0x4C))(hero), 1);
                    *(u8 **)(hero + 0x2F54) = target;
                }
                *(u8 *)(hero + 0x265A) = 1;
                return;
            }
            if (linked != 0) {
                v1 = *(s32 *)(hero + 0x25CC);
                if (v1 != 0x23) {
                    if (v1 != 0x24) {
                        effect_detach_owner_forward(player_record, target);
                        func_0061E468(((VFn)*(s32 *)(*(s32 *)(hero + 0x14) + 0x4C))(hero), 0);
                    }
                }
            }
        } else {
            old_target = *(u8 **)(hero + 0x2F54);
            if (old_target != 0 && func_007021F8(player_record, old_target) != 0) {
                v1 = *(s32 *)(hero + 0x25CC);
                if (v1 != 0x23) {
                    if (v1 != 0x24) {
                        effect_detach_owner_forward(player_record, *(s32 *)(hero + 0x2F54));
                        func_0061E468(((VFn)*(s32 *)(*(s32 *)(hero + 0x14) + 0x4C))(hero), 0);
                        *(u8 **)(hero + 0x2F54) = 0;
                        return;
                    }
                }
            }
            if (func_0061E488(((VFn)*(s32 *)(*(s32 *)(hero + 0x14) + 0x4C))(hero)) != 0) {
                func_0061E468(((VFn)*(s32 *)(*(s32 *)(hero + 0x14) + 0x4C))(hero), 0);
            }
        }
    }
}
