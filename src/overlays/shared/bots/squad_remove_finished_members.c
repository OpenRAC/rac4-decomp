#include "common.h"
#include "names/levels.h"

typedef struct Moby {
    char pad0[0x18];
    f32 f18;
    char pad1C[0x28 - 0x1C];
    s32 next_moby;
    char pad2C[0x34 - 0x2C];
    u16 mode_flags;
    char pad36[0xBC - 0x36];
    s16 class_id;
} Moby;

typedef struct SquadMemberVtable {
    void *(*get_vars)(Moby *);
    char pad4[0x14 - 0x4];
    void (*f14)(Moby *, void *);
} SquadMemberVtable;

typedef struct Type3 {
    char pad0[0x18];
    Moby *held_moby;
} Type3;

typedef struct SquadMemberLink {
    void *owner_squad;
    s32 spawn_link;
    char pad8[0xC - 0x8];
    Type3 *fC;
} SquadMemberLink;

typedef struct Squad {
    char pad0[0xD0];
    Moby *members[16];
    s32 member_count;
} Squad;

extern s32 func_L00_005C8CF0(s16);
extern SquadMemberLink *func_L00_005C8EB8(Moby *);
extern SquadMemberVtable *func_L00_005DEBD0(s32, s32, s32);
extern s32 func_L00_005E6560(Moby *);
extern void func_L00_005E6720(Moby *);
extern f32 *func_L00_005EAC30(Moby *);
extern void moby_list_remove(Moby **, Moby *);
extern void spawn_link_release_order(s32, Moby *);
extern Moby *D_00222D38;

/* Goes through the squad's members, updating the flag at +0x4C of their class hook records and
   calling their class hooks, and removes finished ones from the member list and from their
   owners. */
void squad_remove_finished_members(Squad *squad) {
    char buf[0x50];
    s32 i;
    SquadMemberLink *s2;
    SquadMemberVtable *s1;
    u8 *a0;
    s32 s4;
    Moby *e;
    f32 *fp;

    for (i = 0; i < squad->member_count; i++) {
        s2 = func_L00_005C8EB8(squad->members[i]);
        if (squad->members[i] == 0) {
            continue;
        }
        s1 = func_L00_005DEBD0(func_L00_005C8CF0(squad->members[i]->class_id), 0xE, 0x1C);
        a0 = 0;
        if (s1 != 0 && s1->get_vars != 0) {
            a0 = s1->get_vars(squad->members[i]);
        }
        s4 = 0;
        if (a0 != 0 && a0[0x4C] != 0) {
            s4 = 1;
            if (squad->members[i]->next_moby != 0 || squad->members[i] == D_00222D38 || squad->members[i]->f18 <= 0.0f) {
                a0[0x4C] = 0;
            }
        }
        if (s4 == 0) {
            e = squad->members[i];
            if (e->next_moby == 0 && e != D_00222D38 && !(e->mode_flags & 2)
                && func_L00_005E6560(e) == 0 && s1 != 0 && s1->f14 != 0) {
                fp = func_L00_005EAC30(squad->members[i]);
                if (fp != 0 && *fp <= 0.0f) {
                    func_L00_005E6720(squad->members[i]);
                    s1->f14(squad->members[i], buf);
                }
            }
        }
        if (func_L00_005E6560(squad->members[i]) == 0 || s4 != 0) {
            if (s2 == 0) {
                goto remove;
            }
            if (s2->owner_squad != 0) {
                continue;
            }
        }
        if (s2 != 0) {
            if (s2->fC != 0 && s2->fC->held_moby == squad->members[i]) {
                s2->fC->held_moby = 0;
            }
            if (s2->owner_squad == squad && s2->spawn_link != 0) {
                spawn_link_release_order(s2->spawn_link, squad->members[i]);
            }
        }
    remove:
        moby_list_remove(squad->members, squad->members[i]);
        i--;
    }
}
