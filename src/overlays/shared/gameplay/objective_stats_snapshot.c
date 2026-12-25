#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct Blob { u8 b[0x2A0]; } Blob;
extern Blob objective_start_stats;
extern Blob objective_start_stats_p2;
/* Copies both players' statistics blocks into the snapshot that objective restrictions are
   checked against. */
void objective_stats_snapshot(Blob *player1_stats, Blob *player2_stats) {
    objective_start_stats = *player1_stats;
    objective_start_stats_p2 = *player2_stats;
}
