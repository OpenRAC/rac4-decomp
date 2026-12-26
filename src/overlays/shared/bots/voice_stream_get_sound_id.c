#include "common.h"
#include "names/levels.h"

void *func_L00_00600760(s32);

/* Looks up a record from the second argument and, when both it and the output pointer exist,
   writes the record's third halfword out. Returns 1 on success, else 0. */
s32 voice_stream_get_sound_id(s32 unused0, s32 key, s32 *out) {
    s32 result = 0;
    u16 *entry = func_L00_00600760(key);
    if (entry != NULL && out != NULL) {
        result = 1;
        *out = entry[2];
    }
    return result;
}
