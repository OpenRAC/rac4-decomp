/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 f0; char _p4[0x20]; s32 f24[3]; s32 f30; } Ent_34;
extern Ent_34 *dme_assemblies;
extern s32 net_clock_elapsed_ms(s32 *, u32 *);
extern s32 dme_heap_free(s32 *);
/* Frees the data of reassembly slots that have had no fragment for 30 seconds. Returns 0. */
s32 dme_expire_assemblies(void) {
    u32 i;
    u32 elapsed_ms;
    if (dme_assemblies == 0) {
        return 0;
    }
    for (i = 0; i < 256; i++) {
        if (dme_assemblies[i].f0 != 0) {
            net_clock_elapsed_ms(dme_assemblies[i].f24, &elapsed_ms);
            if (elapsed_ms > 30000) {
                dme_heap_free(&dme_assemblies[i].f30);
                dme_assemblies[i].f0 = 0;
            }
        }
    }
    return 0;
}
