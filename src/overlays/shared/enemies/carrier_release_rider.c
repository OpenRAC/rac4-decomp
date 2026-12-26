#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x1C - 0x11];
    void *owner;
} RiderSoundInstance;

typedef struct {
    u8 pad0[0x30];
    u8 f30;
    u8 pad31[3];
    u16 mode_bits;
    u8 pad36[0x98 - 0x36];
    s32 f98;
} ReleasedRider;

typedef struct {
    s32 f0;
    s32 layer;
    u8 pad8[0x18 - 8];
} RiderAimJoint;

typedef struct {
    s32 f0;
    s32 layer;
    u8 pad8[0x30 - 8];
} RiderAnimJoint;

typedef struct {
    u8 pad0[0x24];
    s32 entry_count;
    RiderAnimJoint *entries;
    u8 pad2C[4];
} RiderAnimGroup;

typedef struct {
    u8 pad0[8];
    s32 aim_joint_count;
    RiderAimJoint *aim_joints;
    u8 pad10[0x34 - 0x10];
    s32 anim_group_count;
    RiderAnimGroup *anim_groups;
} RiderRigSettings;

typedef struct {
    u8 pad0[0x170];
    ReleasedRider *rider;
    RiderRigSettings *rider_settings;
    s32 f178;
    u8 pad17C[0x1C8 - 0x17C];
    s32 sound_handle;
} CarrierReleaseVars;

extern RiderSoundInstance *func_L00_005BD3C0(s16);
extern void func_L00_0066CCE8(void *, s32);
extern void func_L00_0066CD78(s32);
extern void moby_pool_release(void *);
extern void moby_set_state_level(void *a, s32 b, s32 c);
extern void carrier_release_joint_modifier(void *, void *);

/* Lets go of the rider: stops its sound and effects, shows it again and either revives it in
   state 1 or removes it through state 3. */
void carrier_release_rider(void *moby, CarrierReleaseVars *vars, s32 keep_alive) {
    RiderRigSettings *rider_data;
    ReleasedRider *rider;
    RiderSoundInstance *v;
    RiderAimJoint *p;
    RiderAnimGroup *q;
    RiderAnimJoint *r;
    s32 i;
    s32 j;

    rider_data = vars->rider_settings;
    rider = vars->rider;
    v = func_L00_005BD3C0(*(s16 *)&vars->sound_handle);
    if (v != 0 && rider == v->owner && v->f10 != 0) {
        func_L00_0066CD78(vars->sound_handle);
        vars->sound_handle = -1;
    }
    carrier_release_joint_modifier(vars->rider, (u8 *)vars + 0xCE0);
    if (rider_data->aim_joint_count != 0) {
        p = rider_data->aim_joints;
        for (i = 0; i < rider_data->aim_joint_count; i++) {
            carrier_release_joint_modifier(vars->rider, (u8 *)vars + (p->layer * 0x80 + 0x1E0));
            p++;
        }
    }
    if (rider_data->anim_group_count != 0) {
        q = rider_data->anim_groups;
        for (j = 0; j < rider_data->anim_group_count; j++) {
            if (q->entry_count != 0) {
                r = q->entries;
                for (i = 0; i < q->entry_count; i++) {
                    carrier_release_joint_modifier(vars->rider, (u8 *)vars + (r->layer * 0x80 + 0x1E0));
                    r++;
                }
            }
            q++;
        }
    }
    vars->rider->mode_bits |= 0x41;
    vars->rider->mode_bits &= 0xEFFF;
    vars->rider->f98 = 0;
    func_L00_0066CCE8(vars->rider, 1);
    vars->rider->f98 = 0;
    if (keep_alive != 0) {
        moby_set_state_level(vars->rider, 1, -1);
        vars->rider->mode_bits |= 2;
        moby_pool_release(vars->rider);
    } else {
        vars->rider->f30 = 0xFF;
        moby_set_state_level(vars->rider, 3, -1);
    }
    vars->rider_settings = 0;
    vars->rider = 0;
    vars->f178 = 0;
}
