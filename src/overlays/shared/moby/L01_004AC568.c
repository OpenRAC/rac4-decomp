#include "common.h"
#include "names/levels.h"

typedef struct S_arg0 S_arg0;
typedef struct S_temp_s0 S_temp_s0;
struct S_temp_s0 {
    char _p0[0x280];
    f32 health;
};
struct S_arg0 {
    char _p0[0xAC];
    S_temp_s0 *fAC;
};

void func_005A85F8(void *, s32, s32);
s32 func_L00_005EB750(void *, s32);
void func_L00_005F15B8(void *);
void func_L00_0066D220(s32, s32, void *);
void func_L01_00593D50(void *, f32, f32, f32);
void func_L01_005A1B38(void *);
s32 moby_handle_hit(void *);

/* Per-frame update of a damageable moby: runs its damage step, plays effect 5 if health changed
   but is still above zero, then does the common updates. */
void func_L01_004AC568(S_arg0 *moby) {
    f32 health;
    f32 old_health;
    S_temp_s0 *vars;

    vars = moby->fAC;
    old_health = vars->health;
    moby_handle_hit(moby);
    health = vars->health;
    if ((health > 0.0f) && (health != old_health)) {
        func_L00_0066D220(5, 0, moby);
    }
    func_L01_005A1B38(moby);
    func_L00_005F15B8(moby);
    func_L00_005EB750(moby, 0);
    func_L01_00593D50(moby, 32.0f, -1.0f, 0.0f);
    func_005A85F8(moby, 5, -1);
}
