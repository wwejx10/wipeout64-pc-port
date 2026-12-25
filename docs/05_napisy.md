# Napisy z ROM i funkcje, które ich używają

| adres | napis | użyty w |
|---|---|---|
| 80000538 | 'audio.c' | AudioInit, func_8000915C |
| 80000554 | 'gfx.c' | func_800094D0 |
| 800005A4 | 'scene.c:LoadPrm: File %s not found\n' | func_80009E70 |
| 800005C8 | 'Scene.c' | func_80009E70, func_8000A4A8, func_8000A590, func_8000A694 |
| 800005D0 | 'scene.c:LoadPrm(): Failed to allocate memory for file %s\n' | func_80009E70 |
| 8000060C | 'scene.c:LoadPrm(): Failed to load file %s\n' | func_80009E70 |
| 80000638 | 'Bad primitive type \n' | func_80009E70 |
| 80000654 | 'fannybasher' | func_80009E70 |
| 80000660 | 'fart' | func_80009E70 |
| 80000668 | 'C_CART_1' | func_80009E70 |
| 80000674 | 'C_CART_2' | func_80009E70 |
| 80000680 | 'M_CART_4' | func_80009E70 |
| 8000068C | 'V_STEAM' | func_80009E70 |
| 80000694 | 'J_STEAM' | func_80009E70 |
| 8000069C | 'flame' | func_80009E70 |
| 800006A4 | 'claw1' | func_80009E70 |
| 800006AC | 'claw2' | func_80009E70 |
| 80000734 | 'vCount' | func_8000ADD0 |
| 8000073C | 'pCount' | func_8000ADD0 |
| 80000744 | 'size' | func_8000ADD0 |
| 8000074C | 'rData->dlist' | func_8000ADD0 |
| 8000076C | 'grid' | func_8000ADD0 |
| 80000774 | 'bill' | func_8000ADD0 |
| 8000077C | 'rock' | func_8000ADD0 |
| 80000784 | 'cave_ent' | func_8000ADD0 |
| 80000790 | 'caveback' | func_8000ADD0 |
| 8000079C | 'shield' | func_8000ADD0 |
| 80000A30 | 'files.c' | func_8000ED50 |
| 80000A40 | 'Error.c' | func_8000F194 |
| 80000ABC | 'Init.c' | StreamRead, TimDecode, TimDecompress |
| 80000AC4 | 'texture alloc' | TimDecode |
| 80000AD4 | 'Palette alloc' | TimDecode |
| 80000AE4 | 'newTex' | TimDecode |
| 80000AEC | 'Out of mem: texture' | TimDecode |
| 80000B00 | 'Out of mem: pal' | TimDecode |
| 80000B10 | 'Out of mem: newtex' | TimDecode |
| 80000B24 | 'Tim decompress: file %s not found\n' | TimDecompress |
| 80000B48 | 'Decompress Load: Failed to allocate memory for track vertices' | StreamRead, TimDecompress |
| 80000B88 | 'Decompress(): Failed to load file %s\n' | TimDecompress |
| 80000BB0 | 'Out of mem: memBase' | StreamRead, TimDecompress |
| 80000D08 | 'Convert track with track10' | func_80015020 |
| 80000D24 | 'Track.c' | func_80015CA0, func_80016144, func_80016340, func_800164C0 |
| 80000D2C | 'Track.c:InitVertices: Failed to allocate memory for track vertices' | func_80015CA0 |
| 80000D70 | 'Track.c:InitFaces: Failed to allocate memory for track faces' | func_80016144 |
| 80000DB0 | 'Track.c:InitFaces: Failed to allocate memory for copy of colors' | func_80016144 |
| 80000DF0 | 'Track.c:InitSections: Failed to allocate memory for track sections' | func_80016340 |
| 80000E34 | 'Track.c:InitViewList: Failed to allocate memory for view list' | func_80016590 |
| 80000E74 | 'track.c::InitViewList():problem with view list' | func_80016590 |
| 80000EE0 | 'Initrace.c' | func_800183B0 |
| 80000EEC | 'initrace.c : InitCheckPoints (): Failed to allocate memory for file \n' | func_800183B0 |
| 80000F34 | 'initrace.c:InitCheckPoints(): Failed to load file \n' | func_800183B0 |
| 80000FA0 | 'Wadfile.c' | WadOpen, WadOpen2 |
| 80001028 | 'Skeleton.c' | func_80019780 |
| 80001040 | 'Radius.c:SceneRadiusCheck: Maximum number of objects exceeded' | func_8001A028, func_8001A560 |
| 80001080 | 'Radscn.c' | func_8001A028, func_8001A560 |
| 8000108C | 'Error:: radius.c: Not enough memory for section object list' | func_8001A028, func_8001A560 |
| 800010C8 | 'radscn.c::SceneRadiusCheck(): No memory for global object table' | func_8001A560 |
| 80001268 | 'collide.c' | func_80023FEC, func_80026060 |
| 80001290 | 'playerShip' | func_80026060 |
| 8000129C | 'facePtr' | func_80026060 |
| 80001338 | 'Race.c' | RaceInit, RaceStartup |
| 80001340 | 'sroid' | RaceInit, RaceStartup |
| 80001348 | 'light' | RaceInit, RaceStartup |
| 80001350 | 'RaceCompleteDList' | RaceInit |
| 80001364 | 'PauseDList' | RaceInit |
| 80001370 | 'track' | RaceInit |
| 80001378 | 'weaponGrid' | RaceInit |
| 80001384 | 'challengeMedalObject' | RaceInit |
| 80001424 | '%d:%.2d.%.1d' | FormatTime |
| 80001434 | '%.2d:%.2d.%.1d' | FormatTime |
| 80001444 | 'FALSE' | DrawTextBox, DrawTextShadow, func_8002CF44 |
| 8000144C | 'hud.c' | DrawTextBox, DrawTextShadow, func_8002CF44 |
| 8000145C | 'DEMO MODE' | func_8002D350 |
| 80001468 | 'PRESS START' | func_8002D350 |
| 80001474 | 'LAP RECORD' | func_8002D350 |
| 80001480 | 'SESSION BEST' | func_8002D350 |
| 80001490 | 'DANGER' | func_8002D350 |
| 80001498 | 'CRITICAL SHIELD FAILURE' | func_8002D350 |
| 800014B0 | 'LAP TIMES' | func_8002D350 |
| 800014C8 | 'AUTOPILOT' | func_8002D350 |
| 800014D4 | 'DISENGAGING' | func_8002D350 |
| 800014E0 | 'PERFECT LAP' | func_8002D350 |
| 800014F4 | '%i OF %i' | func_8002D350 |
| 80001500 | 'GOLD TARGET' | func_8002D350 |
| 8000150C | 'FINISH 1ST' | func_8002D350 |
| 80001518 | 'DESTROY' | func_8002D350 |
| 80001520 | 'SILVER TARGET' | func_8002D350 |
| 80001530 | 'FINISH 2ND' | func_8002D350 |
| 8000153C | 'BRONZE TARGET' | func_8002D350 |
| 8000154C | 'FINISH 3RD' | func_8002D350 |
| 80001558 | 'WRONG WAY' | func_8002D350 |
| 80001564 | 'MUSIC TRACK: %d   %s [%s]' | func_8002D350 |
| 800015A4 | 'BAD LUCK' | func_80030E38 |
| 800015B0 | 'YOU RAN OUT OF TIME' | func_80030E38 |
| 800015C4 | 'YOUR SHIP WAS DESTROYED' | func_80030E38 |
| 800015DC | 'RACE STATISTICS' | func_80030E38 |
| 800015EC | 'ELIMINATIONS' | func_80030E38 |
| 800015FC | 'CONGRATULATIONS!' | func_80030E38 |
| 80001610 | 'GOLD RACE CHALLENGE' | func_80030E38 |
| 80001624 | 'RACE CHALLENGE ' | func_80030E38 |
| 80001634 | 'GOLD TIME TRIAL CHALLENGE' | func_80030E38 |
| 80001650 | 'TIME TRIAL CHALLENGE ' | func_80030E38 |
| 80001668 | 'GOLD WEAPON CHALLENGE' | func_80030E38 |
| 80001680 | 'WEAPON CHALLENGE ' | func_80030E38 |
| 80001694 | 'GOLD SUPER COMBO CHALLENGE' | func_80030E38 |
| 800016B0 | 'SUPER COMBO CHALLENGE ' | func_80030E38 |
| 800016C8 | 'AWARD' | func_80030E38 |
| 800016D0 | 'GOLD' | func_80030E38 |
| 800016D8 | 'SILVER' | func_80030E38 |
| 800016E0 | 'BRONZE' | func_80030E38 |
| 800016E8 | 'NO AWARD' | func_80030E38 |
| 80001704 | 'RACE' | func_80030E38 |
| 8000170C | 'OUT OF TIME' | func_80030E38 |
| 80001718 | 'SHIP DESTROYED' | func_80030E38 |
| 80001728 | 'CONGRATULATIONS' | func_80030E38 |
| 8000175C | 'EXTENDED TIME' | func_800339C0 |
| 800017F8 | 'F5000' | RenderMessageFrame |
| 80001800 | 'ANTI-GRAVITY' | RenderMessageFrame |
| 80001810 | 'RACING LEAGUE' | RenderMessageFrame |
| 80001820 | 'THIS GAME IS RUMBLE PAK COMPATIBLE.' | RenderMessageFrame |
| 80001844 | 'PLEASE INSERT YOUR RUMBLE PAK NOW' | RenderMessageFrame |
| 80001868 | 'IF YOU WISH TO PLAY WITH IT.' | RenderMessageFrame |
| 80001888 | 'CONTINUE' | RenderMessageFrame |
| 80001894 | 'PLEASE WAIT' | RenderMessageFrame |
| 800018A0 | '((u32)glist2D-(u32)&i->dp) < (GLIST_LEN * sizeof(Gfx))' | RenderMessageFrame |
| 800018D8 | 'loader.c' | RenderMessageFrame |
| 80001928 | 'Tim.c' | LoadTexture, func_80034AE0 |
| 80001930 | 'Tim.c:LoadTexture(): Failed to allocate memory for file %s\n' | LoadTexture |
| 8000196C | 'Tim.c:LoadTexture(): Failed to load file %s\n' | LoadTexture |
| 800019B4 | 'F5000' | func_80034D64 |
| 800019BC | 'ANTI-GRAVITY' | func_80034D64 |
| 800019CC | 'RACING LEAGUE' | func_80034D64 |
| 800019DC | '((u32)glist2D-(u32)&i->dp) < (GLIST_LEN * sizeof(Gfx))' | RenderFrontendFrame, func_80034D64 |
| 80001A14 | 'gfx2d.c' | RenderFrontendFrame, func_80034D64 |
| 80001A38 | 'VENOM' | func_80035650 |
| 80001A40 | 'RAPIER' | func_80035650 |
| 80001A48 | 'PHANTOM' | func_80035650 |
| 80001A50 | 'SCREW UP' | func_80035650, func_800356C8 |
| 80001A5C | 'KLIES BRIDGE' | func_800356C8 |
| 80001A6C | 'QORON IV' | func_800356C8 |
| 80001A78 | 'SOKANA' | func_800356C8 |
| 80001A80 | 'DYRONESS' | func_800356C8 |
| 80001A8C | 'MACHAON II' | func_800356C8 |
| 80001A98 | 'TERAFUMOS' | func_800356C8 |
| 80001AA4 | 'VELOCITAR' | func_800356C8 |
| 80001F38 | 'light' | func_80046A18 |
| 80002140 | 'n64render.c' | RenderListInit |
| 8000226C | 'plasma.c' | func_80050BA4 |
| 800022B4 | 'CONTINUE' | func_800518DC, func_80057528 |
| 800022C0 | 'ACCEPT' | func_800518DC |
| 800022C8 | 'SELECT' | func_800518DC |
| 800022D0 | 'QUIT LEAGUE' | func_800518DC, func_80059094 |
| 800022DC | 'BACK' | func_800518DC |
| 800022E4 | 'MULTI PLAYER' | func_800518DC |
| 800022F4 | 'F5OOO LEAGUE' | func_800518DC |
| 80002304 | 'FINAL STANDINGS' | func_800518DC |
| 80002314 | 'LOAD AND' | func_800518DC |
| 80002320 | 'SAVE DATA' | func_800518DC |
| 8000232C | 'LOAD DATA' | func_800518DC |
| 80002338 | 'GAME SELECT' | func_800518DC |
| 80002344 | 'TEAM SELECT' | func_800518DC |
| 80002350 | 'CLASS SELECT' | func_800518DC |
| 80002360 | 'BONUS' | func_800518DC |
| 80002368 | 'TRACK SELECT' | func_800518DC |
| 80002378 | 'CHALLENGE' | func_800518DC |
| 80002384 | 'RACE' | func_800518DC |
| 8000238C | 'CHALLENGES' | func_800518DC, func_80056684 |
| 80002398 | 'TIME TRIAL' | func_800518DC |
| 800023A4 | 'WEAPON' | func_800518DC |
| 800023AC | 'SUPER COMBO' | func_800518DC, func_80056684 |
| 800023B8 | 'RACE GOLD' | func_800518DC |
| 800023C4 | 'CHALLENGE %i' | func_800518DC |
| 800023D4 | 'TIME TRIAL GOLD' | func_800518DC |
| 800023E4 | 'WEAPON GOLD' | func_800518DC |
| 800023F0 | 'GOLD CHALLENGE' | func_800518DC, func_80056330 |
| 80002400 | 'TEAM SELECTION' | func_800518DC |
| 80002410 | 'MULTIPLAYER' | func_800518DC |
| 8000241C | 'MALARKY' | func_800518DC |
| 80002424 | 'OPTIONS' | func_800518DC |
| 8000242C | 'GAME CONFIG' | func_800518DC |
| 80002438 | 'RECORDS' | func_800518DC |
| 80002440 | 'CONTROLLER' | func_800518DC |
| 8000244C | 'CONFIG' | func_800518DC |
| 80002454 | 'WIPEOUT 64' | func_800518DC, func_80063C60 |
| 80002460 | 'CREDITS' | func_800518DC |
| 80002468 | 'AUDIO CONFIG' | func_800518DC |
| 80002514 | 'MaxLength < FRONTEND_DLIST_SIZE' | func_800522A0 |
| 80002534 | 'frontend.c' | FrontendInit, StartRace, func_800522A0, func_800592C0 |
| 80002618 | 'frontendOptions_g.numPlayers <= 4' | StartRace |
| 8000263C | 'frontendOptions_g.team < 15' | StartRace |
| 80002658 | 'frontendOptions_g.teamClass <= 3' | StartRace |
| 8000267C | 'frontendOptions_g.ownShip[i-1] != -1' | StartRace |
| 800026A4 | 'frontendOptions_g.screenLayout[i-1] != -1' | StartRace |
| 800026D0 | '(ownShip4 >= 0) && (ownShip4 < 15)' | StartRace |
| 800026F4 | '(ownShip3 >= 0) && (ownShip3 < 15)' | StartRace |
| 80002718 | '(ownShip2 >= 0) && (ownShip2 < 15)' | StartRace |
| 8000273C | '(ownShip >= 0) && (ownShip < 15)' | StartRace |
| 8000277C | 'WEAPONS' | func_80054900 |
| 80002784 | 'DEFAULT VIEW' | func_80054900 |
| 80002794 | 'CATCH UP' | func_80054900 |
| 800027A0 | 'CHECKPOINTS' | func_80054900 |
| 800027AC | 'COMPUTER SHIPS' | func_80054900 |
| 800027BC | 'LEAGUE RACES' | func_80054900 |
| 800027CC | 'CYCLONE' | func_80054900, func_80055FC4 |
| 80002834 | 'CURRENT AWARD' | func_80055204, func_8005544C, func_80055694, func_800558E0 |
| 80002844 | 'BRONZE' | func_80055204, func_8005544C, func_80055694, func_800558E0 |
| 8000284C | 'SILVER' | func_80055204, func_8005544C, func_80055694, func_800558E0 |
| 80002854 | 'GOLD' | func_80055204, func_8005544C, func_80055694, func_800558E0 |
| 8000285C | 'WELL DONE!' | func_80055FC4, func_80056330 |
| 80002868 | 'YOU HAVE QUALIFIED ON ALL' | func_80055FC4 |
| 80002884 | 'THE RACE CHALLENGES.' | func_80055FC4 |
| 8000289C | 'BONUS TRACK UNLOCKED:' | func_80055FC4 |
| 800028B4 | 'VELOCITAR' | func_80055FC4 |
| 800028C0 | 'THE TIME TRIAL CHALLENGES.' | func_80055FC4 |
| 800028DC | 'BONUS TEAM UNLOCKED:' | func_80055FC4 |
| 800028F4 | 'PIRANHA II' | func_80055FC4, func_8005CC94, func_8005D104, func_8005EE8C |
| 80002900 | 'THE WEAPON CHALLENGES.' | func_80055FC4 |
| 80002918 | 'NEW WEAPON TECHNOLOGY' | func_80055FC4 |
| 80002930 | 'UNLOCKED:' | func_80055FC4, func_80056330 |
| 8000293C | 'ALL WEAPONS CAUSE 100% EXTRA DAMAGE' | func_80055FC4 |
| 80002960 | 'THE SUPER COMBO' | func_80055FC4 |
| 80002970 | 'CHALLENGES.' | func_80055FC4, func_80056330 |
| 8000297C | 'CAN YOU GET A GOLD' | func_80055FC4 |
| 80002990 | 'QUALIFICATION ON EVERY' | func_80055FC4 |
| 800029A8 | 'CHALLENGE...' | func_80055FC4 |
| 800029B8 | 'YOU HAVE GOLD QUALIFICATIONS' | func_80056330 |
| 800029D8 | 'ON THE FIRST SIX RACE' | func_80056330 |
| 800029F0 | 'BONUS RACE CHALLENGE' | func_80056330 |
| 80002A08 | 'ON THE FIRST SIX TIME TRIAL' | func_80056330 |
| 80002A24 | 'BONUS TIME TRIAL CHALLENGE' | func_80056330 |
| 80002A40 | 'ON THE FIRST SIX WEAPON' | func_80056330 |
| 80002A58 | 'BONUS WEAPON CHALLENGE' | func_80056330 |
| 80002A70 | 'ON THE FIRST SIX SUPER' | func_80056330 |
| 80002A88 | 'COMBO CHALLENGES.' | func_80056330 |
| 80002A9C | 'BONUS SUPER COMBO' | func_80056330 |
| 80002AB0 | 'CHALLENGE UNLOCKED:' | func_80056330 |
| 80002AC4 | 'CHALLENGES OPENED!' | func_80056684 |
| 80002AD8 | 'WELL DONE FSOOO PILOT' | func_80056684 |
| 80002AF0 | 'YOU HAVE PROVED YOUR' | func_80056684 |
| 80002B08 | 'COMPETENCE.' | func_80056684 |
| 80002B14 | 'NOW IT GETS SERIOUS...' | func_80056684 |
| 80002B2C | 'SUPER COMBO COMBINES' | func_80056684 |
| 80002B44 | 'WEAPON AND RACE' | func_80056684 |
| 80002B54 | 'ALL GOLD MEDALS' | func_800567C8 |
| 80002B64 | 'AWARDED!' | func_800567C8 |
| 80002B70 | 'YOU CAN NOW CLASS' | func_800567C8 |
| 80002B84 | 'YOURSELF AMONGST THE FEW' | func_800567C8 |
| 80002BA0 | 'ELITE FSOOO PILOTS.' | func_800567C8 |
| 80002BB4 | 'THE WIPEOUT TEAM' | func_800567C8 |
| 80002BC8 | 'CONGRATULATES YOU ON YOUR' | func_800567C8 |
| 80002BE4 | 'SKILLS... BUT WILL THEY' | func_800567C8 |
| 80002BFC | 'BE GOOD ENOUGH FOR THE' | func_800567C8 |
| 80002C14 | 'NEXT EDITION OF' | func_800567C8 |
| 80002C24 | 'WIPEOUT' | func_800567C8 |
| 80002C30 | 'CPU%i' | func_8005697C |
| 80002C38 | '%d OF %d' | func_80056A20 |
| 80002C44 | 'RACES COMPLETE' | func_80056A20 |
| 80002C54 | 'LOAD INFORMATION' | func_80057528 |
| 80002C68 | 'SAVE INFORMATION' | func_80057528 |
| 80002C84 | 'CONTROLLER PAK' | func_80057528 |
| 80002C94 | 'NOT INSERTED' | func_80057528 |
| 80002CA4 | 'PLEASE INSERT THE' | func_80057528 |
| 80002CB8 | 'TO WHICH' | func_80057528 |
| 80002CC4 | 'YOU WISH TO LOAD' | func_80057528 |
| 80002CD8 | 'YOU WISH TO SAVE' | func_80057528 |
| 80002CEC | 'DATA INTO CONTROLLER 1' | func_80057528 |
| 80002D04 | 'RETRY' | func_80057528 |
| 80002D0C | 'CANCEL' | func_80057528 |
| 80002D14 | 'NEW CONTROLLER' | func_80057528 |
| 80002D24 | 'PAK INSERTED' | func_80057528 |
| 80002D34 | 'WOULD YOU LIKE' | func_80057528 |
| 80002D44 | 'TO LOAD TO THIS' | func_80057528 |
| 80002D54 | 'TO SAVE TO THIS' | func_80057528 |
| 80002D64 | 'DATA LOAD FAILED' | func_80057528 |
| 80002D78 | 'DATA SAVE FAILED' | func_80057528 |
| 80002D8C | 'READING SAVED DATA' | func_80057528 |
| 80002DA0 | 'WRITING DATA' | func_80057528 |
| 80002DB0 | 'DO NOT REMOVE' | func_80057528 |
| 80002DC0 | 'DATA LOADED' | func_80057528 |
| 80002DCC | 'DATA SAVED' | func_80057528 |
| 80002DD8 | 'NO GAME NOTES FREE' | func_80057528 |
| 80002DEC | 'ON CONTROLLER PAK' | func_80057528 |
| 80002E00 | 'SAVE FAILED' | func_80057528 |
| 80002E0C | 'NO DATA ON' | func_80057528 |
| 80002E18 | 'LOAD FAILED' | func_80057528 |
| 80002E24 | 'NOT ENOUGH NOTES' | func_80057528 |
| 80002E38 | 'OR PAGES AVAILABLE.' | func_80057528 |
| 80002E4C | 'WIPEOUT64 REQUIRES' | func_80057528 |
| 80002E60 | '1 NOTE AND' | func_80057528 |
| 80002E6C | 'SIX PAGES.' | func_80057528 |
| 80002E78 | 'A DEVICE OTHER THAN THE' | func_80057528 |
| 80002E90 | 'CONTROLLER PAK IS' | func_80057528 |
| 80002EA4 | 'INSERTED IN CONTROLLER 1' | func_80057528 |
| 80002EC0 | 'PLEASE REMOVE DEVICE' | func_80057528 |
| 80002ED8 | 'AND INSERT CONTROLLER' | func_80057528 |
| 80002EF0 | 'PAK INTO CONTROLLER 1' | func_80057528 |
| 80002F08 | 'IF YOU WOULD LIKE TO' | func_80057528 |
| 80002F20 | 'INSERT THE RUMBLE' | func_80057528 |
| 80002F34 | 'PLEASE DO SO NOW' | func_80057528 |
| 80002F48 | 'PRESS A TO CONTINUE' | func_80057528 |
| 80002F5C | 'YOU ARE ABOUT TO WRITE' | func_80057528 |
| 80002F74 | 'OVER AN EXISTING' | func_80057528 |
| 80002F88 | 'WIPEOUT64 SAVE' | func_80057528 |
| 80002F98 | 'DO YOU WANT TO' | func_80057528 |
| 80002FA8 | 'DAMAGED OR CORRUPTED' | func_80057528 |
| 80002FC0 | 'OR MAY BE' | func_80057528 |
| 80002FCC | 'IMPROPERLY INSERTED.' | func_80057528 |
| 80002FE4 | 'REPAIR' | func_80057528, func_800630C8 |
| 80002FEC | 'WITHOUT SAVING' | func_80057528 |
| 80002FFC | 'WITHOUT LOADING' | func_80057528 |
| 8000300C | 'ATTEMPTING TO REPAIR' | func_80057528 |
| 80003024 | 'THE CONTROLLER PAK' | func_80057528, func_800630C8, func_80063274 |
| 80003038 | 'MAY CAUSE DATA TO' | func_80057528 |
| 8000304C | 'BE LOST.' | func_80057528 |
| 80003058 | 'CONTINUE?' | func_80057528 |
| 80003064 | 'YOU WILL BE UNABLE' | func_80057528, func_8005AC14, func_80063274 |
| 80003078 | 'TO LOAD AND SAVE' | func_80057528, func_8005AC14, func_80063274 |
| 8000308C | 'WIPEOUT64.' | func_80057528, func_8005AC14, func_80063274 |
| 80003158 | 'sprites' | func_80059444 |
| 800031C0 | 'FrontendDList' | FrontendInit, func_800598A0 |
| 800031D0 | 'NO CONTROLLER DETECTED.' | func_8005AADC |
| 800031E8 | 'PLEASE TURN OFF THE' | func_8005AADC |
| 800031FC | 'POWER INSERT A' | func_8005AADC |
| 8000320C | 'CONTROLLER AND TURN' | func_8005AADC |
| 80003220 | 'THE POWER ON.' | func_8005AADC |
| 80003230 | 'WARNING' | func_8005AC14 |
| 80003238 | 'THERE IS NO CONTROLLER' | func_8005AC14 |
| 80003250 | 'PAK ATTACHED OR THE ' | func_8005AC14 |
| 80003268 | 'CONTROLLER PAK IS FULL' | func_8005AC14 |
| 80003280 | 'OR THE CONTROLLER PAK' | func_8005AC14 |
| 80003298 | 'IS CORRUPTED AND OR' | func_8005AC14 |
| 800032AC | 'DAMAGED.' | func_8005AC14 |
| 800032B8 | 'WIPEOUT64 SUPPORTS THE' | func_8005AC14 |
| 800032D0 | 'CONTROLLER PAK AND' | func_8005AC14 |
| 800032E4 | 'RUMBLE PAK.' | func_8005AC14 |
| 800032F0 | 'A PAK SHOULD NOT BE' | func_8005AC14 |
| 80003304 | 'INSERTED OR REMOVED' | func_8005AC14 |
| 80003318 | 'DURING GAMEPLAY.' | func_8005AC14 |
| 8000332C | 'PLEASE WAIT UNTIL' | func_8005AC14 |
| 80003340 | 'PROMPTED BEFORE' | func_8005AC14 |
| 80003350 | 'INSERTING OR REMOVING' | func_8005AC14 |
| 80003368 | 'A PAK.' | func_8005AC14 |
| 80003418 | 'spinningMedal' | func_8005C268 |
| 80003428 | 'frontEndSprites' | FrontendInit |
| 80003438 | 'playerNum < 0' | func_8005CA30 |
| 8000345C | 'BEST LAP TIMES' | func_8005CC94, func_8005D104 |
| 8000346C | 'AURICOM' | func_8005CC94, func_8005D104, func_8005EE8C, func_800604B4 |
| 80003474 | 'FEISAR' | func_8005CC94, func_8005D104, func_8005EE8C, func_800604B4 |
| 8000347C | 'QIREX' | func_8005CC94, func_8005D104, func_8005EE8C, func_800604B4 |
| 80003484 | 'AG SYSTEMS' | func_8005CC94, func_8005D104, func_8005EE8C, func_800604B4 |
| 80003490 | 'WIPEOUT64' | func_8005CC94, func_8005D104 |
| 8000349C | 'VECTOR' | func_8005CC94, func_8005D104 |
| 800034A4 | 'VENOM' | func_8005CC94, func_8005D104 |
| 800034AC | 'RAPIER' | func_8005CC94, func_8005D104 |
| 800034B4 | 'PHANTOM' | func_8005CC94, func_8005D104 |
| 800034D8 | 'BEST RACE TIMES' | func_8005D104 |
| 8000350C | 'BANG ON' | func_8005D6F0 |
| 80003514 | '[%s]' | func_8005D6F0 |
| 8000351C | 'MUSIC VOLUME' | func_8005D6F0 |
| 8000352C | 'SFX VOLUME' | func_8005D6F0 |
| 80003598 | 'WAITING FOR OTHER' | func_8005EE8C |
| 800035AC | 'PLAYERS TO JOIN' | func_8005EE8C |
| 800035BC | 'PLAYER %i' | func_8005EE8C |
| 800035C8 | 'ENTER YOUR NAME' | func_8005EE8C |
| 800035D8 | 'CONFIG %i' | func_8005EE8C, func_80062240 |
| 800035E4 | 'THRUST' | func_8005EE8C, func_8006280C |
| 800035EC | 'FIRE' | func_8005EE8C |
| 800035F4 | 'DISCARD' | func_8005EE8C |
| 800035FC | 'BRAKE LEFT' | func_8005EE8C |
| 80003608 | 'BRAKE RIGHT' | func_8005EE8C |
| 80003614 | 'VIEW' | func_8005EE8C |
| 80003644 | 'TRUE == FALSE' | func_8005FED4 |
| 800036BC | 'NO WEAPONS' | func_800604B4 |
| 800036C8 | 'CLASS:' | func_800604B4 |
| 800036D0 | 'TARGET:' | func_800604B4 |
| 800036D8 | 'TEAM:' | func_800604B4 |
| 800036E0 | 'WEAPONS:' | func_800604B4 |
| 8000377C | 'FINISH 2ND' | func_800616DC, func_80061ED0 |
| 80003788 | 'FINISH 3RD' | func_800616DC, func_80061ED0 |
| 80003794 | 'DESTROY %i' | func_80061BE8, func_80061ED0 |
| 800037BC | 'TOP SPEED' | func_8006280C |
| 800037C8 | 'TURNING ABILITY' | func_8006280C |
| 800037D8 | 'SHIELD ENERGY' | func_8006280C |
| 800037E8 | 'AERODYNAMICS' | func_8006280C |
| 80003B0C | 'THERE IS A PROBLEM WITH' | func_800630C8, func_80063274 |
| 80003B24 | 'ON PORT 1.' | func_800630C8, func_80063274 |
| 80003B34 | 'ATTEMPT' | func_800630C8 |
| 80003B3C | 'RECONNECT' | func_800630C8 |
| 80003B48 | 'NOTE' | func_80063274 |
| 80003B50 | 'PAGES' | func_80063274 |
| 80003B5C | 'PAGES FREE' | func_80063274 |
| 80003B6C | '[EMPTY]' | func_80063274 |
| 80003B74 | 'EMPTY GAME SLOT' | func_80063274 |
| 80003B84 | 'DELETE' | func_80063274 |
| 80003B8C | 'CONFIRM DELETE' | func_80063274 |
| 80003B9C | 'COPYRIGHT PSYGNOSIS' | func_80063C60 |
| 80003BB0 | '1998' | func_80063C60 |
| 80003CB0 | 'retVal != -1' | func_80066130 |
| 80003CC0 | 'n64init.c' | func_80066130, func_800661D4 |
| 80003CE4 | 'Particle.c' | func_800664A0, func_80066C84 |
| 80003CF0 | 'frame >= 0' | func_80066C84 |
| 80003EE8 | 'QORON IV' | func_8006B2D0 |
| 80003EF4 | 'SOKANA' | func_8006B2D0 |
| 80003EFC | 'DYRONESS' | func_8006B2D0 |
| 80003F08 | 'MACHAON II' | func_8006B2D0 |
| 80003F14 | 'TERAFUMOS' | func_8006B2D0 |
| 80003F20 | 'VELOCITAR' | func_8006B2D0 |
| 80003F2C | 'NEW LAP RECORD' | func_8006B2D0 |
| 80003F3C | 'OLD RECORD' | func_8006B2D0 |
| 80003F48 | 'LAP RECORD' | func_8006B2D0 |
| 80003F54 | 'NEW RACE RECORD' | func_8006B2D0 |
| 80003F64 | 'RACE RECORD' | func_8006B2D0 |
| 80003F98 | 'ENTER YOUR NAME' | func_8006BA04 |
| 80003FF8 | 'PHANTOM CHALLENGE' | func_8006CDB0 |
| 8000400C | 'PIRANHA CHALLENGE' | func_8006CDB0 |
| 80004020 | ' CIRCUIT COMPLETE' | func_8006CDB0 |
| 80004034 | ' CIRCUITS COMPLETED' | func_8006CDB0 |
| 80004048 | 'NEXT CIRCUIT' | func_8006CDB0 |
| 80004058 | 'END CHALLENGE' | func_8006CDB0 |
| 80004068 | 'YOU DID NOT QUALIFY' | func_8006CDB0 |
| 8000407C | 'CONTINUE GAME' | func_8006CDB0 |
| 8000408C | 'GO TO MENU' | func_8006CDB0 |
| 80004098 | 'MEDAL ACHIEVED' | func_8006CDB0 |
| 800040A8 | 'FREE CONTINUE AWARDED' | func_8006CDB0 |
| 800040C0 | 'REPLAY CHALLENGE' | func_8006CDB0 |
| 800040D4 | 'REPLAY RACE' | func_8006CDB0 |
| 800040E0 | 'NEXT CHALLENGE' | func_8006CDB0 |
| 800040F0 | 'MaxLength < PAUSE_DLIST_SIZE' | func_8006E8F8 |
| 80004110 | 'Racefunc.c' | func_8006E8F8, func_8006E984 |
| 8000411C | 'MaxLength < RACE_COMPLETE_DLIST_SIZE' | func_8006E984 |
| 80004208 | 'PAUSED' | func_8006EF48 |
| 80004210 | 'CONTINUE' | func_8006EF48 |
| 8000421C | 'RESTART' | func_8006EF48 |
| 80004224 | 'ABORT RACE' | func_8006EF48 |
| 80004230 | 'QUIT LEAGUE' | func_8006EF48 |
| 8000423C | 'RETURN TO MENU' | func_8006EF48 |
| 8000424C | 'ARE YOU SURE YOU' | func_8006F268 |
| 80004260 | 'WANT TO RESTART' | func_8006F268 |
| 80004270 | 'WANT TO ABORT RACE' | func_8006F268 |
| 80004284 | 'WANT TO QUIT' | func_8006F268 |
| 80004294 | 'WANT TO QUIT LEAGUE' | func_8006F268 |
| 800042E8 | 'inspect.c' | func_8006F578, func_8006F804 |
| 800042F4 | 'inspect.c : InspectLoadAiDamage (): Failed to allocate memory for file \n' | func_8006F578 |
| 80004340 | 'inspect.c : InspectLoadAiDamage (): Failed to load file \n' | func_8006F578 |
| 8000437C | 'inspect.c : InspectLoadAiShips (): Failed to allocate memory for file \n' | func_8006F804 |
| 800043C4 | 'inspect.c : InspectLoadAiShips (): Failed to load file \n' | func_8006F804 |
| 80004730 | ' +-#0' | VFormat |
