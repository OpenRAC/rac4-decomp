#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct MobyView {
    u8 pad0[0x10];
    u128 position;
    u8 pad20[0x14];
    u16 mode_bits;
    u8 pad36[0x62];
    s32 collision;
    u8 pad9C[0x20];
    s16 class_id;
    u8 padBE[0x32];
    u128 rotation;
} MobyView;

typedef struct SquadMemberVtable {
    void *(*get_vars)(MobyView *);
    u8 pad4[0x10];
    void (*save_to_record)(MobyView *, void *);
} SquadMemberVtable;

typedef struct MemberVars {
    u8 pad0[0x20];
    u8 keeps_moby;
    u8 pad21[3];
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    u8 pad38[0xC];
    u8 saved_bytes[6];
    u8 pad4A[3];
    u8 f4D;
} MemberVars;

typedef struct StoredMoby {
    void *owner;
    u8 f4;
    u8 kept_moby;
    u8 had_collision;
    u8 attached_had_collision;
    u16 mode_bits;
    u16 attached_mode_bits;
    MobyView *moby;
    s16 class_id;
    u8 saved_bytes[6];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    f32 f2C;
    u128 position;
    u128 rotation;
} StoredMoby;

typedef struct MemberAttachment {
    u8 pad0[0x5C];
    MobyView *attached_moby;
} MemberAttachment;

typedef struct Encounter {
    u8 pad0[2];
    u16 stored_count;
    s32 activation_area;
    u8 pad8[0xC8];
    u8 members[0x311];
    u8 state;
} Encounter;

typedef struct Type7 {
    u8 pad0[0x38];
    f32 f38;
} Type7;

extern MemberAttachment *func_00595D00(MobyView *);
extern Type7 *func_005A16E8(MobyView *);
extern s32 moby_list_count(void *);
extern s32 func_L00_005C8CF0(s16);
extern SquadMemberVtable *func_L00_005DEBD0(s32, s32, s32);
extern void func_L00_0066CCE8(MobyView *, s32);
extern StoredMoby *squad_find_free_stored_moby();
extern MobyView *moby_list_get(void *, s32);
extern s32 moby_list_remove(void *, MobyView *);
extern s32 volume_contains_any_player(s32);

// Drains a queue of objects, building a record for each one.
void squad_store_mobys(Encounter *arg0) {
    MobyView *obj;
    SquadMemberVtable *cls;
    StoredMoby *rec;
    MemberVars *info;
    MemberAttachment *other;
    Type7 *ext;
    s32 i;

    if (arg0 != NULL && arg0->activation_area != -1 && moby_list_count(arg0->members) > 0
        && volume_contains_any_player(arg0->activation_area) == 0) {
    while (moby_list_count(arg0->members) != 0) {
        obj = moby_list_get(arg0->members, 0);
        cls = func_L00_005DEBD0(func_L00_005C8CF0(obj->class_id), 0xE, 0x1C);
        rec = squad_find_free_stored_moby();
        if (rec == NULL) {
            return;
        }
        rec->owner = arg0;
        info = cls->get_vars(obj);
        if (info != NULL && info->keeps_moby != 0) {
            rec->moby = obj;
            rec->kept_moby = 1;
            rec->had_collision = obj->collision != 0;
            rec->mode_bits = obj->mode_bits;
            other = func_00595D00(obj);
            if (other != NULL && other->attached_moby != NULL) {
                rec->attached_had_collision = other->attached_moby->collision != 0;
                rec->attached_mode_bits = other->attached_moby->mode_bits;
                other->attached_moby->mode_bits |= 0x41;
                other->attached_moby->mode_bits &= ~0x1000;
                other->attached_moby->collision = 0;
                func_L00_0066CCE8(other->attached_moby, 1);
                other->attached_moby->mode_bits |= 2;
            }
            obj->mode_bits |= 0x41;
            obj->mode_bits &= ~0x1000;
            obj->collision = 0;
            func_L00_0066CCE8(obj, 1);
            obj->mode_bits |= 2;
        } else {
            rec->kept_moby = 0;
            rec->class_id = func_L00_005C8CF0(obj->class_id);
            rec->position = obj->position;
            rec->rotation = obj->rotation;
            if (info != NULL) {
                for (i = 0; i < 6; i++) {
                    rec->saved_bytes[i] = info->saved_bytes[i];
                }
                rec->f18 = info->f24;
                rec->f1C = info->f28;
                rec->f20 = info->f2C;
                rec->f24 = info->f30;
                rec->f28 = info->f34;
                rec->f4 = info->f4D;
            }
            ext = func_005A16E8(obj);
            if (ext != NULL) {
                rec->f2C = ext->f38;
            }
            cls->save_to_record(obj, rec);
        }
        moby_list_remove(arg0->members, obj);
        arg0->stored_count++;
    }
    arg0->state = 2;
    }
}
