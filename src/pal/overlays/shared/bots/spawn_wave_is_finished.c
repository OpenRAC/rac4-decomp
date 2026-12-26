/* cflags: -O1 */
#include "vu0.h"
#include "names/pal/levels.h"

/* Returns 1 once the wave is finished: it has been started, the remaining count at +0x19C is not
   positive, all required bits are done and, when nothing is required, its end actions have run. */
s32 spawn_wave_is_finished(u8 *wave) {
    s32 result;
        s32 done_bits;
        s32 required_bits;
        s32 matching;

        if (!wave) {
            return 0;
        }
        result = 0;
        if (*(s32 *)(wave + 0x19C) > 0) goto done;
        done_bits = *(s32 *)(wave + 0x178);
        required_bits = *(s32 *)(wave + 0x174);
        matching = done_bits & required_bits;
        if (matching != required_bits) goto done;
        if (!matching && !wave[0x1DB]) goto done;
        if (wave[0x1DC]) {
            s32 active = 1;
            result = active;
        }
    done:
        return result;
}
