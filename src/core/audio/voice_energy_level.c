#include "common.h"
#include "names/core.h"
extern f32 func_00136638(f32 value);
/* Returns a logarithmic level of value plus 1, probably in half-decibel-like units. */
f32 voice_energy_level(f32 energy)
{
    return func_00136638(energy + 1.0f) * 28.33333396911621f;
}
