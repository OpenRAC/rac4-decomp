# Near misses

Best attempts at functions that do not match yet. They are not built; see
[docs/contributing/nonmatching.md](../docs/contributing/nonmatching.md). The index combines generated entries with curated PAL entries.

| Function | Directory | Size | What differs |
|---|---|---|---|
| [`func_00461570`](game/func_00461570.c) | game | 0 | BYTES 0/284, exact only with inline asm (plzcw), which matched C may not use |
| [`func_00461690`](game/func_00461690.c) | game | 0 | BYTES 0/176, exact only with inline asm (plzcw and blezl/sub abs), which matched C may not use |
| [`func_00461740`](game/func_00461740.c) | game | 0 | BYTES 0/588, exact only with inline asm (plzcw), which matched C may not use |
| [`func_00461EA0`](game/func_00461EA0.c) | game | 0 | BYTES 0/476, exact only with inline asm (plzcw), which matched C may not use |
| [`func_004F7420`](game/func_004F7420.c) | game | 928 | BYTES 0/924, exact only with inline asm (plzcw), which matched C may not use |
| [`func_01ECC1C0`](net/func_01ECC1C0.c) | net | 296 | BYTES 1/296 |
| [`func_01EB5EA0`](net/func_01EB5EA0.c) | net | 268 | BYTES 1/268 |
| [`func_01EA70F8`](net/func_01EA70F8.c) | net | 208 | BYTES 1/208 |
| [`func_L00_00769F08`](l00_multiplayer_menu/func_L00_00769F08.c) | l00_multiplayer_menu | 960 | BYTES 5/956. Use the retail copy and allocation callees. The compiler puts source-address setup in the call delay slot where retail stores a flag byte. |
| [`func_L00_0076A2C8`](l00_multiplayer_menu/func_L00_0076A2C8.c) | l00_multiplayer_menu | 912 | BYTES 5/908 (2 words differ). Use the retail copy and allocation callees. The call delay slot still forms the source address instead of clearing a flag byte. |
| [`func_L00_0053F170`](l00_multiplayer_menu/func_L00_0053F170.c) | l00_multiplayer_menu | 1984 | BYTES 12/1980 |
| [`func_001492B8`](core/func_001492B8.c) | core | 164 | BYTES 1/164 |
| [`func_0053D1D0`](game/func_0053D1D0.c) | game | 640 | Masked match, 636 bytes. Main NTSC-U relocations pass. Frontbin and level copies need bindings, and the tracked func_00496E78 wrapper has a conflicting prototype. |
| [`func_0049D9D8`](game/func_0049D9D8.c) | game | 320 | BYTES 2/316 |
| [`func_00163A28`](core/func_00163A28.c) | core | 152 | BYTES 1/152 |
| [`func_01EE74F0`](net/func_01EE74F0.c) | net | 304 | BYTES 2/304 |
| [`func_01EB37A8`](net/func_01EB37A8.c) | net | 144 | BYTES 1/144 |
| [`func_01ECA098`](net/func_01ECA098.c) | net | 136 | BYTES 1/136 |
| [`func_00152BC8`](core/func_00152BC8.c) | core | 244 | Masked match, 244 bytes. NTSC-U relocations pass. PAL still needs D_001A4148 mapped to 0x001A41C8; reconcile the adjacent D_0016F8DC declarations. |
| [`func_01EB3628`](net/func_01EB3628.c) | net | 116 | BYTES 1/116 |
| [`func_L00_0053F930`](l00_multiplayer_menu/func_L00_0053F930.c) | l00_multiplayer_menu | 2004 | BYTES 18/2004 |
| [`func_L00_0076F770`](l00_multiplayer_menu/func_L00_0076F770.c) | l00_multiplayer_menu | 208 | BYTES 2/204 |
| [`func_004BA620`](game/func_004BA620.c) | game | 184 | BYTES 2/184 |
| [`func_01F09FFC`](net/func_01F09FFC.c) | net | 176 | BYTES 2/176 |
| [`func_L00_0053BFF8`](l00_multiplayer_menu/func_L00_0053BFF8.c) | l00_multiplayer_menu | 616 | BYTES 7/616 |
| [`func_004A68D8`](game/func_004A68D8.c) | game | 464 | BYTES 6/464 |
| [`func_L00_00715B30`](l00_multiplayer_menu/func_L00_00715B30.c) | l00_multiplayer_menu | 1160 | BYTES 15/1160 |
| [`func_L00_0068AC58`](shared/func_L00_0068AC58.c) | shared | 688 | BYTES 9/684 |
| [`func_L41_0040F218`](shared/func_L41_0040F218.c) | shared | 376 | BYTES 5/376. Use the resident callee whose copy is at 0x005006D0 in Level 41. The mode-3 arm still starts from a different register and uses movz rather than movn. |
| [`func_01ECFE78`](net/func_01ECFE78.c) | net | 148 | Masked match, 148 bytes. NTSC-U relocations pass. PAL still needs D_00167F3C mapped to 0x00167FBC; the tracked caller also has a void callback declaration. |
| [`func_004934F8`](game/func_004934F8.c) | game | 288 | BYTES 4/288 (2 words differ). The prologue now agrees; the two FP stores at +0xE0 and +0xE4 remain in the opposite order. |
| [`func_00147BA8`](core/func_00147BA8.c) | core | 132 | BYTES 2/132 |
| [`func_0051AE28`](game/func_0051AE28.c) | game | 200 | BYTES 3/196 |
| [`func_004BF658`](game/func_004BF658.c) | game | 192 | BYTES 3/188 |
| [`func_004BF718`](game/func_004BF718.c) | game | 192 | BYTES 3/188 |
| [`func_01F0A0AC`](net/func_01F0A0AC.c) | net | 124 | BYTES 2/124 |
| [`func_004F9680`](game/func_004F9680.c) | game | 232 | BYTES 4/228 |
| [`func_004B41F8`](game/func_004B41F8.c) | game | 336 | BYTES 6/332 |
| [`func_01EA2750`](net/func_01EA2750.c) | net | 216 | BYTES 4/216 |
| [`func_01ED9820`](net/func_01ED9820.c) | net | 316 | BYTES 6/316 |
| [`func_004F6960`](game/func_004F6960.c) | game | 384 | BYTES 8/380. Put the measured flags on the first line so check_func.py uses them; four save and four restore slot offsets remain reversed. |
| [`func_L00_00515E08`](l00_multiplayer_menu/func_L00_00515E08.c) | l00_multiplayer_menu | 376 | BYTES 8/376 |
| [`func_0015E098`](core/func_0015E098.c) | core | 92 | BYTES 2/92 |
| [`func_004B5138`](game/func_004B5138.c) | game | 280 | BYTES 6/276 |
| [`func_004D5678`](game/func_004D5678.c) | game | 320 | BYTES 7/320 |
| [`func_004F6AF0`](game/func_004F6AF0.c) | game | 536 | BYTES 12/536 |
| [`func_01EB87A0`](net/func_01EB87A0.c) | net | 356 | BYTES 8/356 |
| [`func_L00_0053C490`](l00_multiplayer_menu/func_L00_0053C490.c) | l00_multiplayer_menu | 712 | BYTES 16/712 |
| [`func_004C6DD0`](game/func_004C6DD0.c) | game | 752 | BYTES 17/752 |
| [`func_004AB220`](game/func_004AB220.c) | game | 488 | BYTES 11/484 |
| [`func_01F0BCC8`](net/func_01F0BCC8.c) | net | 260 | BYTES 6/260 |
| [`func_L00_0053A138`](l00_multiplayer_menu/func_L00_0053A138.c) | l00_multiplayer_menu | 736 | BYTES 17/736 |
| [`func_005133C8`](game/func_005133C8.c) | game | 416 | BYTES 10/412 |
| [`func_004ED688`](game/func_004ED688.c) | game | 288 | BYTES 7/288 |
| [`func_01EBC2E8`](net/func_01EBC2E8.c) | net | 364 | BYTES 9/364 |
| [`func_0012E4A8`](core/func_0012E4A8.c) | core | 160 | BYTES 4/160 |
| [`func_004BD128`](game/func_004BD128.c) | game | 736 | BYTES 19/732 |
| [`func_0050CAC0`](game/func_0050CAC0.c) | game | 472 | BYTES 13/468 |
| [`func_00547380`](game/func_00547380.c) | game | 752 | BYTES 21/752 |
| [`func_L00_00535680`](l00_multiplayer_menu/func_L00_00535680.c) | l00_multiplayer_menu | 428 | BYTES 12/428 |
| [`func_L01_00568C08`](shared/func_L01_00568C08.c) | shared | 432 | BYTES 12/428 |
| [`func_L00_005472D0`](l00_multiplayer_menu/func_L00_005472D0.c) | l00_multiplayer_menu | 556 | BYTES 16/556 |
| [`func_L00_007412D0`](l00_multiplayer_menu/func_L00_007412D0.c) | l00_multiplayer_menu | 1032 | BYTES 30/1028 (retail's size, 30 differing bytes; the prologue is exact â€” the |
| [`func_0048A7C8`](game/func_0048A7C8.c) | game | 232 | BYTES 7/232 |
| [`func_004B2AD8`](game/func_004B2AD8.c) | game | 256 | BYTES 8/252 |
| [`func_01ECE8F8`](net/func_01ECE8F8.c) | net | 300 | BYTES 10/300 |
| [`func_004B2520`](game/func_004B2520.c) | game | 240 | BYTES 8/236 |
| [`func_005165F8`](game/func_005165F8.c) | game | 744 | BYTES 26/744 |
| [`func_L41_003E3060`](shared/func_L41_003E3060.c) | shared | 432 | BYTES 15/428 |
| [`func_0012E3F0`](core/func_0012E3F0.c) | core | 112 | BYTES 4/112 |
| [`func_0051AFD8`](game/func_0051AFD8.c) | game | 336 | BYTES 12/336 |
| [`func_00522118`](game/func_00522118.c) | game | 616 | BYTES 22/616 |
| [`func_L01_0044A0F0`](shared/func_L01_0044A0F0.c) | shared | 144 | BYTES 5/140 |
| [`func_004D4E80`](game/func_004D4E80.c) | game | 832 | BYTES 30/828 |
| [`func_00510EE0`](game/func_00510EE0.c) | game | 216 | BYTES 8/216 |
| [`func_L00_0072EC88`](l00_multiplayer_menu/func_L00_0072EC88.c) | l00_multiplayer_menu | 312 | BYTES 12/308 |
| [`func_L01_00432D58`](shared/func_L01_00432D58.c) | shared | 528 | BYTES 21/524 |
| [`func_0013C2E8`](core/func_0013C2E8.c) | core | 292 | BYTES 12/292 |
| [`func_L01_004414B0`](shared/func_L01_004414B0.c) | shared | 216 | BYTES 9/216 |
| [`func_01ED1C78`](net/func_01ED1C78.c) | net | 284 | BYTES 12/284 |
| [`func_L00_00596268`](shared/func_L00_00596268.c) | shared | 144 | BYTES 6/140. Bind the call to the resident function's Level 00 copy. The compiler puts the decrement in the branch-likely delay slot rather than at the join. |
| [`func_004B0A00`](game/func_004B0A00.c) | game | 232 | BYTES 10/232 |
| [`func_01EA3348`](net/func_01EA3348.c) | net | 116 | BYTES 5/116 |
| [`func_01EA6EC0`](net/func_01EA6EC0.c) | net | 272 | BYTES 12/272 |
| [`func_01ECEEC8`](net/func_01ECEEC8.c) | net | 180 | BYTES 8/180 |
| [`func_L00_007105E0`](l00_multiplayer_menu/func_L00_007105E0.c) | l00_multiplayer_menu | 200 | BYTES 9/196 |
| [`func_L00_00766300`](l00_multiplayer_menu/func_L00_00766300.c) | l00_multiplayer_menu | 200 | BYTES 9/196 |
| [`func_00547AC8`](game/func_00547AC8.c) | game | 64 | BYTES 3/64 |
| [`func_004F5700`](game/func_004F5700.c) | game | 360 | BYTES 17/360 |
| [`func_L41_0061C668`](shared/func_L41_0061C668.c) | shared | 152 | BYTES 7/148. Bind both lookups to the resident function's Level 41 copy. The branch target and boolean-result copies still differ. |
| [`func_004D0038`](game/func_004D0038.c) | game | 232 | BYTES 11/232 |
| [`func_L00_006AA1F0`](shared/func_L00_006AA1F0.c) | shared | 272 | BYTES 13/272 |
| [`func_01EE3D48`](net/func_01EE3D48.c) | net | 104 | BYTES 5/104 |
| [`func_004B9330`](game/func_004B9330.c) | game | 128 | BYTES 6/124 |
| [`func_004BDDF8`](game/func_004BDDF8.c) | game | 624 | BYTES 30/620 |
| [`func_004B1F38`](game/func_004B1F38.c) | game | 512 | BYTES 25/508 |
| [`func_L00_00528178`](l00_multiplayer_menu/func_L00_00528178.c) | l00_multiplayer_menu | 464 | BYTES 23/464 |
| [`func_00137058`](core/func_00137058.c) | core | 160 | BYTES 8/160 |
| [`func_0047EB98`](game/func_0047EB98.c) | game | 24 | BYTES 1/20 - the OR operand order (regmove tie); delay slot fixed by -fno-delayed-branch |
| [`func_004DC200`](game/func_004DC200.c) | game | 200 | BYTES 10/200 |
| [`func_01F05F30`](net/func_01F05F30.c) | net | 188 | BYTES 10/188 |
| [`func_00548280`](game/func_00548280.c) | game | 280 | BYTES 15/276 |
| [`func_L01_0047F050`](shared/func_L01_0047F050.c) | shared | 128 | BYTES 7/128 |
| [`func_00146570`](core/func_00146570.c) | core | 200 | BYTES 11/200 |
| [`func_L41_00446500`](shared/func_L41_00446500.c) | shared | 840 | BYTES 46/836 |
| [`func_004AEE80`](game/func_004AEE80.c) | game | 744 | BYTES 41/744 |
| [`func_0015E718`](core/func_0015E718.c) | core | 144 | BYTES 8/144 |
| [`func_L00_0068A9B8`](shared/func_L00_0068A9B8.c) | shared | 664 | BYTES 37/664 |
| [`func_004D2D30`](game/func_004D2D30.c) | game | 712 | BYTES 40/712 |
| [`func_01EC6650`](net/func_01EC6650.c) | net | 212 | BYTES 12/212 |
| [`func_0046EAC8`](game/func_0046EAC8.c) | game | 264 | BYTES 15/260 |
| [`func_L00_00775778`](l00_multiplayer_menu/func_L00_00775778.c) | l00_multiplayer_menu | 240 | BYTES 14/240 |
| [`func_004CCDC0`](game/func_004CCDC0.c) | game | 176 | BYTES 11/176 |
| [`func_01EBF9D0`](net/func_01EBF9D0.c) | net | 128 | BYTES 8/128 |
| [`func_01EEDF50`](net/func_01EEDF50.c) | net | 144 | BYTES 9/144 |
| [`func_L00_006EE740`](shared/func_L00_006EE740.c) | shared | 48 | BYTES 3/48 |
| [`func_L01_0049A8F0`](shared/func_L01_0049A8F0.c) | shared | 208 | BYTES 13/208 |
| [`func_01EC3028`](net/func_01EC3028.c) | net | 412 | BYTES 26/412 |
| [`func_01EF73F0`](net/func_01EF73F0.c) | net | 156 | BYTES 10/156 |
| [`func_004B65D8`](game/func_004B65D8.c) | game | 360 | BYTES 23/356 |
| [`func_L00_00670708`](shared/func_L00_00670708.c) | shared | 112 | BYTES 7/108 (3 words differ) |
| [`func_004A90E8`](game/func_004A90E8.c) | game | 432 | BYTES 28/428 |
| [`func_01F0639C`](net/func_01F0639C.c) | net | 120 | BYTES 8/120 |
| [`func_001521D0`](core/func_001521D0.c) | core | 372 | BYTES 25/372 |
| [`func_004C3140`](game/func_004C3140.c) | game | 104 | BYTES 7/104 |
| [`func_L00_00528670`](l00_multiplayer_menu/func_L00_00528670.c) | l00_multiplayer_menu | 416 | BYTES 28/416 |
| [`func_01F04538`](net/func_01F04538.c) | net | 176 | BYTES 12/176 |
| [`func_0011C568`](core/func_0011C568.c) | core | 116 | BYTES 8/116 |
| [`func_L00_005AB468`](shared/func_L00_005AB468.c) | shared | 232 | BYTES 16/232 |
| [`func_004F6750`](game/func_004F6750.c) | game | 496 | BYTES 35/496 |
| [`func_01F0443C`](net/func_01F0443C.c) | net | 184 | BYTES 13/184 |
| [`func_L41_004447E8`](shared/func_L41_004447E8.c) | shared | 168 | BYTES 12/168 |
| [`func_L41_0043A718`](shared/func_L41_0043A718.c) | shared | 320 | BYTES 23/320 |
| [`func_L00_0071C498`](l00_multiplayer_menu/func_L00_0071C498.c) | l00_multiplayer_menu | 472 | BYTES 34/472 |
| [`func_L00_0051F4B0`](l00_multiplayer_menu/func_L00_0051F4B0.c) | l00_multiplayer_menu | 148 | BYTES 11/148 |
| [`func_L00_006ED020`](shared/func_L00_006ED020.c) | shared | 200 | BYTES 15/200 |
| [`func_00526090`](game/func_00526090.c) | game | 848 | BYTES 64/848 |
| [`func_01EFED44`](net/func_01EFED44.c) | net | 132 | BYTES 10/132 |
| [`func_01EFEE4C`](net/func_01EFEE4C.c) | net | 132 | BYTES 10/132 |
| [`func_01EFEF40`](net/func_01EFEF40.c) | net | 132 | BYTES 10/132 |
| [`func_01EFF048`](net/func_01EFF048.c) | net | 132 | BYTES 10/132 |
| [`func_0047B6A8`](game/func_0047B6A8.c) | game | 320 | BYTES 24/316 |
| [`func_004D7BC0`](game/func_004D7BC0.c) | game | 384 | BYTES 30/384 |
| [`func_L00_005C5428`](shared/func_L00_005C5428.c) | shared | 128 | BYTES 10/128 |
| [`func_L00_00538DE0`](l00_multiplayer_menu/func_L00_00538DE0.c) | l00_multiplayer_menu | 292 | BYTES 23/292 |
| [`func_01EE1690`](net/func_01EE1690.c) | net | 200 | BYTES 16/200 |
| [`func_0050D130`](game/func_0050D130.c) | game | 336 | BYTES 27/332 |
| [`func_01E9C4A0`](net/func_01E9C4A0.c) | net | 380 | BYTES 31/380 |
| [`func_01ED6218`](net/func_01ED6218.c) | net | 60 | BYTES 5/60 |
| [`func_L01_003CF4F0`](shared/func_L01_003CF4F0.c) | shared | 144 | BYTES 12/144 |
| [`func_L10_004DCB98`](shared/func_L10_004DCB98.c) | shared | 192 | BYTES 16/192 |
| [`func_L01_004330A8`](shared/func_L01_004330A8.c) | shared | 528 | BYTES 45/524 |
| [`func_004B8B20`](game/func_004B8B20.c) | game | 104 | BYTES 9/104 |
| [`func_L05_004F24B0`](shared/func_L05_004F24B0.c) | shared | 104 | BYTES 9/104 |
| [`func_01E9A590`](net/func_01E9A590.c) | net | 136 | BYTES 12/136 |
| [`func_01EE676C`](net/func_01EE676C.c) | net | 112 | BYTES 10/112 |
| [`func_01EDB108`](net/func_01EDB108.c) | net | 144 | BYTES 13/144 |
| [`func_01ED5FE8`](net/func_01ED5FE8.c) | net | 176 | BYTES 16/176 |
| [`func_0048A9A8`](game/func_0048A9A8.c) | game | 80 | BYTES 7/76 |
| [`func_01ED5D68`](net/func_01ED5D68.c) | net | 104 | BYTES 10/104 |
| [`func_004996D8`](game/func_004996D8.c) | game | 184 | BYTES 18/184 |
| [`func_0015F018`](core/func_0015F018.c) | core | 80 | BYTES 8/80 |
| [`func_0049A694`](game/func_0049A694.c) | game | 20 | BYTES 2/20 |
| [`func_L13_004DCC70`](shared/func_L13_004DCC70.c) | shared | 168 | BYTES 17/168 |
| [`func_005061D8`](game/func_005061D8.c) | game | 384 | BYTES 39/384 |
| [`func_L00_005FED90`](shared/func_L00_005FED90.c) | shared | 88 | BYTES 9/88 |
| [`func_001480B0`](core/func_001480B0.c) | core | 68 | BYTES 7/68 |
| [`func_01EF4E64`](net/func_01EF4E64.c) | net | 76 | BYTES 8/76 |
| [`func_004BF4F0`](game/func_004BF4F0.c) | game | 360 | BYTES 38/360 |
| [`func_01EFA2C8`](net/func_01EFA2C8.c) | net | 160 | BYTES 17/160 |
| [`func_00406D60`](game/func_00406D60.c) | game | 536 | BYTES 57/536 |
| [`func_00147D88`](core/func_00147D88.c) | core | 84 | BYTES 9/84 |
| [`func_004C34D8`](game/func_004C34D8.c) | game | 712 | BYTES 77/712 |
| [`func_0012E918`](core/func_0012E918.c) | core | 92 | BYTES 10/92 |
| [`func_004CB0F0`](game/func_004CB0F0.c) | game | 88 | BYTES 10/88 |
| [`func_L00_0075CC38`](l00_multiplayer_menu/func_L00_0075CC38.c) | l00_multiplayer_menu | 176 | BYTES 20/176 |
| [`func_L00_006F5E28`](shared/func_L00_006F5E28.c) | shared | 472 | BYTES 56/472 |
| [`func_00499320`](game/func_00499320.c) | game | 176 | BYTES 21/176 |
| [`func_L01_004D7008`](shared/func_L01_004D7008.c) | shared | 328 | BYTES 39/324 |
| [`func_L00_0072A178`](l00_multiplayer_menu/func_L00_0072A178.c) | l00_multiplayer_menu | 1968 | BYTES 244/1964 |
| [`func_0046DB78`](game/func_0046DB78.c) | game | 8 | BYTES 1/8 |
| [`func_004766F0`](game/func_004766F0.c) | game | 8 | BYTES 1/8 |
| [`func_004766F8`](game/func_004766F8.c) | game | 8 | BYTES 1/8 |
| [`func_004A8CB0`](game/func_004A8CB0.c) | game | 8 | BYTES 1/8 |
| [`func_L01_00591730`](shared/func_L01_00591730.c) | shared | 112 | BYTES 14/108 |
| [`func_L00_0067FB70`](shared/func_L00_0067FB70.c) | shared | 512 | BYTES 67/508 |
| [`func_001370F8`](core/func_001370F8.c) | core | 128 | BYTES 17/128 |
| [`func_001614C0`](core/func_001614C0.c) | core | 104 | BYTES 14/104 |
| [`func_L01_00494FF0`](shared/func_L01_00494FF0.c) | shared | 96 | BYTES 13/96 |
| [`func_L01_004EF298`](shared/func_L01_004EF298.c) | shared | 496 | BYTES 68/496. Both 68 (p33) and 85 (p18) need -fno-thread-jumps, which |
| [`func_004DCCB8`](game/func_004DCCB8.c) | game | 472 | BYTES 65/472 |
| [`func_01EF5938`](net/func_01EF5938.c) | net | 116 | BYTES 16/116 |
| [`func_L01_004C45A0`](shared/func_L01_004C45A0.c) | shared | 120 | BYTES 16/116 |
| [`func_L00_00705188`](shared/func_L00_00705188.c) | shared | 104 | BYTES 14/100 |
| [`func_01EEBC70`](net/func_01EEBC70.c) | net | 192 | BYTES 27/192 |
| [`func_01EA73A8`](net/func_01EA73A8.c) | net | 76 | BYTES 11/76 |
| [`func_01EF6D7C`](net/func_01EF6D7C.c) | net | 152 | BYTES 22/152 |
| [`func_0049A218`](game/func_0049A218.c) | game | 136 | BYTES 20/136 |
| [`func_01EABC10`](net/func_01EABC10.c) | net | 88 | BYTES 13/88 |
| [`func_00122020`](core/func_00122020.c) | core | 108 | BYTES 16/108 |
| [`func_01EE1550`](net/func_01EE1550.c) | net | 128 | BYTES 19/128 |
| [`func_004DF0F8`](game/func_004DF0F8.c) | game | 448 | BYTES 67/448 |
| [`func_01EFB098`](net/func_01EFB098.c) | net | 144 | BYTES 22/144 |
| [`func_01F087F8`](net/func_01F087F8.c) | net | 144 | BYTES 22/144 |
| [`func_01EBCFD8`](net/func_01EBCFD8.c) | net | 140 | BYTES 21/136 |
| [`func_L41_0044C720`](shared/func_L41_0044C720.c) | shared | 272 | BYTES 42/272 |
| [`func_L01_005AC9D0`](shared/func_L01_005AC9D0.c) | shared | 280 | BYTES 44/280 |
| [`func_01ED8278`](net/func_01ED8278.c) | net | 184 | BYTES 30/184 |
| [`func_L01_004EFF68`](shared/func_L01_004EFF68.c) | shared | 120 | BYTES 19/116 |
| [`func_004954E0`](game/func_004954E0.c) | game | 56 | BYTES 8/48 |
| [`func_01EFEB30`](net/func_01EFEB30.c) | net | 120 | BYTES 20/120; GCC hoists D_0019DA58 into $s4, retail recomputes per iteration |
| [`func_L01_00569478`](shared/func_L01_00569478.c) | shared | 1128 | BYTES 191/1128 (retail's size, 191 differing bytes; permuter output-256-2, re-checked with tools/try_func.py) |
| [`func_L01_006B3FE8`](shared/func_L01_006B3FE8.c) | shared | 144 | BYTES 24/140 |
| [`func_L01_0054D320`](shared/func_L01_0054D320.c) | shared | 128 | BYTES 22/128 |
| [`func_01EFB300`](net/func_01EFB300.c) | net | 140 | BYTES 25/140 |
| [`func_L00_0071BEB8`](l00_multiplayer_menu/func_L00_0071BEB8.c) | l00_multiplayer_menu | 328 | BYTES 59/328 (24 words differ) |
| [`func_L00_0051C9C8`](l00_multiplayer_menu/func_L00_0051C9C8.c) | l00_multiplayer_menu | 192 | BYTES 35/192 (@ee29, first at retail size; was SIZE 176/192) |
| [`func_L01_005BAEC0`](shared/func_L01_005BAEC0.c) | shared | 168 | BYTES 30/164 |
| [`func_01EE7A88`](net/func_01EE7A88.c) | net | 240 | BYTES 44/240 |
| [`func_L41_004463A8`](shared/func_L41_004463A8.c) | shared | 112 | BYTES 21/112 |
| [`func_L01_0045BA88`](shared/func_L01_0045BA88.c) | shared | 168 | BYTES 32/168 |
| [`func_L00_006F7E18`](shared/func_L00_006F7E18.c) | shared | 1440 | BYTES 276/1440 |
| [`func_01EBA498`](net/func_01EBA498.c) | net | 312 | BYTES 60/312 |
| [`func_00128310`](core/func_00128310.c) | core | 56 | BYTES 11/56 (@ee29, MMIO SIO poll; excluded by policy) |
| [`func_0014A150`](core/func_0014A150.c) | core | 132 | BYTES 26/132 |
| [`func_L00_005E0ED0`](shared/func_L00_005E0ED0.c) | shared | 136 | BYTES 26/132 |
| [`func_0048EC08`](game/func_0048EC08.c) | game | 80 | BYTES 15/76; mask-before-store folds to the wrong slots |
| [`func_00476F88`](game/func_00476F88.c) | game | 408 | BYTES 82/408 |
| [`func_01ED0BE0`](net/func_01ED0BE0.c) | net | 108 | BYTES 22/108 |
| [`func_L00_00516FC0`](l00_multiplayer_menu/func_L00_00516FC0.c) | l00_multiplayer_menu | 200 | BYTES 40/196 |
| [`func_01EE5BD0`](net/func_01EE5BD0.c) | net | 288 | BYTES 59/288 |
| [`func_L00_007321E0`](l00_multiplayer_menu/func_L00_007321E0.c) | l00_multiplayer_menu | 112 | BYTES 23/108 |
| [`func_01EF2588`](net/func_01EF2588.c) | net | 144 | BYTES 31/144 (permuter --legal 900 s; best body) |
| [`func_00161168`](core/func_00161168.c) | core | 208 | BYTES 45/208 |
| [`func_01EB5B88`](net/func_01EB5B88.c) | net | 60 | BYTES 13/60 |
| [`func_L01_003CEBA0`](shared/func_L01_003CEBA0.c) | shared | 200 | BYTES 44/200 |
| [`func_01EC90E0`](net/func_01EC90E0.c) | net | 344 | BYTES 76/344 |
| [`func_L01_004CFEC8`](shared/func_L01_004CFEC8.c) | shared | 144 | BYTES 31/140 |
| [`func_01EF2A3C`](net/func_01EF2A3C.c) | net | 228 | BYTES 53/228 |
| [`func_004F2268`](game/func_004F2268.c) | game | 88 | BYTES 21/88 |
| [`func_01EFAFCC`](net/func_01EFAFCC.c) | net | 204 | BYTES 51/204 |
| [`func_L05_004C2008`](shared/func_L05_004C2008.c) | shared | 40 | BYTES 10/36 |
| [`func_01ED8338`](net/func_01ED8338.c) | net | 160 | BYTES 45/160 |
| [`func_L01_0048B600`](shared/func_L01_0048B600.c) | shared | 72 | BYTES 21/72 |
| [`func_L00_0051C548`](l00_multiplayer_menu/func_L00_0051C548.c) | l00_multiplayer_menu | 248 | BYTES 73/248 |
| [`func_00153AF0`](core/func_00153AF0.c) | core | 320 | BYTES 96/320 |
| [`func_01EB5540`](net/func_01EB5540.c) | net | 124 | BYTES 38/124 (@ee32-030210, was 51/124) |
| [`func_L00_00513458`](l00_multiplayer_menu/func_L00_00513458.c) | l00_multiplayer_menu | 88 | BYTES 27/88 |
| [`func_L00_00703320`](shared/func_L00_00703320.c) | shared | 168 | BYTES 52/168 |
| [`func_00155FE0`](core/func_00155FE0.c) | core | 316 | BYTES 100/316 |
| [`func_01EADF8C`](net/func_01EADF8C.c) | net | 48 | BYTES 14/44 |
| [`func_L00_0052ACF0`](l00_multiplayer_menu/func_L00_0052ACF0.c) | l00_multiplayer_menu | 252 | BYTES 83/252 |
| [`func_01EAB6A8`](net/func_01EAB6A8.c) | net | 88 | BYTES 29/88 |
| [`func_L00_00739248`](l00_multiplayer_menu/func_L00_00739248.c) | l00_multiplayer_menu | 160 | BYTES 57/160 |
| [`func_01EA8CA0`](net/func_01EA8CA0.c) | net | 80 | BYTES 29/80 |
| [`func_01ECE588`](net/func_01ECE588.c) | net | 240 | BYTES 89/240 |
| [`func_01EA4F68`](net/func_01EA4F68.c) | net | 340 | BYTES 128/340 |
| [`func_01F06034`](net/func_01F06034.c) | net | 192 | BYTES 74/192 |
| [`func_L01_005888C0`](shared/func_L01_005888C0.c) | shared | 56 | BYTES 22/56; mask coalesces to dying $a0, index stuck in $a2 |
| [`func_L01_00443C98`](shared/func_L01_00443C98.c) | shared | 152 | BYTES 61/152 |
| [`func_L00_00702ED0`](shared/func_L00_00702ED0.c) | shared | 144 | BYTES 59/144 |
| [`func_L00_005CF440`](shared/func_L00_005CF440.c) | shared | 92 | BYTES 35/84 |
| [`func_L00_0070EC08`](l00_multiplayer_menu/func_L00_0070EC08.c) | l00_multiplayer_menu | 160 | BYTES 67/160 |
| [`func_01EF9D10`](net/func_01EF9D10.c) | net | 200 | BYTES 88/200 |
| [`func_01ED6120`](net/func_01ED6120.c) | net | 244 | BYTES 111/244 |
| [`func_L00_00709AC8`](l00_multiplayer_menu/func_L00_00709AC8.c) | l00_multiplayer_menu | 336 | BYTES 153/336 |
| [`func_004B8928`](game/func_004B8928.c) | game | 184 | BYTES 89/184 |
| [`func_L01_005A0CE8`](shared/func_L01_005A0CE8.c) | shared | 16 | BYTES 6/12 |
| [`func_0050E438`](game/func_0050E438.c) | game | 56 | BYTES 27/52 |
| [`func_01ECFB68`](net/func_01ECFB68.c) | net | 112 | BYTES 59/112 (@ee32-030210, was 85/108) |
| [`func_01EB5C40`](net/func_01EB5C40.c) | net | 332 | BYTES 175/332 |
| [`func_0046D600`](game/func_0046D600.c) | game | 104 | BYTES 53/100 |
| [`func_00163290`](core/func_00163290.c) | core | 112 | BYTES 60/112 |
| [`func_01EAA708`](net/func_01EAA708.c) | net | 172 | BYTES 94/172 |
| [`func_004700C8`](game/func_004700C8.c) | game | 40 | BYTES 22/40 (@ee296 -O3 -G8) |
| [`func_01EB9880`](net/func_01EB9880.c) | net | 152 | BYTES 84/152 |
| [`func_001633D0`](core/func_001633D0.c) | core | 56 | BYTES 31/56 |
| [`func_001623A8`](core/func_001623A8.c) | core | 408 | BYTES 231/408 |
| [`func_L10_004D5430`](shared/func_L10_004D5430.c) | shared | 104 | BYTES 57/100 |
| [`func_004EA6D0`](game/func_004EA6D0.c) | game | 192 | BYTES 112/192 |
| [`func_01EA37F0`](net/func_01EA37F0.c) | net | 372 | BYTES 218/372 |
| [`func_00522928`](game/func_00522928.c) | game | 120 | BYTES 71/120 |
| [`func_L02_00405428`](shared/func_L02_00405428.c) | shared | 128 | BYTES 76/128 |
| [`func_01ED9C08`](net/func_01ED9C08.c) | net | 88 | BYTES 53/88 |
| [`func_01EFA964`](net/func_01EFA964.c) | net | 200 | BYTES 120/196 |
| [`func_01EA6D70`](net/func_01EA6D70.c) | net | 164 | BYTES 101/164 |
| [`func_01EFC994`](net/func_01EFC994.c) | net | 128 | BYTES 79/128 (@ee32-030926, first at retail size; was SIZE 124/128) |
| [`func_01EACF60`](net/func_01EACF60.c) | net | 80 | BYTES 50/80 |
| [`func_01EBA5D0`](net/func_01EBA5D0.c) | net | 176 | BYTES 111/176 |
| [`func_01F0682C`](net/func_01F0682C.c) | net | 348 | BYTES 223/348 |
| [`func_L01_00592CD0`](shared/func_L01_00592CD0.c) | shared | 32 | BYTES 21/32 |
| [`func_L00_00520AB4`](l00_multiplayer_menu/func_L00_00520AB4.c) | l00_multiplayer_menu | 92 | BYTES 61/92 |
| [`func_01EFEBA8`](net/func_01EFEBA8.c) | net | 412 | BYTES 277/412 |
| [`func_01EFA604`](net/func_01EFA604.c) | net | 400 | BYTES 281/400 |
| [`func_0011A41C`](core/func_0011A41C.c) | core | 252 | BYTES 179/252 |
| [`func_01EBCB40`](net/func_01EBCB40.c) | net | 224 | BYTES 161/224 |
| [`func_01EAE2C0`](net/func_01EAE2C0.c) | net | 160 | BYTES 123/160 |
| [`func_00128430`](core/func_00128430.c) | core | 144 | BYTES 115/144 |
| [`func_01F072C8`](net/func_01F072C8.c) | net | 56 | BYTES 48/52 |
| [`func_0011E858`](core/func_0011E858.c) | core | 240 | SIZE ours 228 / retail 240 |
| [`func_001270C0`](core/func_001270C0.c) | core | 164 | SIZE ours 152 / disc 164: retail's two sync instructions need inline asm |
| [`func_00127E70`](core/func_00127E70.c) | core | 404 | SIZE ours 392 / retail 404 |
| [`func_00128250`](core/func_00128250.c) | core | 188 | SIZE ours 192 / retail 188 |
| [`func_0012D4E8`](core/func_0012D4E8.c) | core | 64 | SIZE ours 56 / retail 64 |
| [`func_0012E370`](core/func_0012E370.c) | core | 124 | SIZE ours 160 / retail 124 (@ee29, MMIO EE timer; excluded by policy) |
| [`func_0012EB98`](core/func_0012EB98.c) | core | 168 | SIZE ours 160 / retail 168 |
| [`func_00137178`](core/func_00137178.c) | core | 84 | SIZE ours 64 / retail 84, a call-ABI wall: retail saves $gp (daddu $s0,$gp), loads D_1AD5CC into $gp for the jalr and restores it. No C construct emits that sequence, so the body cannot reach retail's extent |
| [`func_00138048`](core/func_00138048.c) | core | 184 | EXACT only with volatile, which matched C forbids; without it SIZE ours 180 / retail 184 |
| [`func_0013EEB0`](core/func_0013EEB0.c) | core | 140 | SIZE ours 132 / disc 140 |
| [`func_0013EF40`](core/func_0013EF40.c) | core | 148 | SIZE ours 144 / disc 148 |
| [`func_0014A0B8`](core/func_0014A0B8.c) | core | 108 | not recorded |
| [`func_00154F70`](core/func_00154F70.c) | core | 200 | SIZE ours 204 / retail 200 |
| [`func_001550F8`](core/func_001550F8.c) | core | 360 | SIZE ours 372 / retail 360 |
| [`func_001559E0`](core/func_001559E0.c) | core | 36 | SIZE 60/36 (tail-call form; tools/try_func.py func_001559E0 build/try/func_001559E0/p1.c --diff) |
| [`func_001593C8`](core/func_001593C8.c) | core | 188 | EXACT only with volatile, which matched C forbids; without it SIZE ours 184 / retail 188 |
| [`func_00159570`](core/func_00159570.c) | core | 56 | SIZE ours 44 / retail 56 |
| [`func_00159D00`](core/func_00159D00.c) | core | 220 | EXACT |
| [`func_00161BA0`](core/func_00161BA0.c) | core | 204 | SIZE ours 212 / retail 204 |
| [`func_00162540`](core/func_00162540.c) | core | 344 | SIZE ours 360 / retail 344 |
| [`func_0046A360`](game/func_0046A360.c) | game | 432 | EXACT bytes, but the {2,3,4,5} initialiser constant gcc emits lands at 0x21F1B0 instead of retail's D_0021F1B8 (audit_relocs mismatch) |
| [`func_00477B90`](game/func_00477B90.c) | game | 136 | SIZE ours 144 / retail 136 |
| [`func_00487FA0`](game/func_00487FA0.c) | game | 2064 | SIZE ours 2112 / retail 2064 -- but this is the best SHAPE the function has |
| [`func_00498730`](game/func_00498730.c) | game | 352 | EXACT bytes, but its 3 calls to libgcc fptoui (0x131850, emitted for the float-to-u32 cast) are unresolved by tools/audit_relocs.py; land once the audit maps libgcc names |
| [`func_0049A3A8`](game/func_0049A3A8.c) | game | 56 | SIZE ours 52 / retail 56; sq/lq $ra where retail has sd/ld, sltu into $v1 not $v0 |
| [`func_0049E048`](game/func_0049E048.c) | game | 248 | SIZE ours 236 / retail 248 |
| [`func_004AB120`](game/func_004AB120.c) | game | 72 | SIZE ours 68 / retail 72 |
| [`func_004B89E0`](game/func_004B89E0.c) | game | 200 | SIZE ours 204 / retail 200 |
| [`func_004BCAE0`](game/func_004BCAE0.c) | game | 176 | SIZE ours 180 / retail 176 |
| [`func_004C6070`](game/func_004C6070.c) | game | 328 | SIZE ours 300 / retail 328 |
| [`func_004C8388`](game/func_004C8388.c) | game | 8 | not recorded |
| [`func_004C8B60`](game/func_004C8B60.c) | game | 272 | SIZE ours 264 / retail 272 |
| [`func_004D7EE0`](game/func_004D7EE0.c) | game | 376 | SIZE ours 368 / retail 376 |
| [`func_004E7450`](game/func_004E7450.c) | game | 208 | SIZE ours 148 / disc 208 |
| [`func_004E80F8`](game/func_004E80F8.c) | game | 112 | SIZE ours 104 / disc 112 |
| [`func_004F4E88`](game/func_004F4E88.c) | game | 232 | SIZE ours 292 / retail 232 |
| [`func_004F8B60`](game/func_004F8B60.c) | game | 664 | SIZE ours 580 / retail 664 |
| [`func_00527458`](game/func_00527458.c) | game | 40 | SIZE ours 8 / retail 40 |
| [`func_01E9AB50`](net/func_01E9AB50.c) | net | 348 | SIZE ours 352 / retail 348 |
| [`func_01E9DA90`](net/func_01E9DA90.c) | net | 332 | SIZE ours 324 / retail 332 |
| [`func_01EA0368`](net/func_01EA0368.c) | net | 296 | SIZE ours 288 / retail 296 |
| [`func_01EA6C60`](net/func_01EA6C60.c) | net | 156 | SIZE ours 160 / retail 156 |
| [`func_01EAE460`](net/func_01EAE460.c) | net | 136 | SIZE ours 140 / retail 136 |
| [`func_01EAE4F0`](net/func_01EAE4F0.c) | net | 136 | SIZE ours 140 / retail 136 |
| [`func_01EB2C50`](net/func_01EB2C50.c) | net | 92 | SIZE ours 72 / retail 92 |
| [`func_01EB62B8`](net/func_01EB62B8.c) | net | 336 | SIZE ours 332 / retail 336 |
| [`func_01EB83D8`](net/func_01EB83D8.c) | net | 172 | SIZE ours 156 / retail 172 |
| [`func_01EBB030`](net/func_01EBB030.c) | net | 172 | SIZE ours 164 / retail 172 |
| [`func_01EBD718`](net/func_01EBD718.c) | net | 52 | SIZE ours 40 / retail 52 |
| [`func_01EBF978`](net/func_01EBF978.c) | net | 88 | SIZE ours 64 / retail 88 |
| [`func_01EC6150`](net/func_01EC6150.c) | net | 160 | SIZE ours 148 / retail 160 |
| [`func_01ECCE40`](net/func_01ECCE40.c) | net | 136 | SIZE ours 144 / retail 136 |
| [`func_01ED4038`](net/func_01ED4038.c) | net | 420 | SIZE ours 380 / retail 420 |
| [`func_01ED5778`](net/func_01ED5778.c) | net | 232 | SIZE ours 216 / retail 232 |
| [`func_01ED5A90`](net/func_01ED5A90.c) | net | 144 | SIZE ours 152 / retail 144 |
| [`func_01ED8528`](net/func_01ED8528.c) | net | 96 | SIZE ours 108 / retail 96 |
| [`func_01EE73DC`](net/func_01EE73DC.c) | net | 276 | SIZE ours 288 / retail 276 |
| [`func_01EF2244`](net/func_01EF2244.c) | net | 280 | SIZE ours 296 / retail 280 |
| [`func_01EF76A4`](net/func_01EF76A4.c) | net | 396 | SIZE ours 392 / retail 396 |
| [`func_01EFA064`](net/func_01EFA064.c) | net | 180 | SIZE ours 176 / retail 180 |
| [`func_01EFC598`](net/func_01EFC598.c) | net | 188 | SIZE ours 192 / retail 188 (the FP-compare nop; unreachable with every shipped cc1) |
| [`func_01EFD0E4`](net/func_01EFD0E4.c) | net | 200 | SIZE ours 204 / retail 200 |
| [`func_01EFF0CC`](net/func_01EFF0CC.c) | net | 384 | SIZE ours 404 / retail 384 |
| [`func_01F01F00`](net/func_01F01F00.c) | net | 196 | SIZE ours 200 / retail 196   (standalone) |
| [`func_01F02FB0`](net/func_01F02FB0.c) | net | 188 | SIZE ours 184 / retail 188 |
| [`func_01F0435C`](net/func_01F0435C.c) | net | 224 | SIZE ours 220 / retail 224 |
| [`func_01F04BF0`](net/func_01F04BF0.c) | net | 60 | SIZE ours 56 / retail 60 |
| [`func_01F04C40`](net/func_01F04C40.c) | net | 52 | SIZE ours 48 / retail 52 |
| [`func_01F066D4`](net/func_01F066D4.c) | net | 264 | SIZE ours 252 / retail 264 |
| [`func_01F073AC`](net/func_01F073AC.c) | net | 172 | SIZE ours 164 / retail 172 |
| [`func_L00_00516990`](l00_multiplayer_menu/func_L00_00516990.c) | l00_multiplayer_menu | 284 | SIZE ours 288 / retail 284 |
| [`func_L00_0052ADF0`](l00_multiplayer_menu/func_L00_0052ADF0.c) | l00_multiplayer_menu | 40 | SIZE ours 64 / retail 40 |
| [`func_L00_005D5CE0`](shared/func_L00_005D5CE0.c) | shared | 400 | SIZE ours 340 / retail 400 |
| [`func_L00_006AA5F8`](shared/func_L00_006AA5F8.c) | shared | 280 | SIZE ours 212 / retail 280 |
| [`func_L00_006D1C68`](shared/func_L00_006D1C68.c) | shared | 304 | SIZE ours 288 / retail 304 |
| [`func_L00_006EE598`](shared/func_L00_006EE598.c) | shared | 368 | SIZE 208/368 |
| [`func_L00_006FEDE8`](shared/func_L00_006FEDE8.c) | shared | 256 | SIZE ours 244 / retail 256 |
| [`func_L00_00708FC0`](l00_multiplayer_menu/func_L00_00708FC0.c) | l00_multiplayer_menu | 408 | SIZE ours 420 / retail 408 |
| [`func_L00_00713270_pal`](l00_multiplayer_menu/func_L00_00713270_pal.c) | l00_multiplayer_menu | 0 | NOT IN US (PAL code from PR #16; no US overlay function has these bytes, and US 0x00713270 is the 0x531 check, now in src) |
| [`func_L00_0073D9E8`](l00_multiplayer_menu/func_L00_0073D9E8.c) | l00_multiplayer_menu | 72 | EXACT by bytes (SIZE 72/72, try_func) but the two -1 stores are emitted in ascending address order (0x221100 then 0x221104) where retail stores 0x221104 first; tools/audit_relocs.py reports the GPREL16 pair swapped. The only source form that fixes the order (a shared base pointer) costs 4 bytes, and -fno-schedule-insns2 changes the bytes. Store-order wall |
| [`func_L00_00750930`](l00_multiplayer_menu/func_L00_00750930.c) | l00_multiplayer_menu | 352 | SIZE ours 340 / retail 352 |
| [`func_L00_0076D158`](l00_multiplayer_menu/func_L00_0076D158.c) | l00_multiplayer_menu | 120 | SIZE ours 116 / retail 120 |
| [`func_L01_0044BC50`](shared/func_L01_0044BC50.c) | shared | 264 | SIZE ours 260 / retail 264 |
| [`func_L01_004BDAE8`](shared/func_L01_004BDAE8.c) | shared | 240 | SIZE ours 204 / retail 240 |
| [`func_L01_004CA294`](shared/func_L01_004CA294.c) | shared | 164 | SIZE ours 156 / retail 164 |
| [`func_L01_004CFBF0`](shared/func_L01_004CFBF0.c) | shared | 240 | SIZE ours 208 / retail 240 |
| [`func_L01_005248A0`](shared/func_L01_005248A0.c) | shared | 288 | SIZE ours 280 / retail 288 |
| [`func_L01_005589E0`](shared/func_L01_005589E0.c) | shared | 304 | SIZE ours 320 / retail 304 |
| [`func_L01_005724C8`](shared/func_L01_005724C8.c) | shared | 264 | SIZE ours 244 / retail 264 |
| [`func_L01_005A2F40`](shared/func_L01_005A2F40.c) | shared | 408 | SIZE ours 384 / retail 408 |
| [`func_L01_00666D98`](shared/func_L01_00666D98.c) | shared | 240 | SIZE ours 244 / retail 240 |
| [`func_L04_00536020`](shared/func_L04_00536020.c) | shared | 32 | NOT IN US (PAL-mapped address; US 0x00536020 holds other code and no US overlay function has these bytes) |
| [`func_L05_004DF3B8`](shared/func_L05_004DF3B8.c) | shared | 280 | SIZE ours 296 / retail 280 |
| [`func_L06_004013F0`](shared/func_L06_004013F0.c) | shared | 112 | SIZE ours 120 / retail 112 |
| [`func_L13_004FE320`](shared/func_L13_004FE320.c) | shared | 48 | 48-byte tail overlaps func_L13_004FE300 and relies on a scheduling barrier |
| [`func_L15_004DD590`](shared/func_L15_004DD590.c) | shared | 200 | SIZE ours 192 / retail 200 |
| [`func_L41_00443898`](shared/func_L41_00443898.c) | shared | 44 | SIZE ours 48 / retail 44 (one arm of a 72-byte function; joins func_L41_004438C4) |
| [`func_001619C0`](core/func_001619C0.c) | core | 212 | BYTES 2/212 (2 words differ): the buffer-loop comparison uses v0 instead of v1. / |
| [`func_L00_00771C70`](l00_multiplayer_menu/func_L00_00771C70.c) | l00_multiplayer_menu | 172 | BYTES 3/172 (3 words differ). The command halfword and its address use different registers. / |
| [`func_004B7890`](game/func_004B7890.c) | game | 212 | BYTES 9/212 (5 words differ). Register allocation and scheduling differ when writing the player's setting. Not part of the build. / |
| [`func_L00_0077A638`](l00_multiplayer_menu/func_L00_0077A638.c) | l00_multiplayer_menu | 64 | BYTES 1/64 (1 word differs). At +0x18 the address addition uses $v0 then $v1; retail uses $v1 then $v0. The legacy catalogue also cuts this function before the tier-one return. |
| [`func_L01_00426AB8`](shared/func_L01_00426AB8.c) | shared | 176 | MATCH (176 bytes; masked US bytes). All seven Level 01 relocations agree. In the 12 other native placements the two callback-list globals move, and the second callback is a byte-identical no-op at a different address from the catalogue's copy of func_L00_005E5E08. These placements still need binding evidence or a mapping. |
| [`func_L00_005DA580`](l00_multiplayer_menu/func_L00_005DA580.c) | l00_multiplayer_menu | 84 | MATCH (84 bytes; native US). The global relocation agrees. The legacy overlay catalogue cuts this function at 68 bytes, before two return paths, so the legacy audit cannot accept it yet. |
| [`func_00159EC0`](core/func_00159EC0.c) | core | 184 | BYTES 12/184 (4 words differ). Only thread-descriptor address materialization and store scheduling differ. / |
| [`func_L00_00730178`](l00_multiplayer_menu/func_L00_00730178.c) | l00_multiplayer_menu | 116 | BYTES 8/116 (2 words differ). The two prologue operations saving the return address and preserving the argument are exchanged. / |
| [`func_004394A8`](game/func_004394A8.c) | game | 208 | BYTES 17/208 (9 words differ). The return address is saved earlier, and the pending-state pointer is moved before the conditional branch rather than in its delay slot. / |
| [`func_0054ADC8`](game/func_0054ADC8.c) | game | 208 | BYTES 19/208 (9 words differ). The first branch load and shared limit-table address setup differ. / |
| [`func_00454298`](game/func_00454298.c) | game | 156 | SIZE ours 148 / disc 156. The three calls now interleave their address pairs. The first fallback branch takes a GP-relative store in its delay slot and retail uses three absolute stores. |
| [`func_004E0638`](game/func_004E0638.c) | game | 484 | BYTES 51/484 (17 words differ). The differences are in the setup and the first clearing loop. Not part of the build. / |
| [`func_0045C6E8`](game/func_0045C6E8.c) | game | 124 | BYTES 14/124 (5 words differ). Packed descriptor store uses a materialized base instead of the mixed absolute and GP-relative stores. / |
| [`func_L00_007690F8`](l00_multiplayer_menu/func_L00_007690F8.c) | l00_multiplayer_menu | 404 | BYTES 56/404 (21 words differ). The initial flag stores and callback argument setup shift the wait-loop entry. / |
| [`func_L05_003E1F28`](shared/func_L05_003E1F28.c) | shared | 92 | BYTES 8/92 (7 words differ). The VU0 lanes now agree. The FPU temporaries for base and amplitude and the EE register feeding qmtc2 still differ. |
| [`func_004F9770`](game/func_004F9770.c) | game | 852 | BYTES 155/852 (55 words differ). The command payload is reconstructed; packet stores and coordinate arguments still schedule differently. |
| [`func_L05_004DD810`](shared/func_L05_004DD810.c) | shared | 112 | BYTES 21/112 (17 words differ). The state and VU0 update use different EE registers for the object, linked records and constant. / |
| [`func_L01_004483F8`](shared/func_L01_004483F8.c) | shared | 60 | BYTES 8/60 (2 words differ). At +0x0C and +0x10 the old-position quadword load and the scale transfer to VU0 are exchanged. |
| [`func_L01_005A2388`](shared/func_L01_005A2388.c) | shared | 328 | BYTES 88/328 (29 words differ). Prologue scheduling, field store order and the final VU delay-slot store differ. / |
| [`func_L07_0053F810`](shared/func_L07_0053F810.c) | shared | 164 | BYTES 46/164 (13 words differ). The interpolation uses different VU0 registers and saves registers later. / |
| [`func_L01_0054FF10`](shared/func_L01_0054FF10.c) | shared | 272 | BYTES 78/272 (35 words differ). The matrix loads are repeated inside the loop instead of being scheduled before it. / |
| [`func_005198B8`](game/func_005198B8.c) | game | 148 | BYTES 46/148 (17 words differ). The vector-lane extraction and network event setup are scheduled differently. |
| [`func_0044A080`](game/func_0044A080.c) | game | 440 | BYTES 140/440 (49 words differ). The full-width save frame and call width agree. Packet pointer registers and UV/coordinate computations are still scheduled differently. / |
| [`func_00548A18`](game/func_00548A18.c) | game | 232 | BYTES 84/232 (28 words differ). List traversal is close, but the time guard and early returns have different branch and register allocation. / |
| [`func_L41_003D6940`](shared/func_L41_003D6940.c) | shared | 132 | BYTES 50/132 (19 words differ): VU0 loads/stores and branch slots differ. / |
| [`func_00157F98`](core/func_00157F98.c) | core | 496 | BYTES 193/496 (72 words differ). The callback loop uses different small-data address setup, and the request-completion guards schedule differently. / |
| [`func_00159AB0`](core/func_00159AB0.c) | core | 376 | BYTES 213/376 (78 words differ). The three copy loops are present; table addressing and loop register allocation differ. / |
| [`func_00155A98`](core/func_00155A98.c) | core | 304 | SIZE ours 72 / disc 304: the catalogue includes a second body after this tail call. Within the 72-byte prefix, allocation and arithmetic scheduling still differ. / |
| [`func_00157D60`](core/func_00157D60.c) | core | 568 | COMPILE failed. The assembler padding pass rejects the branch in a wait loop; the C records the channel and request setup. / |
| [`func_001582A8`](core/func_001582A8.c) | core | 340 | SIZE ours 348 / disc 340. The request and cache-range setup keep an additional saved register and schedule the global stores differently. / |
| [`func_0015A538`](core/func_0015A538.c) | core | 536 | SIZE ours 560 / disc 536. The request layouts and result paths are present; the stack register allocation and polling branches differ. / |
| [`func_0015C2D8`](core/func_0015C2D8.c) | core | 984 | SIZE ours 848 / disc 984. The event and removal paths are present; table reloads and record-copy code generation differ. / |
| [`func_0015D818`](core/func_0015D818.c) | core | 500 | SIZE ours 480 / disc 500: struct copy and setup-loop code generation differ. / |
| [`func_0015FA68`](core/func_0015FA68.c) | core | 932 | SIZE ours 892 / disc 932: record construction and copy code differ. / |
| [`func_00161AE8`](core/func_00161AE8.c) | core | 180 | SIZE ours 164 / disc 180: the asynchronous wait and state reset are scheduled differently. The wait uses a volatile load to retain polling behavior. / |
| [`func_00161C70`](core/func_00161C70.c) | core | 128 | SIZE ours 124 / disc 128: the asynchronous wait uses a different load/branch sequence. The SN route rejects branch padding; this alternate route retains volatile polling. / |
| [`func_00162DC0`](core/func_00162DC0.c) | core | 732 | SIZE ours 704 / disc 732: packet-buffer copying and control flow differ. / |
| [`func_00163300`](core/func_00163300.c) | core | 108 | Native check: MATCH (masked bytes). This draft needs a three-word small-data object at D_0021E0D8. src/core/00162D60.c already defines that symbol as a scalar, so the draft's definition duplicates it. Landing requires agreeing on the shared storage layout and updating its existing declaration/definition. / |
| [`func_004396F0`](game/func_004396F0.c) | game | 236 | SIZE ours 232 / disc 236. The result path now uses the retail table base. The fallback folds the pending-table offset into its address and uses different temporaries. / |
| [`func_004399A0`](game/func_004399A0.c) | game | 348 | SIZE ours 360 / disc 348. An extra saved register holds the shared state base across the poll loop; the loop and callback blocks use different registers. / |
| [`func_00439B28`](game/func_00439B28.c) | game | 508 | SIZE ours 500 / disc 508. Packed bitfield updates now use the retail mask sequence. Slot base materialization, the final state branch and loop scheduling still differ. |
| [`func_00446880`](game/func_00446880.c) | game | 228 | SIZE ours 148 / disc 228. The compiler reuses one indexed entry pointer and removes the saved registers, while retail forms several entry addresses and recomputes the final one. / |
| [`func_00448C68`](game/func_00448C68.c) | game | 304 | SIZE ours 312 / disc 304. The argument is copied to another register and the initial clear loop gets an extra alignment nop; the second clearing loop also allocates registers differently. / |
| [`func_004494E8`](game/func_004494E8.c) | game | 504 | SIZE ours 488 / disc 504. The division, per-frame counter loop, and packet cursor updates are scheduled differently and the compiler uses fewer saved registers. / |
| [`func_00449BF8`](game/func_00449BF8.c) | game | 668 | SIZE ours 652 / disc 668. The full-screen packet branch and strip loop still differ in cursor loads, register allocation and coordinate scheduling. / |
| [`func_00449E98`](game/func_00449E98.c) | game | 468 | SIZE ours 460 / disc 468. The packet constants, cursor temporaries and coordinate stores are scheduled differently; the compiler saves one fewer register. / |
| [`func_0044CFE8`](game/func_0044CFE8.c) | game | 356 | MATCH (356 bytes, masked). The retail scratchpad addresses must be materialized as literals. The main placement's 16 relocations agree; level copies have different globals. |
| [`func_004586F8`](game/func_004586F8.c) | game | 468 | SIZE ours 492 / disc 468. Strip-loop scheduling and register allocation differ. / |
| [`func_004594C8`](game/func_004594C8.c) | game | 532 | SIZE ours 516 / disc 532. Display-list construction and cursor updates differ in scheduling and size. / |
| [`func_0045DC60`](game/func_0045DC60.c) | game | 412 | SIZE ours 420 / disc 412. Guard and timestamp update scheduling differ. / |
| [`func_0045E250`](game/func_0045E250.c) | game | 268 | SIZE ours 276 / disc 268. Array scan setup, pointer scheduling and key register differ. / |
| [`func_0045E9C8`](game/func_0045E9C8.c) | game | 316 | SIZE ours 292 / disc 316. HUD bank loop saves fewer registers and schedules the offset update differently. / |
| [`func_0045F700`](game/func_0045F700.c) | game | 756 | SIZE ours 676 / disc 756. Allocation branches fold more constants and reuse more intermediate values. / |
| [`func_004603F8`](game/func_004603F8.c) | game | 80 | SIZE ours 72 / disc 80. The loop body is close, but entry uses a zero-test branch and different registers. / |
| [`func_00460448`](game/func_00460448.c) | game | 80 | SIZE ours 72 / disc 80. The loop body is close, but entry uses a zero-test branch and different registers. / |
| [`func_00460498`](game/func_00460498.c) | game | 80 | SIZE ours 72 / disc 80. The loop body is close, but entry uses a zero-test branch and different registers. / |
| [`func_00462608`](game/func_00462608.c) | game | 776 | SIZE ours 520 / disc 776. Texture branches share packet field calculations, shrinking the generated function. / |
| [`func_00462910`](game/func_00462910.c) | game | 356 | SIZE ours 308 / disc 356. Texture branches share header generation and schedule descriptor loads differently. / |
| [`func_00462E80`](game/func_00462E80.c) | game | 824 | BYTES 50/824 (30 words differ). The nested relocation and texture-record loop now have the retail extent. The palette and record loops differ in register allocation, load signedness and scheduling. |
| [`func_004635C8`](game/func_004635C8.c) | game | 240 | SIZE ours 228 / disc 240. Transfer setup retains fewer registers; confirm the fixed fallback limit symbol if revisiting. / |
| [`func_00465450`](game/func_00465450.c) | game | 220 | SIZE ours 216 / disc 220. Clear the callback after it runs, as retail does. Ready-flag allocation and the state base differ. The draft's word-sized D_0021F16C conflicts with the halfword definition in src/game/00465530.c. |
| [`func_00468D90`](game/func_00468D90.c) | game | 196 | SIZE ours 152 / disc 196. Packet field copies reuse the source and destination bases; retail advances the source and duplicates the destination. / |
| [`func_00468E58`](game/func_00468E58.c) | game | 652 | SIZE ours 596 / disc 652. Chunk scan and status accounting keep fewer temporaries and schedule branches differently. / |
| [`func_0046AAC0`](game/func_0046AAC0.c) | game | 444 | SIZE ours 428 / disc 444. Entry eligibility branches and secondary scan use different registers and scheduling. / |
| [`func_00473650`](game/func_00473650.c) | game | 296 | SIZE ours 304 / disc 296. Loop setup and VU0 scale scheduling differ. / |
| [`func_00479280`](game/func_00479280.c) | game | 620 | SIZE ours 660 / disc 620. VU0 position update and history loop scheduling differ. / |
| [`func_00489278`](game/func_00489278.c) | game | 236 | SIZE ours 224 / disc 236. Bank addressing, state-store order, and transfer argument setup differ. Not part of the build. / |
| [`func_004BCC40`](game/func_004BCC40.c) | game | 484 | SIZE ours 472 / disc 484. The row-label and rank paths use a different branch and register layout. |
| [`func_004BF7D8`](game/func_004BF7D8.c) | game | 260 | SIZE ours 232 / disc 260. The mode test and entry selection generate fewer instructions. Not part of the build. / |
| [`func_004CB298`](game/func_004CB298.c) | game | 176 | SIZE ours 160 / disc 176. The slot update and packed eight-byte copy use a different schedule. |
| [`func_004CE1D0`](game/func_004CE1D0.c) | game | 248 | BYTES 38/248 (14 words differ). The explicit mask produces retail's shift-and-test sequence. Menu base, addressing and entry-index branches still differ. |
| [`func_004F8778`](game/func_004F8778.c) | game | 996 | SIZE ours 988 / disc 996. Packet-cursor scheduling and register allocation differ around the packet header and draw call. Not part of the build. / |
| [`func_004F8F30`](game/func_004F8F30.c) | game | 956 | SIZE ours 888 / disc 956. Packet stores and coordinate setup still differ with the correct stack-save mode. |
| [`func_004F92F0`](game/func_004F92F0.c) | game | 912 | SIZE ours 892 / disc 912. Packet stores and draw-argument scheduling differ. |
| [`func_004F9B18`](game/func_004F9B18.c) | game | 424 | SIZE ours 400 / disc 424. Dimension setup and the display state comparisons schedule differently. |
| [`func_004F9D38`](game/func_004F9D38.c) | game | 492 | SIZE ours 520 / disc 492. The draft rederives the rounded address that retail reads from the allocator's return register. |
| [`func_00501AA0`](game/func_00501AA0.c) | game | 100 | SIZE ours 120 / disc 100. Reusing the existing definitions changes the external float accesses from GP-relative to absolute. |
| [`func_00522D00`](game/func_00522D00.c) | game | 276 | SIZE ours 272 / disc 276. The fallback shares its state constant instead of loading it twice; float and integer argument moves also swap. / |
| [`func_00548B00`](game/func_00548B00.c) | game | 540 | SIZE ours 544 / disc 540. The stale-entry removal loop and the final eligibility checks schedule differently. / |
| [`func_01ECC498`](net/func_01ECC498.c) | net | 840 | SIZE ours 832 / disc 840: the packet loop and pacing calculation generate different code. / |
| [`func_01EECD38`](net/func_01EECD38.c) | net | 468 | SIZE ours 416 / disc 468: counter reloads and drawing-call setup differ. / |
| [`func_01F088D0`](net/func_01F088D0.c) | net | 708 | SIZE ours 688 / disc 708: stack layout and path scanning differ. The basename buffer is initialized for paths without a separator. / |
| [`func_L00_0051C79C`](l00_multiplayer_menu/func_L00_0051C79C.c) | l00_multiplayer_menu | 68 | SIZE ours 64 / disc 68. Catalogue starts one word before the callback entry used by existing C; decrement uses a different load register. / |
| [`func_L00_0051D068`](l00_multiplayer_menu/func_L00_0051D068.c) | l00_multiplayer_menu | 184 | Native US check: MATCH for the 156-byte body. Held from src/ because the legacy inventory currently gives the function a 56-byte extent. / |
| [`func_L00_005C1C90`](shared/func_L00_005C1C90.c) | shared | 144 | SIZE ours 128 / disc 144. The VU sequence lacks the two stack-vector stores; the angle calls also schedule differently. / |
| [`func_L00_005C4E38`](shared/func_L00_005C4E38.c) | shared | 700 | SIZE ours 668 / disc 700. Packet setup orders global-pointer loads, stores, and the header calculations differently. / |
| [`func_L00_005C88F8`](l00_multiplayer_menu/func_L00_005C88F8.c) | l00_multiplayer_menu | 184 | SIZE ours 172 / disc 184. Profile and slot base calculations and the loop scheduling differ. / |
| [`func_L00_005CAD80`](shared/func_L00_005CAD80.c) | shared | 488 | BYTES 71/488 (21 words differ). Using split addresses recovers the retail extent and matches through +0x160. The final vertex and epilogue differ in scheduling and the texture-global base. |
| [`func_L00_005E0FE0`](shared/func_L00_005E0FE0.c) | shared | 176 | SIZE ours 88 / disc 176. The looped matrix transform does not reproduce the unrolled VU schedule and scratch matrix stores. / |
| [`func_L00_00603358`](shared/func_L00_00603358.c) | shared | 192 | SIZE ours 168 / disc 192. The transform initialization and entry loop omit the scratch-vector store and schedule the table accesses differently. / |
| [`func_L00_0060A250`](shared/func_L00_0060A250.c) | shared | 256 | SIZE ours 244 / disc 256. The position step, lifetime branch and integer division schedule differ. / |
| [`func_L00_0060BF78`](shared/func_L00_0060BF78.c) | shared | 136 | SIZE ours 164 / disc 136. The compiler adds vector-register moves and schedules lifetime color conversion differently. / |
| [`func_L00_0068D9A0`](shared/func_L00_0068D9A0.c) | shared | 456 | SIZE ours 432 / disc 456. Packet pointer accesses and conditional display calls are scheduled differently. / |
| [`func_L00_0068DF88`](shared/func_L00_0068DF88.c) | shared | 564 | SIZE ours 496 / disc 564. Repeated packet-header load/store sequences and the addressable stack cursor use different registers. / |
| [`func_L00_006A9338`](shared/func_L00_006A9338.c) | shared | 308 | SIZE ours 292 / disc 308. Weighting-table base reuse, the nine-entry loop, and branch scheduling differ. / |
| [`func_L00_006D1E38`](shared/func_L00_006D1E38.c) | shared | 188 | SIZE ours 176 / disc 188. The explicit loop improves aligned control flow but is three instructions short. Retail reloads the global base in the loop and schedules the threshold and conditional stores differently. |
| [`func_L00_00703588`](shared/func_L00_00703588.c) | shared | 396 | SIZE ours 404 / disc 396. Snapshot loops reuse globals and update record pointers with different register allocation and branch scheduling. / |
| [`func_L00_00707778`](l00_multiplayer_menu/func_L00_00707778.c) | l00_multiplayer_menu | 732 | SIZE ours 688 / disc 732. Asset table setup schedules the stores and reuses address bases differently. / |
| [`func_L00_00707A98`](l00_multiplayer_menu/func_L00_00707A98.c) | l00_multiplayer_menu | 392 | SIZE ours 376 / disc 392. The selection loop and alignment operations allocate registers differently. / |
| [`func_L00_0070A888`](l00_multiplayer_menu/func_L00_0070A888.c) | l00_multiplayer_menu | 460 | SIZE ours 364 / disc 460. Factoring repeated message setup changes branch layout and stack allocation. / |
| [`func_L00_0070D548`](l00_multiplayer_menu/func_L00_0070D548.c) | l00_multiplayer_menu | 380 | SIZE ours 388 / disc 380. Record initialization and the fallback state reset use different scheduling. / |
| [`func_L00_00730780`](l00_multiplayer_menu/func_L00_00730780.c) | l00_multiplayer_menu | 356 | BYTES 96/356 (39 words differ). The typed packet recovers the retail extent. Initial GP loads, the ready-pointer branch, and packet setup and send scheduling still differ. |
| [`func_L00_007308E8`](l00_multiplayer_menu/func_L00_007308E8.c) | l00_multiplayer_menu | 288 | SIZE ours 284 / disc 288. The initial mode load and final table store do not use retail GP-relative addressing. / |
| [`func_L00_00730A08`](l00_multiplayer_menu/func_L00_00730A08.c) | l00_multiplayer_menu | 340 | BYTES 139/340 (54 words differ). The explicit null check and CRC loops improve the aligned control flow. The transition still uses different address loads, and the CRC store and loop instructions remain scheduled differently. |
| [`func_L00_00732418`](l00_multiplayer_menu/func_L00_00732418.c) | l00_multiplayer_menu | 1100 | SIZE ours 1088 / disc 1100. The menu-record frame, stack spills and construction order differ. / |
| [`func_L00_0073CD78`](l00_multiplayer_menu/func_L00_0073CD78.c) | l00_multiplayer_menu | 252 | SIZE ours 232 / disc 252. Group indexing, accumulator register allocation and loop scheduling differ. / |
| [`func_L00_00747638`](l00_multiplayer_menu/func_L00_00747638.c) | l00_multiplayer_menu | 352 | SIZE ours 356 / disc 352. Computing the slot-array bases after the first-slot test improves aligned instruction order. The spills, vector lookup, and loop schedule still differ. |
| [`func_L00_00752858`](l00_multiplayer_menu/func_L00_00752858.c) | l00_multiplayer_menu | 120 | SIZE ours 124 / disc 120. The existing state global compiles as an absolute store, while retail uses a GP-relative store. / |
| [`func_L00_00754CF8`](l00_multiplayer_menu/func_L00_00754CF8.c) | l00_multiplayer_menu | 168 | SIZE ours 172 / disc 168. The result store and conditional paths are scheduled differently. / |
| [`func_L00_0075B3A8`](l00_multiplayer_menu/func_L00_0075B3A8.c) | l00_multiplayer_menu | 240 | SIZE ours 232 / disc 240. The action-0 return and slot scan have different delay-slot scheduling. / |
| [`func_L00_007652B0`](l00_multiplayer_menu/func_L00_007652B0.c) | l00_multiplayer_menu | 488 | SIZE ours 484 / disc 488. Request setup and polling constants use different saved registers. / |
| [`func_L00_00766068`](l00_multiplayer_menu/func_L00_00766068.c) | l00_multiplayer_menu | 424 | SIZE ours 412 / disc 424. Error dispatch, alignment-sensitive structure copy and register allocation differ. / |
| [`func_L00_00766210`](l00_multiplayer_menu/func_L00_00766210.c) | l00_multiplayer_menu | 196 | SIZE ours 176 / disc 196. The sparse status dispatch and payload copy schedule differ. / |
| [`func_L00_00766A78`](l00_multiplayer_menu/func_L00_00766A78.c) | l00_multiplayer_menu | 392 | SIZE ours 400 / disc 392. The result dispatch and follow-up calls produce a different branch schedule. / |
| [`func_L00_00767A50`](l00_multiplayer_menu/func_L00_00767A50.c) | l00_multiplayer_menu | 524 | SIZE ours 512 / disc 524. Request setup and selection update use different saved registers and branch scheduling. / |
| [`func_L00_00768240`](l00_multiplayer_menu/func_L00_00768240.c) | l00_multiplayer_menu | 404 | SIZE ours 396 / disc 404. The in-progress flags and wait loop schedule differently. / |
| [`func_L00_007685D8`](l00_multiplayer_menu/func_L00_007685D8.c) | l00_multiplayer_menu | 428 | SIZE ours 420 / disc 428. The in-progress flag value is reused instead of being materialized again, and the wait-loop alignment differs. / |
| [`func_L00_00768960`](l00_multiplayer_menu/func_L00_00768960.c) | l00_multiplayer_menu | 436 | SIZE ours 428 / disc 436. The in-progress flag stores and wait-loop alignment differ. / |
| [`func_L00_0076E838`](l00_multiplayer_menu/func_L00_0076E838.c) | l00_multiplayer_menu | 516 | SIZE ours 488 / disc 516. Packet construction and the polling loop use a different schedule. / |
| [`func_L00_00771528`](l00_multiplayer_menu/func_L00_00771528.c) | l00_multiplayer_menu | 396 | SIZE ours 388 / disc 396. Request polling and post-reply branching still use a shorter layout. / |
| [`func_L00_007716D8`](l00_multiplayer_menu/func_L00_007716D8.c) | l00_multiplayer_menu | 396 | SIZE ours 388 / disc 396. Request polling and post-reply branching still use a shorter layout. / |
| [`func_L00_00772D80`](l00_multiplayer_menu/func_L00_00772D80.c) | l00_multiplayer_menu | 784 | SIZE ours 744 / disc 784. The free-list and heap insertion paths still differ around the two record copies. / |
| [`func_L00_00774710`](l00_multiplayer_menu/func_L00_00774710.c) | l00_multiplayer_menu | 692 | SIZE ours 660 / disc 692. The handler chain and timeout updates have a shorter branch layout. / |
| [`func_L00_00777520`](l00_multiplayer_menu/func_L00_00777520.c) | l00_multiplayer_menu | 560 | SIZE ours 552 / disc 560. The request field stores and polling branch layout still differ. / |
| [`func_L00_007777A8`](l00_multiplayer_menu/func_L00_007777A8.c) | l00_multiplayer_menu | 520 | SIZE ours 500 / disc 520. The polling and follow-up paths have a shorter register-save and branch layout. / |
| [`func_L00_0077AB60`](l00_multiplayer_menu/func_L00_0077AB60.c) | l00_multiplayer_menu | 52 | SIZE ours 56 / disc 52. The inverted condition puts the slot path behind the retail branch direction. The two paths still require separate high address loads. The legacy 32-byte extent also cuts the indexed return path. |
| [`func_L00_0077AFF0`](l00_multiplayer_menu/func_L00_0077AFF0.c) | l00_multiplayer_menu | 456 | SIZE ours 428 / disc 456. The local record setup and menu globals differ. Retail consumes the return register of func_L00_00772480; its existing C declaration is void. / |
| [`func_L00_0077B8A0`](l00_multiplayer_menu/func_L00_0077B8A0.c) | l00_multiplayer_menu | 76 | MATCH (76 bytes; native US). The table relocation agrees. The legacy overlay catalogue cuts this function at 56 bytes and lists its loop tail as func_L00_0077B8D8. |
| [`func_L01_003CD200`](shared/func_L01_003CD200.c) | shared | 200 | SIZE ours 212 / disc 200. The transform loop has extra VU loads and global-address setup. / |
| [`func_L01_003EA180`](shared/func_L01_003EA180.c) | shared | 164 | SIZE ours 184 / disc 164. The later VU inputs spill to the stack instead of loading directly. / |
| [`func_L01_00415EC0`](shared/func_L01_00415EC0.c) | shared | 340 | SIZE ours 324 / disc 340. The VU subtraction and send guard have a shorter branch layout. / |
| [`func_L01_0042B7E0`](shared/func_L01_0042B7E0.c) | shared | 332 | SIZE ours 288 / disc 332. The position and distance paths schedule VU loads and scalar branches differently. / |
| [`func_L01_00434A20`](shared/func_L01_00434A20.c) | shared | 276 | SIZE ours 264 / disc 276. The transform loop has a different stack layout and VU load/store sequence. / |
| [`func_L01_00440B80`](shared/func_L01_00440B80.c) | shared | 200 | SIZE ours 216 / disc 200. The transform and endpoint VU expressions allocate different registers and schedule their loads differently. / |
| [`func_L01_00454EE0`](l01_dreadzone_station/func_L01_00454EE0.c) | l01_dreadzone_station | 300 | SIZE ours 308 / disc 300. The four settings accesses and state clearing are scheduled differently. / |
| [`func_L01_00455FD8`](l01_dreadzone_station/func_L01_00455FD8.c) | l01_dreadzone_station | 436 | SIZE ours 424 / disc 436. The mode gates and pool loops differ in branch and relocation placement. / |
| [`func_L01_00459A60`](shared/func_L01_00459A60.c) | shared | 380 | SIZE ours 400 / disc 380. Vector normalization crosses scalar branches; the draft transfers VU values through GPRs between phases. / |
| [`func_L01_0045F7E0`](shared/func_L01_0045F7E0.c) | shared | 328 | SIZE ours 312 / disc 328. List iteration branches, register allocation, and scheduling around the two height updates differ. / |
| [`func_L01_0047D5C8`](shared/func_L01_0047D5C8.c) | shared | 164 | SIZE ours 172 / disc 164. Scale setup and VU result transfers differ in scheduling around calls. / |
| [`func_L01_004950F0`](shared/func_L01_004950F0.c) | shared | 300 | BYTES 84/300 (28 words differ). Separate loop indices recover the retail extent; operand-based VU operations improve alignment. The distance block and selection-loop schedule still differ. |
| [`func_L01_00495220`](shared/func_L01_00495220.c) | shared | 156 | SIZE ours 164 / disc 156. The return branches and the scheduling of the squared vector stack store differ. / |
| [`func_L01_004A88F8`](shared/func_L01_004A88F8.c) | shared | 180 | BYTES 10/180 (8 words differ). Stack slots and the branch delay slot now agree. The state and offset pointers use the opposite saved registers, changing their prologue and later uses. |
| [`func_L01_004AF530`](shared/func_L01_004AF530.c) | shared | 240 | SIZE ours 244 / disc 240. Inventory address calculation and scheduling around the direction store and count call differ. / |
| [`func_L01_004B9808`](shared/func_L01_004B9808.c) | shared | 456 | SIZE ours 420 / disc 456. The axis transforms are generated as loops instead of the two interleaved VU batches. / |
| [`func_L01_004C8460`](shared/func_L01_004C8460.c) | shared | 244 | SIZE ours 224 / disc 244. The draft has a smaller frame and does not interleave scalar restores with the final VU stores. / |
| [`func_L01_004CF340`](shared/func_L01_004CF340.c) | shared | 640 | SIZE ours 620 / disc 640. Flag restoration uses a common inline helper; the pointer reloads and the VU height adjustment schedule differ. / |
| [`func_L01_004FDDC0`](shared/func_L01_004FDDC0.c) | shared | 200 | SIZE ours 192 / disc 200. Separate vector operations improve the aligned history updates. The scalar counter operations and lane arguments still do not interleave with the VU0 square-root sequence as in retail. |
| [`func_L01_004FF498`](shared/func_L01_004FF498.c) | shared | 168 | BYTES 53/168 (17 words differ). Reading the saved position before the null check recovers the retail extent and delay slot. The VU registers, state pointer, and store schedule still differ. |
| [`func_L01_00501C98`](shared/func_L01_00501C98.c) | shared | 300 | SIZE ours 284 / disc 300. The VU arguments and temporaries spill differently around the indirect call and angle calculations. / |
| [`func_L01_005154E0`](shared/func_L01_005154E0.c) | shared | 580 | SIZE ours 592 / disc 580. The high-tier threshold expression and candidate loop register allocation and branches differ. / |
| [`func_L01_0059F1A8`](shared/func_L01_0059F1A8.c) | shared | 104 | SIZE ours 96 / disc 104. The float bit transfer and base adjustment use fewer instructions, and restores come after the VU block. / |
| [`func_L01_005A1778`](shared/func_L01_005A1778.c) | shared | 480 | SIZE ours 456 / disc 480. The filter branches and VU-to-GPR lane extraction and reload schedule differ. / |
| [`func_L01_0063ABC0`](shared/func_L01_0063ABC0.c) | shared | 136 | MATCH (136 bytes, masked). The level 01 call and global targets agree. The two GP-relative globals differ in the catalogue's other 12 copies and need placement-specific bindings. |
| [`func_L02_004C4C00`](shared/func_L02_004C4C00.c) | shared | 132 | SIZE ours 124 / disc 132. Pointer setup and the body pointer load are scheduled differently around the matrix transform. / |
| [`func_L02_004C4C98`](shared/func_L02_004C4C98.c) | shared | 236 | SIZE ours 228 / disc 236. The return path, spawn table indexing and branch delay slots differ. / |
| [`func_L04_0065F480`](shared/func_L04_0065F480.c) | shared | 136 | SIZE ours 128 / disc 136. The vertical probe groups VU0 operations; retail interleaves them with stack and argument setup and loads the margin twice. / |
| [`func_L05_003E3F00`](shared/func_L05_003E3F00.c) | shared | 204 | SIZE ours 196 / disc 204. The pair of object updates has different vector transfer and loop scheduling. / |
| [`func_L05_003E6A18`](shared/func_L05_003E6A18.c) | shared | 424 | SIZE ours 368 / disc 424. Horizontal range checks differ in square-root spill, comparison materialization and loop scheduling. / |
| [`func_L05_00491340`](shared/func_L05_00491340.c) | shared | 196 | BYTES 124/196 (40 words differ). The reordered VU0 operations reach the 196-byte extent. Coefficient transfer scheduling and VU0 register allocation remain different. |
| [`func_L05_004D66C0`](shared/func_L05_004D66C0.c) | shared | 216 | SIZE ours 208 / disc 216. Rotated corner calculations differ in the interleaving of floating-point arithmetic and VU0 stores. / |
| [`func_L05_004DB930`](l05_dark_cathedral/func_L05_004DB930.c) | l05_dark_cathedral | 20 | SIZE ours 12 / disc 20. The getter matches at the entry referenced by the overlay data, 004DB938, eight bytes after the catalogue start. / |
| [`func_L05_00569978`](shared/func_L05_00569978.c) | shared | 124 | SIZE ours 116 / disc 124. The probe's VU0 block changes constant, stack, and call argument scheduling. / |
| [`func_L06_004C7220`](shared/func_L06_004C7220.c) | shared | 220 | SIZE ours 200 / disc 220. The horizontal scale differs in the reciprocal-square-root schedule, spills, and zero handling path. / |
| [`func_L07_00407258`](shared/func_L07_00407258.c) | shared | 436 | SIZE ours 340 / disc 436. The coordinate loop replaces retail's unrolled VU0 updates; state branches are also scheduled differently. / |
| [`func_L07_00499B30`](shared/func_L07_00499B30.c) | shared | 256 | SIZE ours 228 / disc 256. Different outgoing argument, vector save, and global address codegen; the initializer's small-data binding needs review. / |
| [`func_L08_004B7170`](shared/func_L08_004B7170.c) | shared | 376 | BYTES 19/376 (7 words differ). Mission record addressing and loop registers now agree. Initial field loads and stores and the mission ID load are scheduled differently. |
| [`func_L08_004D0750`](shared/func_L08_004D0750.c) | shared | 900 | SIZE ours 584 / disc 900. The chain constructor folds repeated address calculations and child-pointer reloads; the retail frame and VU0 spill schedule differ. / |
| [`func_L08_004D0BC8`](shared/func_L08_004D0BC8.c) | shared | 396 | SIZE ours 276 / disc 396. The force accumulator has fewer caller-save spills and different nested-loop address calculations. / |
| [`func_L08_004D0D58`](shared/func_L08_004D0D58.c) | shared | 164 | SIZE ours 148 / disc 164. The velocity and position integration has different loop setup and vector writeback scheduling. / |
| [`func_L10_004D5498`](shared/func_L10_004D5498.c) | shared | 212 | SIZE ours 196 / disc 212. The heading setup groups the VU0 square root and leaves out retail's scratch stores and interleaving. / |
| [`func_L10_004D5570`](shared/func_L10_004D5570.c) | shared | 488 | SIZE ours 528 / disc 488. The nearest-object search uses different list termination control flow and fewer VU0 spills. / |
| [`func_L13_003DEE50`](shared/func_L13_003DEE50.c) | shared | 144 | SIZE ours 172 / disc 144. The transform and state updates differ in frame size and VU0 copies and stores. / |
| [`func_L13_00458878`](shared/func_L13_00458878.c) | shared | 612 | SIZE ours 604 / disc 612. Different VU0 temporary spills and corner/texture-coordinate scheduling. / |
| [`func_L41_003DF780`](shared/func_L41_003DF780.c) | shared | 300 | SIZE ours 296 / disc 300. Delayed entry initialization fixes the saved-register assignment. Entry addressing, the final early exit and the VU0 call setup still differ. |
| [`func_L41_00449608`](shared/func_L41_00449608.c) | shared | 584 | SIZE ours 552 / disc 584: the vertex block and color/UV setup use different schedules. / |
| [`func_L41_004D5420`](shared/func_L41_004D5420.c) | shared | 428 | SIZE ours 444 / disc 428: the matrix and draw loops group VU0 work differently. / |
| [`func_L41_0061F8E8`](shared/func_L41_0061F8E8.c) | shared | 572 | SIZE ours 524 / disc 572: mode selection, iteration and call setup differ. / |
| [`func_L15_004D80A8`](shared/func_L15_004D80A8.c) | shared | 188 | Worker-checked 188-byte native candidate. The overlay's D_0022212C collides with a different PAL object now defined in src/pal/game/00501888.c. |
| [`func_0015B498`](core/func_0015B498.c) | core | 172 | Native NTSC-U match; held for PAL binding verification. The PAL callback slot D_0021DB94 still lacks an independent identity check at 0x0021DC14. |
| [`func_00427278`](game/func_00427278.c) | game | 296 | Native NTSC-U match; held for PAL binding verification. The PAL occupancy array D_00222DD0 needs independent proof in main and Frontbin; the NTSC-U bindings are verified. |
| [`func_00437CA8`](game/func_00437CA8.c) | game | 48 | Native NTSC-U match; held for PAL binding verification. The PAL state table D_002371F0 still lacks independent proof in main and Frontbin; the NTSC-U bindings are verified. |
| [`func_L00_0075A8E8`](pal/l00_multiplayer_menu/func_L00_0075A8E8.c) | pal/l00_multiplayer_menu | 92 | 19/23 (82.61%) relocation-masked positional words; 96/92 candidate/target bytes. Data ownership and callback target remain unverified. |
| [`func_L00_0050D780`](pal/l00_multiplayer_menu/func_L00_0050D780.c) | pal/l00_multiplayer_menu | 72 | BYTES 4/72 (2 words differ). Submits the request and releases the handle. The epilogue restores s0 and ra in the opposite order. |
| [`func_L00_0050DEB8`](pal/l00_multiplayer_menu/func_L00_0050DEB8.c) | pal/l00_multiplayer_menu | 72 | BYTES 4/72 (2 words differ). Submits the request and releases the handle. The epilogue restores s0 and ra in the opposite order. |
| [`func_L00_0055ACF8`](pal/l00_multiplayer_menu/func_L00_0055ACF8.c) | pal/l00_multiplayer_menu | 72 | BYTES 4/72 (2 words differ). Submits the request and releases the handle. The epilogue restores s0 and ra in the opposite order. |
| [`func_L01_0059FC18`](pal/l01_dreadzone_station/func_L01_0059FC18.c) | pal/l01_dreadzone_station | 104 | 16/26 (61.54%) relocation-masked positional words; 108/104 candidate/target bytes. Instruction order, callee signature and layout remain unresolved. |
| [`func_01EF28AC`](pal/net/func_01EF28AC.c) | pal/net | 400 | 94/100 (94.00%) relocation-masked positional words; 400/400 candidate/target bytes. Register allocation, signatures and layouts remain unresolved. |
| [`func_00479920`](pal/game/func_00479920.c) | pal/game | 200 | BYTES 3/200 (3 words differ); bindings/semantics unapproved |
| [`func_L00_005F0BD8`](pal/shared/func_L00_005F0BD8.c) | pal/shared | 200 | BYTES 3/200 (3 words differ); bindings/semantics unapproved |
| [`func_00540A00`](pal/game/func_00540A00.c) | pal/game | 176 | BYTES 3/176 (1 words differ); bindings/semantics unapproved |
| [`func_L02_004050F8`](pal/shared/func_L02_004050F8.c) | pal/shared | 80 | BYTES 2/80 (2 words differ); MATCH; bindings/semantics unapproved |
| [`func_L41_003BDF18`](pal/l41_battledome_tower/func_L41_003BDF18.c) | pal/l41_battledome_tower | 56 | BYTES 3/56 (3 words differ); bindings/semantics unapproved |
| [`func_00476548`](pal/game/func_00476548.c) | pal/game | 176 | BYTES 10/176 (5 words differ); bindings/semantics unapproved |
| [`func_L00_00533D30`](pal/l00_multiplayer_menu/func_L00_00533D30.c) | pal/l00_multiplayer_menu | 216 | BYTES 13/216 (10 words differ). The loop allocates v0/v1 in the opposite order; signed nibble extraction, calls and size agree. |
| [`func_L41_004475C0`](pal/l41_battledome_tower/func_L41_004475C0.c) | pal/l41_battledome_tower | 72 | BYTES 5/72 (3 words differ); bindings/semantics unapproved |
| [`func_L02_004CDEF8`](pal/shared/func_L02_004CDEF8.c) | pal/shared | 96 | BYTES 7/96 (6 words differ); bindings/semantics unapproved |
| [`func_L01_003EA5A0`](pal/shared/func_L01_003EA5A0.c) | pal/shared | 80 | BYTES 4/80 (4 words differ) in all 13 PAL placements. Register save and restore slots differ. |
| [`func_L01_004EF0D8`](pal/shared/func_L01_004EF0D8.c) | pal/shared | 36 | BYTES 3/36 (3 words differ); bindings/semantics unapproved |
| [`func_001614D0`](pal/core/func_001614D0.c) | pal/core | 104 | BYTES 10/104 (8 words differ); bindings/semantics unapproved |
| [`func_L00_0074C440`](pal/l00_multiplayer_menu/func_L00_0074C440.c) | pal/l00_multiplayer_menu | 120 | BYTES 14/120 (6 words differ); continuation schedule and field-address folding unresolved |
| [`func_L00_006FAC10`](pal/shared/func_L00_006FAC10.c) | pal/shared | 300 | BYTES 38/300 (18 words differ); bindings/semantics unapproved |
| [`func_L01_005270B0`](pal/shared/func_L01_005270B0.c) | pal/shared | 136 | BYTES 22/136 (8 words differ). The compiler places 0.1f differently and schedules the branches and delay slots differently. |
| [`func_L01_004EF0A0`](pal/shared/func_L01_004EF0A0.c) | pal/shared | 52 | BYTES 9/52 (3 words differ); bindings/semantics unapproved |
| [`func_0048A890`](pal/game/func_0048A890.c) | pal/game | 80 | BYTES 14/80 (4 words differ); bindings/semantics unapproved |
| [`func_01EF9E18`](pal/net/func_01EF9E18.c) | pal/net | 120 | BYTES 25/120 (13 words differ); bindings/semantics unapproved |
| [`func_0046C940`](pal/game/func_0046C940.c) | pal/game | 112 | Register allocation differs; float conversion/index domain remains unresolved and separate actual compiled source is missing. |
| [`func_L01_005DCBD0`](pal/shared/func_L01_005DCBD0.c) | pal/shared | 44 | BYTES 10/44 (5 words differ); BYTES 9/44 (5 words differ); bindings/semantics unapproved |
| [`func_L01_00444D00`](pal/shared/func_L01_00444D00.c) | pal/shared | 152 | BYTES 35/152 (19 words differ); bindings/semantics unapproved |
| [`func_L01_0044B170`](pal/shared/func_L01_0044B170.c) | pal/shared | 168 | BYTES 39/168 (12 words differ); bindings/semantics unapproved |
| [`func_00149FD8`](pal/core/func_00149FD8.c) | pal/core | 116 | Pre-DIV NOP/register scheduling differs; required second-stage reloads remain after the first output store. |
| [`func_L01_00427C80`](pal/shared/func_L01_00427C80.c) | pal/shared | 308 | One supported native-normalized u8 local/default trial emits304B versus true308B; native two ANDI normalizations are optimized away and status-register/branch allocation still differs. |
| [`func_01EF2E24`](pal/net/func_01EF2E24.c) | pal/net | 616 | Repeated helper argument setup is scheduled differently: object and descriptor argument copies occupy different call/delay positions. Complete616B body remains nonexact; source/ABI qualifications in the dated report remain. |
| [`func_004BD990`](pal/game/func_004BD990.c) | pal/game | 176 | Preferred 180 B; selected-index graph repaired; container/result-bypass/delay remain. Native NULL hazard retained; carrier qualifications open. Not built. |
| [`func_00159580`](pal/core/func_00159580.c) | pal/core | 56 | Retained source defines a zero-initialized resident word. It is non-built WIP only; this packaging does not approve canonical data ownership or a production definition. |
| [`func_L05_00468540`](pal/shared/func_L05_00468540.c) | pal/shared | 44 | BYTES 16/44 (4 words differ); bindings/semantics unapproved |
| [`func_L01_0067CF48`](pal/shared/func_L01_0067CF48.c) | pal/shared | 400 | No exact ordinary reconstruction of native metric f0->f2 copy and threshold/field register lifetime found. |
| [`func_L00_00533318`](pal/l00_multiplayer_menu/func_L00_00533318.c) | pal/l00_multiplayer_menu | 56 | BYTES 56/56 size, 12/14 masked words; branch-likely scheduling differs (draft from #167) |
| [`func_0014B380`](pal/core/func_0014B380.c) | pal/core | 272 | SIZE ours 260 / disc 272; bindings/semantics unapproved |
| [`func_0014C6B0`](pal/core/func_0014C6B0.c) | pal/core | 156 | SIZE ours 152 / disc 156; bindings/semantics unapproved |
| [`func_0014CBD0`](pal/core/func_0014CBD0.c) | pal/core | 208 | SIZE ours 204 / disc 208; bindings/semantics unapproved |
| [`func_0014D0E0`](pal/core/func_0014D0E0.c) | pal/core | 244 | SIZE ours 200 / disc 244; bindings/semantics unapproved |
| [`func_0014EAA0`](pal/core/func_0014EAA0.c) | pal/core | 140 | SIZE ours 136 / disc 140; bindings/semantics unapproved |
| [`func_001505B0`](pal/core/func_001505B0.c) | pal/core | 140 | SIZE ours 132 / disc 140; bindings/semantics unapproved |
| [`func_00159718`](pal/core/func_00159718.c) | pal/core | 36 | PAL code and relocations match all 36 bytes. The native source name is already owned by src/core/00159718.c. |
| [`func_003FE788`](pal/game/func_003FE788.c) | pal/game | 68 | SIZE 64/68; typed pointer-entry loop; native internal NOP and branch layout remain |
| [`func_003FE980`](pal/game/func_003FE980.c) | pal/game | 104 | 14/26 (53.85%) relocation-masked positional words; 104/104 candidate/target bytes. The matched callees forward eight registers; remaining call inputs are unspecified. |
| [`func_003FF720`](pal/game/func_003FF720.c) | pal/game | 104 | 21/26 (80.77%) relocation-masked positional words; 104/104 candidate/target bytes. The D_003CCEC0 pointee and owner are unknown. |
| [`func_00404C70`](pal/game/func_00404C70.c) | pal/game | 48 | 7/12 (58.33%) relocation-masked positional words; 28/48 candidate/target bytes. Historical 48-byte comparison. The current PAL checker selects the mapped 28-byte entry. |
| [`func_0040EA30`](pal/game/func_0040EA30.c) | pal/game | 64 | SIZE ours 56 / disc 64; bindings/semantics unapproved |
| [`func_00413B10`](pal/game/func_00413B10.c) | pal/game | 60 | 2/15 (13.33%) relocation-masked positional words; 56/60 candidate/target bytes. Recorded extent includes bytes from a separately declared function; callback prototype is hypothetical. |
| [`func_00477FA8`](pal/game/func_00477FA8.c) | pal/game | 64 | SIZE ours 72 / disc 64; bindings/semantics unapproved |
| [`func_004889C0`](pal/game/func_004889C0.c) | pal/game | 152 | SIZE ours 144 / disc 152; two native pre-divide NOPs and consequent branch/tail differences |
| [`func_0048BAB0`](pal/game/func_0048BAB0.c) | pal/game | 168 | 148B/native168B; direct sign/NEG recovered, selected-bound/common SUB and missing two reachable pre-DIV NOPs remain; FP/max/return/loop continuations differ. |
| [`func_004A30F8`](pal/game/func_004A30F8.c) | pal/game | 92 | 10/23 (43.48%) relocation-masked positional words; 100/92 candidate/target bytes. Two extra words; aggregate layout and callee contracts remain hypotheses. |
| [`func_004AEC70`](pal/game/func_004AEC70.c) | pal/game | 116 | SIZE 112/116; symbolic table/format, all16 program bindings checked; native register copy and scheduling unresolved |
| [`func_004C01D0`](pal/game/func_004C01D0.c) | pal/game | 328 | SIZE ours 316 / disc 328; bindings/semantics unapproved |
| [`func_004C7AE8`](pal/game/func_004C7AE8.c) | pal/game | 272 | SIZE 264/272; symbolic table and loaded entry pointers, all16 program bindings checked; allocation and branch layout unresolved |
| [`func_004CB780`](pal/game/func_004CB780.c) | pal/game | 92 | SIZE 88/92; three scalar bindings checked unmasked at all49 callable copies; result-copy/common-return join unresolved |
| [`func_004D1A70`](pal/game/func_004D1A70.c) | pal/game | 68 | 12/17 (70.59%) relocation-masked positional words; 68/68 candidate/target bytes. Table extent and overlapping byte views remain unproved. |
| [`func_004EF820`](pal/game/func_004EF820.c) | pal/game | 360 | SIZE ours 344 / disc 360; bindings/semantics unapproved |
| [`func_004F2EA0`](pal/game/func_004F2EA0.c) | pal/game | 100 | 19/25 (76.00%) relocation-masked positional words; 100/100 candidate/target bytes. The draft reloads the global while the target polls a cached pointer; polling semantics remain unresolved. |
| [`func_004F60A8`](pal/game/func_004F60A8.c) | pal/game | 164 | SIZE ours 168 / disc 164; bindings/semantics unapproved |
| [`func_004F9260`](pal/game/func_004F9260.c) | pal/game | 68 | 2/17 (11.76%) relocation-masked positional words; 72/68 candidate/target bytes. One extra word is emitted; existing global owner is referenced by extern. |
| [`func_00503850`](pal/game/func_00503850.c) | pal/game | 104 | 24/26 (92.31%) relocation-masked positional words; 104/104 candidate/target bytes. Two scheduling/register words differ; mapped callee signatures are used. |
| [`func_0054C408`](pal/game/func_0054C408.c) | pal/game | 168 | One-input callee contract retained; frame, branch/result and delay scheduling differ. |
| [`func_01EBF978`](pal/net/func_01EBF978.c) | pal/net | 88 | SIZE ours 84 / disc 88; bindings/semantics unapproved |
| [`func_01EC8F00`](pal/net/func_01EC8F00.c) | pal/net | 100 | 13/25 (52.00%) relocation-masked positional words; 100/100 candidate/target bytes. Existing caller prototype conflicts; the returned pointer needs a readable +12 word. |
| [`func_01ECCCD8`](pal/net/func_01ECCCD8.c) | pal/net | 108 | 14/27 (51.85%) relocation-masked positional words; 108/108 candidate/target bytes. Callee interfaces, global ownership and pointer extents remain unproved. |
| [`func_01EE94F8`](pal/net/func_01EE94F8.c) | pal/net | 100 | 20/25 (80.00%) relocation-masked positional words; 100/100 candidate/target bytes. Callee func_01EF0748 argument contract conflicts with its published void prototype; requires reconciliation. |
| [`func_01EECC40`](pal/net/func_01EECC40.c) | pal/net | 72 | BYTES 19/72 (8 words differ). Dispatches with mode zero and depth 200000. Prologue and argument setup order differ. |
| [`func_01EECCF4`](pal/net/func_01EECCF4.c) | pal/net | 68 | BYTES 10/68 (3 words differ). Dispatches with the supplied mode and depth 100000, omitting the third input float. The vtable load, ra save and first float move are reordered. |
| [`func_01EED598`](pal/net/func_01EED598.c) | pal/net | 16 | PAL code and relocations match all 16 bytes. The native source name is already owned by src/net/01EED598.c. |
| [`func_01EEF83C`](pal/net/func_01EEF83C.c) | pal/net | 104 | 21/26 (80.77%) relocation-masked positional words; 104/104 candidate/target bytes. Scalar global declaration conflicts with existing pointer-array declaration; return ABI remains a hypothesis. |
| [`func_01EF587C`](pal/net/func_01EF587C.c) | pal/net | 16 | PAL code and relocations match all 16 bytes. The native source name is already owned by src/net/01EF587C.c. |
| [`func_01F07320`](pal/net/func_01F07320.c) | pal/net | 140 | SIZE ours 136 / disc 140. See the archived bounds and ABI notes. |
| [`func_01F09B50`](pal/net/func_01F09B50.c) | pal/net | 108 | 25/27 (92.59%) relocation-masked positional words; 108/108 candidate/target bytes. Branch-likely instructions differ; return declaration, global allocation and input bounds remain unproved. |
| [`func_01F0BF70`](pal/net/func_01F0BF70.c) | pal/net | 108 | 17/27 (62.96%) relocation-masked positional words; 108/108 candidate/target bytes. Wrapper return ABI and -O1 recipe remain unproved. |
| [`func_01F0C22C`](pal/net/func_01F0C22C.c) | pal/net | 96 | 21/24 (87.50%) relocation-masked positional words; 96/96 candidate/target bytes. Global storage and the indirect method ABI remain unknown. |
| [`func_L00_004EF400`](pal/l00_multiplayer_menu/func_L00_004EF400.c) | pal/l00_multiplayer_menu | 92 | 12/23 (52.17%) relocation-masked positional words; 92/92 candidate/target bytes. Callee signatures and stack-buffer contract remain hypotheses. |
| [`func_L00_0051F2C0`](pal/l00_multiplayer_menu/func_L00_0051F2C0.c) | pal/l00_multiplayer_menu | 64 | 15/16 (93.75%) relocation-masked positional words; 60/64 candidate/target bytes. One trailing word after return omitted; callback ABI remains unproved. |
| [`func_L00_005212C8`](pal/l00_multiplayer_menu/func_L00_005212C8.c) | pal/l00_multiplayer_menu | 60 | 13/15 (86.67%) relocation-masked positional words; 52/60 candidate/target bytes. Two words after return are omitted; callback ABI is unknown. |
| [`func_L00_005414C8`](pal/l00_multiplayer_menu/func_L00_005414C8.c) | pal/l00_multiplayer_menu | 56 | 8/14 (57.14%) relocation-masked positional words; 36/56 candidate/target bytes. One call delay slot differs and five words after return are omitted. |
| [`func_L00_00541DF8`](pal/l00_multiplayer_menu/func_L00_00541DF8.c) | pal/l00_multiplayer_menu | 208 | 51/52 (98.08%) relocation-masked positional words; 204/208 bytes; trailing word after return omitted; callee types remain hypotheses. |
| [`func_L00_005C2078`](pal/l00_multiplayer_menu/func_L00_005C2078.c) | pal/l00_multiplayer_menu | 428 | Still424B versus native428B. Output/masked-value registers, branch-delay constant allocation, final branch extent and six-byte arm store scheduling differ. |
| [`func_L00_005C48C8`](pal/shared/func_L00_005C48C8.c) | pal/shared | 356 | SIZE ours 352 / disc 356; bindings/semantics unapproved |
| [`func_L00_006969F0`](pal/shared/func_L00_006969F0.c) | pal/shared | 120 | SIZE ours 124 / disc 120; bindings/semantics unapproved |
| [`func_L00_006CF328`](pal/shared/func_L00_006CF328.c) | pal/shared | 84 | BYTES 4/84 (1 word differs). The result narrowing instruction replaces a register move at +0x38. All 14 PAL overlays give the same result and the player query call relocation matches in each. |
| [`func_L00_006BED98`](pal/shared/func_L00_006BED98.c) | pal/shared | 52 | SIZE 56/52, compiler materializes a zero quadword and schedules stores differently |
| [`func_L00_006F2158`](pal/shared/func_L00_006F2158.c) | pal/shared | 364 | SIZE ours 360 / disc 364; bindings/semantics unapproved |
| [`func_L00_0070D7D8`](pal/l00_multiplayer_menu/func_L00_0070D7D8.c) | pal/l00_multiplayer_menu | 48 | 0/12 (0.00%) relocation-masked positional words; 64/48 candidate/target bytes. All 12 target positions differ and four extra words are emitted; pointer validity is assumed. |
| [`func_L00_0070DDF8`](pal/l00_multiplayer_menu/func_L00_0070DDF8.c) | pal/l00_multiplayer_menu | 184 | SIZE ours 200 / disc 184; bindings/semantics unapproved |
| [`func_L00_0071BBE0`](pal/l00_multiplayer_menu/func_L00_0071BBE0.c) | pal/l00_multiplayer_menu | 84 | 7/21 (33.33%) relocation-masked positional words; 88/84 candidate/target bytes. One extra word; four-slot data view and index domain require review. |
| [`func_L00_00727320`](pal/l00_multiplayer_menu/func_L00_00727320.c) | pal/l00_multiplayer_menu | 144 | SIZE 140/144. The compiler coalesces the context base and puts the profile load in a branch-likely slot. This revision uses the existing pointer declarations in place of the earlier draft's literal addresses. |
| [`func_L00_00773D98`](pal/l00_multiplayer_menu/func_L00_00773D98.c) | pal/l00_multiplayer_menu | 80 | 13/20 (65.00%) relocation-masked positional words; 80/80 candidate/target bytes. Indirect callback and return ABI remain unproved. |
| [`func_L01_003CC778`](pal/shared/func_L01_003CC778.c) | pal/shared | 112 | SIZE ours 124 / disc 112; bindings/semantics unapproved |
| [`func_L01_003CD2D8`](pal/shared/func_L01_003CD2D8.c) | pal/shared | 40 | SIZE ours 44 / disc 40; bindings/semantics unapproved |
| [`func_L01_00427B10`](pal/shared/func_L01_00427B10.c) | pal/shared | 364 | SIZE ours 360 / disc 364; bindings/semantics unapproved |
| [`func_L01_00428B58`](pal/l01_dreadzone_station/func_L01_00428B58.c) | pal/l01_dreadzone_station | 120 | 20/30 (66.67%) relocation-masked positional words; 124/120 candidate/target bytes, one extra word. Pointee bounds and return usage remain unproved. |
| [`func_L01_00434608`](pal/l01_dreadzone_station/func_L01_00434608.c) | pal/l01_dreadzone_station | 80 | 8/20 (40.00%) relocation-masked positional words; 76/80 candidate/target bytes. Shared context type needs reconciliation across existing callers. |
| [`func_L01_0045C538`](pal/l01_dreadzone_station/func_L01_0045C538.c) | pal/l01_dreadzone_station | 104 | 15/26 (57.69%) relocation-masked positional words; 104/104 candidate/target bytes. Pointee bounds, alignment and return usage remain unproved. |
| [`func_L01_0045D358`](pal/shared/func_L01_0045D358.c) | pal/shared | 40 | SIZE ours 36 / disc 40; bindings/semantics unapproved |
| [`func_L01_0046AA98`](pal/l01_dreadzone_station/func_L01_0046AA98.c) | pal/l01_dreadzone_station | 60 | 12/15 (80.00%) relocation-masked positional words; 60/60 candidate/target bytes. Parameter and callee types are hypotheses. |
| [`func_L01_0048CCA8`](pal/l01_dreadzone_station/func_L01_0048CCA8.c) | pal/l01_dreadzone_station | 72 | 11/18 (61.11%) relocation-masked positional words; 72/72 candidate/target bytes. Float-register caller/callee contract remains unresolved. |
| [`func_L01_0049CCA8`](pal/shared/func_L01_0049CCA8.c) | pal/shared | 60 | SIZE ours 64 / disc 60; bindings/semantics unapproved |
| [`func_L01_004B0758`](pal/shared/func_L01_004B0758.c) | pal/shared | 152 | SIZE ours 144 / disc 152; bindings/semantics unapproved |
| [`func_L01_004B8B90`](pal/l01_dreadzone_station/func_L01_004B8B90.c) | pal/l01_dreadzone_station | 104 | 23/26 (88.46%) relocation-masked positional words; 104/104 candidate/target bytes. Callee return declaration conflicts with existing PAL callers and remains unproved. |
| [`func_L01_004E64A0`](pal/l01_dreadzone_station/func_L01_004E64A0.c) | pal/l01_dreadzone_station | 72 | 14/18 (77.78%) relocation-masked positional words; 72/72 candidate/target bytes. Callee return and pointer types are hypotheses. |
| [`func_L01_004EF0A0`](pal/l01_dreadzone_station/func_L01_004EF0A0.c) | pal/l01_dreadzone_station | 52 | 10/13 (76.92%) relocation-masked positional words; 52/52 candidate/target bytes. Fallback instruction scheduling differs; field types are hypotheses. |
| [`func_L01_004F1D78`](pal/l01_dreadzone_station/func_L01_004F1D78.c) | pal/l01_dreadzone_station | 88 | 13/22 (59.09%) relocation-masked positional words; 92/88 candidate/target bytes. One extra word; global extent and indirect callee ABI remain unproved. |
| [`func_L01_004F5108`](pal/shared/func_L01_004F5108.c) | pal/shared | 180 | SIZE ours 176 / disc 180 at all 12 placements. Restores the full-word explicit ID, signed fallback ID and floating-point timing test. The mapped predicate resolves in all copies; FP registers and the branch-likely result join remain different. |
| [`func_L01_004FF540`](pal/shared/func_L01_004FF540.c) | pal/shared | 132 | SIZE ours 128 / disc 132; bindings/semantics unapproved |
| [`func_L01_00527138`](pal/shared/func_L01_00527138.c) | pal/shared | 100 | SIZE ours 96 / disc 100; bindings/semantics unapproved |
| [`func_L01_00570278`](pal/l01_dreadzone_station/func_L01_00570278.c) | pal/l01_dreadzone_station | 44 | 10/11 (90.91%) relocation-masked positional instructions; 44/44 bytes; addu operand order differs. |
| [`func_L01_005883D8`](pal/l01_dreadzone_station/func_L01_005883D8.c) | pal/l01_dreadzone_station | 72 | 16/18 (88.89%) relocation-masked positional words; 72/72 candidate/target bytes. Global store addressing differs; forwarded callback interface remains uncertain. |
| [`func_L01_00598DF8`](pal/shared/func_L01_00598DF8.c) | pal/shared | 68 | BYTES 12/68 (4 words differ). The absolute-value sequence and final pointer-store schedule differ in every PAL placement. |
| [`func_L01_00653F88`](pal/shared/func_L01_00653F88.c) | pal/shared | 76 | BYTES 10/76 (4 words differ). The final return sequence differs in all 13 PAL placements. Every pointer-table relocation matches. |
| [`func_L02_003C5B40`](pal/shared/func_L02_003C5B40.c) | pal/shared | 176 | SIZE ours 160 / disc 176; bindings/semantics unapproved |
| [`func_L02_004D1630`](pal/l02_catacrom_graveyard/func_L02_004D1630.c) | pal/l02_catacrom_graveyard | 36 | BYTES 8/36 (2 words differ). The compiler inverts the signed comparison of the second field. There are no relocations. |
| [`func_L05_004C3860`](pal/l05_dark_cathedral/func_L05_004C3860.c) | pal/l05_dark_cathedral | 36 | SIZE ours 32 / disc 36; bindings/semantics unapproved |
| [`func_L41_003E3370`](pal/l41_battledome_tower/func_L41_003E3370.c) | pal/l41_battledome_tower | 92 | 13/23 (56.52%) relocation-masked positional words; 96/92 candidate/target bytes. Global and argument types are hypotheses. |
| [`func_00163298`](pal/core/func_00163298.c) | pal/core | 112 | BYTES 80/112 (26 words differ) Differing instruction offsets include 0x4, 0x8, 0xC, 0x10 and later offsets. |
| [`func_0043B2F8`](pal/game/func_0043B2F8.c) | pal/game | 500 | BYTES 86/500 (40 words differ) Differing instruction offsets include 0xB4, 0xBC, 0xC0, 0xC8 and later offsets. |
| [`func_00454328`](pal/game/func_00454328.c) | pal/game | 72 | SIZE ours 68 / disc 72 |
| [`func_00454370`](pal/game/func_00454370.c) | pal/game | 72 | SIZE ours 68 / disc 72 |
| [`func_00454410`](pal/game/func_00454410.c) | pal/game | 56 | BYTES 26/56 (10 words differ) on all 16 placements. The upper branch doubles pi before subtracting the angle distance. Float scheduling still differs. |
| [`func_0045EE70`](pal/game/func_0045EE70.c) | pal/game | 180 | BYTES 29/180 (11 words differ) Differing instruction offsets include 0xC, 0x14, 0x18, 0x20 and later offsets. |
| [`func_00460C38`](pal/game/func_00460C38.c) | pal/game | 80 | BYTES 11/80 (5 words differ) in main and frontbin. Only the count load and entry guard differ. |
| [`func_00460C88`](pal/game/func_00460C88.c) | pal/game | 80 | BYTES 11/80 (5 words differ) in main and frontbin. Only the count load and entry guard differ. |
| [`func_00460CD8`](pal/game/func_00460CD8.c) | pal/game | 80 | BYTES 11/80 (5 words differ) in main and frontbin. Only the count load and entry guard differ. |
| [`func_00470970`](pal/game/func_00470970.c) | pal/game | 32 | BYTES 6/32 (4 words differ). The accumulator uses a1 where retail uses v0. All 16 PAL placements are byte-identical and have no relocations. |
| [`func_004709A8`](pal/game/func_004709A8.c) | pal/game | 40 | BYTES 15/40 (9 words differ). The packed load uses lw instead of lwu and the temporaries use different registers. All 16 PAL placements are byte-identical and have no relocations. |
| [`func_00476020`](pal/game/func_00476020.c) | pal/game | 88 | BYTES 24/88 (8 words differ) Differing instruction offsets include 0x8, 0xC, 0x10, 0x14 and later offsets. |
| [`func_0048B280`](pal/game/func_0048B280.c) | pal/game | 232 | BYTES 7/232 (7 words differ) Differing instruction offsets include 0x14, 0x1C, 0x38, 0x40 and later offsets. |
| [`func_0048B4E8`](pal/game/func_0048B4E8.c) | pal/game | 532 | SIZE ours 516 / disc 532 |
| [`func_0048B778`](pal/game/func_0048B778.c) | pal/game | 500 | SIZE ours 460 / disc 500 |
| [`func_00494088`](pal/game/func_00494088.c) | pal/game | 288 | BYTES 4/288 (2 words differ) Differing instruction offsets include 0xE0, 0xE4. |
| [`func_004A9B40`](pal/game/func_004A9B40.c) | pal/game | 172 | SIZE 192/172. The compiler emits comparisons and moves for the two clamps in place of max.s and min.s. |
| [`func_004A9E60`](pal/game/func_004A9E60.c) | pal/game | 428 | BYTES 18/428 (6 words differ). The surviving SN mismatch is control-flow scheduling at +0x68, +0x6C, +0x70, +0x98, +0x9C and +0xA4. The normal menu contract supplies valid roster and row indices, a live hero inventory pointer, and eight handle/feature entries. The typed row removes the signed left shift of the published draft. Stock main positional references: 26/26; unresolved: 0. |
| [`func_004ABDF8`](pal/game/func_004ABDF8.c) | pal/game | 164 | BYTES 21/164. Eleven words differ. Retail also copies the row address to two argument registers and rebuilds the first argument. |
| [`func_004B0110`](pal/game/func_004B0110.c) | pal/game | 184 | BYTES 6/184 (2 words differ) The two argument loads are reversed. The draft retains the callee's established C prototype. |
| [`func_004B34D8`](pal/game/func_004B34D8.c) | pal/game | 220 | BYTES 38/220 (16 words differ). Uses the shared flow layout and the actual menu label group. Float and prologue scheduling differ. |
| [`func_004B74C8`](pal/game/func_004B74C8.c) | pal/game | 356 | SIZE ours 352 / disc 356. The body fixes the table arithmetic operands and registration ABI while remaining four bytes short. Condition rewrites all reused the same compare into a3. The cast-based record address uses unsigned target-width arithmetic, and the first word access assumes a valid 0x1F8 menu record. The EE ABI carries pointer words in the same integer-sized parameter registers. Stock main positional references: 6/27; unresolved: 0. |
| [`func_004B9818`](pal/game/func_004B9818.c) | pal/game | 184 | SIZE ours 176 / disc 184. The unsigned base/offset arithmetic avoids signed shift overflow and keeps more distinct adds, but still shares saved registers. Reads are the s32 label members of a valid selected PalResidentOption, selected by an initialized PalResidentOptionState. Stock main positional references: 2/9; unresolved: 0. |
| [`func_004BFCC8`](pal/game/func_004BFCC8.c) | pal/game | 136 | SIZE ours 128 / disc 136 |
| [`func_004C0318`](pal/game/func_004C0318.c) | pal/game | 360 | BYTES 39/360 (19 words differ). The compiler selects an intermediate constant-return path and different count and flag temporaries. Two state-load relocation positions still differ in each copy. The active slot and the positive count require initialized row storage and valid payloads. The loop snapshots the count and selected level after the provider calls. The first use of D_0021DE98 is GP-relative in the call delay slot. Both subsequent uses use address halves. The existing audit verifies one physical target in every copy, while the D_0030B358 rows absent from the stock map are supplied temporarily for frontbin and the levels. All six mapped callees bind at the retail positions in each of the 16 copies. Stock main positional references: 11/13; unresolved: 0. December 8 follow-up recorded in the draft. |
| [`func_004C0480`](pal/game/func_004C0480.c) | pal/game | 188 | BYTES 3/188 (3 words differ) Differing instruction offsets include 0x44, 0x58, 0x64. |
| [`func_004C0540`](pal/game/func_004C0540.c) | pal/game | 188 | BYTES 3/188 (3 words differ) Differing instruction offsets include 0x44, 0x58, 0x64. |
| [`func_004C3FD0`](pal/game/func_004C3FD0.c) | pal/game | 168 | BYTES 2/168. One addition swaps the two source registers. The remaining words match. |
| [`func_004C7BF8`](pal/game/func_004C7BF8.c) | pal/game | 752 | Masked match, 752 bytes. Main PAL relocations pass. Frontbin and the level copies still need data bindings and resident callee mappings. |
| [`func_004C9988`](pal/game/func_004C9988.c) | pal/game | 272 | BYTES 50/272 (19 words differ). The list, count and last-index register allocations remain different through +0x94. A list address materialization remains positionally different with the temporary map. The populated row storage needs 64 entries of 0x24 bytes within the containing menu. The list flag at +0x94 belongs to that same enclosing object. The C owners of the existing list operations expose private views that would need a common declaration before integration in the build. Frontend list storage rows are absent from the stock map. The temporary data audit restores one positional reference in frontbin and each overlay. Frontbin func_004E6F70 remains a stock callee mismatch. The PAL pair catalogue identifies the target as 004E6870 at that call, and the level catalogue establishes the 14 overlay targets. The ordered direct call evidence agrees for all 16 copies. It does not imply a source signature approval for the still-unmatched PAL row builder. Stock main positional references: 9/10; unresolved: 0. |
| [`func_004CBF90`](pal/game/func_004CBF90.c) | pal/game | 88 | BYTES 1/88, sources of the add are reversed |
| [`func_004CDD68`](pal/game/func_004CDD68.c) | pal/game | 264 | BYTES 32/264. Seventeen words differ. The array initializer keeps the base in a different register and reorders its first stores and the small-data flag. |
| [`func_004D8AD8`](pal/game/func_004D8AD8.c) | pal/game | 384 | SIZE ours 404 / disc 384. The selected text buffer D_00221BF8__pal remains an unsized external holding the prior PAL draft's identity. Both its C storage owner and its writable extent are unresolved. The separate overlay word D_00221BF8 and the former eight-byte placeholder provide no evidence for the extent of this resident buffer. The C providers expose incompatible declarations of D_0031FF90 and D_31FF90. Their PAL address correlation is recorded separately from C typing. The views and the formatter's output bounds require reconciliation before a build integration. The reconstructed body assumes a valid current slot, initialized table with an in-range selected index, and enough writable text storage for both formatter calls. The candidate adds no substitute storage or bounds guesses. PAL 00498618 is the locale-aware formatter and differs from US 004979A8. It stays a direct PAL import. PAL 004D8DF8 is the native counterpart of the retained func_004D7EE0 near. The stock relocation audit lacks that mapped C alias even where its call position agrees. The independent catalogue evidence verifies the actual destinations of both providers across the 16 programs. Temporary data bindings improve frontbin and level positional references from 3/23 to 5/23. Eighteen positional mismatches remain in every program. The later calls are shifted by address materialization and scheduling changes, with their targets independently verified. The audit records physical buffer addresses and ordered call targets. These facts leave the C provider contracts and buffer allocation open. Stock main positional references: 5/23; unresolved: 0. |
| [`func_004EE7E0`](pal/game/func_004EE7E0.c) | pal/game | 72 | Current stock checker reports SIZE ours 72 / disc 16. Earlier comparison reported BYTES 6/72 (2 words differ). The global address setup and index initialization trade places in all 16 PAL bodies. The compiler moves the high half out of the first branch delay slot. |
| [`func_004F6780`](pal/game/func_004F6780.c) | pal/game | 360 | BYTES 14/360 (6 words differ) Differing instruction offsets include 0x0, 0x4, 0x8, 0xC and later offsets. |
| [`func_004F79E0`](pal/game/func_004F79E0.c) | pal/game | 380 | BYTES 8/380 (8 words differ). Four saved-register stack slots and their restores differ. Command shifts and the count increment use defined unsigned wrap; the tail calls the shared C owner. All 32 references across 16 PAL placements are verified. |
| [`func_004FA700`](pal/game/func_004FA700.c) | pal/game | 228 | BYTES 4/228 (4 words differ) Differing instruction offsets include 0x8, 0x3C, 0x88, 0xA0. |
| [`func_00511F00`](pal/game/func_00511F00.c) | pal/game | 128 | SIZE ours 132 / disc 128 |
| [`func_005120D8`](pal/game/func_005120D8.c) | pal/game | 72 | BYTES 13/72 (6 words differ) Differing instruction offsets include 0x8, 0xC, 0x10, 0x14 and later offsets. |
| [`func_00512470`](pal/game/func_00512470.c) | pal/game | 176 | BYTES 108/176 (39 words differ) Differing instruction offsets include 0x4, 0x8, 0xC, 0x10 and later offsets. |
| [`func_00514498`](pal/game/func_00514498.c) | pal/game | 412 | BYTES 10/412 (5 words differ) Differing instruction offsets include 0x98, 0xA0, 0xEC, 0xF4 and later offsets. |
| [`func_0051BFA8`](pal/game/func_0051BFA8.c) | pal/game | 196 | BYTES 3/196 (2 words differ) Differing instruction offsets include 0x84, 0x88. |
| [`func_00522410`](pal/game/func_00522410.c) | pal/game | 156 | BYTES 42/156 (26 words differ) Differing instruction offsets include 0x0, 0x4, 0x8, 0xC and later offsets. |
| [`func_005411A0`](pal/game/func_005411A0.c) | pal/game | 260 | SIZE ours 256 / disc 260 |
| [`func_00549010`](pal/game/func_00549010.c) | pal/game | 64 | BYTES 3/64 (2 words differ) in all 16 copies. The return value initialization and conditional move differ. |
| [`func_005497E8`](pal/game/func_005497E8.c) | pal/game | 276 | BYTES 15/276 (5 words differ) Differing instruction offsets include 0x24, 0x28, 0x30, 0x34 and later offsets. |
| [`func_L00_004F0288`](pal/l00_multiplayer_menu/func_L00_004F0288.c) | pal/l00_multiplayer_menu | 152 | BYTES 12/152 (5 words). Split-address register, branch-likely instruction and status-store scheduling differ. |
| [`func_L00_004F1C38`](pal/l00_multiplayer_menu/func_L00_004F1C38.c) | pal/l00_multiplayer_menu | 24 | BYTES 2/24 (2 words differ). The mask and OR use a0 instead of v1. The two L00 callers pass 2 and 5 and use the halfword results. |
| [`func_L00_004F89C8`](pal/l00_multiplayer_menu/func_L00_004F89C8.c) | pal/l00_multiplayer_menu | 440 | SIZE ours 436 / disc 440 |
| [`func_L00_004F8B98`](pal/l00_multiplayer_menu/func_L00_004F8B98.c) | pal/l00_multiplayer_menu | 24 | BYTES 2/24 (2 words differ). The right key uses t7 instead of v1. The signed result conversion is in the return delay slot. |
| [func_L00_004FC120](pal/l00_multiplayer_menu/func_L00_004FC120.c) | pal/l00_multiplayer_menu | 164 | BYTES 10/164. Ten words differ because $s0 and $s2 hold the remaining count and cursor in the reverse order. |
| [`func_L00_004FE0C8`](pal/l00_multiplayer_menu/func_L00_004FE0C8.c) | pal/l00_multiplayer_menu | 276 | SIZE 272/276. Indexed fill uses the shared dispatch record layout. The aligned diagnostic improves from 40 to 21 words. The wider 376-byte extent includes two further entries. |
| [func_L00_004FE418](pal/l00_multiplayer_menu/func_L00_004FE418.c) | pal/l00_multiplayer_menu | 200 | BYTES 44/200. Register allocation and the layout of the allocation-failure path still differ. |
| [`func_L00_004FE7C8`](pal/l00_multiplayer_menu/func_L00_004FE7C8.c) | pal/l00_multiplayer_menu | 192 | SIZE 160/192. The compiler shares two error exits that the retail layout keeps apart. |
| [func_L00_004FE948](pal/l00_multiplayer_menu/func_L00_004FE948.c) | pal/l00_multiplayer_menu | 300 | BYTES 4/300 (4 words differ). The two saved registers holding fields 0x94 and 0xF8 are exchanged on load and restore. |
| [func_L00_004FEAE0](pal/l00_multiplayer_menu/func_L00_004FEAE0.c) | pal/l00_multiplayer_menu | 268 | SIZE 256/268. For command 11, the compiler uses a signed word load. Retail loads the 64-bit field, sign-extends its low word, then moves the result. |
| [func_L00_004FEF10](pal/l00_multiplayer_menu/func_L00_004FEF10.c) | pal/l00_multiplayer_menu | 264 | SIZE ours 252 / disc 264. Pointer-table setup and the key search are reconstructed. The base address and loop schedule still differ. |
| [func_L00_004FF060](pal/l00_multiplayer_menu/func_L00_004FF060.c) | pal/l00_multiplayer_menu | 328 | SIZE ours 332 / disc 328. All six call sites and relocations match. Flag-test registers and the last retry epilogue differ. |
| [func_L00_004FF1A8](pal/l00_multiplayer_menu/func_L00_004FF1A8.c) | pal/l00_multiplayer_menu | 344 | BYTES 33/344. The two request paths and pending byte count are reconstructed. Result registers and branch delay slots still differ. |
| [func_L00_00500AF8](pal/l00_multiplayer_menu/func_L00_00500AF8.c) | pal/l00_multiplayer_menu | 272 | SIZE 284/272 with ee29. The final flush becomes a sibling jump. The stock SN profile is 276 bytes. |
| [func_L00_005013B8](pal/l00_multiplayer_menu/func_L00_005013B8.c) | pal/l00_multiplayer_menu | 424 | SIZE 420/424. Releases when the alternate slot is null, following the retail branch. Register allocation and both error paths still differ. The wrapper at 0x00501560 has its own entry. |
| [func_L00_005026A8](pal/l00_multiplayer_menu/func_L00_005026A8.c) | pal/l00_multiplayer_menu | 2036 | SIZE 2068/2036. The switch preserves the state transitions. Saved constants, branch form and sign-extension scheduling differ. |
| [`func_L00_0050D6F8`](pal/l00_multiplayer_menu/func_L00_0050D6F8.c) | pal/l00_multiplayer_menu | 100 | SIZE 92/100. On the reachable 92-byte body, 32 bytes differ in 12 words. The handler call resolves to PAL L00 00532E10. Call setup and result scheduling remain different; the catalogue includes eight bytes after the return delay slot. |
| [`func_L00_0050DE30`](pal/l00_multiplayer_menu/func_L00_0050DE30.c) | pal/l00_multiplayer_menu | 100 | SIZE 92/100. On the reachable 92-byte body, 32 bytes differ in 12 words. The handler call resolves to PAL L00 00533038. Call setup and result scheduling remain different; the catalogue includes eight bytes after the return delay slot. |
| [`func_L00_005114F0`](pal/l00_multiplayer_menu/func_L00_005114F0.c) | pal/l00_multiplayer_menu | 152 | BYTES 7/152 (7 words differ). The RPC client and retry counter use opposite saved registers. The four PAL bodies are byte-identical and all eight call relocations match. |
| [func_L00_005174C0](pal/l00_multiplayer_menu/func_L00_005174C0.c) | pal/l00_multiplayer_menu | 196 | BYTES 17/196. The saved registers for the buffer and length remain exchanged. The error logger takes a nullable string. |
| [func_L00_0051A0F8](pal/l00_multiplayer_menu/func_L00_0051A0F8.c) | pal/l00_multiplayer_menu | 196 | BYTES 16/196. The two argument moves and the two sign-extension instructions are scheduled in opposite order before the tail call. |
| [`func_L00_0051A850`](pal/l00_multiplayer_menu/func_L00_0051A850.c) | pal/l00_multiplayer_menu | 128 | BYTES 1/128 (1 word differs). The first null branch reaches the error path through the cleanup guard. |
| [`func_L00_0051AC40`](pal/l00_multiplayer_menu/func_L00_0051AC40.c) | pal/l00_multiplayer_menu | 116 | BYTES 1/116 (1 word differs). The first null branch reaches the error path through the cleanup guard. The checker excludes one trailing fill word. |
| [`func_L00_0051AF08`](pal/l00_multiplayer_menu/func_L00_0051AF08.c) | pal/l00_multiplayer_menu | 316 | BYTES 5/316 (2 words differ) Differing instruction offsets include 0xEC, 0xF0. |
| [func_L00_0051BB20](pal/l00_multiplayer_menu/func_L00_0051BB20.c) | pal/l00_multiplayer_menu | 548 | BYTES 143/548 (64 words differ). The checksum and 18 mixing rounds are recovered. Pointer bases and scheduling differ in both loops. |
| [`func_L00_0051C6B8`](pal/l00_multiplayer_menu/func_L00_0051C6B8.c) | pal/l00_multiplayer_menu | 216 | BYTES 90/216. The lookup follows up to ten indirect links. Null checks, loop entry and return branches differ. |
| [`func_L00_0051CA48`](pal/l00_multiplayer_menu/func_L00_0051CA48.c) | pal/l00_multiplayer_menu | 248 | SIZE ours 260 / disc 248. Hashes the tagged value through one of four branches. Dispatch delay slots and the packing of tag and hash differ. |
| [`func_L00_0051DBB8`](pal/l00_multiplayer_menu/func_L00_0051DBB8.c) | pal/l00_multiplayer_menu | 444 | BYTES 3/444 (2 words differ) Differing instruction offsets include 0x158, 0x160. |
| [func_L00_00520BE8](pal/l00_multiplayer_menu/func_L00_00520BE8.c) | pal/l00_multiplayer_menu | 136 | SIZE ours 132 / disc 136. The positive-capacity guard uses a direct branch to the epilogue instead of the retail branch-likely and separate exit. |
| [`func_L00_005271D8`](pal/l00_multiplayer_menu/func_L00_005271D8.c) | pal/l00_multiplayer_menu | 208 | BYTES 38/208 (16 words differ). The encoder result uses a different register and the associated header stores are reordered. The direct send call relocation matches. |
| [func_L00_00528B70](pal/l00_multiplayer_menu/func_L00_00528B70.c) | pal/l00_multiplayer_menu | 416 | BYTES 14/416. The container and selected-slot pointers are assigned to $s4 and $s5 in the reverse order. |
| [`func_L00_0052E250`](pal/l00_multiplayer_menu/func_L00_0052E250.c) | pal/l00_multiplayer_menu | 396 | SIZE 400/396. Compares tagged fields after the records report the same type. The paired address/length locals give the retail frame, with four bytes of extra code and register differences. |
| [`func_L00_00531400`](pal/l00_multiplayer_menu/func_L00_00531400.c) | pal/l00_multiplayer_menu | 544 | SIZE 552/544. XORs each input block with the previous output before invoking slot +8. Byte-packing order and register allocation differ. |
| [`func_L00_00531620`](pal/l00_multiplayer_menu/func_L00_00531620.c) | pal/l00_multiplayer_menu | 544 | SIZE 552/544. Invokes slot +0xC, XORs its output with the preceding input and saves the current input. Byte-packing order and register allocation differ. |
| [`func_L00_00531BD0`](pal/l00_multiplayer_menu/func_L00_00531BD0.c) | pal/l00_multiplayer_menu | 420 | BYTES 10/420 (8 words differ). The eight differing instructions are in the first two packed input words. The +8 callback slot takes the scratch words as both input and output. Confirm the callback signature and positive 8-byte-granular block sizes. The prior draft compiled to 428 bytes for a 420-byte retail body. Relocation bindings and private interfaces remain unverified. |
| [`func_L00_00531D78`](pal/l00_multiplayer_menu/func_L00_00531D78.c) | pal/l00_multiplayer_menu | 420 | BYTES 10/420 (8 words differ). The eight differing instructions are in the first two packed input words. The +0xC callback slot takes the scratch words as both input and output. Confirm the callback signature and positive 8-byte-granular block sizes. The prior draft compiled to 428 bytes for a 420-byte retail body. Relocation bindings and private interfaces remain unverified. |
| [`func_L00_00532668`](pal/l00_multiplayer_menu/func_L00_00532668.c) | pal/l00_multiplayer_menu | 76 | SIZE ours 72 / disc 76. Six aligned instruction differences remain in the early exit and loop. |
| [`func_L00_005329E8`](pal/l00_multiplayer_menu/func_L00_005329E8.c) | pal/l00_multiplayer_menu | 840 | SIZE 820/840. Processes two 32-bit words through the initial permutation, 16 table rounds, and the inverse permutation. The loop uses a different register and table-load schedule. |
| [`func_L00_00533630`](pal/l00_multiplayer_menu/func_L00_00533630.c) | pal/l00_multiplayer_menu | 204 | SIZE 196/204. Folds uppercase ASCII before searching the operation list. The candidate needs a different branch and register schedule in the byte loop. December 8 follow-up recorded in the draft. |
| [`func_L00_00533AC0`](pal/l00_multiplayer_menu/func_L00_00533AC0.c) | pal/l00_multiplayer_menu | 60 | BYTES 4/60 (4 words differ) Differing instruction offsets include 0x10, 0x14, 0x18, 0x24. |
| [`func_L00_00533C78`](pal/l00_multiplayer_menu/func_L00_00533C78.c) | pal/l00_multiplayer_menu | 184 | SIZE 176/184. The lookup returns two record words and a pointer to the remaining words. The entry branch, count reload and register allocation differ. December 8 follow-up recorded in the draft. |
| [`func_L00_00534BD8`](pal/l00_multiplayer_menu/func_L00_00534BD8.c) | pal/l00_multiplayer_menu | 428 | SIZE 416/428. Sets up the record, forwards the fixed-size input, then releases both allocated objects through a common cleanup path. The compiler emits a shorter frame and different return branches. [December 8 follow-up](pal/l00_multiplayer_menu/func_L00_00534BD8.md). |
| [`func_L00_00535650`](pal/l00_multiplayer_menu/func_L00_00535650.c) | pal/l00_multiplayer_menu | 432 | BYTES 61/432. Writes the tag, sign prefix, and payload. The sign and cursor branches still differ. |
| [`func_L00_00535800`](pal/l00_multiplayer_menu/func_L00_00535800.c) | pal/l00_multiplayer_menu | 568 | SIZE 556/568. Decodes the tag and payload, with allocation rollback on error. The two copying branches and their cursor updates differ. |
| [func_L00_00535A38](pal/l00_multiplayer_menu/func_L00_00535A38.c) | pal/l00_multiplayer_menu | 148 | Current stock checker reports SIZE ours 140 / disc 152. Earlier comparison reported SIZE ours 140 / disc 148. The decoder validates the integer type and length and assembles the bytes in order. The loop and returned value use different registers. |
| [`func_L00_00535B80`](pal/l00_multiplayer_menu/func_L00_00535B80.c) | pal/l00_multiplayer_menu | 432 | BYTES 9/428 (3 words differ). Input cursor update and return scheduling differ. All seven relocations agree. One catalogue word is fill. |
| [`func_L00_00536410`](pal/l00_multiplayer_menu/func_L00_00536410.c) | pal/l00_multiplayer_menu | 160 | SIZE 164/160. Eight instruction edits remain after alignment, down from 28. The backward loop uses a different counter register and the final cursor store is outside the return delay slot. |
| [`func_L00_00536690`](pal/l00_multiplayer_menu/func_L00_00536690.c) | pal/l00_multiplayer_menu | 224 | SIZE 216/224. Resolves the input length, grows its storage, and restores the old pointer on allocation failure. The saved pointer and branch schedule differ. |
| [`func_L00_005380B0`](pal/l00_multiplayer_menu/func_L00_005380B0.c) | pal/l00_multiplayer_menu | 312 | BYTES 10/312 (4 words differ). The first subtraction result test and the sign-store and return delay slots differ. |
| [`func_L00_00539068`](pal/l00_multiplayer_menu/func_L00_00539068.c) | pal/l00_multiplayer_menu | 216 | BYTES 1/212 executable bytes. At +0x90 the C stores the new method table from v1 and retail stores it from v0. The final catalogue word is fill. |
| [`func_L00_005392E0`](pal/l00_multiplayer_menu/func_L00_005392E0.c) | pal/l00_multiplayer_menu | 296 | Current stock checker reports BYTES 23/292 (11 words differ). Earlier comparison reported SIZE ours 292 / disc 296. The catalogue includes a fill word. The instruction bytes differ by 23 bytes in 11 words. |
| [`func_L00_0053A330`](pal/l00_multiplayer_menu/func_L00_0053A330.c) | pal/l00_multiplayer_menu | 220 | SIZE ours 228 / disc 220. The four-limb addition uses different loop scheduling and branch delay slots. [Reproduce against the explicit PAL text window](pal/l00_multiplayer_menu/L00_0053A330_0053A410.md). |
| [`func_L00_0053A410`](pal/l00_multiplayer_menu/func_L00_0053A410.c) | pal/l00_multiplayer_menu | 188 | SIZE ours 184 / disc 188. The four-limb subtraction compiles to a shorter function. [Reproduce against the explicit PAL text window](pal/l00_multiplayer_menu/L00_0053A330_0053A410.md). |
| [`func_L00_0053A918`](pal/l00_multiplayer_menu/func_L00_0053A918.c) | pal/l00_multiplayer_menu | 168 | BYTES 21/168 (12 words differ). Canonical table D_00476F88 and the fallback sentinel recover their retail registers. The flags mask and early initializations are reordered and the index and table base still exchange registers. Confirm a compatible shared entry and callback contract. The prior draft was a 164-byte size miss. Relocation bindings and private interfaces remain unverified. |
| [`func_L00_0053C1F0`](pal/l00_multiplayer_menu/func_L00_0053C1F0.c) | pal/l00_multiplayer_menu | 476 | Current stock checker reports SIZE ours 472 / disc 492. Earlier comparison reported SIZE ours 472 / disc 476. The two quotient digits and correction paths are recovered. The compiler schedules the loop count and product temporaries differently. The catalogue includes 16 bytes beyond the epilogue. |
| [`func_L00_0053D968`](pal/l00_multiplayer_menu/func_L00_0053D968.c) | pal/l00_multiplayer_menu | 324 | Current stock checker reports BYTES 151/328 (54 words differ). Earlier comparison reported SIZE ours 328 / disc 324. The two type decoders and ownership-sensitive cleanup are recovered. The reuse path and conditional branches differ. |
| [`func_L00_00540AF8`](pal/l00_multiplayer_menu/func_L00_00540AF8.c) | pal/l00_multiplayer_menu | 392 | BYTES 65/392 (36 words differ). Trims encoded input and decodes four-character groups. Table lookups and loop entry still use different registers. [December 8 follow-up](pal/l00_multiplayer_menu/func_L00_00540AF8.md). |
| [`func_L00_00540F90`](pal/l00_multiplayer_menu/func_L00_00540F90.c) | pal/l00_multiplayer_menu | 372 | Current stock checker reports SIZE ours 368 / disc 376. Earlier comparison reported SIZE ours 368 / disc 372. Flushes the final block, checks the repeated trailing byte and copies the remaining data. Saved registers and loop branches differ. |
| [`func_L00_00541110`](pal/l00_multiplayer_menu/func_L00_00541110.c) | pal/l00_multiplayer_menu | 568 | SIZE ours 536 / disc 568. Feeds the input and optional salt to the configured digest, then fills the two output buffers from successive digests. Stack layout and loop scheduling differ. |
| [`func_L00_00541818`](pal/l00_multiplayer_menu/func_L00_00541818.c) | pal/l00_multiplayer_menu | 276 | BYTES 131/276 (48 words differ). For flag 0x800, accepts lengths from 10 up to the exclusive limit. Delimiter scanning and exit scheduling still differ. |
| [`func_L00_00541930`](pal/l00_multiplayer_menu/func_L00_00541930.c) | pal/l00_multiplayer_menu | 248 | BYTES 37/248 (16 words). Arithmetic association and header-store scheduling differ. |
| [`func_L00_005456B8`](pal/l00_multiplayer_menu/func_L00_005456B8.c) | pal/l00_multiplayer_menu | 332 | Current stock checker reports SIZE ours 316 / disc 396. Earlier comparison reported SIZE ours 316 / disc 332. Unpacks the input, invokes the transform callback, serializes the result and releases both temporaries. The compiler schedules the return and save area differently. The catalogue includes the start of a separate routine. |
| [`func_L00_005461B0`](pal/l00_multiplayer_menu/func_L00_005461B0.c) | pal/l00_multiplayer_menu | 496 | Current stock checker reports SIZE ours 492 / disc 500. Earlier comparison reported SIZE ours 492 / disc 496. Validates the tag against the supplied bit mask, delegates tag 3 and adopts a copied payload. The reused-record branch and cleanup differ. |
| [`func_L00_005463A8`](pal/l00_multiplayer_menu/func_L00_005463A8.c) | pal/l00_multiplayer_menu | 224 | BYTES 4/224 (2 words). The final two loads at offsets 0xA4 and 0xAC are reversed. |
| [`func_L00_00547450`](pal/l00_multiplayer_menu/func_L00_00547450.c) | pal/l00_multiplayer_menu | 276 | Current stock checker reports SIZE ours 264 / disc 280. Earlier comparison reported SIZE ours 264 / disc 276. Grows the word array if necessary, clears the added words and sets the bit. The compiler shares the expansion count with the zeroing loop. |
| [`func_L00_005475C8`](pal/l00_multiplayer_menu/func_L00_005475C8.c) | pal/l00_multiplayer_menu | 516 | Current stock checker reports SIZE ours 488 / disc 520. Earlier comparison reported SIZE ours 488 / disc 516. Uses two entries from the temporary pool, multiplies or squares the input and reduces the product. Register allocation and failure exits differ. |
| [`func_L00_005477D0`](pal/l00_multiplayer_menu/func_L00_005477D0.c) | pal/l00_multiplayer_menu | 556 | Current stock checker reports SIZE ours 548 / disc 560. Earlier comparison reported SIZE ours 548 / disc 556. Reduces a copied integer in place before shifting it into the result. Carry-loop scheduling and temporary allocation differ. |
| [`func_L00_00552548`](pal/l00_multiplayer_menu/func_L00_00552548.c) | pal/l00_multiplayer_menu | 608 | SIZE ours 624 / disc 608. Builds the target index and allocates operand storage for the descriptor program. Register allocation and the table-growth loop differ. |
| [`func_L00_00552940`](pal/l00_multiplayer_menu/func_L00_00552940.c) | pal/l00_multiplayer_menu | 44 | BYTES 13/44 (5 words differ). Bit 0x80 selects the low-nibble table entry and returns its sign-extended low word. The index extension and entry load differ. |
| [`func_L00_00553188`](pal/l00_multiplayer_menu/func_L00_00553188.c) | pal/l00_multiplayer_menu | 332 | Current stock checker reports SIZE ours 324 / disc 348. Earlier comparison reported SIZE ours 324 / disc 332. Dispatches each descriptor word to a method and stops on a terminal opcode or nonzero callback result. Call scheduling and return flow differ. |
| [`func_L00_0055AC70`](pal/l00_multiplayer_menu/func_L00_0055AC70.c) | pal/l00_multiplayer_menu | 100 | SIZE 92/100. On the reachable 92-byte body, 32 bytes differ in 12 words. The handler call resolves to PAL L00 00533038. Call setup and result scheduling remain different; the catalogue includes eight bytes after the return delay slot. |
| [`func_L00_0055C2D0`](pal/l00_multiplayer_menu/func_L00_0055C2D0.c) | pal/l00_multiplayer_menu | 488 | SIZE ours 428 / disc 488. The two routines share one reconstructed preparation flow. Their retail bodies differ only in four label addresses and the final validation call. Stack and descriptor initialization differ from the compiler output. |
| [`func_L00_0055C4E8`](pal/l00_multiplayer_menu/func_L00_0055C4E8.c) | pal/l00_multiplayer_menu | 100 | SIZE 92/100. On the reachable 92-byte body, 32 bytes differ in 12 words. The handler call resolves to PAL L00 00532E10. Call setup and result scheduling remain different; the catalogue includes eight bytes after the return delay slot. |
| [`func_L00_0055C550`](pal/l00_multiplayer_menu/func_L00_0055C550.c) | pal/l00_multiplayer_menu | 72 | BYTES 4/72 (2 words differ). Submits the request and releases the handle. The epilogue restores s0 and ra in the opposite order. |
| [`func_L00_0055C598`](pal/l00_multiplayer_menu/func_L00_0055C598.c) | pal/l00_multiplayer_menu | 488 | SIZE ours 428 / disc 488. The retail twin uses the second set of descriptor labels and the second validation call. Stack and descriptor initialization differ from the compiler output. |
| [`func_L00_0055C7B0`](pal/l00_multiplayer_menu/func_L00_0055C7B0.c) | pal/l00_multiplayer_menu | 100 | SIZE 92/100. On the reachable 92-byte body, 32 bytes differ in 12 words. The handler call resolves to PAL L00 00533038. Call setup and result scheduling remain different; the catalogue includes eight bytes after the return delay slot. |
| [`func_L00_0055C818`](pal/l00_multiplayer_menu/func_L00_0055C818.c) | pal/l00_multiplayer_menu | 80 | SIZE 72/80 in the current catalogue; BYTES 4/72 (2 words differ) on the reachable body. Submits the request and releases the handle. Eight catalogue bytes follow the return delay slot. The epilogue restores s0 and ra in the opposite order. |
| [`func_L00_0055CD40`](pal/l00_multiplayer_menu/func_L00_0055CD40.c) | pal/l00_multiplayer_menu | 152 | BYTES 7/152 (7 words differ). The RPC client and retry counter use opposite saved registers. The four PAL bodies are byte-identical and all eight call relocations match. |
| [`func_L00_0055CF98`](pal/l00_multiplayer_menu/func_L00_0055CF98.c) | pal/l00_multiplayer_menu | 184 | SIZE ours 172 / disc 184. Searches descriptor keys and returns three fields. Loop entry and the clearing stores differ. |
| [`func_L00_005669D0`](pal/l00_multiplayer_menu/func_L00_005669D0.c) | pal/l00_multiplayer_menu | 24 | BYTES 2/24 (2 words differ). The mask and OR use a0 instead of v1. Both PAL callers mask the input to 16 bits. |
| [`func_L00_005C26B8`](pal/l00_multiplayer_menu/func_L00_005C26B8.c) | pal/l00_multiplayer_menu | 168 | BYTES 13/168 (7 words differ). The mapping result uses a different register and the low-byte store is scheduled differently. Both call relocations match. |
| [`func_L00_0070C3C0`](pal/l00_multiplayer_menu/func_L00_0070C3C0.c) | pal/l00_multiplayer_menu | 176 | BYTES 102/176 (36 words differ). The packed ID copy, argument preparation and saved registers differ. |
| [`func_L00_0070CB28`](pal/l00_multiplayer_menu/func_L00_0070CB28.c) | pal/l00_multiplayer_menu | 376 | SIZE ours 380 / disc 376 |
| [`func_L00_0070CF40`](pal/l00_multiplayer_menu/func_L00_0070CF40.c) | pal/l00_multiplayer_menu | 308 | BYTES 178/308 (63 words differ). The pool base is hoisted across registration and the row and free-list loops are scheduled differently. |
| [`func_L00_0070D8B0`](pal/l00_multiplayer_menu/func_L00_0070D8B0.c) | pal/l00_multiplayer_menu | 336 | BYTES 4/336 (1 word differs). One instruction differs at +0xE0. The emitted register move and the retail stack-relative add pass the same message pointer. All 11 relocations match. |
| [`func_L00_0070E318`](pal/l00_multiplayer_menu/func_L00_0070E318.c) | pal/l00_multiplayer_menu | 188 | SIZE ours 180 / disc 188. Builds seven entries. Has one fewer saved register and schedules the inner loop differently. |
| [`func_L00_0070E838`](pal/l00_multiplayer_menu/func_L00_0070E838.c) | pal/l00_multiplayer_menu | 272 | SIZE ours 268 / disc 272. Inlining the pending check loses its byte mask and changes predicate temporaries. The visible-panel guard and the dialog argument order match. |
| [`func_L00_0070E948`](pal/l00_multiplayer_menu/func_L00_0070E948.c) | pal/l00_multiplayer_menu | 280 | BYTES 3/280 (3 words differ). The three GP stores at +0xCC to +0xD4 are reordered. The decoded opcodes, registers and destination addresses of the three stores agree when compared by destination. |
| [`func_L00_0070EF18`](pal/l00_multiplayer_menu/func_L00_0070EF18.c) | pal/l00_multiplayer_menu | 444 | SIZE ours 452 / disc 444. Clears the complete request before submitting it. The initialization changes the code size and displaces the relocation checks. |
| [`func_L00_00710238`](pal/l00_multiplayer_menu/func_L00_00710238.c) | pal/l00_multiplayer_menu | 120 | SIZE ours 108 / disc 120. The improved variable-bit loop retains the shift and likely branch but keeps one field pointer instead of rebuilding the table address. The bit-zero case also stores through a shared tail. Requires a valid option index and writable result slots. Relocation bindings and private interfaces remain unverified. |
| [`func_L00_00710A60`](pal/l00_multiplayer_menu/func_L00_00710A60.c) | pal/l00_multiplayer_menu | 320 | BYTES 166/320 (54 words differ). Uses the verified option and request layouts and both mapped C callees. Branch and request-store scheduling still differ. |
| [`func_L00_00710E58`](pal/l00_multiplayer_menu/func_L00_00710E58.c) | pal/l00_multiplayer_menu | 328 | BYTES 6/328 (2 words differ). Initializing the stack word changes the two instructions at +0x38 and +0x3C. All subsequent words and all 11 relocations agree. |
| [`func_L00_007110B0`](pal/l00_multiplayer_menu/func_L00_007110B0.c) | pal/l00_multiplayer_menu | 392 | SIZE ours 384 / disc 392. Known-address comparison improves from 153 to 109 differing bytes on the same 384-byte overlap. Three calls resolve; ten of 22 reference positions differ. Reuse the existing small-data owners before integration. |
| [`func_L00_00711260`](pal/l00_multiplayer_menu/func_L00_00711260.c) | pal/l00_multiplayer_menu | 200 | SIZE 208/200. Uses the existing slot-status globals and an integer address during the descending loop. The standalone object schedules the global stores differently. |
| [`func_L00_007119C8`](pal/l00_multiplayer_menu/func_L00_007119C8.c) | pal/l00_multiplayer_menu | 312 | SIZE 308/312. The slot result uses a conditional move and remains in a saved register. |
| [`func_L00_007120A0`](pal/l00_multiplayer_menu/func_L00_007120A0.c) | pal/l00_multiplayer_menu | 276 | SIZE 264/276. The comparison and the slot table use different registers, and the scan omits a copy. |
| [`func_L00_007121B8`](pal/l00_multiplayer_menu/func_L00_007121B8.c) | pal/l00_multiplayer_menu | 248 | SIZE 256/248. Uses the existing request globals. The standalone object emits full addresses for the two retail GP-relative loads. |
| [`func_L00_007122B0`](pal/l00_multiplayer_menu/func_L00_007122B0.c) | pal/l00_multiplayer_menu | 248 | SIZE ours 244 / disc 248. Restores the unsigned slot scan and the name at slot+0x10. The five remaining reference-position differences concern slot reloads, the GP read and loop alignment; all seven target identities are established. |
| [`func_L00_00712A28`](pal/l00_multiplayer_menu/func_L00_00712A28.c) | pal/l00_multiplayer_menu | 160 | BYTES 38/160 after masking (42 bytes after resolving known addresses). The first global references and the call resolve. The second table pair is shifted; the prologue and test registers remain different. Entry[] is a local view of the word-table owner. |
| [`func_L00_00712EB8`](pal/l00_multiplayer_menu/func_L00_00712EB8.c) | pal/l00_multiplayer_menu | 240 | SIZE 232/240. Two early exits use ordinary branches and the string clear and copy reuse one address. December 8 follow-up recorded in the draft. |
| [`func_L00_00713850`](pal/l00_multiplayer_menu/func_L00_00713850.c) | pal/l00_multiplayer_menu | 352 | BYTES 96/352 (38 words). Saved-register allocation, status branches and reply setup differ. The GP globals require ownership reconciliation. |
| [`func_L00_00713F30`](pal/l00_multiplayer_menu/func_L00_00713F30.c) | pal/l00_multiplayer_menu | 72 | BYTES 19/72 (14 words differ) Differing instruction offsets include 0x0, 0x4, 0x8, 0xC and later offsets. |
| [`func_L00_00714400`](pal/l00_multiplayer_menu/func_L00_00714400.c) | pal/l00_multiplayer_menu | 196 | BYTES 44/196 (17 words differ). Reads up to five IDs from the reply. Prologue scheduling and the count and slot registers differ. |
| [`func_L00_00715528`](pal/l00_multiplayer_menu/func_L00_00715528.c) | pal/l00_multiplayer_menu | 228 | SIZE 220/228. Register allocation exchanges the table and flag and keeps the original index live. |
| [`func_L00_007156F8`](pal/l00_multiplayer_menu/func_L00_007156F8.c) | pal/l00_multiplayer_menu | 204 | SIZE 196/204. Retail copies the table base and uses a branch-likely exit. December 8 follow-up recorded in the draft. |
| [`func_L00_007157C8`](pal/l00_multiplayer_menu/func_L00_007157C8.c) | pal/l00_multiplayer_menu | 164 | SIZE ours 160 / disc 164. Moving the forward increment into the continuation reduces the size gap to four bytes. The downward branch, flag base copy and forward delay slot still differ. The caller must provide a nonnegative index and storage for the advertised flag count. Relocation bindings and private interfaces remain unverified. |
| [`func_L00_007161B8`](pal/l00_multiplayer_menu/func_L00_007161B8.c) | pal/l00_multiplayer_menu | 128 | BYTES 51/128 (21 words differ) Differing instruction offsets include 0x0, 0x4, 0x20, 0x24 and later offsets. |
| [`func_L00_00719178`](pal/l00_multiplayer_menu/func_L00_00719178.c) | pal/l00_multiplayer_menu | 472 | BYTES 167/472 (69 words). Trimming and ellipsis loop code generation differs. Verify the text bounds, including all-space input and widths requiring repeated truncation. |
| [`func_L00_0071B998`](pal/l00_multiplayer_menu/func_L00_0071B998.c) | pal/l00_multiplayer_menu | 276 | BYTES 10/276 (4 words). Two saved registers are exchanged for the loop value and the -1 sentinel. |
| [`func_L00_0071BB10`](pal/l00_multiplayer_menu/func_L00_0071BB10.c) | pal/l00_multiplayer_menu | 208 | SIZE 264/208. The compiler inserts additional widening instructions before packing the float components. |
| [`func_L00_0071D9E8`](pal/l00_multiplayer_menu/func_L00_0071D9E8.c) | pal/l00_multiplayer_menu | 228 | BYTES 16/228 (16 words differ). The clamp and typed callback agree with retail. The register save area is allocated in the opposite order. |
| [`func_L00_0071DBC0`](pal/l00_multiplayer_menu/func_L00_0071DBC0.c) | pal/l00_multiplayer_menu | 160 | BYTES 8/160. Eight words differ. The saved float registers and locations of the saved return address and object are swapped. |
| [`func_L00_0071F6B8`](pal/l00_multiplayer_menu/func_L00_0071F6B8.c) | pal/l00_multiplayer_menu | 148 | SIZE 152/148. Uses the verified 96-slot ring. The scan is down from 33 to 28 aligned instruction edits. The initial slot check is still duplicated. |
| [`func_L00_00723CB8`](pal/l00_multiplayer_menu/func_L00_00723CB8.c) | pal/l00_multiplayer_menu | 68 | BYTES 23/68 (11 words differ) Differing instruction offsets include 0x14, 0x18, 0x1C, 0x20 and later offsets. |
| [`func_L00_00725588`](pal/l00_multiplayer_menu/func_L00_00725588.c) | pal/l00_multiplayer_menu | 284 | SIZE 280/284. A missing panel allows the dialog. Shared success exits and argument setup still differ. |
| [`func_L00_007256A8`](pal/l00_multiplayer_menu/func_L00_007256A8.c) | pal/l00_multiplayer_menu | 204 | BYTES 30/204 (22 words differ). The screen and menu-state pointers exchange saved registers, changing the guard branch and register restores. |
| [`func_L00_007294C0`](pal/l00_multiplayer_menu/func_L00_007294C0.c) | pal/l00_multiplayer_menu | 204 | BYTES 30/204 (22 words differ). The screen and menu-state pointers exchange saved registers, as in the other selection routine. |
| [`func_L00_00733200`](pal/l00_multiplayer_menu/func_L00_00733200.c) | pal/l00_multiplayer_menu | 308 | BYTES 12/308 (4 words differ). Only the final virtual call differs. The compiler changes the condition register and places the conditional move in the jalr delay slot. December 8 follow-up recorded in the draft. |
| [`func_L00_007346F0`](pal/l00_multiplayer_menu/func_L00_007346F0.c) | pal/l00_multiplayer_menu | 116 | BYTES 8/116 (2 words differ) Differing instruction offsets include 0x10, 0x14. |
| [`func_L00_00734F80`](pal/l00_multiplayer_menu/func_L00_00734F80.c) | pal/l00_multiplayer_menu | 340 | SIZE 344/340. Folding the profile field offset into its address leads to an extra argument move. |
| [`func_L00_007367A8`](pal/l00_multiplayer_menu/func_L00_007367A8.c) | pal/l00_multiplayer_menu | 108 | BYTES 9/108 (9 words differ). Only temporary register allocation differs. All five relocations match. |
| [`func_L00_007381A0`](pal/l00_multiplayer_menu/func_L00_007381A0.c) | pal/l00_multiplayer_menu | 144 | SIZE 152/144. The word and halfword loads use different argument registers and add a move and mask at the call. |
| [`func_L00_0073D900`](pal/l00_multiplayer_menu/func_L00_0073D900.c) | pal/l00_multiplayer_menu | 160 | BYTES 9/160 (7 words differ). The flag array and alternate tint exchange registers s3 and s4. Both call relocations match. |
| [`func_L00_0073DCE8`](pal/l00_multiplayer_menu/func_L00_0073DCE8.c) | pal/l00_multiplayer_menu | 396 | BYTES 44/396 (16 words differ) Differing instruction offsets include 0xBC, 0xC4, 0x118, 0x11C and later offsets. Canonical signed-reason bindings give 392/396; the diagnostic 27/396 uses a conflicting unsigned declaration. |
| [`func_L00_0073E760`](pal/l00_multiplayer_menu/func_L00_0073E760.c) | pal/l00_multiplayer_menu | 388 | BYTES 6/388 (6 words differ). Context temporaries and the signed count clamp still differ. The two context references and three call targets agree. |
| [`func_L00_00741338`](pal/l00_multiplayer_menu/func_L00_00741338.c) | pal/l00_multiplayer_menu | 248 | BYTES 16/248 (14 words). The saved widget and loop bases occupy exchanged registers. |
| [`func_L00_00741430`](pal/l00_multiplayer_menu/func_L00_00741430.c) | pal/l00_multiplayer_menu | 252 | SIZE 240/252. One roster base replaces the three addresses retail keeps live. |
| [`func_L00_00746030`](pal/l00_multiplayer_menu/func_L00_00746030.c) | pal/l00_multiplayer_menu | 192 | BYTES 4/192 (2 words differ). The adjacent length and capacity loads at +0x14 and +0x18 are reversed. |
| [`func_L00_0074A4B0`](pal/l00_multiplayer_menu/func_L00_0074A4B0.c) | pal/l00_multiplayer_menu | 252 | SIZE 240/252. One roster base replaces the three addresses retail keeps live. |
| [`func_L00_0074E088`](pal/l00_multiplayer_menu/func_L00_0074E088.c) | pal/l00_multiplayer_menu | 336 | SIZE ours 340 / disc 336. The clamp restores the retail copy/movz sequence and register choice. The loop retains an extra test and different cursor lifetimes. Requires an initialized menu with the advertised row bounds. PAL forwards a float to the widget provider while its canonical C declaration still omits it. Relocation bindings and private interfaces remain unverified. |
| [`func_L00_00755F78`](pal/l00_multiplayer_menu/func_L00_00755F78.c) | pal/l00_multiplayer_menu | 428 | BYTES 49/428 (23 words differ). Explicitly initializes the list on each path. The profile context reference matches and scan registers still differ. |
| [`func_L00_007566F0`](pal/l00_multiplayer_menu/func_L00_007566F0.c) | pal/l00_multiplayer_menu | 420 | BYTES 36/420 (13 words differ). The availability check and error-buffer setup differ. The two shifted call targets have been verified. |
| [`func_L00_00756918`](pal/l00_multiplayer_menu/func_L00_00756918.c) | pal/l00_multiplayer_menu | 128 | BYTES 44/128 (19 words differ). Stores the record defaults in a different order. The second shared-byte load is scheduled later. |
| [`func_L00_00757C28`](pal/l00_multiplayer_menu/func_L00_00757C28.c) | pal/l00_multiplayer_menu | 136 | BYTES 2/136 (2 words differ). The accepted-state store uses v1 instead of v0. |
| [`func_L00_0075A808`](pal/l00_multiplayer_menu/func_L00_0075A808.c) | pal/l00_multiplayer_menu | 176 | SIZE 180/176. Formats the menu prompt and refreshes the child. The draft uses the existing global and the PAL page address. Retail stores to the menu global through the global pointer. |
| [`func_L00_0075ACB0`](pal/l00_multiplayer_menu/func_L00_0075ACB0.c) | pal/l00_multiplayer_menu | 360 | BYTES 6/360 (6 words differ). Two storage-pointer sequences exchange v0 and v1. |
| [`func_L00_0075F670`](pal/l00_multiplayer_menu/func_L00_0075F670.c) | pal/l00_multiplayer_menu | 316 | SIZE ours 308 / disc 316. Uses the mask-state header's canonical D_L00_0021E070 spelling to restore compilation. The previous size verdict remains and the compiler still folds two retail moves. The dialog predicate targets PAL 0x0071DD50. Verify the shared dialog and menu context interfaces before exact adoption. Relocation bindings and private interfaces remain unverified. |
| [`func_L00_00760738`](pal/l00_multiplayer_menu/func_L00_00760738.c) | pal/l00_multiplayer_menu | 348 | SIZE ours 308 / disc 348 |
| [`func_L00_00764088`](pal/l00_multiplayer_menu/func_L00_00764088.c) | pal/l00_multiplayer_menu | 192 | SIZE 184/192. The loop matches. The profile base is formed in its saved register, omitting the copy in the branch delay slot and the pre-loop nop. |
| [`func_L00_00768FE0`](pal/l00_multiplayer_menu/func_L00_00768FE0.c) | pal/l00_multiplayer_menu | 192 | SIZE 184/192. The loop matches. The profile base is formed in its saved register, omitting the copy in the branch delay slot and the pre-loop nop. |
| [`func_L00_0076B310`](pal/l00_multiplayer_menu/func_L00_0076B310.c) | pal/l00_multiplayer_menu | 196 | BYTES 9/196 (7 words differ) Differing instruction offsets include 0x50, 0x54, 0x5C, 0x60 and later offsets. |
| [`func_L00_00771B58`](pal/l00_multiplayer_menu/func_L00_00771B58.c) | pal/l00_multiplayer_menu | 80 | BYTES 18/80 (10 words differ). The alignment operands use different registers and the stack saves and restores are reordered. The call relocation matches. |
| [`func_L00_00771C50`](pal/l00_multiplayer_menu/func_L00_00771C50.c) | pal/l00_multiplayer_menu | 212 | BYTES 44/212 (26 words differ). An explicit carried comparison preserves the conditional entry selection. The object and index registers, initial comparisons and second loop branch still differ. |
| [`func_L00_00773A50`](pal/l00_multiplayer_menu/func_L00_00773A50.c) | pal/l00_multiplayer_menu | 156 | BYTES 46/156 (26 words differ) The mode and context registers are exchanged. The fallback branch and callee signature need review. |
| [`func_L00_00776C80`](pal/l00_multiplayer_menu/func_L00_00776C80.c) | pal/l00_multiplayer_menu | 172 | BYTES 8/172 in five words, command and saved-field loads and stores |
| [`func_L00_0077A358`](pal/l00_multiplayer_menu/func_L00_0077A358.c) | pal/l00_multiplayer_menu | 140 | BYTES 16/140 (12 words differ). The original record pointer and loop counter use opposite saved registers. The two call relocations match. |
| [`func_L00_0077A3E8`](pal/l00_multiplayer_menu/func_L00_0077A3E8.c) | pal/l00_multiplayer_menu | 156 | SIZE ours 164 / disc 156. An extra saved register and hoisted stack address shift the first loop. The second loop keeps its limit in s4 and moves the countdown into the call delay slot. |
| [`func_L00_0077B0C8`](pal/l00_multiplayer_menu/func_L00_0077B0C8.c) | pal/l00_multiplayer_menu | 272 | BYTES 30/272 (27 words differ). Only the allocation of saved registers s1 through s4 differs. The two calls and the L00 literal reference match. |
| [`func_L00_0077B790`](pal/l00_multiplayer_menu/func_L00_0077B790.c) | pal/l00_multiplayer_menu | 420 | BYTES 30/420 (27 words differ). The state and found/index registers are exchanged, and two epilogue branches use different delay-slot forms. All seven relocations match. December 8 follow-up recorded in the draft. |
| [`func_L00_0077F880`](pal/l00_multiplayer_menu/func_L00_0077F880.c) | pal/l00_multiplayer_menu | 272 | SIZE 268/272. Both copy loops match. A separate move of the index into the argument register is absent. |
| [`func_L00_0077FA58`](pal/l00_multiplayer_menu/func_L00_0077FA58.c) | pal/l00_multiplayer_menu | 196 | SIZE 192/196, nop before the floating-point division and branch displacement |
| [`func_L00_0077FD30`](pal/l00_multiplayer_menu/func_L00_0077FD30.c) | pal/l00_multiplayer_menu | 140 | SIZE 136/140. Uses the verified profile scale and bounds and the mapped clamp. Floating-point scheduling still differs. |
| [`func_L00_00780170`](pal/l00_multiplayer_menu/func_L00_00780170.c) | pal/l00_multiplayer_menu | 172 | SIZE ours 164 / disc 172. Only two NOPs immediately before div.s remain missing. Both call relocations match. |
| [`func_L00_00781BF8`](pal/l00_multiplayer_menu/func_L00_00781BF8.c) | pal/l00_multiplayer_menu | 316 | SIZE ours 312 / disc 316. The compiler splits off the first match comparison in both searches and fills the selection branch delay slots differently. The menu-state relocation matches. |
| [`func_L00_007823E0`](pal/l00_multiplayer_menu/func_L00_007823E0.c) | pal/l00_multiplayer_menu | 236 | BYTES 65/236. The pool link loop enters with different setup and delay-slot scheduling. |
| [`func_L00_007827B8`](pal/l00_multiplayer_menu/func_L00_007827B8.c) | pal/l00_multiplayer_menu | 332 | BYTES 51/332. The packed register saves keep ra at the beginning of the frame instead of the end. |
| [`func_L00_00782968`](pal/l00_multiplayer_menu/func_L00_00782968.c) | pal/l00_multiplayer_menu | 260 | BYTES 13/260. The saved registers for the object and color are reversed, changing their slots and the prologue and epilogue. |
| [`func_L00_00782A70`](pal/l00_multiplayer_menu/func_L00_00782A70.c) | pal/l00_multiplayer_menu | 260 | BYTES 13/260. The same saved-register and save-slot difference as func_L00_00782968. |
| [`func_L00_00782E70`](pal/l00_multiplayer_menu/func_L00_00782E70.c) | pal/l00_multiplayer_menu | 240 | BYTES 47/240. The packed register saves and reloads use a different order and save area. |
| [`func_L00_00783068`](pal/l00_multiplayer_menu/func_L00_00783068.c) | pal/l00_multiplayer_menu | 416 | SIZE ours 408 / disc 416. Output setup, comparison registers and the count load are reordered. The key mappings and terminator behavior are recovered. |
| [`func_L01_003D2488`](pal/l01_dreadzone_station/func_L01_003D2488.c) | pal/l01_dreadzone_station | 216 | BYTES 45/216 (18 words differ) with a defined zero seed. The retail transform consumes the W lane from the stack. Its original value is still unknown. |
| [`func_L01_00457690`](pal/l01_dreadzone_station/func_L01_00457690.c) | pal/l01_dreadzone_station | 156 | SIZE 152/156. Reuses the moby class layout and tests the child player pointer. The mode guard, data load scheduling and comparison register copy differ. |
| [`func_L01_004580B8`](pal/l01_dreadzone_station/func_L01_004580B8.c) | pal/l01_dreadzone_station | 104 | SIZE 96/104. Tests the mode and object states 4, 0xFD and 0xFE. Retail can load the state before testing the nullable pointer. The draft tests it first. |
| [`func_L01_00458120`](pal/l01_dreadzone_station/func_L01_00458120.c) | pal/l01_dreadzone_station | 180 | SIZE 164/180. The compiler uses scalar field reads instead of the retail packed vector loads and lane extraction. |
| [`func_L01_00463FD8`](pal/l01_dreadzone_station/func_L01_00463FD8.c) | pal/l01_dreadzone_station | 168 | BYTES 5/168. Five instruction words differ, including the branch-likely bit on the return path. |
| [`func_L01_004B5A80`](pal/l01_dreadzone_station/func_L01_004B5A80.c) | pal/l01_dreadzone_station | 132 | BYTES 5/132 (2 words differ). Uses the packed position and fresh Z load. Both calls and the shared record address resolve. The shape address and Z load are exchanged; the shape storage identity is confirmed separately from its shifted relocation sites. |
| [`func_L01_004CC080`](pal/l01_dreadzone_station/func_L01_004CC080.c) | pal/l01_dreadzone_station | 228 | SIZE 220/228. The saved object registers differ and the compiler omits two nops before the divide. |
| [`func_L01_004CC1A8`](pal/l01_dreadzone_station/func_L01_004CC1A8.c) | pal/l01_dreadzone_station | 180 | SIZE 168/180. The first lookup peels an iteration and extends the key again. Saved registers also differ. December 8 follow-up recorded in the draft. |
| [`func_L01_004E2468`](pal/l01_dreadzone_station/func_L01_004E2468.c) | pal/l01_dreadzone_station | 144 | BYTES 48/144. The kind 0xF branch uses the size load in its delay slot, shifting 19 words. The file-local PAL literal initializers still need verification. [December 8 follow-up](pal/l01_dreadzone_station/func_L01_004E2468.md). |
| [`func_L01_004E6BF0`](pal/l01_dreadzone_station/func_L01_004E6BF0.c) | pal/l01_dreadzone_station | 348 | SIZE 344/348. The absolute value is scheduled in the call delay slot. The entry also uses a branch-likely with the register restore in its delay slot. |
| [`func_L01_004E7850`](pal/l01_dreadzone_station/func_L01_004E7850.c) | pal/l01_dreadzone_station | 460 | SIZE 452/460. The two branch-likely instructions and the division remainder sequences differ. |
| [`func_L01_00506E00`](pal/l01_dreadzone_station/func_L01_00506E00.c) | pal/l01_dreadzone_station | 144 | BYTES 48/144. The case 0xF delay slot materializes size 0x10 early and moves the table address into the return delay slot. [December 8 follow-up](pal/l01_dreadzone_station/func_L01_00506E00.md). |
| [`func_L01_00509318`](pal/l01_dreadzone_station/func_L01_00509318.c) | pal/l01_dreadzone_station | 144 | BYTES 48/144. The same case 0xF delay-slot scheduling as func_L01_00506E00, with four different tables. [December 8 follow-up](pal/l01_dreadzone_station/func_L01_00509318.md). |
| [`func_L01_0050DA28`](pal/l01_dreadzone_station/func_L01_0050DA28.c) | pal/l01_dreadzone_station | 288 | SIZE 256/288. The class tests and the two address forms for the same entity schedule differently. |
| [`func_L02_004007F8`](pal/l02_catacrom_graveyard/func_L02_004007F8.c) | pal/l02_catacrom_graveyard | 432 | SIZE 436/432. Hoisting the callback queue address widens the saved-register frame. |
| [`func_L02_00401080`](pal/l02_catacrom_graveyard/func_L02_00401080.c) | pal/l02_catacrom_graveyard | 444 | SIZE ours 448 / disc 444. Uses a defined seed for the first transform. Both W values are replaced by the particle constructor. |
| [`func_L05_003E5CA8`](pal/l05_dark_cathedral/func_L05_003E5CA8.c) | pal/l05_dark_cathedral | 480 | BYTES 46/480 (13 words). The state-2 setup schedules the vector move and the level-owned global address differently. The first two states match. |
| [`func_L05_004C1908`](pal/l05_dark_cathedral/func_L05_004C1908.c) | pal/l05_dark_cathedral | 120 | BYTES 28/120 (20 words differ) The store schedule and registers differ. Level data remains external. |
| [`func_L05_004C1980`](pal/l05_dark_cathedral/func_L05_004C1980.c) | pal/l05_dark_cathedral | 120 | BYTES 28/120 (20 words differ) The store schedule and registers differ. Level data remains external. |
| [`func_L05_004C19F8`](pal/l05_dark_cathedral/func_L05_004C19F8.c) | pal/l05_dark_cathedral | 120 | BYTES 28/120 (20 words differ) The store schedule and registers differ. Level data remains external. |
| [`func_L05_004C37A0`](pal/l05_dark_cathedral/func_L05_004C37A0.c) | pal/l05_dark_cathedral | 124 | BYTES 14/124 (6 words differ). Both calls resolve. The L05 data target 00222B18 is independently established from the loader but still absent from data_symbols.tsv. Load order and constant registers differ; the object parameter needs a shared C view. |
| [`func_L05_004D2168`](pal/l05_dark_cathedral/func_L05_004D2168.c) | pal/l05_dark_cathedral | 244 | MATCH 244/244 bytes and eight reference operands (six calls and two HI/LO pairs). Retained outside src: the queue callback needs its pointer contract and the empty L05 hook at 004D2CB0 needs its own identity, separate from the coalesced L00 void(void) routine. |
| [`func_L05_004F3F58`](pal/l05_dark_cathedral/func_L05_004F3F58.c) | pal/l05_dark_cathedral | 552 | SIZE 548/552. The effect call schedule matches. The later null branch and delay slot still differ. |
| [`func_L05_004F46A0`](pal/l05_dark_cathedral/func_L05_004F46A0.c) | pal/l05_dark_cathedral | 444 | SIZE 436/444. The two random calls are in retail order. The save frame and instructions in the slot scan still differ. |
| [`func_L06_00401AE8`](pal/l06_temple_of_shaar/func_L06_00401AE8.c) | pal/l06_temple_of_shaar | 84 | SIZE 80/84. Fast math produces the retail clamp but replaces the divide with reciprocal multiplication. |
| [`func_L07_003C9E08`](pal/l07_valix_lighthouse/func_L07_003C9E08.c) | pal/l07_valix_lighthouse | 312 | BYTES 141/312 (47 words). The float constant is hoisted, two pvar stores are exchanged, and the mode dispatch uses a different schedule. |
| [`func_L07_0049BA20`](pal/l07_valix_lighthouse/func_L07_0049BA20.c) | pal/l07_valix_lighthouse | 472 | SIZE 464/472. Two early loop exits share the result assignment, and the cursor check moves ahead of the ID and null checks. |
| [`func_L07_00542D30`](pal/l07_valix_lighthouse/func_L07_00542D30.c) | pal/l07_valix_lighthouse | 216 | SIZE 204/216. A redundant byte mask and two nops before division are absent, and the table and index use exchanged registers. |
| [`func_L08_003E7C08`](pal/l08_mining_facility/func_L08_003E7C08.c) | pal/l08_mining_facility | 516 | BYTES 188/516 (63 words). Index and floating-point registers differ, and the compiler hoists the direction argument instead of the result-byte table base. |
| [`func_L08_004B8CD0`](pal/l08_mining_facility/func_L08_004B8CD0.c) | pal/l08_mining_facility | 376 | BYTES 27/376. The float load and flag stores are scheduled differently, and the shift constant and slot pointer use exchanged registers. |
| [`func_L08_004B9D48`](pal/l08_mining_facility/func_L08_004B9D48.c) | pal/l08_mining_facility | 264 | SIZE 228/264. The loop omits the retail branch-likely structure and the two nops before division. |
| [`func_L08_004D2240`](pal/l08_mining_facility/func_L08_004D2240.c) | pal/l08_mining_facility | 436 | SIZE 448/436. Scalar velocity stores replace the retail GPR packing and quadword store. Some saved floating-point registers are exchanged. |
| [`func_L08_00675DF8`](pal/l08_mining_facility/func_L08_00675DF8.c) | pal/l08_mining_facility | 288 | SIZE 280/288. The opening guard is one branch sequence shorter than the retail body. |
| [`func_L10_004D5E20`](pal/l10_torval_ruins/func_L10_004D5E20.c) | pal/l10_torval_ruins | 184 | BYTES 15/184. Seven instruction words differ in the table address registers and the call delay slot. |
| [`func_L10_004DE7B0`](pal/l10_torval_ruins/func_L10_004DE7B0.c) | pal/l10_torval_ruins | 192 | BYTES 16/192 (4 words differ). The object move and state constants are exchanged around the shared call. |
| [`func_L13_004DE878`](pal/l13_maraxus_prison/func_L13_004DE878.c) | pal/l13_maraxus_prison | 168 | BYTES 18/168. Unsigned shifts define the record offsets. The record address registers and height-load order differ. |
| [`func_L13_004DEE78`](pal/l13_maraxus_prison/func_L13_004DEE78.c) | pal/l13_maraxus_prison | 252 | BYTES 5/252. Two words differ. A branch-likely uses the index increment in its delay slot, where retail has a regular branch and nop. |
| [`func_L14_003E9C98`](pal/l14_ghost_station/func_L14_003E9C98.c) | pal/l14_ghost_station | 472 | SIZE 468/472. A pointer increment occupies the first return delay slot and the following loop loses its alignment nop. |
| [`func_L15_004A1488`](pal/l15_control_level/func_L15_004A1488.c) | pal/l15_control_level | 300 | SIZE 296/300. The saved object and state registers are exchanged. The last two call blocks are reordered and share an object-argument move. |
| [`func_L15_004A15B8`](pal/l15_control_level/func_L15_004A15B8.c) | pal/l15_control_level | 276 | BYTES 130/276 (47 words differ). Uses the level-local table and object-array base. The compiler spills packed vectors and schedules the handle checks differently. |
| [`func_L15_004A24B0`](pal/l15_control_level/func_L15_004A24B0.c) | pal/l15_control_level | 116 | BYTES 3/116. Three words differ because the private-state pointer lands in a0 rather than a1. |
| [`func_L15_004CDBF8`](pal/l15_control_level/func_L15_004CDBF8.c) | pal/l15_control_level | 428 | BYTES 80/428 (31 words differ). Vector lane extraction is restored. The loop entry, branches, register allocation and the list-address load remain different. Two calls and three data pairs resolve; the list pair addresses the right storage at shifted instructions. |
| [`func_L15_004DF238`](pal/l15_control_level/func_L15_004DF238.c) | pal/l15_control_level | 196 | SIZE 192/196. The compiler reuses the recently stored pointer instead of reloading it from state and moves the fallback store. |
| [`func_L15_004E4E18`](pal/l15_control_level/func_L15_004E4E18.c) | pal/l15_control_level | 372 | SIZE 340/372. The direction constant is hoisted into a saved register used for the position table in retail. The slot-clear branches also differ. |
| [`func_L15_004E4F90`](pal/l15_control_level/func_L15_004E4F90.c) | pal/l15_control_level | 364 | SIZE 400/364. The compiler hoists the direction vector and duplicates the condition, expanding the stack frame. |
| [`func_L41_003BC870`](pal/l41_battledome_tower/func_L41_003BC870.c) | pal/l41_battledome_tower | 176 | SIZE 164/176. Dead-code elimination removes a byte load and the saved register that carries its base. |
| [`func_L41_003E3898`](pal/l41_battledome_tower/func_L41_003E3898.c) | pal/l41_battledome_tower | 428 | BYTES 16/428 (14 words differ) Differing instruction offsets include 0x8, 0x10, 0x1C, 0x38 and later offsets. December 8 follow-up recorded in the draft. |
| [`func_L41_0040F068`](pal/l41_battledome_tower/func_L41_0040F068.c) | pal/l41_battledome_tower | 308 | BYTES 174/308. The candidate saves one additional register and schedules the reset loop and following calls differently. |
| [`func_L41_0040F6E8`](pal/l41_battledome_tower/func_L41_0040F6E8.c) | pal/l41_battledome_tower | 420 | SIZE 384/420. The frame lacks three saved registers, and the effect update schedules differently. |
| [`func_L41_0040F890`](pal/l41_battledome_tower/func_L41_0040F890.c) | pal/l41_battledome_tower | 112 | SIZE ours 108 / disc 112 |
| [`func_L41_0040FA78`](pal/l41_battledome_tower/func_L41_0040FA78.c) | pal/l41_battledome_tower | 460 | SIZE 440/460. Two saved registers are exchanged and the constant 4.0 is loaded after the small-data address. [December 8 follow-up](pal/l41_battledome_tower/func_L41_0040FA78.md). |
| [`func_L41_0040FD38`](pal/l41_battledome_tower/func_L41_0040FD38.c) | pal/l41_battledome_tower | 376 | BYTES 5/376. In case 3, the compiler reverses the two moves and uses movz where PAL uses movn. |
| [`func_L41_0040FEB0`](pal/l41_battledome_tower/func_L41_0040FEB0.c) | pal/l41_battledome_tower | 164 | SIZE 160/164. Selects the last nonzero slot and divides its table value by the base byte. The GP binding is verified. Branch and return scheduling differ. |
| [`func_L41_00412740`](pal/l41_battledome_tower/func_L41_00412740.c) | pal/l41_battledome_tower | 336 | SIZE 332/336. The shared result path reduces the aligned diagnostic from 50 to 46 words. The five call targets and two data references agree. |
| [`func_L41_0043B708`](pal/l41_battledome_tower/func_L41_0043B708.c) | pal/l41_battledome_tower | 320 | BYTES 142/320 (52 words differ). Uses the verified argument types and reject path. The aligned diagnostic improves from 49 to 41 words. |
| [`func_L41_004449E0`](pal/l41_battledome_tower/func_L41_004449E0.c) | pal/l41_battledome_tower | 388 | SIZE 340/388. The clear-bit scan and bounded retry loop are shorter than the branch-likely retail loops. |
| [`func_L41_004458E8`](pal/l41_battledome_tower/func_L41_004458E8.c) | pal/l41_battledome_tower | 168 | SIZE 164/168. The result of sltu is written directly to the argument register, omitting the result copy. |
| [`func_L41_004472A8`](pal/l41_battledome_tower/func_L41_004472A8.c) | pal/l41_battledome_tower | 104 | SIZE ours 96 / disc 104 |
| [`func_L41_004474B0`](pal/l41_battledome_tower/func_L41_004474B0.c) | pal/l41_battledome_tower | 112 | BYTES 21/112 (13 words differ). Uses the shared descriptor table and level-specific token. Load and store scheduling differ. |
| [`func_L41_0044A230`](pal/l41_battledome_tower/func_L41_0044A230.c) | pal/l41_battledome_tower | 264 | SIZE 256/264. Vector packing differs from the retail quadword store, and the prologue omits a move after sltiu. |
| [`func_L41_0044D828`](pal/l41_battledome_tower/func_L41_0044D828.c) | pal/l41_battledome_tower | 272 | BYTES 40/272 (19 words differ). Uses the mapped record lookup. Key, counter and table setup still differ. |
| [`func_L41_0044D938`](pal/l41_battledome_tower/func_L41_0044D938.c) | pal/l41_battledome_tower | 272 | BYTES 40/272 (19 words differ). Uses the mapped record lookup and the second removal callback. Key, counter and table setup still differ. |
| [`func_L41_0055EE78`](pal/l41_battledome_tower/func_L41_0055EE78.c) | pal/l41_battledome_tower | 160 | SIZE 156/160. The compiler keeps the record pointer in a different register and omits the extra copy before the float store. |
| [`func_L41_005D1780`](pal/l41_battledome_tower/func_L41_005D1780.c) | pal/l41_battledome_tower | 68 | BYTES 8/68 (4 words differ). Reads the count once and uses the existing record-table identity. The count register and base setup differ. |
| [`func_L41_00620DE0`](pal/l41_battledome_tower/func_L41_00620DE0.c) | pal/l41_battledome_tower | 148 | BYTES 7/148 (4 words differ) Differing instruction offsets include 0x68, 0x78, 0x7C, 0x80. |
| [`func_L41_00623FA8`](pal/l41_battledome_tower/func_L41_00623FA8.c) | pal/l41_battledome_tower | 244 | Current stock checker reports SIZE ours 248 / disc 240. Earlier comparison reported SIZE 248/244 on the verified body. The explicit shift mask preserves valid mode-zero behavior. |
| [`func_L41_0062A598`](pal/l41_battledome_tower/func_L41_0062A598.c) | pal/l41_battledome_tower | 288 | SIZE 252/288. The compiler emits reciprocal multiplication instead of the retail float divide in the clamp. |
| [`func_01EB3628__pal`](pal/net/func_01EB3628.c) | pal/net | 116 | BYTES 1/116 (1 word differs). The compiler uses a branch-likely instruction for the null check. Historical precursor BYTES 1/116 (1 word differs). |
| [`func_01EB37A8__pal`](pal/net/func_01EB37A8.c) | pal/net | 144 | BYTES 1/144 (1 word differs). The node-null branch remains branch-likely while the destination-null branch already agrees. Historical precursor BYTES 1/144 (1 word differs). |
| [`func_01EBD718`](pal/net/func_01EBD718.c) | pal/net | 52 | SIZE ours 56 / disc 52. Returns the pointer past the two-byte header or the optional counted words. An extra move copies the result from v1 to v0. |
| [`func_01ECEEC8__pal`](pal/net/func_01ECEEC8.c) | pal/net | 180 | BYTES 8/180 (2 words differ). The message byte and active-index load appear in the opposite order. |
| [`func_01ED5FE8`](pal/net/func_01ED5FE8.c) | pal/net | 176 | BYTES 16/176 (8 words differ). Validates the request and dispatches a typed stack record. The callback store and stack initialization are scheduled differently. |
| [`func_01EE3D48__pal`](pal/net/func_01EE3D48.c) | pal/net | 104 | BYTES 5/104 (4 words differ). See the archived bounds and ABI notes. |
| [`func_01EE5234`](pal/net/func_01EE5234.c) | pal/net | 52 | BYTES 9/52 (4 words differ). Copies the eight-byte HTTPS name list and passes it to the common dispatcher. Address formation differs. |
| [`func_01EE676C`](pal/net/func_01EE676C.c) | pal/net | 112 | BYTES 10/112 (5 words differ). Resets the context and releases the two attached objects. The first conditional is branch-likely and the vtable loads use different registers. |
| [`func_01EE9F28`](pal/net/func_01EE9F28.c) | pal/net | 52 | BYTES 9/52 (4 words differ). Copies the eight-byte HTTP name list and passes it to the common dispatcher. Address formation differs. |
| [`func_01EECC88`](pal/net/func_01EECC88.c) | pal/net | 60 | BYTES 2/60 (2 words differ). Dispatches with the supplied mode and depth 100000. The load and jalr use v1 instead of v0. |
| [`func_01EEE07C`](pal/net/func_01EEE07C.c) | pal/net | 64 | SIZE ours 60 / disc 64. Recognizes six ASCII separators. The candidate has two returns and retail has one. |
| [`func_01EF4E64`](pal/net/func_01EF4E64.c) | pal/net | 76 | BYTES 4/76 (2 words differ). Initializes the two dispatch pointers and state. The epilogue restores s0 and ra in the opposite order. |
| [`func_01EF5938__pal`](pal/net/func_01EF5938.c) | pal/net | 116 | BYTES 16/116. See the archived bounds and ABI notes. |
| [`func_01EF73F0__pal`](pal/net/func_01EF73F0.c) | pal/net | 156 | BYTES 10/156 (6 words differ). See the archived bounds and ABI notes. |
| [`func_01F06034`](pal/net/func_01F06034.c) | pal/net | 192 | BYTES 50/192 (21 word differs). Compacts the list and clears the old count slot. The branch and loop scheduling differ. Improves the prior 74/192 result. |
| [`func_L00_00596E68`](pal/shared/func_L00_00596E68.c) | pal/shared | 140 | BYTES 6/140 (2 words differ) Differing instruction offsets include 0x4C, 0x50. |
| [`func_L00_00598D18`](pal/shared/func_L00_00598D18.c) | pal/shared | 228 | BYTES 37/228 (16 words differ) Differing instruction offsets include 0x58, 0x5C, 0x64, 0x6C and later offsets. |
| [`func_L00_0059B9C8`](pal/shared/func_L00_0059B9C8.c) | pal/shared | 76 | BYTES 22/76 (12 words differ) Differing instruction offsets include 0xC, 0x10, 0x14, 0x18 and later offsets. |
| [`func_L00_005CD9A8`](pal/shared/func_L00_005CD9A8.c) | pal/shared | 80 | BYTES 26/80 (9 words differ) Differing instruction offsets include 0x0, 0x4, 0x8, 0xC and later offsets. |
| [`func_L00_005CD9F8`](pal/shared/func_L00_005CD9F8.c) | pal/shared | 80 | BYTES 26/80 (9 words differ) Differing instruction offsets include 0x0, 0x4, 0x8, 0xC and later offsets. |
| [`func_L00_005D4FA0`](pal/shared/func_L00_005D4FA0.c) | pal/shared | 280 | SIZE ours 264 / disc 280. The tag, float fields and reference agree. The loop memory schedule differs. |
| [`func_L00_005D51C0`](pal/shared/func_L00_005D51C0.c) | pal/shared | 204 | SIZE ours 196 / disc 204. Sizes the output, clears the three regions and records the count. Call and prologue scheduling differ. |
| [`func_L00_005D5CC0`](pal/shared/func_L00_005D5CC0.c) | pal/shared | 196 | BYTES 72/196 (23 words differ). Copies and resolves the payload. Address and loop scheduling differ. |
| [`func_L00_005D5ED8`](pal/shared/func_L00_005D5ED8.c) | pal/shared | 220 | BYTES 33/220 (11 words differ). Copies 0x90 bytes with a source stride of 0x80. Saved registers and loop differ. |
| [`func_L00_005D5FB8`](pal/shared/func_L00_005D5FB8.c) | pal/shared | 200 | SIZE ours 192 / disc 200. Representative of three 0x80-stride loaders. Stack frame and address scheduling differ. |
| [`func_L00_00673D78`](pal/shared/func_L00_00673D78.c) | pal/shared | 108 | BYTES 2/108 (2 words differ) in all 14 PAL placements. The upper object-table address uses another temporary. |
| [`func_L00_00698B38`](pal/shared/func_L00_00698B38.c) | pal/shared | 88 | SIZE ours 72 / disc 88. Tests all three lanes below the bound. The vector spills to the stack. |
| [`func_L00_00698B90`](pal/shared/func_L00_00698B90.c) | pal/shared | 92 | SIZE ours 80 / disc 92. Tests any lane below the bound. The vector spills to the stack. |
| [`func_L00_00698BF0`](pal/shared/func_L00_00698BF0.c) | pal/shared | 88 | SIZE ours 72 / disc 88. Tests all three lanes above the bound. The vector spills to the stack. |
| [`func_L00_00698C48`](pal/shared/func_L00_00698C48.c) | pal/shared | 92 | SIZE ours 80 / disc 92. Tests any lane above the bound. The vector spills to the stack. |
| [`func_L00_00698CA8`](pal/shared/func_L00_00698CA8.c) | pal/shared | 60 | SIZE ours 56 / disc 60. Tests the first two lanes below the bound. The vector spills to the stack. |
| [`func_L00_006997B0`](pal/shared/func_L00_006997B0.c) | pal/shared | 272 | BYTES 16/272 (5 words differ) in all 14 placements. Float conversion and division scheduling and one temporary register remain. |
| [`func_L00_006AC900`](pal/shared/func_L00_006AC900.c) | pal/shared | 128 | BYTES 53/128 (19 words). Retail moves the next slot load before the loop branch. Symbol bindings were checked in level 00 and vary across levels. |
| [`func_L00_006ACB58`](pal/shared/func_L00_006ACB58.c) | pal/shared | 308 | SIZE ours 296 / disc 308. Profile coefficient and slot checks are present. Branch and address scheduling differ. |
| [`func_L00_006ACEE0`](pal/shared/func_L00_006ACEE0.c) | pal/shared | 136 | BYTES 57/136 (20 words). The loop branch and pointer allocation differ. Symbol bindings were checked in level 00 and vary across levels. |
| [`func_L00_006ACF68`](pal/shared/func_L00_006ACF68.c) | pal/shared | 96 | BYTES 46/96 (15 words). The first-slot clear moves after the search loop. Symbol bindings were checked in level 00 and vary across levels. |
| [`func_L00_006ADA10`](pal/shared/func_L00_006ADA10.c) | pal/shared | 272 | BYTES 13/272 (9 words differ). Allocates and initializes a list node. Owner and live head registers are exchanged. |
| [`func_L00_006EE588`](pal/shared/func_L00_006EE588.c) | pal/shared | 188 | SIZE ours 176 / disc 188. Three scalar loads replace the packed load and unpacking. The argument and flag schedule also differs. |
| [`func_L00_006EFD70`](pal/shared/func_L00_006EFD70.c) | pal/shared | 116 | BYTES 20/116 (10 words differ). Global load, mask registers and entry saves differ. Call sites and length handling agree. |
| [`func_L00_006F0BE0`](pal/shared/func_L00_006F0BE0.c) | pal/shared | 200 | BYTES 15/200 (15 words differ). Register allocation on the zero paths and the common return target differ. |
| [`func_L00_006F22C8`](pal/shared/func_L00_006F22C8.c) | pal/shared | 52 | BYTES 3/52 (3 words differ). Candidate and retail both contain the two returns. Registers for the mask loads and AND differ. |
| [`func_L00_006F2F98`](pal/shared/func_L00_006F2F98.c) | pal/shared | 488 | SIZE ours 448 / disc 488. Packs the angle triplet and conditional coordinates. Packed extraction, scratch stores and scheduling differ. |
| [`func_L00_006F6C90`](pal/shared/func_L00_006F6C90.c) | pal/shared | 268 | BYTES 28/268 (11 words differ). Scheduling of the temporary position and two dispatch calls differs. |
| [`func_L01_0044AD68`](pal/shared/func_L01_0044AD68.c) | pal/shared | 156 | BYTES 2/156. The height loads at +0x2C and +0x38 use exchanged FPU registers. |
| [`func_L01_0044AE08`](pal/shared/func_L01_0044AE08.c) | pal/shared | 156 | BYTES 2/156. The height loads at +0x2C and +0x38 use exchanged FPU registers. |
| [`func_L01_0044AEA8`](pal/shared/func_L01_0044AEA8.c) | pal/shared | 168 | BYTES 28/168 (7 words differ) Differing instruction offsets include 0x38, 0x3C, 0x40, 0x44 and later offsets. |
| [`func_L01_0045D658`](pal/shared/func_L01_0045D658.c) | pal/shared | 220 | SIZE ours 216 / disc 220. Packed coordinates spill to the stack instead of using prot3w and mtc1. |
| [`func_L01_0045D738`](pal/shared/func_L01_0045D738.c) | pal/shared | 160 | SIZE ours 164 / disc 160. Extra por before the quadword store and different argument scheduling. |
| [`func_L01_0049C140`](pal/shared/func_L01_0049C140.c) | pal/shared | 208 | BYTES 13/208 (6 words differ) Differing instruction offsets include 0x64, 0x6C, 0x84, 0x88 and later offsets. |
| [`func_L01_004A9670`](pal/shared/func_L01_004A9670.c) | pal/shared | 368 | BYTES 121/368 (36 words differ) Differing instruction offsets include 0xA0, 0xA4, 0xA8, 0xAC and later offsets. |
| [`func_L01_004B07F0`](pal/shared/func_L01_004B07F0.c) | pal/shared | 116 | SIZE ours 112 / disc 116. The only missing instruction is a NOP before div.s in all seven PAL placements. |
| [`func_L01_0053AB18`](pal/shared/func_L01_0053AB18.c) | pal/shared | 72 | Masked match, 72 bytes. The local proposed weight-array bindings pass in all 13 PAL placements; the tracked bindings fail in the 12 copies outside Level 01. |
| [`func_L01_0056E308`](pal/shared/func_L01_0056E308.c) | pal/shared | 84 | BYTES 8/84 (4 words differ). The final two flag-byte loads use a different register and the compiler emits a conditional move. |
| [`func_L04_004A0D98`](pal/shared/func_L04_004A0D98.c) | pal/shared | 20 | BYTES 9/20 (3 words differ) Differing instruction offsets include 0x0, 0x4, 0x8. |
| [`func_L05_003E2578`](pal/shared/func_L05_003E2578.c) | pal/shared | 88 | BYTES 12/88 (8 words differ) Differing instruction offsets include 0xC, 0x10, 0x14, 0x18 and later offsets. |
| [`func_L05_00466380`](pal/shared/func_L05_00466380.c) | pal/shared | 20 | BYTES 9/20 (3 words differ) Differing instruction offsets include 0x0, 0x4, 0x8. |
| [`func_L05_004F0C38`](pal/shared/func_L05_004F0C38.c) | pal/shared | 100 | SIZE ours 96 / disc 100 |
| [`func_L13_004C6008`](pal/shared/func_L13_004C6008.c) | pal/shared | 20 | BYTES 9/20 (3 words differ) Differing instruction offsets include 0x0, 0x4, 0x8. |
| [`func_L00_007123A8`](pal/l00_multiplayer_menu/func_L00_007123A8.c) | pal/l00_multiplayer_menu | 444 | SIZE 452/444. Prologue register allocation and the reset store order differ. |
| [`func_L00_007125E0`](pal/l00_multiplayer_menu/func_L00_007125E0.c) | pal/l00_multiplayer_menu | 436 | SIZE 440/436. The peer-slot index uses different multiply/address code, and the frame differs. |
| [`func_L00_0071BD10`](pal/l00_multiplayer_menu/func_L00_0071BD10.c) | pal/l00_multiplayer_menu | 472 | BYTES 245/472 (88 words differ). Cursor updates and branch scheduling shift parts of the loop. |
| [`func_L00_0075AC70`](pal/l00_multiplayer_menu/func_L00_0075AC70.c) | pal/l00_multiplayer_menu | 60 | BYTES 4/60 (1 word differs). The final sign test uses SRL where retail uses signed SLTI after NOR. |
| [`func_L00_007675A8`](pal/l00_multiplayer_menu/func_L00_007675A8.c) | pal/l00_multiplayer_menu | 488 | SIZE 484/488. The prologue, indexed state loop and final selection are scheduled differently. |
| [`func_L00_00767FD8`](pal/l00_multiplayer_menu/func_L00_00767FD8.c) | pal/l00_multiplayer_menu | 468 | SIZE 460/468. The paint-loop schedule and the encoding of the all-ones value differ. |
| [`func_L00_00774210`](pal/l00_multiplayer_menu/func_L00_00774210.c) | pal/l00_multiplayer_menu | 128 | SIZE 124/128. The compiler shares the +0x14 field load across status-code branches. |
| [`func_L00_00783430`](pal/l00_multiplayer_menu/func_L00_00783430.c) | pal/l00_multiplayer_menu | 140 | BYTES 24/140 (12 words differ). Retail uses two address forms for the length store and reloads the length for the copy. The compiled relocation offsets shift. |
| [`func_L01_00458438`](pal/l01_dreadzone_station/func_L01_00458438.c) | pal/l01_dreadzone_station | 136 | SIZE 164/136. The six scene parameters use PAL data symbols. The compiler expands their retail GP-relative accesses. |
| [`func_L01_00530C70`](pal/l01_dreadzone_station/func_L01_00530C70.c) | pal/l01_dreadzone_station | 76 | BYTES 25/76 (16 words differ). The comparison registers and load order differ. The middle record pointer uses its PAL data symbol. |
| [`func_L06_004212A0`](pal/l06_temple_of_shaar/func_L06_004212A0.c) | pal/l06_temple_of_shaar | 248 | SIZE 256/248. Initializing the vector avoids an indeterminate W input to the point helper and changes code generation. |
| [`func_L01_004DDB60`](pal/shared/func_L01_004DDB60.c) | pal/shared | 116 | BYTES 3/116 (3 words differ) in all 13 copies. The pointer sum swaps inputs and the record byte uses another register. |
| [`func_L01_0056E200`](pal/shared/func_L01_0056E200.c) | pal/shared | 156 | SIZE ours 152 / disc 156 in all 12 PAL placements. Branch and register scheduling differ. |
| [`func_L01_005AF720`](pal/shared/func_L01_005AF720.c) | pal/shared | 104 | SIZE 96/104. Packed field extraction spills to SQ/LWC1 in place of retail's PROT3W/MTC1. |
| [`func_L01_005AF830`](pal/shared/func_L01_005AF830.c) | pal/shared | 120 | SIZE 136/120. Packed union lane extraction uses SQ/LWC1 transfers where retail uses MTC1. |
| [`func_L01_005AF8A8`](pal/shared/func_L01_005AF8A8.c) | pal/shared | 120 | SIZE 136/120. Packed union lane extraction uses SQ/LWC1 transfers where retail uses MTC1. |
| [`func_L01_005AF998`](pal/shared/func_L01_005AF998.c) | pal/shared | 104 | SIZE 96/104. Packed field extraction spills to SQ/LWC1 in place of retail's PROT3W/MTC1. |
| [`func_L01_00496AB8`](pal/shared/func_L01_00496AB8.c) | pal/shared | 108 | BYTES 19/108 (9 words differ). List prologue, register assignments and the class test delay slot differ. |
| [`func_L01_00537B20`](pal/shared/func_L01_00537B20.c) | pal/shared | 136 | BYTES 66/136 (27 words differ). Address formation, register assignments and loop scheduling differ. |
| [`func_L01_0054FCC0`](pal/shared/func_L01_0054FCC0.c) | pal/shared | 128 | SIZE ours 120 / disc 128. Register assignment differs and the player slot address uses one offset. |
| [`func_L01_00599B20`](pal/shared/func_L01_00599B20.c) | pal/shared | 136 | SIZE ours 124 / disc 136. Three NOPs before floating-point branches are missing. |
| [`func_0045EB78`](pal/game/func_0045EB78.c) | pal/game | 108 | SIZE ours 88 / disc 108 in all 16 PAL placements. The loop retains an entry pointer and the state count. |
| [`func_00139E28`](pal/core/func_00139E28.c) | pal/core | 152 | SIZE ours 120 / disc 152. The hardware-register addressing differs. |
| [`func_0013EFD8`](pal/core/func_0013EFD8.c) | pal/core | 52 | BYTES 15/52 (9 words differ). The hardware-register addressing differs. |
| [`func_00141108`](pal/core/func_00141108.c) | pal/core | 52 | BYTES 15/52 (9 words differ). The hardware-register addressing differs. |
| [`func_001412A8`](pal/core/func_001412A8.c) | pal/core | 80 | SIZE ours 76 / disc 80. The hardware-register addressing differs. |
| [`func_00141820`](pal/core/func_00141820.c) | pal/core | 200 | SIZE ours 144 / disc 200. The hardware-register addressing differs. |
| [`func_001469F8`](pal/core/func_001469F8.c) | pal/core | 104 | SIZE ours 100 / disc 104. The loop reloads a hardware register differently. |
| [`func_00460720`](pal/game/func_00460720.c) | pal/game | 108 | BYTES 2/108 (2 words differ). The hardware-register addressing differs. |
| [`func_004E8378`](pal/game/func_004E8378.c) | pal/game | 204 | SIZE ours 148 / disc 204. The hardware-register addressing differs. |
| [`func_004F0670`](pal/game/func_004F0670.c) | pal/game | 152 | BYTES 17/152 (8 words differ). The hardware-register addressing differs. |
| [`func_004F2078`](pal/game/func_004F2078.c) | pal/game | 488 | SIZE ours 472 / disc 488. The hardware-register addressing differs. |
| [`func_L41_003E0E80`](pal/l41_battledome_tower/func_L41_003E0E80.c) | pal/l41_battledome_tower | 116 | 116-byte aggregate exact, but overlaps the separately matched 100-byte entry at PAL 003E0E90; resume when dual-entry overlap can be represented without double count. |
| [`func_0011BDE0`](pal/core/func_0011BDE0.c) | pal/core | 424 | Log callee0x0011B7C8 is native-only, not MATCH. Full64 operands repaired, but generated24B constant pool, real relocations, frame/packing/scheduling remain. |
| [`func_0011C798`](pal/core/func_0011C798.c) | pal/core | 168 | Best ordinary graphs have full168B/control/delay/read/store structure but fixed logical-role/plus-constant register choices: statusa3/accessv1 versus native statust1/accessa3, extra t0 matches; plusconstant a0 versus nativev1. |
| [`func_00131A90`](pal/core/func_00131A90.c) | pal/core | 1008 | Full64 operators and old-count pretest repaired; defined shift masks/word packing/frame/delay layout remain. Existing IEEE representation and license notice retained. |
| [`func_0014BBE0`](pal/core/func_0014BBE0.c) | pal/core | 232 | Actual initial table read/FP producer ordering and later read/predicate scheduling remain different despite source capture statements. |
| [`func_0014D5A0`](pal/core/func_0014D5A0.c) | pal/core | 404 | Integer selection/deadband read graph repaired. Predicate MOVZ/MOVN encoding, cap/4000 constant placement, FP registers and positive/negative continuation scheduling remain different; 404B is nonexact. |
| [`func_0014D738`](pal/core/func_0014D738.c) | pal/core | 304 | Native entry DADDUa3,a1/state lifetime copy absent; candidate usesa1 directly and a3 forbin vsnativet0. Entry/mask/constant/address instruction scheduling differs, though consumed addresses nowuseSLL2. |
| [`func_0014DDC0`](pal/core/func_0014DDC0.c) | pal/core | 188 | Native+00..+14: SLL;CONST255;SRA;LBkind;SLTI mode<255;MOVN(selected=mode). Actual+00..+18: SLL;CONST254;SRA;CONST255;SLT254<mode;LBkind;MOVZ(selected=mode). |
| [`func_0014F278`](pal/core/func_0014F278.c) | pal/core | 252 | Initial pointer copies and sum MOV schedule differ: actual preguard t2/t0 captures versus native postguard setup; actual BC1F+28 versus native+20 with relocated same operations. No memory dereference added to earlyexit. |
| [`func_00162768`](pal/core/func_00162768.c) | pal/core | 220 | Invalid latch GPREL16: physical0x212164-GP0x2259FF=-0x1389B, outside signed16; two real GP uses remain unresolved. Compiler also hoists the required live profile+0x10 reload. Header/type-view and helper/binding limitations remain. |
| [`func_0040A600`](pal/game/func_0040A600.c) | pal/game | 384 | Exact native returntail duplication/sharedvalue placement andbranch-delay scheduling still absent despite recovered actualcase-node grouping. |
| [`func_0040D948`](pal/game/func_0040D948.c) | pal/game | 572 | Continuation byte capture before count store repaired. Native result/error case joins, redundant byte-code normalization and scheduling remain; chosen original captured-u8 draft avoids later read-coalescing/type experiments. |
| [`func_0040ED08`](pal/game/func_0040ED08.c) | pal/game | 224 | Native224B versusactual200B atmain/front/L00. Nativeearlyv0zero, headerhelds2/counts0/basea1 versusoursheaderhelds0/counta0/basev1, different BEQL/BNEjoins and returnrestores, internalbranch/padding schedules remain. |
| [`func_0040F138`](pal/game/func_0040F138.c) | pal/game | 408 | Native408B versusactual412B. Same0x30 frame, differing s2/s3 allocation, status/default MOVZ/MOVN and returnjoin, loop precomputations/scheduling, two DSLL32/DSRA32 shift-count extension pairs; see source header. |
| [`func_00410A40`](pal/game/func_00410A40.c) | pal/game | 184 | h02 has49instructions versus native46: two initial DSLL32/DSRA32 parity-boolean canonicalizers (+30/+34) and one final a0->v0 statuscopy (+A0) are the three extra instructions. |
| [`func_0043A710`](pal/game/func_0043A710.c) | pal/game | 196 | Duration1/2 region: native BNEL nonzero with LWC438 delay then zero-duration stores/forward branch; candidate BEQL zero with SWC434 delay, nonzero conversion region first and later SB448=0. |
| [`func_0044B728`](pal/game/func_0044B728.c) | pal/game | 136 | Address/base registers, loop branches and delay scheduling differ; no full-byte match. |
| [`func_00454328`](pal/round20-alternatives/game/func_00454328.c) | pal/game | 72 | All useful explored ordinary source models remain20Bormore larger. h01 keeps sumf12 and boundf1, branchesBC1FL with firstSUB in likelydelay, loads lowerbound only on lower-test arm and returns through MOV.S. Historical alternative; current upstream draft preserved. |
| [`func_00454410`](pal/round20-alternatives/game/func_00454410.c) | pal/game | 56 | All4normalgraphs fold pi+pi to40C90FDBmaterialization andomitnative runtimeADD.S f1,f14,f14. Trials1/2/3emit64B,trial4commonpredicateresult76B; native56B. Also differresultregister/controlschedule. h01duplicatesoldactual64Btext. Historical alternative; current upstream draft preserved. |
| [`func_0045EB78`](pal/round20-alternatives/game/func_0045EB78.c) | pal/game | 108 | Best104B family h04/h06/h07 has native livecount reread/indexedLH/statehighhalf reuse, but keepsbase in a2/resultina3 and foldsstatebase recompute into firstcomparison delay. Historical alternative; current upstream draft preserved. |
| [`func_00460C38`](pal/round20-alternatives/game/func_00460C38.c) | pal/game | 80 | All seven ordinary forms emit HI16/LO16 for D0021EF98; native begins with one GP-relative LW at effective221EF98. No alias/global definition/profile trick was attempted. Historical alternative; current upstream draft preserved. |
| [`func_00464300`](pal/game/func_00464300.c) | pal/game | 180 | Extra retained table base s3 across calls, native rematerializes final table pointer. |
| [`func_004644F8`](pal/game/func_004644F8.c) | pal/game | 184 | Actual B8 store precedes A4 despite source A4-before-B8 order. This store-order mismatch is retained explicitly. |
| [`func_0046F9E0`](pal/game/func_0046F9E0.c) | pal/game | 284 | Address-add operand/register scheduling differs. |
| [`func_00470970`](pal/round20-alternatives/game/func_00470970.c) | pal/game | 32 | Packed-word OR/shift/result registers and store scheduling differ. Historical alternative; current upstream draft preserved. |
| [`func_004709A8`](pal/round20-alternatives/game/func_004709A8.c) | pal/game | 40 | Word-load signedness, byte extraction registers and output scheduling differ; legacy draft preserved. Historical alternative; current upstream draft preserved. |
| [`func_00484CF0`](pal/game/func_00484CF0.c) | pal/game | 444 | Two defined low6 count masks remain; actual current direct-mask elimination rejects DI count at SI predicate. Guarded bases differ from native preloop computations; common output extent absent in existing pins. |
| [`func_00489398`](pal/game/func_00489398.c) | pal/game | 156 | FP argument/register allocation and call/save scheduling differ; source ABI qualifications remain. |
| [`func_00490330`](pal/game/func_00490330.c) | pal/game | 144 | Captured signed minimum and live sample reloads retained, but bound/count/loop register roles, likely-branch joins and scheduling differ. Optional output store still precedes the required fresh sample read. |
| [`func_004C0708`](pal/game/func_004C0708.c) | pal/game | 384 | SIZE ours 388 / disc 384. The result, group and page register choices differ. The rejection branch materializes -1, and both loops retain an extra stride induction variable. The active slot needs valid row storage and initialized item payloads in the two allowed modes. The signed count bounds both forward scans. Mode rejection returns before reading a row. The three mapped calls agree at their positions in all copies. Frontbin and level copies need their D_0030B358 address pairs in the temporary map to reach 6/6 references. The missing D_0021DE98 rows are listed separately in the audit. Stock main positional references: 6/6; unresolved: 0. December 8 follow-up recorded in the draft. |
| [`func_004DB940`](pal/game/func_004DB940.c) | pal/game | 84 | No primary exact. Closest shared-return84B form has native initial ID branch/return instructions, but folds provider+36 into address/negativeoffset bases rather than native highpart copy and fullbase rematerializations. |
| [`func_004E0E28`](pal/game/func_004E0E28.c) | pal/game | 92 | Actual object omits the mandatory intermediate halfword store although source assigns it. Missing effect remains unresolved. |
| [`func_004E10A8`](pal/game/func_004E10A8.c) | pal/game | 252 | Nativeentryrecordcopy v1<-a0 absent inours; pointer/baseline registers swapped. NativebaselineLW physicallybeforemodeBEQ, ours inordinaryBEQdelay (stillunconditional). |
| [`func_004F1668`](pal/game/func_004F1668.c) | pal/game | 76 | Actual compiler reverses completion stores (zero0x221FF4 before one0x221FF0); unused native a0 setup and register/layout gaps remain. |
| [`func_004F5E80`](pal/game/func_004F5E80.c) | pal/game | 84 | h02/h03 recover BEQL fill-arm SW(-1), copy LW/SW, periteration byte-clear, signed16-loop/wordpointer/inputstride structure; register/color/base initialization differ from native. |
| [`func_004F76C8`](pal/game/func_004F76C8.c) | pal/game | 264 | No saved-register frame; native SP-20,SQ s0/s1,LQ restores/SP+20 are absent, with call-clobbered temporary allocation instead. |
| [`func_00518C90`](pal/game/func_00518C90.c) | pal/game | 892 | Private getter(object) declaration follows native consumption but conflicts with current MATCH no-argument source interface. Dependency/source-ABI debt and nonexact traversal/layout remain. |
| [`func_00522410`](pal/round20-alternatives/game/func_00522410.c) | pal/game | 156 | Actual count clamp/register roles differ; six output-word stores are scheduled in a different order from native. No source/effect or exactness approval is implied. Historical alternative; current upstream draft preserved. |
| [`func_00526138`](pal/game/func_00526138.c) | pal/game | 252 | comparison is always true due to limited range of data type |
| [`func_00526388`](pal/game/func_00526388.c) | pal/game | 188 | Native copies object a0->a1 and table high part v0->a2; trial keeps object in a0 and one full table base in a1. Native forms table low part again in final class rejection delay; trial uses cached fullbase and NOP there. |
| [`func_00527668`](pal/game/func_00527668.c) | pal/game | 168 | Non-built WIP: actual 176B; extra deep-status read on threshold rejection and invalid GPREL16 +0x12EC35 outside signed16. ABI/header-view/data-owner qualifications remain. |
| [`func_00548108`](pal/game/func_00548108.c) | pal/game | 124 | Preferred h02 has correct consumed fullword result, unconditional mode3 halfword reads and native read order; remaining instructions differ in initial pointer/base register allocation, shared SLL1/table base; see source header. |
| [`func_01EA3B10`](pal/net/func_01EA3B10.c) | pal/net | 116 | Guard/result/frame scheduling differs; callback and caller return-declaration qualifications remain. |
| [`func_01EA8AC8`](pal/net/func_01EA8AC8.c) | pal/net | 172 | BYTES 95/172 (30 words differ). The arithmetic and normalized branch destinations agree. |
| [`func_01EAA7B8`](pal/net/func_01EAA7B8.c) | pal/net | 212 | Invalid actual GPREL16: physical0x168C10 - GP0x2259FF = -0xBCDEF, outside signed16. Extra ordinary-delay row-cell read remains. No masked/truncated binding is accepted. |
| [`func_01EAB420`](pal/net/func_01EAB420.c) | pal/net | 212 | h05/t05 and h06/t06 and h07/t07 emit identical208B text, native212B. Initial data/guard instructions through native+0x68 agree apart from shifted final-return branch offsets. |
| [`func_01EAB6A8`](pal/net/func_01EAB6A8.c) | pal/net | 88 | 88B/native88B; 35 real-bound bytes/12 words differ. Canonical state and ordered fresh field/output effects retained; base/status/branch tail, nominal wrapper ABI and whole-link/carrier debt remain. |
| [`func_01EABAF8`](pal/net/func_01EABAF8.c) | pal/net | 280 | Direct unsigned conversion and postcall0x640 repaired; 296B versus native280B. MTC1/CVT and loop NOPs, symbol/base copies, and merged final store/return schedule remain. |
| [`func_01EB2C50`](pal/net/func_01EB2C50.c) | pal/net | 92 | Native grouped 64-bit read preserved; loop/layout differs and arbitrary signed count decrement can underflow. |
| [`func_01EB9880__pal`](pal/net/func_01EB9880.c) | pal/net | 152 | SIZE ours 260 / disc 152. The archive uses the byte-copy helper to read the peer status. The precursor had a delay-slot scheduling difference. Historical precursor BYTES 8/152 (2 words differ). |
| [`func_01EBF0A0`](pal/net/func_01EBF0A0.c) | pal/net | 96 | Compiled104B versus complete native96B; new compiled text is not an old104B object duplicate. |
| [`func_01EC1DF8`](pal/net/func_01EC1DF8.c) | pal/net | 468 | SIZE ours 460 / disc 468. Historical precursor SIZE ours 460 / disc 468. |
| [`func_01EC97D0`](pal/net/func_01EC97D0.c) | pal/net | 136 | SIZE ours 132 / disc 136. This replaces the older loop draft with the canonical D_00167F38 binding. |
| [`func_01ED8528`](pal/net/func_01ED8528.c) | pal/net | 96 | Guarded-shift draft remains92B/native96B: increment occupies native NOP, sentinel materialization and branch/return placement differ. No missing source or new runtime shift-domain promise is inferred. |
| [`func_01ED9C60`](pal/net/func_01ED9C60.c) | pal/net | 64 | Dispatch branches, constants, result registers and return joins differ. |
| [`func_01EE0D90`](pal/net/func_01EE0D90.c) | pal/net | 136 | Terminal positive action still merges into one compiled store; 128B versus native136B. Real assertion strings/helper relocations are valid; return/store layout remains. |
| [`func_01EE3CEC`](pal/net/func_01EE3CEC.c) | pal/net | 92 | Traversal/direct results recovered; max selection, prologue/register and call-delay scheduling differ. Constructor remains NONMATCH with caller ABI debt. |
| [`func_01EEE07C`](pal/round20-alternatives/net/func_01EEE07C.c) | pal/net | 64 | Dispatch/result constants, register roles and branch/return joins differ. Historical alternative; current upstream draft preserved. |
| [`func_01EF24D4`](pal/net/func_01EF24D4.c) | pal/net | 180 | Native recalculates index*8, keeps separate p/q/offset/index/handle/object values and saves s0..s5. Candidate strength-reduces addresses to a q cursor advanced by8, uses p=q-4 and saves s0..s3. [Follow-up](pal/net/func_01EF24D4.md). |
| [`func_01EFB4E8`](pal/net/func_01EFB4E8.c) | pal/net | 88 | Native saves original a2 in v0, forwards a1 directly into a2 and a3 into t0. Compiled first saves a1 in t1 and a2 in v1 before forwarding, adding one move and rescheduling the setup. |
| [`func_01EFC994`](pal/net/func_01EFC994.c) | pal/net | 128 | Actual compiler still loads object+B0 after the second result store, contrary to the required native read-before-store region. |
| [`func_01F03110`](pal/net/func_01F03110.c) | pal/net | 92 | Count/duration read-store and loop/register scheduling differ; no full-byte match. |
| [`func_01F074CC`](pal/net/func_01F074CC.c) | pal/net | 48 | Instruction/result/return scheduling differs; retained full residual is documented in the source header. |
| [`func_L00_004F5460`](pal/l00_multiplayer_menu/func_L00_004F5460.c) | pal/l00_multiplayer_menu | 180 | Read-wrapper consumed arguments and error-getter address return are private native-supported interfaces with current MATCH source declaration debt. Result/control/layout nonexact. |
| [`func_L00_004F8B98`](pal/round20-alternatives/l00_multiplayer_menu/func_L00_004F8B98.c) | pal/l00_multiplayer_menu | 24 | Defined full64 projection/indexing retained, but signed projection and shift/mask/control scheduling differ from native. No result-type or register forcing is included. Historical alternative; current upstream draft preserved. |
| [`func_L00_00532668`](pal/round20-alternatives/l00_multiplayer_menu/func_L00_00532668.c) | pal/l00_multiplayer_menu | 76 | Postdecrement-operator yields allones sentinel88B. Explicit zero-test loops64B. Explicit capturedold loop72B closest. Rotated do/while72B, nestedkey72B, commonresult60/72B, searchpredicatewhile68B, hitbreak64B. Historical alternative; current upstream draft preserved. |
| [`func_L00_00533AC0`](pal/round20-alternatives/l00_multiplayer_menu/func_L00_00533AC0.c) | pal/l00_multiplayer_menu | 60 | Sentinel materialization, byte/result registers and likely-branch return scheduling differ. Historical alternative; current upstream draft preserved. |
| [`func_L00_005380B0`](pal/round20-alternatives/l00_multiplayer_menu/func_L00_005380B0.c) | pal/l00_multiplayer_menu | 312 | Resolved count captures, signedmax, capacity comparison, resize call and successful resize guard +84..+B3 are identical. Later failure-branch displacement differs because return join differs; no wider block equality claimed. Historical alternative; current upstream draft preserved. |
| [`func_L00_005C2FE0`](pal/shared/func_L00_005C2FE0.c) | pal/shared | 132 | Native early pool return and bound-result control recovered. Symbol-plus-field address folding remains different in the132B body; no masked or byte-exact acceptance. |
| [`func_L00_005DCDC0`](pal/l00_multiplayer_menu/func_L00_005DCDC0.c) | pal/l00_multiplayer_menu | 188 | Actual compiler CSE omits two path-specific required fresh final status loads. Source spelling of reloads is not emitted-effect proof. |
| [`func_L00_005DF8F0`](pal/shared/func_L00_005DF8F0.c) | pal/shared | 140 | Nativeendword arrives inv1 then DADDUa2,v1 at+28 aftertimecapture; actualendword directly livesa1 withnocopy. Native latched livesa1, actuala2. NativefirstLBU+30/NOP+34, actualfirstLBU+2C withnoNOP. |
| [`func_L00_00603AF0`](pal/shared/func_L00_00603AF0.c) | pal/shared | 408 | Native has oneNOPbetweenSUB.S andeachnearDIV.S, andtwoNOPsbetweenfarSUB.S/commonfarDIV.S; actualh05defaultemissionhasnone. Branchimmediatedifferencesarecorrespondingspacingdeltas. Actualrawbinarylengthdiffers16B. |
| [`func_L00_006ACF68`](pal/round20-alternatives/shared/func_L00_006ACF68.c) | pal/shared | 96 | Native zero-initializes index before firstelement and later increments; t03 initializes1 afterfirstmiss. Native saveskeya0intoa2 and higharraybaseintoa3; t03 keepskeya0/basea2. US catalogue extent contains a separate shorter source; relation remains unproved. Historical alternative; current upstream draft preserved. |
| [`func_L00_006D5840`](pal/shared/func_L00_006D5840.c) | pal/shared | 188 | Actual object reverses object-clear store order in addition to fixed base/scheduling differences; source order is not output certification. |
| [`func_L00_006FAD40`](pal/shared/func_L00_006FAD40.c) | pal/shared | 264 | SIX additional ANDI31 shiftcount masks at compiled6C/78/8C/DC/E0/100 plus one loopNOP account for28B size difference. No native-only opcode counts. Registers, scalar scheduling and branch offsets consequently differ. |
| [`func_L00_00723CB8`](pal/round20-alternatives/l00_multiplayer_menu/func_L00_00723CB8.c) | pal/l00_multiplayer_menu | 68 | Pointer/result registers and final store/return scheduling differ. Historical alternative; current upstream draft preserved. |
| [`func_L00_00746030`](pal/round20-alternatives/l00_multiplayer_menu/func_L00_00746030.c) | pal/l00_multiplayer_menu | 192 | +14/+18: default compiler loads capacity first, native loads count first; both snapshots occur before any write/call. Historical alternative; current upstream draft preserved. |
| [`func_L00_0077FD30`](pal/round20-alternatives/l00_multiplayer_menu/func_L00_0077FD30.c) | pal/l00_multiplayer_menu | 140 | Actual lower-bound LWC occurs before DIV and upper-bound LWC after DIV, differing from native. Consumed FP return repaired but read/order remains nonexact. Historical alternative; current upstream draft preserved. |
| [`func_L00_00781BF8`](pal/round20-alternatives/l00_multiplayer_menu/func_L00_00781BF8.c) | pal/l00_multiplayer_menu | 316 | Float/word element indexing repaired; native mismatch-only likely branch, pointer copies, context pointer-read scheduling and result join remain different. Actual288B/native316B, with real owned table binding only. Historical alternative; current upstream draft preserved. |
| [`func_L01_004562E8`](pal/l01_dreadzone_station/func_L01_004562E8.c) | pal/l01_dreadzone_station | 296 | Native has two complete MULT/store/reload/config-store kernels and separate mode-owned return regions. The two tested normal control families retain one common kernel and fold config field addends into selected bases. |
| [`func_L01_00457690`](pal/round20-alternatives/l01_dreadzone_station/func_L01_00457690.c) | pal/l01_dreadzone_station | 156 | Native two value copies and first-LH delay NOP are absent; direct actual register roles and subsequent layout differ. All source-cell bindings retain their dated ownership qualifications. Historical alternative; current upstream draft preserved. |
| [`func_L01_0045F878`](pal/l01_dreadzone_station/func_L01_0045F878.c) | pal/l01_dreadzone_station | 256 | Actual288B/native256B: extra signed LB before each required LBU (three extra byte reads), branch-owned store layout and repeated constant materialization remain. |
| [`func_L01_00496AB8`](pal/round20-alternatives/shared/func_L01_00496AB8.c) | pal/shared | 108 | Base/count/register roles and loop branch scheduling differ. Historical alternative; current upstream draft preserved. |
| [`func_L01_004B07F0`](pal/round20-alternatives/shared/func_L01_004B07F0.c) | pal/shared | 116 | 104B/native116B; threshold/late A8 read repaired; pre-DIV NOP and selected-result/shared return differ; getter-marker source-linkage and exceptional conversion debt remain. Historical alternative; current upstream draft preserved. |
| [`func_L01_004DAD90`](pal/shared/func_L01_004DAD90.c) | pal/shared | 340 | Missing native redundantANDIFF, payload/type register roles; selected2/3 conversion still forward joins before common math. |
| [`func_L01_004DDB60`](pal/round20-alternatives/shared/func_L01_004DDB60.c) | pal/shared | 116 | Tested ordinary graphs retain required accessed-memory effects but complete output still differs in CFG/delay slots/return blocks/equality lowering. Historical alternative; current upstream draft preserved. |
| [`func_L01_0056E308`](pal/round20-alternatives/shared/func_L01_0056E308.c) | pal/shared | 84 | A legitimate ordinary source result/control graph producing native conditional ADDIU1 branch rather than the observed SLTU result normalization. Historical alternative; current upstream draft preserved. |
| [`func_L01_00570140`](pal/shared/func_L01_00570140.c) | pal/shared | 192 | Every current difference is secondFPgroup+5C..78: native loadswidthnode/root thenpositionnode/root andADDwidths beforeSUB/ABSdistance. Bestemitted group stilluses other order/registerdataflow. |
| [`func_L01_00576530`](pal/shared/func_L01_00576530.c) | pal/shared | 544 | Preheader GPR/FPR assignment and address-addend materialization differ. |
| [`func_L01_005B4F98`](pal/shared/func_L01_005B4F98.c) | pal/shared | 184 | BYTES 51/184 (30 words differ). Restores the wide saved-register frame. The twelve getter calls resolve. Saved slots, the ninth-argument load and the store at +0x4E remain reordered; the getter declaration still needs a shared object type. |
| [`func_L01_006B1460`](pal/shared/func_L01_006B1460.c) | pal/shared | 52 | Record index/base producer, field-read and call/register scheduling differ. |
| [`func_L02_004DE168`](pal/shared/func_L02_004DE168.c) | pal/shared | 208 | Native initial stride a1 / highpart v0 copied t0; h01 initial realarray LUI+ADDIU consumes v0 directly, stride a0, capturedentry a0 versusnativea1. Native later reuses highpart t0-3100 and store displacements2D8/2C8. |
| [`func_L05_00466398`](pal/shared/func_L05_00466398.c) | pal/shared | 60 | Conditional result uses zero initialization/MOVZ instead of native input copy/MOVN; final zero-result and return scheduling differ. Actual effects remain subject to the retained source contract. |
| [`func_L41_00412740`](pal/round20-alternatives/l41_battledome_tower/func_L41_00412740.c) | pal/l41_battledome_tower | 336 | Native copies normalized equality from v0 to v1 before ANDI; best compiler writes SLTIU directly to v1 and omits this copy. No additional required semantic computation is known. Historical alternative; current upstream draft preserved. |
| [`func_L41_005D1780`](pal/round20-alternatives/l41_battledome_tower/func_L41_005D1780.c) | pal/l41_battledome_tower | 68 | Actualcount loaded directly intoa2 instead of nativev1 then copieda2; actual separate exhausted-loop andnonpositive-countJR/-1 tails versus nativeoneconvergedJR/-1. Thus emitted72B, native68B; resolveddataaddressesarecorrect. Historical alternative; current upstream draft preserved. |
| [`func_0011D020`](pal/core/func_0011D020.c) | pal/core | 964 | BYTES 1/964 (1 words differ). newlib __sfvwrite: the branch into the line-buffered block targets the nop before the loop label (+0x224) instead of +0x228; moving the nlknown init loses the delay-slot fill or adds 8 bytes. |
| [`func_00124F98`](pal/core/func_00124F98.c) | pal/core | 1840 | MATCH. Exact, but only with one-argument prototypes for func_0011F338 and func_0011F398 (malloc lock/unlock); src/core/0011F338.c and 0011F398.c define them with none. |
| [`func_00125B30`](pal/core/func_00125B30.c) | pal/core | 1404 | MATCH: exact, but only with func_0011F338 and func_0011F398 taking the reent pointer, as retail passes it; src/core/0011F338.c and 0011F398.c define them as (void). |
| [`func_0012B980`](pal/core/func_0012B980.c) | pal/core | 620 | BYTES 26/620 (16 words differ). Same instructions and size; the semaphore id and no-wait flag swap $s2/$s3, `nowait = mode` is scheduled before the func_00126BE0 call instead of after it, and `nowait = 0` in the else branch lands one slot earlier. |
| [`func_001418E8`](pal/core/func_001418E8.c) | pal/core | 436 | MATCH: exact, but only with func_00142380 returning a value: retail compares its result with -1, but src/core/00142380.c defines it as void. |
| [`func_00147E48`](pal/core/func_00147E48.c) | pal/core | 616 | BYTES 17/616 (5 words differ), same size. Only scheduling in the 63-step smoothing loop: retail loads env[q+1] and arg0[k] after scaling the fraction (high address in $a1), ours loads arg0[k] first and uses $v0. |
| [`func_00149570`](pal/core/func_00149570.c) | pal/core | 388 | BYTES 10/388 (4 words differ). The im address is scheduled after the pos init instead of before it, and the D_0016F7D0 address uses lui $v0 instead of $v1. |
| [`func_0014A6C8`](pal/core/func_0014A6C8.c) | pal/core | 384 | BYTES 17/384 (7 words differ). Size, control flow and FP code match; an allocator tie in the update loop swaps the read/write pointers between t1 and v1, so the loop setup order and three loop words differ. |
| [`func_0014AC78`](pal/core/func_0014AC78.c) | pal/core | 348 | BYTES 11/348 (4 words differ). In the fallback loop the 7.0f constant and the accumulator swap $f1/$f2, and the places/spec+7 pointer setups ($t0/$a0) come in the other order. |
| [`func_0014B008`](pal/core/func_0014B008.c) | pal/core | 508 | BYTES 7/508 (7 words differ). The hoisted &out[2] and &power spills take swapped stack slots (0x270/0x274), and the D_0016F7D0[0] load uses v0/v1 swapped. |
| [`func_0014B278`](pal/core/func_0014B278.c) | pal/core | 260 | BYTES 4/260 (2 words differ). Only the order of the $f12/$f13 loads before the func_0014B380 call differs. |
| [`func_0014C3B8`](pal/core/func_0014C3B8.c) | pal/core | 756 | BYTES 11/756 (3 words differ), same size. Argument setup at the first func_001488B8 call is ordered differently (retail puts mov.s $f15 before the jal and $t0 in the delay slot); the second call matches. |
| [`func_0014E7D0`](pal/core/func_0014E7D0.c) | pal/core | 716 | BYTES 5/716 (2 words differ). Only the 28/100 select on D_0016F750 differs: retail emits slt v0,zero,D + movn, ours slti v0,D,1 + movz. |
| [`func_0014F0B8`](pal/core/func_0014F0B8.c) | pal/core | 152 | BYTES 27/152 (19 words differ). Instructions identical; only registers differ (retail i in $t0 and swap temp in $a2, ours i in $a3 and temp in $t0). |
| [`func_0014F900`](pal/core/func_0014F900.c) | pal/core | 612 | BYTES 28/612 (16 words differ). Bias/matrix addresses in each sel arm use v1/a0 swapped and are scheduled differently; loop-entry setup order and the bias register (v0 vs a0) in the final loop differ. |
| [`func_0014FB70`](pal/core/func_0014FB70.c) | pal/core | 368 | BYTES 2/368 (1 words differ). Only the addu operand order computing &src[idx[1]] differs. |
| [`func_00151EE8`](pal/core/func_00151EE8.c) | pal/core | 368 | BYTES 13/368 (5 words differ). Retail loads *arg3 for the rounded size argument before reloading D_0016F8DC[0] into $a3; ours does the reverse (scheduling only). |
| [`func_001536E8`](pal/core/func_001536E8.c) | pal/core | 584 | BYTES 20/584 (20 words differ). Register allocation and one branch form: the byte-packing loop uses a1/a0/v1/a2 where retail has a2/a1/a0/v1, the empty count loop ends with bnel where retail has bne, and v0/v1 swap around the f100 store. |
| [`func_00159EF0`](pal/core/func_00159EF0.c) | pal/core | 184 | BYTES 12/184 (4 words differ). Only the scheduling of the ThreadParam fill before func_001269A0 differs: lui $a2 comes before addiu $v1, and move $a0,$sp is swapped with sw $v1,4($sp). Registers agree. |
| [`func_0015B4A8`](pal/core/func_0015B4A8.c) | pal/core | 172 | BYTES 11/172 (9 words differ). Every difference belongs to the tail (f220 = f218, then the D_0021DC14 hook). Retail rematerialises the D_001721E0 base in $v1 (ours $v0) at +0x48/+0x68/+0x74 and loads the hook into $a0 before f218, while ours loads f218 first. |
| [`func_0015D828`](pal/core/func_0015D828.c) | pal/core | 500 | MATCH: exact, but only with func_0015DD78 returning a value: retail tests its result, but src/core/0015DD78.c defines it as void. |
| [`func_0015E728`](pal/core/func_0015E728.c) | pal/core | 144 | BYTES 8/144 (8 words differ). Only the loop that clears D_01F31380[9..0].f4 differs: the counter and pointer registers ($v0/$v1) are swapped. This is an allocator tie, the same as in the US twin func_0015E718. |
| [`func_001619D0`](pal/core/func_001619D0.c) | pal/core | 212 | BYTES 2/212 (2 words differ). The slt/bnez exit test of the 16 x 0x780 memset loop uses $v0 where retail uses $v1 (register-allocator tie). |
| [`func_00161BB0`](pal/core/func_00161BB0.c) | pal/core | 204 | BYTES 5/204 (5 words differ). v0/v1 swapped between the entry address (func_00161890) and the constant 0x800; store order, an inline helper and -fno-opt-stack do not move it. |
| [`func_00162548`](pal/core/func_00162548.c) | pal/core | 344 | BYTES 10/344 (6 words differ). Only words 0x58-0x6C: retail loads D_0021DF60 into $v0 and -1 into $v1, ours uses $v1 and $a0 (register allocation around the poll counter). |
| [`func_003F99D0`](pal/game/func_003F99D0.c) | pal/game | 892 | BYTES 1/892 (1 words differ). At +0x70 retail branches with bne and we emit bnel with the same delay slot, which is the delay-slot filler's choice. Everything else is identical (needs @ee296 -O2 -G0 -fno-strict-aliasing). |
| [`func_00408110`](pal/game/func_00408110.c) | pal/game | 332 | MATCH, but only with the seven-argument signature the PAL code uses. src/game/004071F0.c, 00407448.c and 00407478.c declare it with eight arguments. |
| [`func_0040FC30`](pal/game/func_0040FC30.c) | pal/game | 980 | Exact, but only with `for (;;) { ... break; }` around the body as the error exit, a form excluded from src/. |
| [`func_00410FF0`](pal/game/func_00410FF0.c) | pal/game | 920 | Exact, but only with `for (;;) { ... break; }` around the whole body as the error exit (do/while(0) also matches); plain gotos give SIZE 916/920. |
| [`func_00414D48`](pal/game/func_00414D48.c) | pal/game | 376 | BYTES 20/376 (15 words differ), same size. Register allocation: position and dir swap $s2/$s3, and scale * 2.85 lands in $f0 instead of $f1, so the position->z load takes $f1 and the height store comes after the flag store. |
| [`func_0041CDE8`](pal/game/func_0041CDE8.c) | pal/game | 340 | SIZE ours 328 / disc 340. Retail keeps the 128-bit zero passed to func_00493E80 in callee-saved $s1 (frame 0xA0); SN cc1 folds every plain-C zero to por $t1,$zero,$zero, so the frame is 0x90 and saved registers shift. |
| [`func_0042BCC0`](pal/game/func_0042BCC0.c) | pal/game | 340 | MATCH, but only with the nested one-line ternary macros UP1..UP8 for the eight-step owner walk. The equivalent bounded loop gives SIZE 296/340 instead of retail's unrolled beql/movz chain. |
| [`func_00454F98`](pal/game/func_00454F98.c) | pal/game | 736 | BYTES 11/736 (11 words differ). In the inlined kerning loop the pointer and the more flag sit in swapped registers ($a0/$v1) and one addu has reversed operands; the rest matches. |
| [`func_004590E8`](pal/game/func_004590E8.c) | pal/game | 2824 | Exact, but only with a `u64 fbp` steering local loaded before each FBP update (gives retail's lh); reading the field inline gives BYTES 1/2824. |
| [`func_00469D70`](pal/game/func_00469D70.c) | pal/game | 340 | MATCH. Exact, but only with func_003F1020 called with no argument; src/game/003F1020.c defines it with eight. |
| [`func_0046C1F0`](pal/game/func_0046C1F0.c) | pal/game | 304 | BYTES 3/304 (2 words differ). Retail leaves the bne $s1 delay slot empty (nop); ours fills it with the gp flag load from the branch target and branches one word further. |
| [`func_004A6888`](pal/game/func_004A6888.c) | pal/game | 1008 | MATCH (`@divpad -ffast-math`), but only with a steering local `panel = D_00221728;` before each func_005052D0 call (SIZE 1000 without it). It also needs func_00497AE0 declared with the int argument last, which disagrees with src/game/00497AE0.c. |
| [`func_004B1120`](pal/game/func_004B1120.c) | pal/game | 1152 | MATCH. Exact, but only with func_00506000 declared with an s64 second parameter; src/pal/game/00506000.c defines it (s32 handle, s32 enabled). With the s32 prototype the best form is BYTES 4/1152 (1 word differs). |
| [`func_004B15A0`](pal/game/func_004B15A0.c) | pal/game | 608 | MATCH. Exact, but only with the float as the third argument of `func_00498670`; `src/game/00498670.c` defines it as the fourth (with that order: BYTES 6/608, 2 words differ). |
| [`func_004EDAC8`](pal/game/func_004EDAC8.c) | pal/game | 1544 | MATCH: exact, but only with the func_00455288 parameters reordered (f32, f32, unsigned long, s32, s32, f32, f32, ...): same registers, but it disagrees with the extern in src/pal/game/00449D20.c and the two overlay callers. |
| [`func_00511968`](pal/game/func_00511968.c) | pal/game | 256 | MATCH. Exact, but only with a seven-argument prototype for PAL 0x714A40, whose src definition func_L00_00710C20 (src/overlays/shared/L00_00710C20.c) takes none. |
| [`func_00523310`](pal/game/func_00523310.c) | pal/game | 616 | MATCH, but only with a one-off struct cast for the single +0x25D0 store (`((PlayerState *)p)->f25D0 = 1`), which stops it aliasing D_00220C64. With the plain `*(s32 *)` store BYTES 22/616 (7 words differ). |
| [`func_L00_00513E38`](pal/l00_multiplayer_menu/func_L00_00513E38.c) | pal/l00_multiplayer_menu | 1496 | BYTES 21/1496 (15 words differ), with @ee296 @eeas. Register choice only: the first byte-copy loop (retail a2/a3/t0, here a3/t0/a2) and the fn720 pointer ($v0 vs $v1). Needs Sony's ee-as in the @ee296 root. |
| [`func_L00_00711718`](pal/l00_multiplayer_menu/func_L00_00711718.c) | pal/l00_multiplayer_menu | 688 | BYTES 19/688 (9 words differ). Retail keeps an andi 0xFF after the merge of the u8 is-host helper; the && form gives movn with the constant 1 in s3 and swaps the s1/s5 setup copies. |
| [`func_L00_00711B00`](pal/l00_multiplayer_menu/func_L00_00711B00.c) | pal/l00_multiplayer_menu | 744 | BYTES 7/744 (3 words differ). Retail loads -1 once into v1 and copies it into the slot register before movn; ours loads the -1 constant twice. |
| [`func_L00_00722A20`](pal/l00_multiplayer_menu/func_L00_00722A20.c) | pal/l00_multiplayer_menu | 1240 | MATCH. Exact, but only with a five-argument prototype (f32 first) for PAL 0x769E98, whose src definition func_L00_00764E88 (src/overlays/l00_multiplayer_menu/L00_00764E88.c) takes four s32. |
| [`func_L00_00725C30`](pal/l00_multiplayer_menu/func_L00_00725C30.c) | pal/l00_multiplayer_menu | 916 | BYTES 14/916 (9 words differ). Code, frame and stack layout agree; only the callee-saved registers holding &D and &E swap ($fp/$s7, allocator tie). |
| [`func_L00_00728D00`](pal/l00_multiplayer_menu/func_L00_00728D00.c) | pal/l00_multiplayer_menu | 588 | BYTES 10/588 (10 words differ). Same size and code; in both state-set calls on p->xBC the slti result and the method pointer swap $v0/$v1 (allocator tie). |
| [`func_L00_00728FE0`](pal/l00_multiplayer_menu/func_L00_00728FE0.c) | pal/l00_multiplayer_menu | 736 | BYTES 25/736 (10 words differ). Only the empty-list branch differs: retail loads s->xBC into $v0, copies the Pair through $v1 and sets a2 in the jalr delay slot; this version uses $a3/$v0 and sets a2 earlier. |
| [`func_L00_007343B8`](pal/l00_multiplayer_menu/func_L00_007343B8.c) | pal/l00_multiplayer_menu | 820 | BYTES 18/820 (7 words differ). Only the D_002234A4->x44 read before func_L00_00770AD8 differs: retail sets o = 0 in the beqz delay slot, this version hoists it into the func_L00_00710CD8 delay slot and uses bnezl. Retail also passes p+0xCC8 to func_L00_00710CD8, which src/ declares without arguments. |
| [`func_L00_0073A5E0`](pal/l00_multiplayer_menu/func_L00_0073A5E0.c) | pal/l00_multiplayer_menu | 732 | BYTES 6/732 (2 words differ). The two argument moves before the 0x44 method call (daddu a0,s0 / daddu a3,v0) come out in the opposite order. |
| [`func_L00_0073D9A8`](pal/l00_multiplayer_menu/func_L00_0073D9A8.c) | pal/l00_multiplayer_menu | 780 | BYTES 15/780 (12 words differ). Register allocation tie: retail keeps the hoisted count in s5 and the type-7 select item in s4 and stores the count through the item pointer; ours swaps s4/s5 and folds that store to sp+0x198. |
| [`func_L00_00743D90`](pal/l00_multiplayer_menu/func_L00_00743D90.c) | pal/l00_multiplayer_menu | 1240 | MATCH. Exact, but only with a five-argument prototype (f32 first) for PAL 0x769E98, whose src definition func_L00_00764E88 (src/overlays/l00_multiplayer_menu/L00_00764E88.c) takes four s32. |
| [`func_L00_00745B00`](pal/l00_multiplayer_menu/func_L00_00745B00.c) | pal/l00_multiplayer_menu | 1028 | BYTES 30/1028 (16 words differ). Retail computes dx before dy yet keeps dx in f2 and dy in f3; ours must compute dy first to get that allocation (dx first swaps f2/f3 everywhere, 68/1028). Retail also twice uses bc1t + nop where ours emits bc1tl with abs.s in the delay slot. |
| [`func_L00_0074B380`](pal/l00_multiplayer_menu/func_L00_0074B380.c) | pal/l00_multiplayer_menu | 2164 | BYTES 24/2164 (20 words differ). Every instruction and the stack layout match; only the saved registers for the pointers of items 17..21 differ (retail s4,fp,s7,s6,s5; ours fp,s7,s6,s5,s4), an allocator priority tie. |
| [`func_L00_00750A98`](pal/l00_multiplayer_menu/func_L00_00750A98.c) | pal/l00_multiplayer_menu | 812 | BYTES 26/812 (11 words differ). Frame, loop and the n>0 branch match; in the n==0 branch retail loads p->xE0 into v0 and moves it to a0 after the struct copy, where ours loads it into a3 (scheduling and allocation only). |
| [`func_L00_0053A638`](pal/l00_multiplayer_menu/func_L00_0053A638.c) | pal/l00_multiplayer_menu | 736 | MATCH only with two steering stores (a dead assignment in a while condition and a dead initialiser); without them BYTES 17/736 or SIZE 728/736. |
| [`func_L01_00457E98`](pal/l01_dreadzone_station/func_L01_00457E98.c) | pal/l01_dreadzone_station | 328 | MATCH. Exact, but only with func_00483D08 declared s32 (u8 *) and passed the moby; its US twin func_00483340 is defined with no parameter in src/game/00483340.c. |
| [`func_L41_0040EDE0`](pal/l41_battledome_tower/func_L41_0040EDE0.c) | pal/l41_battledome_tower | 548 | MATCH, but only with func_L00_006A57B8 called with an argument. src/overlays/shared/L00_006A57B8.c defines it (void). |
| [`func_01E9C678`](pal/net/func_01E9C678.c) | pal/net | 376 | MATCH. Exact, but only with `func_01E9B700` called with three arguments (declared unprototyped); `src/net/01E9B700.c` defines it with one (`u8 *`). |
| [`func_01E9CC80`](pal/net/func_01E9CC80.c) | pal/net | 328 | MATCH, but only with an unprototyped func_01E9B700 called with three arguments. src/net/01E9B700.c defines it with one argument, so the two need to be reconciled before it can land. |
| [`func_01EEEE20`](pal/net/func_01EEEE20.c) | pal/net | 432 | MATCH, but only with func_01EEF9B4 and func_01EEF8A4 called with the session pointer. src/pal/net/01EEF9B4.c and src/net/01EEF8A4.c define them (void). |
| [`func_01EF51C0`](pal/net/func_01EF51C0.c) | pal/net | 360 | MATCH, but only with func_01EA8C68 and func_01EA8DC8 called with arguments. src/net/01EA8C68.c and src/net/01EA8DC8.c define them (void). |
| [`func_01EF748C`](pal/net/func_01EF748C.c) | pal/net | 508 | MATCH, but only with `func_01EF794C` and `func_01EF7DAC` declared unprototyped: each gets one more argument than src/net/01EF794C.c and src/net/01EF7DAC.c define. |
| [`func_01EFDF74`](pal/net/func_01EFDF74.c) | pal/net | 420 | MATCH, but only with `func_01EFE4DC` declared unprototyped: the tail call passes three arguments, while src/net/01EFE4DC.c defines it with one. |
| [`func_01EFFAC0`](pal/net/func_01EFFAC0.c) | pal/net | 388 | MATCH, but only with `func_01F00074` declared unprototyped: the tail call passes three arguments, while src/net/01F00074.c defines it with one. |
| [`func_L00_00598978`](pal/shared/func_L00_00598978.c) | pal/shared | 632 | BYTES 28/632 (8 words differ). Only the sine branch scheduling differs: abs.s is issued right after the call, retail converts amp first, then abs.s, base and the multiply. |
| [`func_L00_0068C7B0`](pal/shared/func_L00_0068C7B0.c) | pal/shared | 452 | BYTES 15/452 (13 words differ), @divpad profile. Only the loop register allocation differs: retail keeps x in a0, x/y0<<16 in a2 and the mfc1 result in a3, ours uses a1/a3/a0. |
| [`func_L00_0068F4E8`](pal/shared/func_L00_0068F4E8.c) | pal/shared | 448 | MATCH. Exact, but only when `func_L00_0068C2D0` takes two `u64` arguments; `src/pal/overlays/shared/L00_0068C2D0.c` defines them as `Vec2` structs (with that prototype: SIZE ours 392 / disc 448). |
| [`func_L00_006BA630`](pal/shared/func_L00_006BA630.c) | pal/shared | 416 | BYTES 2/416 (2 words differ): only the vec_z pextuw/mtc1 scratch register differs ($v0 here, $v1 in retail), an allocator tie with no other integer value in the block. |
| [`func_L00_006EE7C0`](pal/shared/func_L00_006EE7C0.c) | pal/shared | 824 | MATCH. Exact, but only with the function taking s32 idx; src/overlays/shared/L00_006EAB90.c declares and calls the US twin func_L00_006EAC00 as (void), although retail passes the slot in $a0. |
| [`func_L00_006FB220`](pal/shared/func_L00_006FB220.c) | pal/shared | 768 | MATCH, but only with two steering locals: `slot = i;` at the top of the loop body and the named index `last = slot - 1;`. Without both BYTES 247/768 (83 words differ); without `last` alone BYTES 13/768 (4 words differ). |
| [`func_L01_003CED38`](pal/shared/func_L01_003CED38.c) | pal/shared | 336 | MATCH. Exact, but only with three arguments passed to `func_00472DF8` (PAL address of US `func_00472518`); `src/game/00472518.c` defines it with two. |
| [`func_L01_00407058`](pal/shared/func_L01_00407058.c) | pal/shared | 272 | BYTES 6/272 (3 words differ). Registers and stores match; the constant 10 for f44 is loaded before 4 and 6, retail loads it after them. |
| [`func_L01_00428E50`](pal/shared/func_L01_00428E50.c) | pal/shared | 236 | MATCH, but only with `func_L00_00724B70` declared unprototyped: retail passes 0x1D0000, while src/overlays/shared/L00_00724B70.c defines it `(void)`. |
| [`func_L01_00433B70`](pal/shared/func_L01_00433B70.c) | pal/shared | 524 | Exact, but only with a redundant `t != 0 &&` test repeated inside the `if (t != 0)` block; without it SIZE ours 528 / disc 524. |
| [`func_L01_0043D530`](pal/shared/func_L01_0043D530.c) | pal/shared | 204 | SIZE ours 200 / disc 204: retail leaves the last jal delay slot empty (only volatile reproduces it). The s0/s1 allocation and the lui $a1/lwc1 $f12 and prot3w/mtc1 $f12 orders around the calls also differ. |
| [`func_L01_0046CAB8`](pal/shared/func_L01_0046CAB8.c) | pal/shared | 272 | BYTES 8/272 (3 words differ). Before the func_004535C0 call retail loads f13 from the slot before the &D_00222C28 address in a0; ours loads a0 first. |
| [`func_L01_004718C0`](pal/shared/func_L01_004718C0.c) | pal/shared | 216 | MATCH. Exact, but only with func_00477F80 declared returning a 128-bit quad; src/game/00477F80.c defines it returning long (SIZE 228/216 with long). |
| [`func_L01_00474048`](pal/shared/func_L01_00474048.c) | pal/shared | 436 | BYTES 8/436 (2 words differ). The qzero sq $zero store is scheduled one slot before addiu $a0, -1; retail has them the other way round. |
| [`func_L01_00479AB8`](pal/shared/func_L01_00479AB8.c) | pal/shared | 412 | BYTES 6/412 (2 words differ): the qzero() asm dual-issues with the f1C store, while retail schedules its sq after addiu $a1 and the f28 store. Also needs func_00548478 to return f32 (src/game/00548478.c defines it as s32). |
| [`func_L01_0047F3F0`](pal/shared/func_L01_0047F3F0.c) | pal/shared | 804 | BYTES 17/804 (9 words differ): all in the final bone copy after func_0046D160. Retail loads matrix row 0, the position and matrix row 1, stores those three, then loads row 2; ours loads all four quadwords first. |
| [`func_L01_00483408`](pal/shared/func_L01_00483408.c) | pal/shared | 224 | BYTES 25/224 (18 words differ). obj and state get s0/s1 the other way round (with the saves), and the &D_00222C28 address in a0 is loaded before the f13 load of state->f6C ahead of the func_004535C0 call. |
| [`func_L01_004850D8`](pal/shared/func_L01_004850D8.c) | pal/shared | 424 | MATCH: exact, but only with the func_L00_005A81B0 parameters reordered (f32 third): same registers, but its five src/pal declarations put the f32 last. |
| [`func_L01_004971C0`](pal/shared/func_L01_004971C0.c) | pal/shared | 132 | BYTES 5/132 (2 words differ): before the second call retail issues lui $a1 before lwc1 $f12. sched2 breaks the tie the other way because the epilogue ld $s1 also depends on the load. |
| [`func_L01_004C5600`](pal/shared/func_L01_004C5600.c) | pal/shared | 340 | MATCH, but only by reusing the local r for the +0x60 test (`r = vars->f60; if (r != 0)`). Testing `vars->f60` directly loads it into $v0 instead of $v1 (2 words differ). |
| [`func_L01_00575248`](pal/shared/func_L01_00575248.c) | pal/shared | 596 | BYTES 16/596 (8 words differ), same size. The two add.s for the column bounds are swapped, and GCC folds +0x2E into the D_24F120 base where retail keeps the base and uses lhu/sh 0x2E(v0), which also reorders the loop setup. |
| [`func_L01_00576998`](pal/shared/func_L01_00576998.c) | pal/shared | 600 | MATCH. Exact, but only with func_L01_00573B60 declared (void *, void *, s32, f32, f32, s32); src/overlays/shared/L01_00573B60.c puts the last s32 before the floats (same EABI registers). With that order, BYTES 38/600 (12 words differ). |
| [`func_L01_005CE9C0`](pal/shared/func_L01_005CE9C0.c) | pal/shared | 252 | BYTES 19/252 (7 words differ). Same instructions and size; retail hoists the `lui` of D_00285A90 to just after the store of the func_00472560 result, ours emits it (as `lui $v0`) right before the lw. |
| [`func_003FE9E8`](pal/game/func_003FE9E8.c) | pal/game | 276 | SIZE ours 280 / disc 276. The draft records the verified bindings, remaining control-flow differences and input-domain limits. |
| [`func_0040DDA0`](pal/game/func_0040DDA0.c) | pal/game | 120 | BYTES 96/120 (27 words differ). The draft records the verified bindings, remaining control-flow differences and input-domain limits. |
| [`func_00447028`](pal/game/func_00447028.c) | pal/game | 104 | SIZE ours 100 / disc 104. The draft records the verified bindings, remaining control-flow differences and input-domain limits. |
| [`func_0046E430`](pal/game/func_0046E430.c) | pal/game | 48 | SIZE ours 44 / disc 48. The draft records the verified bindings, remaining control-flow differences and input-domain limits. |
| [`func_00489D30__pal`](pal/game/func_00489D30__pal.c) | pal/game | 236 | SIZE ours 228 / disc 236. The draft records the verified bindings, remaining control-flow differences and input-domain limits. |
| [`func_004F2780`](pal/game/func_004F2780.c) | pal/game | 304 | SIZE ours 296 / disc 304. The draft records the verified bindings, remaining control-flow differences and input-domain limits. |
| [`func_00500CF0__pal`](pal/game/func_00500CF0__pal.c) | pal/game | 216 | SIZE ours 196 / disc 216. The draft records the verified bindings, remaining control-flow differences and input-domain limits. |
| [`func_00514048`](pal/game/func_00514048.c) | pal/game | 168 | SIZE ours 164 / disc 168. The draft records the verified bindings, remaining control-flow differences and input-domain limits. |
| [`func_01E9BFE0`](pal/net/func_01E9BFE0.c) | pal/net | 204 | SIZE ours 212 / disc 204. The retry countdown uses a different decrement and exit branch. The launch call target matches. Positional references: 1/1; unresolved: 0. |
| [`func_01E9C0B0`](pal/net/func_01E9C0B0.c) | pal/net | 124 | BYTES 32/124 (11 words differ). The countdown and status temporaries use different registers, shifting the final poll-result scheduling. Positional references: 1/1; unresolved: 0. |
| [`func_01EA1D30`](pal/net/func_01EA1D30.c) | pal/net | 280 | BYTES 71/280 (29 words differ). Callback loads, driver field reads, and setup-block stores have a different schedule. Four address-pair placements differ. The callback argument layout is retained from the tested draft. Reconcile its shared type with the mapped callback definitions before landing. Positional references: 7/11; unresolved: 0. |
| [`func_01EA44C8`](pal/net/func_01EA44C8.c) | pal/net | 88 | BYTES 35/88 (13 words differ). The index calculation, frame setup, and delay-slot return occur in a different order. The tested draft forms the slot pointer before its bounds check. Move that calculation inside the valid-index path before landing. The already tested alternatives also form it early. Positional references: 1/2; unresolved: 0. |
| [`func_01EA46B0`](pal/net/func_01EA46B0.c) | pal/net | 160 | BYTES 51/160 (26 words differ). Saved-register assignment differs, as do the two paths that compute the table address. The mapped allocator wrapper has a historical eight-word declaration. The PAL wrapper itself supplies a fixed size and consumes no input argument. Positional references: 3/3; unresolved: 0. |
| [`func_01EA4810`](pal/net/func_01EA4810.c) | pal/net | 148 | SIZE ours 152 / disc 148. An extra move transfers the selected result from the argument register into the return register. Positional references: 1/1; unresolved: 0. |
| [`func_01EA6E18`](pal/net/func_01EA6E18.c) | pal/net | 164 | BYTES 20/164 (7 words differ). The availability result uses a different register and the used-count store is scheduled differently before the follow-up call. Positional references: 2/2; unresolved: 0. |
| [`func_01EA8688`](pal/net/func_01EA8688.c) | pal/net | 152 | BYTES 8/152 (2 words differ). The final offset increment and the load of the bounds status appear in the opposite order. Positional references: 1/1; unresolved: 0. |
| [`func_01EA9BC8`](pal/net/func_01EA9BC8.c) | pal/net | 180 | BYTES 52/180 (22 words differ). The refresh branch aligns. The accumulator loads, rotate expressions and temporary register choices still differ. Positional references: 5/5; unresolved: 0. |
| [`func_01EAC9A8`](pal/net/func_01EAC9A8.c) | pal/net | 164 | BYTES 25/164 (7 words differ). The allocation-status branch changes when the count is loaded and shifts the failure exit and initialization setup. Positional references: 2/2; unresolved: 0. |
| [`func_01EB6428`](pal/net/func_01EB6428.c) | pal/net | 228 | SIZE ours 216 / disc 228. The validation exits, predecessor scan and bitmap update merge differently. The bitmap call targets the right PAL address at a different offset. Positional references: 0/1; unresolved: 0. |
| [`func_01EB7798`](pal/net/func_01EB7798.c) | pal/net | 204 | BYTES 36/204 (14 words differ). Peer reset stores and the two indirect calls use a different schedule and register allocation. The self-contained peer view is the tested layout for this draft. Reconcile its extra fields with the shared PAL peer header before landing. Positional references: 2/2; unresolved: 0. |
| [`func_01EC4D48__pal`](pal/net/func_01EC4D48.c) | pal/net | 168 | SIZE ours 172 / disc 168. The final buffer failure branch reloads the context and shifts cleanup by one word. The allocator still reserves 0x2E0 bytes. The two queue fields use the tracked NetTransferQueue layout and the initializer takes a signed 64-bit size. Stock main positional references: 3/4; unresolved: 0. |
| [`func_01ECC080`](pal/net/func_01ECC080.c) | pal/net | 316 | BYTES 42/316 (24 words differ). Saved-register selection, callback argument stores and the null-field path's delay slots still differ. Positional references: 2/2; unresolved: 0. |
| [`func_01ECC2E8`](pal/net/func_01ECC2E8.c) | pal/net | 292 | BYTES 43/292 (20 words differ). Register allocation and the final stores to the submission record still differ. The PAL callee at 01EC9A08 forwards the index and preserves the returned pointer. Its mapped C owner declares void(void), so the source contract must be reconciled before landing. Positional references: 6/6; unresolved: 0. |
| [`func_01ED5658`](pal/net/func_01ED5658.c) | pal/net | 92 | SIZE ours 84 / disc 92. The two early status calls use sibling jumps. The last status call also tail-jumps in this draft, while retail calls it and returns locally. Positional references: 1/4; unresolved: 0. |
| [`func_01ED5B90`](pal/net/func_01ED5B90.c) | pal/net | 280 | BYTES 43/280 (16 words differ). Handler field loads and stores are scheduled differently, including a split-data low half that shifts by one word. The caller observes the result of the PAL tail transfer through 01ED9420 to 01ED93E8. The earlier mapped C owner declares void, so the source contract must be reconciled before landing. Positional references: 9/10; unresolved: 0. |
| [`func_01EE6254`](pal/net/func_01EE6254.c) | pal/net | 88 | SIZE ours 8 / disc 88. The live PAL entry skips the retained clearing loop and only resets the count. The compiled draft omits the skipped span. |
| [`func_01EE62AC`](pal/net/func_01EE62AC.c) | pal/net | 88 | SIZE ours 8 / disc 88. The live PAL entry skips the retained clearing loop and only resets the count. The compiled draft omits the skipped span. |
| [`func_01EE6304`](pal/net/func_01EE6304.c) | pal/net | 88 | SIZE ours 8 / disc 88. The live PAL entry skips the retained two-entry clearing loop and only resets the count. The compiled draft omits the skipped span. |
| [`func_01EEFC44`](pal/net/func_01EEFC44.c) | pal/net | 252 | SIZE ours 248 / disc 252. The order of the null tests, cursor advance and branch delay slots differs. Five references move within the shifted body. Positional references: 1/6; unresolved: 0. |
| [`func_01EF2190`](pal/net/func_01EF2190.c) | pal/net | 108 | SIZE ours 112 / disc 108. The lookup expressions use different temporaries and an extra move. Both materializations of the PAL table pointer move. Positional references: 0/2; unresolved: 0. |
| [`func_01EFB44C`](pal/net/func_01EFB44C.c) | pal/net | 156 | BYTES 73/156 (25 words differ). The loop uses different induction registers and delay slots. The halfword next-index decrement also differs. Positional references: 2/2; unresolved: 0. |
| [`func_01F093F0`](pal/net/func_01F093F0.c) | pal/net | 220 | BYTES 11/220 (8 words differ). The subrecord length and owner count use exchanged registers during submission setup. Positional references: 5/5; unresolved: 0. |
| [`func_01F0B4EC`](pal/net/func_01F0B4EC.c) | pal/net | 172 | BYTES 29/172 (11 words differ). The count and insertion pointer use different registers, and the final result load starts earlier. The recorded flags retain the post-store size reload. Positional references: 4/4; unresolved: 0. |
| [`func_01EB42C0`](pal/net/func_01EB42C0.c) | pal/net | 600 | BYTES 231/600 (81 words differ). The case dispatch, saved registers and fallback branches still differ. The high three tag bits select the transform and the low 29 bits carry its checksum. The final fallback assumes a valid secondary record, as in the PAL body. Reconcile the scalar, address and callback types with the matching transform layout before landing. Positional references: 6/14; unresolved: 0. |
| [`func_01EB4778`](pal/net/func_01EB4778.c) | pal/net | 532 | BYTES 134/532 (53 words differ). The case branches and saved-register order differ. The 0xE0000000 path retries the checksum, and the two 0x40-byte callback output areas must be valid. The caller supplies the fifth argument in t0. Share the transform layout with 01EB42C0 when the address and handle types are established. Positional references: 9/11; unresolved: 0. |
| [`func_01EB6510`](pal/net/func_01EB6510.c) | pal/net | 472 | SIZE ours 468 / disc 472. The shared invalid-input exit and the pool/span registers are scheduled differently. The existing prefix and the reverse span iteration follow the retail order. The routine assumes a valid block slot, a prefix that fits the old block, and a bounded span count and total. The allocator and bitmap helpers use 32-bit block addresses. Positional references: 0/4; unresolved: 0. |
| [`func_01EB7F88`](pal/net/func_01EB7F88.c) | pal/net | 564 | SIZE ours 552 / disc 564. The span append and broadcast loop still differ in address setup and branch delay slots. The span list must have capacity for an extra header and the selected-peer buffer must fit the active peer count. Share these views with 01EB81C0 and the other peers. Positional references: 0/4; unresolved: 0. |
| [`func_01EB81C0`](pal/net/func_01EB81C0.c) | pal/net | 532 | SIZE ours 524 / disc 532. The bitmap loop and choice of saved result register differ. Flags enter in t0 and the span list in t1. This range path assumes valid bitmap and peer indices and room for the appended header span. Reconcile the peer and span types with 01EB7F88. Positional references: 0/3; unresolved: 0. |
| [`func_01EB8BE0`](pal/net/func_01EB8BE0.c) | pal/net | 696 | SIZE ours 692 / disc 696. The packet header, source index and result use different stack locations. The indexed-recipient loop also has a different delay-slot structure. Valid group, recipient and channel bounds and span capacity are required. The selected draft uses the existing 01EA97E0 s32 value declaration. Positional references: 0/9; unresolved: 0. |
| [`func_01EB90C8`](pal/net/func_01EB90C8.c) | pal/net | 660 | SIZE ours 656 / disc 660. The material difference begins with the branch to the final clock response and its stack-address setup. The third incoming register is masked to u16. The notice callback supplies its output payload before the send. Extend the landed peer types without changing the existing offsets or the 0x50-byte stride. Positional references: 11/14; unresolved: 0. |
| [`func_01EBA7C0`](pal/net/func_01EBA7C0.c) | pal/net | 632 | SIZE ours 612 / disc 632. The 0xD0 PAL frame and the short-list iteration still differ, including where decoded group bytes and sequence are staged. The caller must validate the packet length and the decoded group and peer indices. The receive callback takes eight arguments and may cause the final peer-table reload. Positional references: 0/5; unresolved: 0. |
| [`func_01EBDA08`](pal/net/func_01EBDA08.c) | pal/net | 668 | SIZE ours 656 / disc 668. The constructor uses different input registers and places its allocation and error paths differently. The allocation slot and the 0x90-byte record stride are retained. The wrapper 01EAB288 uses its shared one-output-pointer declaration. Positional references: 3/14; unresolved: 0. |
| [`func_01EBECA0`](pal/net/func_01EBECA0.c) | pal/net | 384 | SIZE ours 360 / disc 384. The PAL stack places the aligned address aggregate and both header halfwords differently. The reverse span-copy loop follows the PAL guards. Keep the two-word address aggregate by value for the existing C callees 01EA8BA0 and 01EA7830. The draft assumes valid span lengths and packet capacity. Positional references: 0/3; unresolved: 0. |
| [`func_01EC4898`](pal/net/func_01EC4898.c) | pal/net | 340 | SIZE ours 328 / disc 340. Address hoisting, saved registers and the common exit differ from the PAL 0x40 frame. The active-timer path assumes an active peer. The PAL timer at 01EAB2A0 uses its __pal spelling because the unqualified C owner maps elsewhere. Reconcile the shared session and peer views before landing. Positional references: 4/6; unresolved: 0. |
| [`func_01EC4AB8`](pal/net/func_01EC4AB8.c) | pal/net | 652 | SIZE ours 636 / disc 652. The outgoing-buffer flush and common error paths are arranged differently. The two acknowledgement paths preserve the six input words to 01EC5618. The PAL timer uses __pal, and the session and peer types are provisional shared views. Positional references: 0/15; unresolved: 0. |
| [`func_01EC4E30`](pal/net/func_01EC4E30.c) | pal/net | 576 | SIZE ours 556 / disc 576. Conditional peer construction and the shared error exit still differ in branches and register allocation. The table and count are external, and the constructor has a known PAL address. The caller must supply a valid output slot and supported buffer sizes. Positional references: 2/18; unresolved: 0. |
| [`func_01EC5328`](pal/net/func_01EC5328.c) | pal/net | 440 | SIZE ours 436 / disc 440. The frame size matches, but the result register, prologue scheduling and return path across buffer release differ. When the callback path is enabled, the methods table must be initialized and its callbacks must fill the stack outputs. Retail copies the output after f48 even when the status reports failure. The 01EC78C8 identifier contract needs reconciliation. Positional references: 12/13; unresolved: 0. |
| [`func_01EC5618`](pal/net/func_01EC5618.c) | pal/net | 444 | SIZE ours 460 / disc 444. The eligible batch kinds use a different branch tree, and the status and epilogue are placed differently. Existing call sites establish all six inputs, including length and flags. The peer batch view assumes a valid handle and maintained length at most 512. Positional references: 0/3; unresolved: 0. |
| [`func_01EC7920`](pal/net/func_01EC7920.c) | pal/net | 376 | SIZE ours 384 / disc 376. See the archived bounds and ABI notes. |
| [`func_01EC87E8`](pal/net/func_01EC87E8.c) | pal/net | 324 | BYTES 98/324 (43 words differ). The return-status copy and the loop's table cursor and destination registers differ. The capability tables remain external. The PAL caller supplies an identifier to 01EC78C8, although the existing mapped definition declares no parameters. Positional references: 9/13; unresolved: 0. |
| [`func_01ECAA58`](pal/net/func_01ECAA58.c) | pal/net | 520 | SIZE ours 508 / disc 520. The first input spill, allocation guards and final stores differ in placement. The ninth argument arrives on the stack. The transfer entry shares the 0x44-byte stride of the mapped lookup, and its pointer-word arithmetic assumes successful allocation within the target address range. Positional references: 0/6; unresolved: 0. |
| [`func_01ECF3E0`](pal/net/func_01ECF3E0.c) | pal/net | 356 | BYTES 81/356 (34 words differ). The first guard, saved-register schedule and final stores before group emission differ. The completion callback receives a two-word record. The PAL call prepares a1 for 01EA3B10 while the existing mapped source declares one input. Resolve that inherited interface discrepancy before landing. Positional references: 6/8; unresolved: 0. |
| [`func_01EE7098`](pal/net/func_01EE7098.c) | pal/net | 456 | SIZE ours 448 / disc 456. This tested draft calls 01EE7904 with the three inputs its body consumes and reads the length returned in v0. The existing C owner declares void. The setup path and final 01EE74F0 transfer have different placement. The closer four-argument sketch overstates the consumed interface and is omitted. Positional references: 3/18; unresolved: 0. |
| [`func_01EE7260`](pal/net/func_01EE7260.c) | pal/net | 380 | BYTES 120/380 (50 words differ). This tested draft retains the three consumed inputs and result of 01EE7904. Its mapped C owner still declares void. The result setup and final 01EE73DC sibling transfer shift the scratch and restore order. The closer four-argument sketch is omitted. Positional references: 7/15; unresolved: 0. |
| [`func_01EE8B88`](pal/net/func_01EE8B88.c) | pal/net | 400 | SIZE ours 388 / disc 400. The event switch merges cases 1 and 2 and schedules dispatch and the two initialized stack actions differently. The registered-handler list and callback-written actions remain an interface precondition. Validate the shared session and callback views before landing. Positional references: 0/6; unresolved: 0. |
| [`func_01EEC268`](pal/net/func_01EEC268.c) | pal/net | 540 | SIZE ours 528 / disc 540. [Follow-up](pal/net/func_01EEC268.md). |
| [`func_01EEF414`](pal/net/func_01EEF414.c) | pal/net | 660 | SIZE ours 652 / disc 660. [Follow-up](pal/net/func_01EEF414.md). |
| [`func_01EF6F04`](pal/net/func_01EF6F04.c) | pal/net | 572 | Retained C SIZE 544/572. Follow-up tied the retained draft. [Follow-up](pal/net/func_01EF6F04.md). |
| [`func_01EF7B14`](pal/net/func_01EF7B14.c) | pal/net | 328 | BYTES 161/328 (64 words differ). The character tests and likely branches differ, as do the register saves and queue-step placement. The draft uses the shared NetworkSlotQueue ABI. Reconcile the private 01EF7CA8 view and verify the biased character-table domain before accepting signed byte indices outside ASCII. Positional references: 5/15; unresolved: 0. |
| [`func_01EFA118`](pal/net/func_01EFA118.c) | pal/net | 396 | BYTES 212/396 (70 words differ). The shared diagnostic block still changes the order of the refresh and diagnostic calls. Arithmetic assumes valid viewport indices and a repeat counter maintained by this input path. Positional references: 0/6; unresolved: 0. |
| [`func_01EFA794`](pal/net/func_01EFA794.c) | pal/net | 408 | SIZE ours 396 / disc 408. Each width-check path and the character reload are placed differently before the final trimming call. The cursor starts within the text buffer, and the caller supplies valid row bounds, positive capacity, and storage for the active row range. Positional references: 0/4; unresolved: 0. |
| [`func_01EFAD0C`](pal/net/func_01EFAD0C.c) | pal/net | 584 | BYTES 75/584 (47 words differ). |
| [`func_01F05D6C`](pal/net/func_01F05D6C.c) | pal/net | 452 | SIZE ours 456 / disc 452. The parser loop and its register save and restore order differ. The list collector bounds and initializes the 100-node output array. The list slots and arena must accept that returned count. D_0016E3A8 uses the PAL data binding. Positional references: 24/24; unresolved: 0. |
| [`func_01F0A710`](pal/net/func_01F0A710.c) | pal/net | 352 | BYTES 21/352 (15 words differ). The final scan uses different cursor and count registers and likely branches. A lookup call and the PAL table load shift. The expected AST node kinds and named-option table come from the existing PAL catalogue and data mapping. Positional references: 18/20; unresolved: 0. |
| [`func_01EA6EC0__pal`](pal/net/func_01EA6EC0.c) | pal/net | 272 | BYTES 4/272 (3 words differ). The unsigned available-space test around +0x50..+0x58 uses a different temporary register. Valid ring bounds, initialized counts and readable source of size bytes are required. The C declaration in 01EF55DC omits the PAL data and size arguments. Reconcile queue types and callers before landing an exact replacement. Stock positional references: 4/4; unresolved: 0. [Follow-up](pal/net/func_01EA6EC0.md). |
| [`func_01EA70F8__pal`](pal/net/func_01EA70F8.c) | pal/net | 208 | BYTES 1/208 (1 words differ). The branch at +0x70 is likely in this build. Its target and delay-slot content agree with PAL. Copy mode needs scratch storage for the unread ring bytes. Some legacy callers carry the queue and scratch pointers as address words. Additional whole-file optimization, scheduling, EE29 and EE32 profile checks did not improve the retained branch difference. Stock positional references: 4/4; unresolved: 0. [Follow-up](pal/net/func_01EA70F8.md). |
| [`func_01ECC1C0__pal`](pal/net/func_01ECC1C0.c) | pal/net | 296 | BYTES 1/296 (1 words differ). The early length branch at +0x34 is likely in this build. The output needs 0xC plus the positive payload length in writable bytes and the transfer entry needs valid backing storage. The copied 0xC-byte header includes the native padding byte at +0x5, whose value is unspecified. Reconcile the queue view used by 01EA73A8 and 01EA72C8 with their existing C definitions before landing. Additional whole-file optimization, scheduling, EE29 and EE32 profile checks did not improve the retained branch difference. Stock positional references: 7/7; unresolved: 0. |
| [`func_01ECE8F8__pal`](pal/net/func_01ECE8F8.c) | pal/net | 300 | BYTES 15/300 (7 words differ). See the archived bounds and ABI notes. |
| [`func_01EC6650__pal`](pal/net/func_01EC6650.c) | pal/net | 212 | BYTES 12/212. See the archived bounds and ABI notes. |
| [`func_01EB5EA0__pal`](pal/net/func_01EB5EA0.c) | pal/net | 268 | BYTES 1/268 (1 words differ). The last difference is a likely versus ordinary signed length branch at +0x9C. This path requires a nonnegative output capacity backed by capacity times eight bytes and an RPC result capped by the requested three records. The stack sample buffer has room for three 16-byte entries. Canonical data identities have three PAL address bindings missing from the checked-in table. See the independently corroborated bindings above. Additional whole-file optimization, scheduling, EE29 and EE32 profile checks did not improve the retained branch difference. Stock positional references: 4/7; unresolved: 0. |
| [`func_01EB62B8__pal`](pal/net/func_01EB62B8.c) | pal/net | 336 | SIZE ours 332 / disc 336. |
| [`func_01EBC2E8__pal`](pal/net/func_01EBC2E8.c) | pal/net | 364 | BYTES 9/364 (8 words differ). The initial rank loop uses a different register order and branch form. The group uses 0x18-byte records and a valid peer pointer array. The rank lookup must be in its supported table domain and produce three signed byte ranks on success. The existing 01EBA680 caller supplies a legacy fourth argument. PAL 01EBC2E8 consumes the first three. Stock positional references: 1/1; unresolved: 0. |
| [`func_01EB87A0__pal`](pal/net/func_01EB87A0.c) | pal/net | 356 | BYTES 13/356 (6 words differ). The generation field load and the final comparison registers are scheduled differently. The group slots and peer pointer table must cover the selected index and active peer count. The 4-byte broadcast span uses the native trailing padding byte, whose value is unspecified. The broadcast passes a real PalNetSpans pointer in its fifth argument. Reconcile 01EBAEE0 and the private group-slot view with the shared peer types before landing. Stock positional references: 4/4; unresolved: 0. |
| [`func_01EE74F0__pal`](pal/net/func_01EE74F0.c) | pal/net | 304 | BYTES 2/304 (2 words differ). Follow-up tied the retained draft. [Follow-up](pal/net/func_01EE74F0.md). |
| [`func_01EE5BD0__pal`](pal/net/func_01EE5BD0.c) | pal/net | 288 | BYTES 34/288 (30 words differ). The object and array-base register placement, virtual-table temporary, and final reverse loop differ. The input must be a live context with three initialized arrays of 0x268-byte elements. The reverse traversal releases the base element as in PAL. Both direct 01EEEE20 call sites ignore the result. The optional final 01EE5BA0 call keeps its existing s32 address-word interface. The private virtual destructor type remains to be reconciled. Stock positional references: 4/4; unresolved: 0. |
| [`func_01EFF0CC__pal`](pal/net/func_01EFF0CC.c) | pal/net | 384 | SIZE ours 392 / disc 384. The member loop and callback join remain displaced, including seven references even after supplying the observed PAL addresses in memory. The registry must be initialized and every populated member slot must contain a live object. The PAL diagnostic on a null populated slot does not guard subsequent access if the logger returns. The tracked 01EFD8CC caller still uses a registry address word, and the private callback slot types need agreement with their providers before exact adoption. Stock positional references: 2/10; unresolved: 0. |
| [`func_01F0435C__pal`](pal/net/func_01F0435C.c) | pal/net | 224 | BYTES 17/224 (14 words differ). The base and walk cursor registers remain swapped. The caller's three-word interface supplies a live table and nonnull key and value pointers. The table count must be between zero and 64. The PAL diagnostic branches alone do not repair an invalid input or table. The observed PAL diagnostic binding is missing from the checked-in table. Stock positional references: 4/6; unresolved: 0. |
| [`func_01F066D4__pal`](pal/net/func_01F066D4.c) | pal/net | 264 | SIZE ours 268 / disc 264. The sentinel loop organization and saved-register order differ. Twelve references remain displaced after supplying the four observed data identities in memory. The 01F065D4 caller establishes the three-argument constructor. The global context must have an initialized registry table with up to 256 valid slots, and each live slot must contain an object with a name. Stock positional references: 1/14; unresolved: 0. |
| [`func_01F0BCC8__pal`](pal/net/func_01F0BCC8.c) | pal/net | 260 | BYTES 6/260 (2 words differ). The read of field 0 and the store of -0x100 to field +0x30 exchange instruction positions +0x6C and +0x7C. The typed constructor forwards all three arguments from the tracked 01F0BB00 caller. It requires a valid allocated record and parse context. The 20/20 temporary result applies only to this object. Global rows for D_0019E730 or D_0019E740 would redirect the distinct native 01F0AAC8 storage. Give the two storages distinct canonical identities before proposing shared mappings. Stock positional references: 13/20; unresolved: 0. [Follow-up](pal/net/func_01F0BCC8.md). |
| [`func_01ED1C78__pal`](pal/net/func_01ED1C78.c) | pal/net | 284 | BYTES 12/284 (6 words differ). The row rejection uses a different branch-likely form. Loads from the registered callback carrier and stores into its event buffer are scheduled differently. The raw row lookup and the callback registrar still need a shared contract before a match can land. Stock main positional references: 4/4; unresolved: 0. |
| [`func_01ED5778__pal`](pal/net/func_01ED5778.c) | pal/net | 232 | BYTES 38/232 (18 words differ). The result and selected request buffer exchange saved registers. One branch uses a different likely form and final dispatcher argument setup is scheduled differently. For the stable type values 0x12 and 0x2D, 01ED5720 copies the entire matching buffer. 01ED5638 copies the final 0x30 bytes within the same buffer. Stock main positional references: 10/10; unresolved: 0. [Follow-up](pal/net/func_01ED5778.md). |
| [`func_01ED6120__pal`](pal/net/func_01ED6120.c) | pal/net | 244 | SIZE ours 248 / disc 244. The canonical 01E9E8C8 provider takes one s32 address word. PAL also assigns registers a1-a3 around the call, whose independent formal uses are not established by that provider. Global address scheduling differs. Refer to the stock and temporary binding audits separately. Stock main positional references: 4/11; unresolved: 0. |
| [`func_01EC90E0__pal`](pal/net/func_01EC90E0.c) | pal/net | 344 | SIZE ours 364 / disc 344. The canonical PAL byte-fill helper clears the entire 0x24-byte payload, including serialized reserved fields. The response status starts at zero before the transport call. The added byte-fill call resolves to 0011A518. Retail has a separate call to that helper for the transport request, and the payload clear is additional. The four named retail calls agree in order and target and are shifted in the archive. The archive shares complete Req_40 and Res_30 layouts with src/net/01EA1270.c. Its 364-byte verdict agrees with the aggregate-initialized p7, which emitted a compiler-generated unresolved memset. The two earlier variants leave the response status or serialized reserved bytes indeterminate. A future defined reconstruction is still possible. Stock main positional references: 1/6; unresolved: 0. |
| [`func_004BD8E0__pal`](pal/game/func_004BD8E0.c) | pal/game | 176 | SIZE ours 180 / disc 176. The compiler hoists the +0x4C8 row list address and uses BNEL with a count load in its delay slot. Retail places the list address calculation in the BNE delay slot. The current slot must refer to an initialized state. Positive counts require valid row entries and payloads. The loop starts at zero and the count stays unchanged while it scans, so the negative-index fallback is unreachable on that domain. Main has 2/2 positional references with the stock map. Frontbin and each level have 1/2 because the stock map lacks their D_0030A6F0 rows. The extracted address pairs establish 2/2 in all copies with the temporary data map. The sole call reaches the mapped current-slot provider in all 16 copies. The existing US definition named func_004BD8E0 corresponds to PAL 004BE6E0. Stock main positional references: 2/2; unresolved: 0. |
| [`func_01EAE460__pal`](pal/net/func_01EAE460.c) | pal/net | 136 | SIZE ours 140 / disc 136. The compiler moves the input registers and places a final state store in the return delay slot. Retail uses only temporary registers and leaves a nop in that slot. Requires a positive byte count, readable writable payload, and a live aligned permutation state. The neighboring routine suggests a handwritten profile. Relocation bindings and private interfaces remain unverified. |
| [`func_01EBA498__pal`](pal/net/func_01EBA498.c) | pal/net | 312 | SIZE ours 316 / disc 312. The packed four-byte transfer and three-input 01EBC2E8 call follow the retail interfaces. Initializing the transmitted reserved byte adds a store that retail lacks. Entry and peer indices must address initialized tables. The allocator and peer views remain provisional. Relocation bindings and private interfaces remain unverified. |
| [`func_01EC54F8`](pal/net/func_01EC54F8.c) | pal/net | 284 | BYTES 4/284 (2 words differ). The packed pair loads occur in reverse order at +0x88 and +0x8C. The natural two-word aggregate argument is preserved. Confirm the canonical identity and extent of the PAL buffer at 0x001B6A20 before integration. Relocation bindings and private interfaces remain unverified. |
| [`func_01EC77C0`](pal/net/func_01EC77C0.c) | pal/net | 184 | BYTES 13/184 (11 words differ). The saved buffer and output registers are exchanged, and the packed pair loads are reversed. The caller must provide a writable output slot and an input satisfying the advertised extent. The pack layout and callee declarations still need reconciliation. Relocation bindings and private interfaces remain unverified. |
| [`func_01ECA098__pal`](pal/net/func_01ECA098.c) | pal/net | 136 | BYTES 1/136 (1 words differ). The branch at +0x44 is likely where retail uses an ordinary branch. The transfer table at PAL 0x001B72D8 uses the canonical initializer name D_1B7258, whose placement and layout still need a shared declaration. Relocation bindings and private interfaces remain unverified. |
| [`func_01ECE588__pal`](pal/net/func_01ECE588.c) | pal/net | 240 | Masked match, 240 bytes. All six PAL relocations pass. The lookup wrapper must forward its index and return a record pointer; the tracked wrapper declares void (void). |
| [`func_01ECFE78__pal`](pal/net/func_01ECFE78.c) | pal/net | 148 | BYTES 2/148 (2 words differ). The callback pointer base uses v1 instead of v0 at +0x58 and +0x5C. A valid session must provide a live callback table; slot +0x70 consumes an index byte and writes a word. The PAL installer publishes D_00167F3C at 0x00167FBC; confirm that placement in the data table. Relocation bindings and private interfaces remain unverified. |
| [`func_01ED03B8`](pal/net/func_01ED03B8.c) | pal/net | 208 | SIZE ours 216 / disc 208. The status-checked timer path adds control flow and moves the initial status before the null branch. The prior shorter form passed an argument 01ED0018 does not consume. Retail compares the output regardless of failure; this draft reads it only on success. A timer output invariant and the native PAL thunk binding still need proof. Relocation bindings and private interfaces remain unverified. |
| [`func_01ED0BE0__pal`](pal/net/func_01ED0BE0.c) | pal/net | 108 | SIZE ours 104 / disc 108. A separate null-base exit avoids forming a pointer from a null table and restores the unsigned full-width index contract. The retail branch-likely and pointer-result register remain different. Requires a live channel and an in-bounds unsigned row offset. Shared callers still need the wider index declaration. Relocation bindings and private interfaces remain unverified. |
| [`func_01ED2678`](pal/net/func_01ED2678.c) | pal/net | 284 | SIZE ours 280 / disc 284. The initialized four-byte callback prefix avoids forwarding indeterminate header bytes. The two span append paths still use different temporaries and count loads. The output callback may write only half of the prefix or return without writing it, so omitting the initialization would require a consumer-domain proof. The callback table and request layouts remain provisional. Relocation bindings and private interfaces remain unverified. |
| [`func_01ED3F48`](pal/net/func_01ED3F48.c) | pal/net | 240 | BYTES 23/240 (13 words differ). Separating the zero-length check from the upper bound recovers the retail extent and guard shape. Saved-register placement and the mask/test sequence still differ. Requires a live packet window and readable input for nonzero accepted lengths. Relocation bindings and private interfaces remain unverified. |
| [`func_01ED5D68__pal`](pal/net/func_01ED5D68.c) | pal/net | 104 | BYTES 8/104 (4 words differ). The state and halfword stores and their high halves are scheduled differently around +0x40 through +0x4C. The name spans 17 bytes. The request globals and the shutdown callee still need placement and declaration reconciliation. Relocation bindings and private interfaces remain unverified. |
| [`func_01ED9C08__pal`](pal/net/func_01ED9C08.c) | pal/net | 88 | SIZE ours 76 / disc 88. Grouping the subtype-tested kinds recovers the supported kind and subtype rules while leaving fewer instructions than retail. Retail's separate threshold branches and return blocks remain the useful structural distinction. Relocation bindings and private interfaces remain unverified. |
| [`func_01EDB108__pal`](pal/net/func_01EDB108.c) | pal/net | 144 | BYTES 13/144 (12 words differ). The argument temporaries differ and the +0xB0-derived store moves out of the transfer delay slot. The payload is a live 0xCC-byte request. The status globals and request-code bindings still need relocation and interface verification. Relocation bindings and private interfaces remain unverified. |
| [`func_01EFA2C8__pal`](pal/net/func_01EFA2C8.c) | pal/net | 160 | SIZE ours 156 / disc 160. The clamp drops retail's compare normalization, and the display pointer load moves after two stores. This draft uses the three consumed inputs to the string copy. Requires a terminated source and an initialized, adequately sized writable destination. The ignored result of 01EFA604 still needs the shared declaration. Relocation bindings and private interfaces remain unverified. |
| [`func_01F0443C__pal`](pal/net/func_01F0443C.c) | pal/net | 184 | BYTES 13/184 (11 words differ). The table and index use opposite saved registers. The explicit two-word array needs an initialized nonnegative count at most 64 and a valid key. A returning diagnostic does not establish those preconditions. Reconcile the table and entry accessor contracts. Relocation bindings and private interfaces remain unverified. |
| [`func_01F04538__pal`](pal/net/func_01F04538.c) | pal/net | 176 | SIZE ours 184 / disc 176. This version checks the second delimiter before dereferencing and advances by 14 bytes only after finding it. The closer versions left that read unguarded. Use writable terminated input and verify the delimiter identity and registrar contract before landing. Relocation bindings and private interfaces remain unverified. |
| [`func_01F084C8`](pal/net/func_01F084C8.c) | pal/net | 224 | SIZE ours 236 / disc 224. The void destructor gives the retail final sibling jump. The compiler still saves another register and holds the derived record address across free. Requires a live object and initialized allocation fields. The vtable at PAL 0x00170FB0 has a provisional canonical spelling. Relocation bindings and private interfaces remain unverified. |
| [`func_01F087F8__pal`](pal/net/func_01F087F8.c) | pal/net | 144 | SIZE ours 148 / disc 144. This draft passes the original zero flag to 01EEA034, which reads that second argument in PAL. The compiler explicitly zeroes a1 and uses an offset load rather than retaining the original register and preformed field base. Requires a live object and its two allocation records. Relocation bindings and private interfaces remain unverified. |
| [`func_01E9A170`](pal/net/func_01E9A170.md) | pal/net | 316 | Stopped before compilation. The catalogue entry would return with the stack pointer 0x20 above entry. The preceding body already has its own return and the ordinary prologue starts at 0x01E9A178. Verify entry and fragment boundaries before testing C. |
| [`func_01E9C4A0`](pal/net/func_01E9C4A0.md) | pal/net | 380 | BYTES 25/380 (11 words differ). The draft gives separate canonical identities to the head and tail and improves the queue publication stores over 35/380. It frees a newly published node on transfer failure without clearing either global. Establish the external unlink or prove that ring-reservation failure cannot occur on the publishing path. No replacement C is proposed. |
| [`func_01EAD714`](pal/net/func_01EAD714.md) | pal/net | 300 | Stopped before compilation. The 128-word right shift is a leaf with explicit quadword preservation of caller-saved registers and reloads the input pointer from the saved a0 slot. Stock C could not reproduce that convention; investigate assembly retention. |
| [`func_01EAD840`](pal/net/func_01EAD840.md) | pal/net | 328 | Stopped before compilation. The 128-word left shift uses a handwritten frame preserving a0-a3 and t0-t1 in quadwords, with empty loop delay slots. Stock C could not reproduce that convention; investigate assembly retention. |
| [`func_01EADE5C`](pal/net/func_01EADE5C.md) | pal/net | 304 | Stopped before compilation. The limb multiply stages products in a 512-byte scratch area. The existing zeroing helper covers only the clear loop, while inconsistent register-copy forms, reuse of a scalar spill slot as the array base, and explicit loop delay handling indicate a handwritten body. |
| [`func_01EAE360`](pal/net/func_01EAE360.md) | pal/net | 248 | Stopped before compilation. The 256-byte permutation initializer uses two dead register writes, an explicit materialization sequence and empty delay slots. The 4-byte seed and 64-byte key passes were identified, but plain C does not explain the handwritten register setup. |
| [`func_01EB0CA0`](pal/net/func_01EB0CA0.md) | pal/net | 116 | Stopped before compilation. The byte-order loop uses a packed MMI extract, halfword reversal and pack sequence that the supported compiler path and approved helpers cannot produce. |
| [`func_01EB31D8`](pal/net/func_01EB31D8.md) | pal/net | 236 | Stopped before compilation. The record is cleared before the null check. The allocator explicitly writes a null result on failure. Prove allocation success on every reachable path or find a defined reconstruction before retrying. The canonical D_0016819C load points to PAL 0x0016821C. |
| [`func_01EB3970`](pal/net/func_01EB3970.md) | pal/net | 280 | Stopped before compilation. The lookup-miss allocator can fail, yet the next field store dereferences its result. A later buffer allocation failure is also ignored before copying. The retail-backed success path needs a proven allocation contract before retaining C. |
| [`func_01EC3028`](pal/net/func_01EC3028.md) | pal/net | 412 | Stopped before compilation. The second string copy writes 251 bytes including padding into a 256-byte stack buffer advanced past the first string. A permitted five-byte first string already exceeds that buffer. The earlier draft also subtracts pointers to separate extern arrays. Resolve both hazards before testing C. |
| [`func_01EC3F58`](pal/net/func_01EC3F58.md) | pal/net | 364 | Stopped before compilation. The 364-byte catalogue span contains two independent stack frames and returns. The first body ends before the separate prologue at 0x01EC3FF8. Correct the boundary before compiling the two entries independently. |
| [`func_01EC8930`](pal/net/func_01EC8930.c) | pal/net | 372 | SIZE ours 352 / disc 372. Keeps one division, the 0x50-byte frame and the three consumed inputs to 01EC78E8. The shorter size remains due to division and branch scheduling. The dispatcher must guarantee two readable bytes and four when the length is greater than two. The 01EC78C8 declaration and diagnostic data placement need reconciliation. Relocation bindings or private interfaces remain unverified. |
| [`func_01ED4788`](pal/net/func_01ED4788.md) | pal/net | 272 | Stopped before compilation. The first part of the listed span contains stack-restoration and store fragments. An independent framed body appears to start at 0x01ED4818. Verify its true entry and catalogue extent before retrying. |
| [`func_01ED7D28`](pal/net/func_01ED7D28.md) | pal/net | 248 | Stopped before compilation. The listed first word restores stack space before a separate framed entry at 0x01ED7D30. Establish the epilogue ownership and move the catalogue start before testing C. |
| [`func_01ED8278__pal`](pal/net/func_01ED8278.c) | pal/net | 184 | BYTES 29/184 (12 words differ). The halfword store, callback and cookie stores, and pair of source loads are interleaved differently at +0x44 through +0x78. The mutable request spans 0x30 bytes and the last transport argument is passed as an EE address word. The scratch D_1BC948, D_1BCB40 and D_1BD290 spellings still need reconciliation with the now-shared request header and verified PAL bindings. Relocation bindings or private interfaces remain unverified. |
| [`func_01ED9820`](pal/net/func_01ED9820.md) | pal/net | 316 | BYTES 6/316 (2 words differ). The best draft reverses a halfword store and a word store, but it uses an unchecked channel shift and calls a sizing callback twice around a stack allocation. Verify the channel range, positive bounded size, and stable buffer-length contract. The 24-byte hidden-return ABI of 01EDB3E0 is supported by the call site. |
| [`func_01F05F30`](pal/net/func_01F05F30.md) | pal/net | 188 | BYTES 8/188 (6 words differ). Typed entries recover the retail store order but use the opposite count and address registers. The draft dereferences the allocator callback result without a null check. The wrapper returns the callback result unchanged, so prove a nonnull allocation contract for this arena and 0 <= count <= capacity <= 100 before retaining C. |
| [`func_01F09FFC__pal`](pal/net/func_01F09FFC.c) | pal/net | 176 | BYTES 2/176 (2 words differ). The typed eight-byte records retain the two-word near score. Branches at +0x58 and +0x7C are likely where retail uses ordinary branches. The caller must provide five live slots, a valid key and a valid value. Reuse the shared registry entry type and reconcile the diagnostic and registrar declarations before integration. Relocation bindings or private interfaces remain unverified. |
| [`func_01EA6C60__pal`](pal/net/func_01EA6C60.c) | pal/net | 156 | SIZE ours 164 / disc 156. Queue initialization preserves the saved queue and the allocator call. Historical precursor SIZE ours 164 / disc 156. |
| [`func_01EA6D70__pal`](pal/net/func_01EA6D70.c) | pal/net | 164 | SIZE ours 156 / disc 164. The wrap branch fills its delay slot with a store instead of subtraction, and the final status branch is scheduled differently. |
| [`func_01EB83D8__pal`](pal/net/func_01EB83D8.c) | pal/net | 172 | SIZE ours 184 / disc 172. The descriptor advertises four bytes and the downstream copy can consume all four. Historical precursor SIZE ours 156 / disc 172. |
| [`func_01EBA5D0__pal`](pal/net/func_01EBA5D0.c) | pal/net | 176 | SIZE ours 228 / disc 176. The archive uses the byte-copy helper to read the group pointer. The precursor reversed operands in two address additions. Historical precursor BYTES 2/176 (2 words differ). |
| [`func_01EBB030__pal`](pal/net/func_01EBB030.c) | pal/net | 172 | SIZE ours 160 / disc 172. The four-byte span may be copied in full. |
| [`func_01EC7140`](pal/net/func_01EC7140.md) | pal/net | 416 | Closest draft SIZE ours 428 / disc 416. No C retained. |
| [`func_01ECFB68__pal`](pal/net/func_01ECFB68.c) | pal/net | 112 | BYTES 55/112 (24 words differ). Uses the canonical D_00167F38 binding and an eight-byte entry. |
| [`func_01EF2588__pal`](pal/net/func_01EF2588.c) | pal/net | 144 | BYTES 37/144 (19 words differ). Saved-register assignment and the second call's delay slot differ. Historical precursor BYTES 37/144 (19 words differ). |
| [`func_01E9AB50__pal`](pal/net/func_01E9AB50.c) | pal/net | 348 | SIZE ours 340 / disc 348. See the archived bounds and ABI notes. |
| [`func_01EA37F0__pal`](pal/net/func_01EA37F0.c) | pal/net | 372 | BYTES 48/372 (27 words differ). See the archived bounds and ABI notes. |
| [`func_01EA4F68__pal`](pal/net/func_01EA4F68.c) | pal/net | 340 | BYTES 128/340 (49 words differ). See the archived bounds and ABI notes. |
| [`func_01EAD158`](pal/net/func_01EAD158.c) | pal/net | 508 | SIZE ours 532 / disc 508. Zero-exponent handling retained. |
| [`func_01EAD368`](pal/net/func_01EAD368.c) | pal/net | 620 | BYTES 128/620 (65 words differ). See the archived bounds and ABI notes. |
| [`func_01EB5C40__pal`](pal/net/func_01EB5C40.c) | pal/net | 332 | SIZE ours 336 / disc 332. See the archived bounds and ABI notes. |
| [`func_01EBEE20`](pal/net/func_01EBEE20.md) | pal/net | 616 | Notes only. The compiled drafts can leave a borrowed stack pointer in the caller-owned span list. |
| [`func_01EC0DB8`](pal/net/func_01EC0DB8.c) | pal/net | 492 | SIZE ours 468 / disc 492. See the archived bounds and ABI notes. |
| [`func_01ECE350`](pal/net/func_01ECE350.c) | pal/net | 568 | SIZE ours 564 / disc 568. See the archived bounds and ABI notes. |
| [`func_01ED0488`](pal/net/func_01ED0488.c) | pal/net | 496 | SIZE ours 488 / disc 496. See the archived bounds and ABI notes. |
| [`func_01ED3B60`](pal/net/func_01ED3B60.c) | pal/net | 488 | SIZE ours 464 / disc 488. See the archived bounds and ABI notes. |
| [`func_01ED41E0`](pal/net/func_01ED41E0.c) | pal/net | 408 | BYTES 50/408 (15 words differ). See the archived bounds and ABI notes. |
| [`func_01EDD190`](pal/net/func_01EDD190.md) | pal/net | 212 | Notes only. No draft was compiled. The transmitted stack record can contain unwritten bytes. |
| [`func_01EE3070`](pal/net/func_01EE3070.c) | pal/net | 484 | BYTES 29/484 (24 words differ). See the archived bounds and ABI notes. |
| [`func_01EECF0C`](pal/net/func_01EECF0C.c) | pal/net | 428 | BYTES 77/428 (42 words differ). See the archived bounds and ABI notes. |
| [`func_01EED0B8`](pal/net/func_01EED0B8.c) | pal/net | 436 | SIZE ours 464 / disc 436. See the archived bounds and ABI notes. |
| [`func_01EED26C`](pal/net/func_01EED26C.c) | pal/net | 576 | SIZE ours 588 / disc 576. See the archived bounds and ABI notes. |
| [`func_01EEDF50__pal`](pal/net/func_01EEDF50.c) | pal/net | 144 | BYTES 9/144 (7 words differ). See the archived bounds and ABI notes. |
| [`func_01EEF6A8`](pal/net/func_01EEF6A8.c) | pal/net | 248 | SIZE ours 292 / disc 248. See the archived bounds and ABI notes. |
| [`func_01EF2A3C__pal`](pal/net/func_01EF2A3C.c) | pal/net | 228 | SIZE ours 248 / disc 228. See the archived bounds and ABI notes. |
| [`func_01EF76A4__pal`](pal/net/func_01EF76A4.c) | pal/net | 396 | BYTES 231/396 (82 words differ). See the archived bounds and ABI notes. |
| [`func_01EFA604__pal`](pal/net/func_01EFA604.c) | pal/net | 400 | BYTES 239/400 (78 words differ). See the archived bounds and ABI notes. |
| [`func_01EFC3A4`](pal/net/func_01EFC3A4.c) | pal/net | 324 | BYTES 122/324 (39 words differ). See the archived bounds and ABI notes. |
| [`func_01EFC814`](pal/net/func_01EFC814.c) | pal/net | 384 | SIZE ours 380 / disc 384. See the archived bounds and ABI notes. |
| [`func_01EFEBA8__pal`](pal/net/func_01EFEBA8.md) | pal/net | 412 | Notes only. The compiled drafts rely on unverified non-null and name-size preconditions for dereferences and an unbounded copy. |
| [`func_01F07198`](pal/net/func_01F07198.c) | pal/net | 304 | SIZE ours 300 / disc 304. See the archived bounds and ABI notes. |
| [`func_00404B10__pal`](pal/game/func_00404B10.c) | pal/game | 216 | SIZE ours 212 / disc 216. See the archived bounds and ABI notes. |
| [`func_0040F3C8__pal`](pal/shared/func_0040F3C8.c) | pal/shared | 424 | BYTES 47/424 (16 words differ). See the archived bounds and ABI notes. |
| [`func_0040F728`](pal/shared/func_0040F728.c) | pal/shared | 520 | SIZE ours 512 / disc 520. See the archived bounds and ABI notes. |
| [`func_00411710`](pal/shared/func_00411710.c) | pal/shared | 444 | BYTES 188/444 (66 words differ). See the archived bounds and ABI notes. |
| [`func_004122D0`](pal/shared/func_004122D0.c) | pal/shared | 276 | BYTES 100/276 (43 words differ). See the archived bounds and ABI notes. |
| [`func_L00_00535F10`](pal/l00_multiplayer_menu/func_L00_00535F10.c) | pal/l00_multiplayer_menu | 520 | SIZE ours 532 / disc 520. See the archived bounds and ABI notes. |
| [`func_004D0978__pal`](pal/shared/func_004D0978.c) | pal/shared | 336 | SIZE ours 328 / disc 336. See the archived bounds and ABI notes. |
| [`func_00546CC0`](pal/shared/func_00546CC0.c) | pal/shared | 572 | SIZE ours 588 / disc 572. See the archived bounds and ABI notes. |
| [`func_L01_003ECAA8`](pal/shared/func_L01_003ECAA8.c) | pal/shared | 364 | BYTES 248/364 (76 words differ). See the archived bounds and ABI notes. |
| [`func_004A0928`](pal/game/func_004A0928.c) | pal/game | 1104 | BYTES 117/1104 (59 words differ). |
| [`func_01EDEB80`](pal/net/func_01EDEB80.c) | pal/net | 824 | BYTES 59/824 (29 words differ). |
| [`func_01EE0648`](pal/net/func_01EE0648.c) | pal/net | 820 | BYTES 128/820 (64 words differ). |
| [`func_01EB6B80`](pal/net/func_01EB6B80.c) | pal/net | 1004 | SIZE ours 1024 / disc 1004. |
| [`func_01ED3320`](pal/net/func_01ED3320.c) | pal/net | 848 | SIZE ours 836 / disc 848. |
| [`func_01ED0678`](pal/net/func_01ED0678.c) | pal/net | 824 | SIZE ours 676 / disc 824. |
| [`func_01EC0628`](pal/net/func_01EC0628.md) | pal/net | 1104 | Blocked on initialized receive storage and record extents. |
| [`func_01EC0A78`](pal/net/func_01EC0A78.md) | pal/net | 832 | Guarded investigation draft SIZE 804/832. Receive extent and callee ABI unresolved. |
| [`func_01F02C18`](pal/net/func_01F02C18.c) | pal/net | 920 | SIZE ours 916 / disc 920. |
| [`func_L00_0059FAC8`](pal/shared/func_L00_0059FAC8.md) | pal/shared | 832 | Unsupported MMI. Zero compilation variants. |
| [`func_L00_005D4B40`](pal/shared/func_L00_005D4B40.md) | pal/shared | 908 | Unsupported MMI. Zero compilation variants. |
| [`func_L14_003E97A0`](pal/l14_ghost_station/func_L14_003E97A0.md) | pal/l14_ghost_station | 876 | Unsupported MMI. Zero compilation variants. |
| [`func_L41_00448370`](pal/l41_battledome_tower/func_L41_00448370.md) | pal/l41_battledome_tower | 1196 | Unsupported MMI. Zero compilation variants. |
| [`func_L00_00719978`](pal/l00_multiplayer_menu/func_L00_00719978.c) | pal/l00_multiplayer_menu | 1160 | BYTES 2/1160 (2 words differ). Follow-up tied the retained draft. |
| [`func_L00_0076A638`](pal/l00_multiplayer_menu/func_L00_0076A638.md) | pal/l00_multiplayer_menu | 1048 | Typed investigation draft BYTES 614/1048. Nullable payload and callee ABI unresolved. |
| [`func_01EA1028`](pal/net/func_01EA1028.md) | pal/net | 460 | Raw MATCH. Bitmap capacity precondition unproved. |
| [`func_004F32D0`](pal/game/func_004F32D0.c) | pal/game | 88 | BYTES 12/88 (5 words differ). |
| [`func_01EBE908`](pal/net/func_01EBE908.c) | pal/net | 920 | SIZE ours 916 / disc 920. |
| [`func_01EC8290`](pal/net/func_01EC8290.md) | pal/net | 536 | Joined bodies. No C candidate compiled. |
| [`func_01EC85B8`](pal/net/func_01EC85B8.md) | pal/net | 560 | Input extents and callback lifetime unresolved. No C candidate compiled. |
| [`func_01EC7E20`](pal/net/func_01EC7E20.c) | pal/net | 904 | SIZE ours 928 / disc 904. |
| [`func_01EC8AA8`](pal/net/func_01EC8AA8.md) | pal/net | 856 | Joined bodies. No C candidate compiled. |
| [`func_01ECDF68`](pal/net/func_01ECDF68.md) | pal/net | 1000 | Notes only. Guarded investigation draft SIZE 1088/1000; full frame and group-table extents remain unverified. |
| [`func_01F01120`](pal/net/func_01F01120.md) | pal/net | 636 | Notes only. Investigation draft BYTES 3/636; mapped status-return declaration and live method providers need reconciliation. |
| [`func_01EE6B80`](pal/net/func_01EE6B80.c) | pal/net | 864 | SIZE ours 1188 / disc 864. |
| [`func_01ED1818`](pal/net/func_01ED1818.c) | pal/net | 784 | BYTES 517/784 (168 words differ). |
| [`func_01E9C7F0`](pal/net/func_01E9C7F0.md) | pal/net | 672 | Notes only. Guarded investigation draft SIZE 684/672. Span and completion-provider contracts remain unresolved. |
| [`func_01EB5018`](pal/net/func_01EB5018.md) | pal/net | 896 | Notes only. Investigation draft BYTES 609/896. Operation callback and return contracts remain unresolved. |
| [`func_01EEBEA4`](pal/net/func_01EEBEA4.md) | pal/net | 956 | Notes only. Investigation draft SIZE 968/956. Format identities and status return contract remain unresolved. |
| [`func_01ECA198`](pal/net/func_01ECA198.c) | pal/net | 832 | SIZE ours 828 / disc 832. |
| [`func_L00_0051B7A0`](pal/l00_multiplayer_menu/func_L00_0051B7A0.c) | pal/l00_multiplayer_menu | 456 | SIZE ours 444 / disc 456. A callback references 0051B7A8, eight bytes after the catalogue start. The body matches at the referenced entry after trimming trailing alignment fill. / |
| [`func_L00_0051D018`](pal/l00_multiplayer_menu/func_L00_0051D018.c) | pal/l00_multiplayer_menu | 68 | SIZE ours 60 / disc 68. A callback references 0051D020, eight bytes after the catalogue start. The comparator body matches at the referenced entry. / |
| [`func_L01_00491248`](pal/shared/func_L01_00491248.c) | pal/shared | 940 | SIZE ours 900 / disc 940. Different spawn search scheduling, VU0 spills, and register allocation. PAL table and callee bindings need audit. / |
| [`func_01ECB548`](pal/net/func_01ECB548.md) | pal/net | 1088 | Notes only. Initialized-header investigation draft SIZE 1076/1088. Registered layout and callback contracts remain unresolved. |
| [`func_01F01F00`](pal/net/func_01F01F00.md) | pal/net | 196 | Notes only. Typed investigation draft measured 192/196. Complete row and fallback allocation still needs verification. |
| [`func_01EFA964`](pal/net/func_01EFA964.md) | pal/net | 200 | Notes only. Shared-layout investigation draft measured 192/200. Parser index bounds still need verification. |
