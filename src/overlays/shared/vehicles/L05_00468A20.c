/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    Moby *f10;
} Link;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    Link *f24;
    u8 pad28[0x98 - 0x28];
    Moby *f98;
};

typedef struct {
    u8 pad0[0x230];
    Moby *targets[12];
    u8 pad260[6];
    u8 f266;
    u8 f267;
    u8 pad268[0x18];
    vu0_q f280;
} Shooter;

typedef struct Hero Hero;

extern s32 D_0021E694;
extern Moby *func_L01_0068E5D8(Hero *, vu0_q *, vu0_q *, s32, Moby **, f32, f32, f32, f32, f32);
extern s32 func_L05_00467D58(Moby *, Shooter *, Moby *);
extern s32 func_00453568(void *);
extern s32 sound_play_moby(s32, s32, Moby *);

/* Find the target of the moby's shot among the shooter's targets and start the shot's effect when it is due. */
Moby *func_L05_00468A20(Moby *moby, Shooter *shooter, vu0_q velocity, Hero *hero, s32 ready, s32 atMoby) {
    Moby *list[16];
    vu0_q point;
    Moby *found;
    s32 total;
    s32 count;
    s32 i;
    s32 j;

    total = D_0021E694 == 1 ? 6 : 12;
    count = 0;
    for (i = 0; i < total; i++) {
        Moby *target = shooter->targets[i];

        if (target != 0) {
            for (j = 0; j < count; j++) {
                if (list[j] == target) break;
            }
            if (j >= count) {
                list[count++] = target;
                target->f98 = 0;
            }
        }
    }
    list[count] = 0;
    if (atMoby) {
        point = moby->f10;
    } else {
        vu0_q offset = shooter->f280;

        point = vu0_add_xyz(moby->f10, offset);
    }
    moby->f98 = 0;
    found = func_L01_0068E5D8(hero, &point, &velocity, 0, list, 0.08726646f, 0.17453292f, 70.0f, 0.6981317f, 0.2617994f);
    for (j = 0; j < count; j++) {
        Moby *target = list[j];

        target->f98 = target->f24->f10;
    }
    if (found == 0) {
        found = func_L01_0068E5D8(hero, &point, &velocity, 0, 0, 0.08726646f, 0.17453292f, 70.0f, 0.6981317f, 0.2617994f);
    }
    moby->f98 = moby->f24->f10;
    func_00453568(&shooter->f267);
    if (func_00453568(&shooter->f266) && ready && func_L05_00467D58(moby, shooter, found)) {
        shooter->f266 = 4;
        shooter->f267 = 0xF;
        sound_play_moby(9, 0, moby);
    }
    return found;
}
