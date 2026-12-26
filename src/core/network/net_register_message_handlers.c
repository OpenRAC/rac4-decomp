#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_app_message_types_short[];
extern s32 dme_register_app_handler(s32 arg0, s32 arg1);
extern char net_on_message_0[];
extern char net_on_message_1[];
extern char net_on_message_2[];
extern char net_on_message_3[];
extern char net_on_message_4[];
extern char net_on_message_5[];
extern char net_on_message_6[];
extern char net_on_message_7[];
extern char net_on_message_8[];
extern char net_on_message_9[];
extern char net_on_message_10[];
extern char net_on_message_11[];
extern char net_on_message_12[];
extern char net_on_message_13[];
extern char net_on_message_14[];
extern char net_on_message_15[];
extern char net_on_message_16[];
extern char net_on_message_17[];
extern char net_on_message_18[];

/* Registers the 19 callbacks of the table at `net_app_message_types_short` with `dme_register_app_handler`; 1 if any call fails, else the last call's result != 0. */
s32 net_register_message_handlers(void)
{
    char *base;

    base = (char *)net_app_message_types_short;
    if (dme_register_app_handler((s32)base, (s32)net_on_message_0) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x4), (s32)net_on_message_1) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x8), (s32)net_on_message_2) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0xC), (s32)net_on_message_3) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x10), (s32)net_on_message_4) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x14), (s32)net_on_message_5) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x18), (s32)net_on_message_6) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x1C), (s32)net_on_message_7) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x20), (s32)net_on_message_8) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x24), (s32)net_on_message_9) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x28), (s32)net_on_message_10) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x2C), (s32)net_on_message_11) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x30), (s32)net_on_message_12) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x34), (s32)net_on_message_13) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x38), (s32)net_on_message_14) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x3C), (s32)net_on_message_15) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x40), (s32)net_on_message_16) != 0) {
        return 1;
    }
    if (dme_register_app_handler((s32)(base + 0x44), (s32)net_on_message_17) == 0) {
        return dme_register_app_handler((s32)(base + 0x48), (s32)net_on_message_18) != 0;
    }
    return 1;
}
