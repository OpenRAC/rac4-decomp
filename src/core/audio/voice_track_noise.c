#include "common.h"
#include "names/core.h"

/* Updates the noise floor from the frame energy, falling quickly on quiet frames and rising
   slowly otherwise, capped at 5059644. */
void voice_track_noise(u8 *gate, f32 energy) {
    f32 floor = *(f32 *)gate;
    f32 next = floor;
    f32 t;

    if (next < 160000.0f) {
        f32 a = floor * 1.00547f;
        f32 b = floor + 1.125f;
        next = (b <= a) ? a : b;
    } else {
        next = floor * (floor < 500000.0f ? 1.001367f : 1.000684f);
    }
    if (energy < floor) {
        if (*(s8 *)(gate + 0x12) <= 0) {
            f32 u = floor * 0.1f + (energy + 1.0f) * 0.9f;
            next = (u <= next) ? u : next;
        }
        if (energy <= floor * 0.001f) {
            if (energy < 1.0f) {
                t = floor * 0.65f + (energy + 1.0f) * 0.35f;
                next = (t <= next) ? t : next;
            } else {
                t = floor * 0.4f + energy * 0.6f;
                next = (t <= next) ? t : next;
            }
        } else if (energy <= floor * 0.01f) {
            t = floor * 0.3f + energy * 0.7f;
            next = (t <= next) ? t : next;
        } else {
            t = floor * 0.2f + energy * 0.8f;
            next = (t <= next) ? t : next;
        }
    } else if (*(s8 *)(gate + 0x13) == 0) {
        t = floor * 0.75f + energy * 0.25f;
        next = (next <= t) ? t : next;
    }
    if (next > 5059644.0f) {
        next = 5059644.0f;
    }
    if ((s8)gate[0x12] <= 0) {
        gate[0x12] += 1;
    }
    *(f32 *)gate = next;
}
