#include "common.h"
#include "names/game.h"

/* Callback for a voice whose request number still matches: stores the result as its handle,
   clears the voice when the result is 0 and drops the pending request. */
void sound_voice_start_callback(s32 handle, s64 user_data) {
    char *voice;

    voice = (char *) ((user_data << 0x20) >> 0x20);
    if (voice != NULL && (unsigned char)voice[0x13] == *(unsigned short *)(voice + 0x5A)) {
        *(s32 *)voice = handle;
        if (handle == 0) {
            *(s32 *)(voice + 0x1C) = 0;
            *(s32 *)(voice + 0x40) = 0;
            voice[0x10] = 0;
        }
        voice[0x13] = 0;
    }
}
