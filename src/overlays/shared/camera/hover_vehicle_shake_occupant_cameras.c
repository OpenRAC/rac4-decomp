/* cflags: -O2 -G8 */
#include "common.h"
#include "names/level_04.h"
#include "names/levels.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Hero *);
} HeroVtable;

struct Hero {
    u8 pad0[0x14];
    HeroVtable *vtable;
    u8 pad18[0x266D - 0x18];
    u8 is_local;
    u8 pad266E[0x2F00 - 0x266E];
    s32 f2F00;
};

typedef struct {
    u8 pad0[0x2B8];
    Hero *f2B8;
    Hero *f2BC;
} HoverVehicleSeats;

typedef struct {
    u8 pad0[0x2D0];
    HoverVehicleSeats *seats;
} HoverVehicleVars;

typedef struct {
    u8 pad0[0xAC];
    HoverVehicleVars *fAC;
} Moby;

typedef struct {
    u8 pad0[0x20];
    f32 shake_amplitude;
    u8 pad24[4];
    s32 shake_frames;
    s32 shake_elapsed;
    f32 f30;
    u8 pad34[4];
    s32 f38;
    u8 pad3C[4];
    f32 f40;
    u8 pad44[4];
    s32 f48;
    u8 pad4C[0x470 - 0x4C];
} PlayerCameraRecord;

extern PlayerCameraRecord view_cameras[];
s32 func_004E6970(s32, s32);
void func_005D7268(s32, s32, Moby *);

/* For each of the vehicle's two occupants that has the byte at +0x266D set, probably a local
   player, starts a short shake of that player's camera, then triggers a sound or effect on the
   moby. */
void hover_vehicle_shake_occupant_cameras(Moby *moby) {
    HoverVehicleVars *pvars = moby->fAC;
    s32 view = -1;
    Hero *occupant = pvars->seats->f2B8;
    if (occupant != NULL && occupant->is_local != 0) {
        s32 idx = occupant->vtable->f4C(occupant);
        PlayerCameraRecord *p;
        func_004E6970(0x12, occupant->f2F00);
        p = &view_cameras[idx];
        p->shake_amplitude = 0.3f;
        p->f30 = 0.1f;
        p->f40 = 0.01f;
        p->shake_frames = 0x18;
        p->f38 = 0x18;
        p->f48 = 0x18;
        p->shake_elapsed = 0;
    }
    occupant = pvars->seats->f2BC;
    if (occupant != NULL && occupant->is_local != 0) {
        func_004E6970(0x12, occupant->f2F00);
        view = occupant->vtable->f4C(occupant);
    }
    if (view >= 0) {
        PlayerCameraRecord *p = &view_cameras[view];
        p->shake_amplitude = 0.3f;
        p->f30 = 0.1f;
        p->f40 = 0.01f;
        p->shake_frames = 0x18;
        p->f38 = 0x18;
        p->f48 = 0x18;
        p->shake_elapsed = 0;
    }
    func_005D7268(2, 0, moby);
}
