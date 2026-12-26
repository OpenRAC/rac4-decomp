#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 weather_opening_indices[];
s32 weather_opening_camera_index = 0;

// Return whether the `weather_opening_indices` entry for index equals `weather_opening_camera_index`.
s32 weather_opening_order_matches(s32 index) {
    return (weather_opening_indices[index] ^ weather_opening_camera_index) == 0;
}
