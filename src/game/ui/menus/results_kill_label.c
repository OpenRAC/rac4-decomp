#include "common.h"
#include "names/game.h"

extern s32 text_get(s32);

/* Returns the string shown for a kill count kind: maps the kind's text id to another id, with
   the string for -1 as the fallback. */
s32 results_kill_label(s32 kind) {
    s32 label_id;
    s32 label;

    label = text_get(-1);
    switch (kind) {
    case 0x2051: label_id = 0x320C; break;
    case 0x2695: label_id = 0x320D; break;
    case 0x26E0: label_id = 0x320E; break;
    case 0x2473: label_id = -1; break;
    case 0x2130: label_id = 0x3211; break;
    case 0x26CF: label_id = 0x3212; break;
    case 0x26D1: label_id = 0x3213; break;
    case 0x26D4: label_id = 0x3214; break;
    case 0x26D7: label_id = 0x3215; break;
    case 0x246D: label_id = 0x3629; break;
    case 0x20A1: label_id = 0x3216; break;
    case 0x26E1: label_id = 0x3217; break;
    case 0x2468: label_id = 0x362A; break;
    case 0x20F6: label_id = 0x32B9; break;
    case 0x2463: label_id = 0x362B; break;
    case 0x242C: label_id = 0x320F; break;
    case 0x23FF: label_id = 0x3210; break;
    case 0x099C: label_id = 0x32BB; break;
    case 0x243F: label_id = 0x32BD; break;
    case 0x24D3: label_id = 0x32B8; break;
    case 0x2570: label_id = 0x3220; break;
    case 0x20C4: label_id = 0x321F; break;
    case 0x24F9: label_id = 0x32BC; break;
    case 0x2722: label_id = 0x32B7; break;
    case 0x2039: label_id = 0x321D; break;
    case 0x205C: label_id = 0x321E; break;
    case 0x2008: label_id = 0x3219; break;
    case 0x2730: label_id = 0x321B; break;
    case 0x2731:
    default:
        goto out;
    }
    label = text_get(label_id);
out:
    return label;
}
