#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_L01_00568380(void);
s32 station_dialog_answer = -1;

/* Stores the value in `station_dialog_answer` and calls func_L01_00568380. */
void mission_station_store_dialog_answer(s32 value) {
    station_dialog_answer = value;
    func_L01_00568380();
}

/* Stores the value in `station_dialog_answer` and calls func_L01_00568380; the same code as
   `mission_station_store_dialog_answer`. */
void mission_station_store_followup_answer(s32 value) {
    station_dialog_answer = value;
    func_L01_00568380();
}
