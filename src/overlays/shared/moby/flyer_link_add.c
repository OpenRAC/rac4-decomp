#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

extern f32 func_L00_005E6118(f32, f32);
extern u8 flyer_pack_links_short[];

/* Links two objects with a beam: if the pair is not already listed, takes the first free of 100
   entries, adds it to the list and gives it random values. */
void flyer_link_add(u8 *moby, s32 from, s32 to) {
    u8 *vars;
    u8 *link;
    u8 *entry;
    s32 n;

    vars = *(u8 **)(moby + 0xAC);
    link = *(u8 **)(vars + 0x264);
    if (link != 0) {
        while (link != 0) {
            if (*(s32 *)(link + 4) == from && *(s32 *)link == to) {
                return;
            }
            link = *(u8 **)(link + 8);
        }
    }
    entry = flyer_pack_links_short;
    n = 0;
    for (;;) {
        n += 1;
        if (*(s32 *)entry == 0) {
            *(u8 **)(entry + 8) = *(u8 **)(vars + 0x264);
            *(u8 **)(vars + 0x264) = entry;
            *(s32 *)entry = from;
            *(s32 *)(entry + 4) = to;
            *(s32 *)(entry + 0xC) = 0;
            *(f32 *)(entry + 0x10) = func_L00_005E6118(0.0f, 1.0f);
            *(f32 *)(entry + 0x14) = func_L00_005E6118(0.0f, 1.0f);
            break;
        }
        entry += 0x20;
        if (n >= 0x64) {
            break;
        }
    }
}
