#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 text_get(s32);

typedef struct {
    u8 pad[0x14];
    s32 text_id;
    u8 pad2[0x8];
} NoticeType;

extern NoticeType notice_types[];

// Conditional lookup in array and function call
s32 squad_notice_get_text(u32 arg0) {
    if (arg0 < 0xD) {
        return text_get(notice_types[arg0].text_id);
    }
    return 0;
}
