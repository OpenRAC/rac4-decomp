#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/level_41.h"
#include "names/levels.h"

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
    s16 iop_region_count;
    s16 ee_region_count;
    s32 total1;
    s32 total2;
    ChecksumRegion iop_regions[50];
    ChecksumRegion ee_regions[50];
} ChecksumRegionLists;

extern ChecksumRequest checksum_request_queue[];
extern ChecksumRequest checksum_second_request_queue[];
extern u8 checksum_iop_buffer[];
extern ChecksumRegionLists checksum_region_lists;
extern u32 checksum_crc_table[];
s32 checksum_queue_read_index = 0;
s32 checksum_queue_write_index = 0;
s32 checksum_second_queue_read_index = 0;
s32 checksum_second_queue_write_index = 0;
s32 checksum_step_last_cycles = 0;
s32 checksum_step_max_cycles = 0;
extern void sif_rpc_get_other_data(void *, s32, void *, s32, s32);

/* Continues the CRC in *crc over the words from word up to end, a byte at a time through the
   table `checksum_crc_table`, and returns the first word not processed. */
static __inline__ u32 *crc_004B4210(u32 *crc, u32 *word, u32 *end) {
    u32 value = *crc;

    for (; word < end; word++) {
        value ^= *word;
        value = (value >> 8) ^ checksum_crc_table[value & 0xFF];
        value = (value >> 8) ^ checksum_crc_table[value & 0xFF];
        value = (value >> 8) ^ checksum_crc_table[value & 0xFF];
        value = (value >> 8) ^ checksum_crc_table[value & 0xFF];
    }
    *crc = value;
    return word;
}

/* Does one step, at most 0x800 bytes, of the oldest queued checksum request: IOP memory is
   fetched into `checksum_iop_buffer` first, EE memory is read in place. A request over a region list
   moves on to the next region at the end of each one. Records the CPU cycles used and their
   maximum. The second queue is served only when the first is empty. */
void checksum_queue_step(void) {
    u8 receive_data[0x20];
    u32 start_count;
    s32 elapsed;
    s32 pos;
    s32 chunk_end;
    s32 region_end;
    u32 *next;

    start_count = CpuGetCount();
    if (checksum_queue_read_index != checksum_queue_write_index) {
        pos = checksum_request_queue[checksum_queue_read_index].pos;
        chunk_end = pos + 0x800;
        if (checksum_request_queue[checksum_queue_read_index].is_iop != 0) {
            if (checksum_request_queue[checksum_queue_read_index].iop_end >= pos && checksum_request_queue[checksum_queue_read_index].iop_end < chunk_end) {
                chunk_end = checksum_request_queue[checksum_queue_read_index].iop_end;
            }
            if (checksum_request_queue[checksum_queue_read_index].region_index != 0xFF &&
                checksum_region_lists.iop_regions[checksum_request_queue[checksum_queue_read_index].region_index].end < chunk_end) {
                s32 size;

                size = checksum_region_lists.iop_regions[checksum_request_queue[checksum_queue_read_index].region_index].end - (pos & ~3);
                sif_rpc_get_other_data(receive_data, pos & ~3, checksum_iop_buffer, (size + 3) & ~3, 0);
                crc_004B4210(&checksum_request_queue[checksum_queue_read_index].crc, (u32 *)(checksum_iop_buffer + (checksum_request_queue[checksum_queue_read_index].pos & ~3)), (u32 *)(checksum_iop_buffer + size));
                checksum_request_queue[checksum_queue_read_index].region_index = (checksum_request_queue[checksum_queue_read_index].region_index + 1) % checksum_region_lists.iop_region_count;
                checksum_request_queue[checksum_queue_read_index].pos = checksum_region_lists.iop_regions[checksum_request_queue[checksum_queue_read_index].region_index].start;
            } else {
                s32 size;

                size = chunk_end - (checksum_request_queue[checksum_queue_read_index].pos & ~3);
                sif_rpc_get_other_data(receive_data, checksum_request_queue[checksum_queue_read_index].pos & ~3, checksum_iop_buffer, (size + 3) & ~3, 0);
                crc_004B4210(&checksum_request_queue[checksum_queue_read_index].crc, (u32 *)(checksum_iop_buffer + (checksum_request_queue[checksum_queue_read_index].pos & 3)), (u32 *)(checksum_iop_buffer + size));
                checksum_request_queue[checksum_queue_read_index].pos = chunk_end;
            }
            if (checksum_request_queue[checksum_queue_read_index].pos == checksum_request_queue[checksum_queue_read_index].iop_end) {
                checksum_queue_read_index = (checksum_queue_read_index + 1) & 0xF;
            }
        } else {
            if (checksum_request_queue[checksum_queue_read_index].ee_end >= pos && checksum_request_queue[checksum_queue_read_index].ee_end < chunk_end) {
                chunk_end = checksum_request_queue[checksum_queue_read_index].ee_end;
            }
            if (checksum_request_queue[checksum_queue_read_index].region_index != 0xFF &&
                (region_end = checksum_region_lists.ee_regions[checksum_request_queue[checksum_queue_read_index].region_index].end) < chunk_end) {
                crc_004B4210(&checksum_request_queue[checksum_queue_read_index].crc, (u32 *)checksum_request_queue[checksum_queue_read_index].pos, (u32 *)region_end);
                checksum_request_queue[checksum_queue_read_index].region_index = (checksum_request_queue[checksum_queue_read_index].region_index + 1) % checksum_region_lists.ee_region_count;
                checksum_request_queue[checksum_queue_read_index].pos = checksum_region_lists.ee_regions[checksum_request_queue[checksum_queue_read_index].region_index].start;
            } else {
                next = crc_004B4210(&checksum_request_queue[checksum_queue_read_index].crc, (u32 *)checksum_request_queue[checksum_queue_read_index].pos, (u32 *)chunk_end);
                checksum_request_queue[checksum_queue_read_index].pos = (s32)next;
            }
            if (checksum_request_queue[checksum_queue_read_index].pos == checksum_request_queue[checksum_queue_read_index].ee_end) {
                checksum_queue_read_index = (checksum_queue_read_index + 1) & 0xF;
            }
        }
    } else if (checksum_second_queue_read_index != checksum_second_queue_write_index) {
        s32 pos_2;
        s32 chunk_end_2;
        u32 *next_2;

        pos_2 = checksum_second_request_queue[checksum_second_queue_read_index].pos;
        chunk_end_2 = pos_2 + 0x800;
        if (checksum_second_request_queue[checksum_second_queue_read_index].ee_end < chunk_end_2) {
            chunk_end_2 = checksum_second_request_queue[checksum_second_queue_read_index].ee_end;
        }
        next_2 = crc_004B4210(&checksum_second_request_queue[checksum_second_queue_read_index].crc, (u32 *)pos_2, (u32 *)chunk_end_2);
        checksum_second_request_queue[checksum_second_queue_read_index].pos = (s32)next_2;
        if (checksum_second_request_queue[checksum_second_queue_read_index].pos == checksum_second_request_queue[checksum_second_queue_read_index].ee_end) {
            checksum_second_queue_read_index = (checksum_second_queue_read_index + 1) & 0xF;
        }
    }
    elapsed = CpuGetCount() - start_count;
    checksum_step_last_cycles = elapsed;
    if (checksum_step_max_cycles < elapsed) {
        checksum_step_max_cycles = elapsed;
    }
}
