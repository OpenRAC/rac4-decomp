#include "common.h"
#include "names/resident_data.h"
extern void *match_rules;
/* When game settings byte +0xA is set, clears the seven bytes at +0x44 to +0x4A. */
void func_L41_00625FE0(void) {
    void *settings;

    settings = match_rules;
    if ((*(u8 *)((u8 *)(settings) + 0xA)) != 0) {
        (*(s8 *)((u8 *)(settings) + 0x44)) = 0;
        (*(s8 *)((u8 *)((s32)match_rules) + 0x45)) = 0;
        (*(s8 *)((u8 *)((s32)match_rules) + 0x46)) = 0;
        (*(s8 *)((u8 *)((s32)match_rules) + 0x47)) = 0;
        (*(s8 *)((u8 *)((s32)match_rules) + 0x48)) = 0;
        (*(s8 *)((u8 *)((s32)match_rules) + 0x49)) = 0;
        (*(s8 *)((u8 *)((s32)match_rules) + 0x4A)) = 0;
    }
}
