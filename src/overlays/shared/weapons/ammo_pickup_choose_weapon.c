/* cflags: -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Hero {
    char pad0[0x25CC];
    s32 state;
    s32 pad25D0;
    s32 f25D4;
    char pad25D8[0x26E4 - 0x25D8];
    s32 weapon_record;
} Hero;

typedef struct Type2 {
    s32 f0;
    s32 f4;
    s32 (*f8)(void);
} Type2;

extern Hero *hero_pointers_view[];
extern s32 *hero_count_ptr;
extern Hero *func_006658C0(s32);
extern Type2 *func_L00_005DEBD0(s32, s32, s32);
extern s32 func_L00_005E60A0(s32);
extern s32 func_L00_006FF6D0(s32, s32);
extern s32 func_L00_006FF700(s32, s32);
extern s32 func_L00_00700708(s32, s32);

static inline s32 func_inl(Hero *p) {
    return p->f25D4 == 0xF || p->state == 0x27 || p->state == 0x28 || p->state == 0x29 ||
           p->state == 0x2A || p->state == 0x3E || p->state == 0x3F;
}

/* Picks which weapon to give ammo for, at random: a weapon some hero owns that is short of ammo,
   else any owned one that takes ammo; weapon 2 is forced when a hero in certain states is short
   of it. Returns 0 when nobody owns such a weapon. */
s32 ammo_pickup_choose_weapon(s32 moby, s32 *weapon_out) {
    s32 force_weapon_2;
    s32 i;
    s32 j;
    s32 total;
    s32 short_count;
    Type2 *obj;
    Hero *q;

    force_weapon_2 = 0;
    q = hero_pointers_view[0];
    for (j = 0; j < 10; j++, q = hero_pointers_view[j]) {
        if (q != 0) {
            u8 ok = func_inl(q);
            if (ok && func_L00_006FF6D0(q->weapon_record, 2) < func_L00_006FF700(q->weapon_record, 2)) {
                force_weapon_2 = 1;
                break;
            }
        }
    }

    short_count = 0;
    total = 0;
    obj = func_L00_005DEBD0(0x2102, 0x11, 0xC);
    for (i = 0; i < *hero_count_ptr; i++) {
        Hero *p = func_006658C0(i);
        if (p == 0) continue;
        for (j = 2; j < 20; j++) {
            s32 n;
            if (j == 10) continue;
            if (j > 10 && j != 15) continue;
            if (obj != 0 && obj->f8() && !func_L00_006FF6D0(p->weapon_record, j)) continue;
            if (!func_L00_00700708(p->weapon_record, j)) continue;
            n = func_L00_006FF700(p->weapon_record, j);
            if (n > 0) {
                total++;
                short_count += func_L00_006FF6D0(p->weapon_record, j) < n;
            }
        }
    }

    if (total == 0) {
        return 0;
    }

    if (short_count != 0) {
        s32 k = func_L00_005E60A0(short_count);
        for (i = 0; k != -1 && i < *hero_count_ptr; i++) {
            Hero *p = func_006658C0(i);
            if (p == 0) continue;
            for (j = 2; j < 20; j++) {
                s32 n;
                if (j == 10) continue;
                if (j > 10 && j != 15) continue;
                n = func_L00_006FF700(p->weapon_record, j);
                if (obj != 0 && obj->f8() && !func_L00_006FF6D0(p->weapon_record, j)) continue;
                if (!func_L00_00700708(p->weapon_record, j)) continue;
                if (n <= 0) continue;
                if (func_L00_006FF6D0(p->weapon_record, j) >= n) continue;
                if (k == 0) {
                    k = -1;
                    *weapon_out = j;
                } else {
                    k--;
                }
            }
        }
    } else {
        s32 k = func_L00_005E60A0(total);
        for (i = 0; k != -1 && i < *hero_count_ptr; i++) {
            Hero *p = func_006658C0(i);
            if (p == 0) continue;
            for (j = 2; j < 20; j++) {
                s32 n;
                if (j == 10) continue;
                if (j > 10 && j != 15) continue;
                n = func_L00_006FF700(p->weapon_record, j);
                if (obj != 0 && obj->f8() && !func_L00_006FF6D0(p->weapon_record, j)) continue;
                if (!func_L00_00700708(p->weapon_record, j)) continue;
                if (n <= 0) continue;
                if (k == 0) {
                    k = -1;
                    *weapon_out = j;
                } else {
                    k--;
                }
            }
        }
    }

    if (force_weapon_2) {
        *weapon_out = 2;
        return 1;
    }
    return 1;
}
