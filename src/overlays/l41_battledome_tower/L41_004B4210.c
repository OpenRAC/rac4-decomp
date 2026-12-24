#include "common.h"
#include "cpu.h"

typedef struct {
    u8 region_index;
    u8 is_iop;
    s16 id;
    s32 pos;
    s32 iop_end;
    s32 ee_end;
    u32 crc;
} ChecksumRequest;

typedef struct {
    s32 start;
    s32 end;
} ChecksumRegion;

typedef struct {
    s32 w0;
    s16 n1;
    s16 n2;
    s32 total1;
    s32 total2;
    ChecksumRegion r1[50];
    ChecksumRegion r2[50];
} ChecksumRegionLists;

extern ChecksumRequest D_0023AA80[];
extern ChecksumRequest D_0023ABC0[];
extern u8 D_0023AD00[];
extern ChecksumRegionLists D_00390758;
extern u32 D_00390A88[];
s32 D_0021E370 = 0;
s32 D_0021E374 = 0;
s32 D_0021E37C = 0;
s32 D_0021E380 = 0;
s32 D_0021E3A0 = 0;
s32 D_0021E3A4 = 0;
extern void func_0012A270(void *, s32, void *, s32, s32);

/* Continues the CRC in *crc over the words from word up to end, a byte at a time through the
   table `D_00390A88`, and returns the first word not processed. */
static __inline__ u32 *crc_004B4210(u32 *crc, u32 *word, u32 *end) {
    u32 value = *crc;

    for (; word < end; word++) {
        value ^= *word;
        value = (value >> 8) ^ D_00390A88[value & 0xFF];
        value = (value >> 8) ^ D_00390A88[value & 0xFF];
        value = (value >> 8) ^ D_00390A88[value & 0xFF];
        value = (value >> 8) ^ D_00390A88[value & 0xFF];
    }
    *crc = value;
    return word;
}

/* Does one step, at most 0x800 bytes, of the oldest queued checksum request: IOP memory is
   fetched into `D_0023AD00` first, EE memory is read in place. A request over a region list
   moves on to the next region at the end of each one. Records the CPU cycles used and their
   maximum. The second queue is served only when the first is empty. */
void func_L41_004B4210(void) {
    u8 receive_data[0x20];
    u32 start_count;
    s32 elapsed;
    s32 pos;
    s32 chunk_end;
    s32 region_end;
    u32 *next;

    start_count = CpuGetCount();
    if (D_0021E370 != D_0021E374) {
        pos = D_0023AA80[D_0021E370].pos;
        chunk_end = pos + 0x800;
        if (D_0023AA80[D_0021E370].is_iop != 0) {
            if (D_0023AA80[D_0021E370].iop_end >= pos && D_0023AA80[D_0021E370].iop_end < chunk_end) {
                chunk_end = D_0023AA80[D_0021E370].iop_end;
            }
            if (D_0023AA80[D_0021E370].region_index != 0xFF &&
                D_00390758.r1[D_0023AA80[D_0021E370].region_index].end < chunk_end) {
                s32 size;

                size = D_00390758.r1[D_0023AA80[D_0021E370].region_index].end - (pos & ~3);
                func_0012A270(receive_data, pos & ~3, D_0023AD00, (size + 3) & ~3, 0);
                crc_004B4210(&D_0023AA80[D_0021E370].crc, (u32 *)(D_0023AD00 + (D_0023AA80[D_0021E370].pos & ~3)), (u32 *)(D_0023AD00 + size));
                D_0023AA80[D_0021E370].region_index = (D_0023AA80[D_0021E370].region_index + 1) % D_00390758.n1;
                D_0023AA80[D_0021E370].pos = D_00390758.r1[D_0023AA80[D_0021E370].region_index].start;
            } else {
                s32 size;

                size = chunk_end - (D_0023AA80[D_0021E370].pos & ~3);
                func_0012A270(receive_data, D_0023AA80[D_0021E370].pos & ~3, D_0023AD00, (size + 3) & ~3, 0);
                crc_004B4210(&D_0023AA80[D_0021E370].crc, (u32 *)(D_0023AD00 + (D_0023AA80[D_0021E370].pos & 3)), (u32 *)(D_0023AD00 + size));
                D_0023AA80[D_0021E370].pos = chunk_end;
            }
            if (D_0023AA80[D_0021E370].pos == D_0023AA80[D_0021E370].iop_end) {
                D_0021E370 = (D_0021E370 + 1) & 0xF;
            }
        } else {
            if (D_0023AA80[D_0021E370].ee_end >= pos && D_0023AA80[D_0021E370].ee_end < chunk_end) {
                chunk_end = D_0023AA80[D_0021E370].ee_end;
            }
            if (D_0023AA80[D_0021E370].region_index != 0xFF &&
                (region_end = D_00390758.r2[D_0023AA80[D_0021E370].region_index].end) < chunk_end) {
                crc_004B4210(&D_0023AA80[D_0021E370].crc, (u32 *)D_0023AA80[D_0021E370].pos, (u32 *)region_end);
                D_0023AA80[D_0021E370].region_index = (D_0023AA80[D_0021E370].region_index + 1) % D_00390758.n2;
                D_0023AA80[D_0021E370].pos = D_00390758.r2[D_0023AA80[D_0021E370].region_index].start;
            } else {
                next = crc_004B4210(&D_0023AA80[D_0021E370].crc, (u32 *)D_0023AA80[D_0021E370].pos, (u32 *)chunk_end);
                D_0023AA80[D_0021E370].pos = (s32)next;
            }
            if (D_0023AA80[D_0021E370].pos == D_0023AA80[D_0021E370].ee_end) {
                D_0021E370 = (D_0021E370 + 1) & 0xF;
            }
        }
    } else if (D_0021E37C != D_0021E380) {
        s32 pos_2;
        s32 chunk_end_2;
        u32 *next_2;

        pos_2 = D_0023ABC0[D_0021E37C].pos;
        chunk_end_2 = pos_2 + 0x800;
        if (D_0023ABC0[D_0021E37C].ee_end < chunk_end_2) {
            chunk_end_2 = D_0023ABC0[D_0021E37C].ee_end;
        }
        next_2 = crc_004B4210(&D_0023ABC0[D_0021E37C].crc, (u32 *)pos_2, (u32 *)chunk_end_2);
        D_0023ABC0[D_0021E37C].pos = (s32)next_2;
        if (D_0023ABC0[D_0021E37C].pos == D_0023ABC0[D_0021E37C].ee_end) {
            D_0021E37C = (D_0021E37C + 1) & 0xF;
        }
    }
    elapsed = CpuGetCount() - start_count;
    D_0021E3A0 = elapsed;
    if (D_0021E3A4 < elapsed) {
        D_0021E3A4 = elapsed;
    }
}
