#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void blur_buffer_256(s32 arg0, s32 arg1, s32 arg2);
extern s32 screen_capture_buffer_256;
extern s32 screen_region_blur_buffer;
extern s32 screen_region_blur_list_size;
extern s64 screen_region_blur_packet[];

// Fills a packet header in `screen_region_blur_packet`, runs `blur_buffer_256` twice, stores the packet size.
void screen_region_build_blur_list(void) {
    s64 *p;

    screen_region_blur_packet[0] = 0x1000000000000005;
    screen_region_blur_packet[1] = 0xE;
    screen_region_blur_packet[3] = 0x3F;
    screen_region_blur_packet[4] = 0xA0000000A0;
    screen_region_blur_packet[5] = 0x19;
    screen_region_blur_packet[6] = 0x100000000;
    screen_region_blur_packet[7] = 0x4F;
    screen_region_blur_packet[8] = 0x60;
    screen_region_blur_packet[9] = 0x15;
    screen_region_blur_packet[10] = 5;
    screen_region_blur_packet[11] = 9;
    screen_region_blur_packet[2] = 0;
    p = &screen_region_blur_packet[12];
    blur_buffer_256((s32)&p, screen_capture_buffer_256, screen_region_blur_buffer);
    blur_buffer_256((s32)&p, screen_capture_buffer_256, screen_region_blur_buffer);
    screen_region_blur_list_size = (s32)p - (s32)screen_region_blur_packet;
}
