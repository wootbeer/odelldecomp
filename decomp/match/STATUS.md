Matching status
===============

Written by `python decomp/tools/match.py all`. A function counts when every byte of it matches
ODELL.EXE. `link.py` compares the whole file.

**272 of 272 functions match, 73018 of 73034 bytes (100.0%).** The rest fills up to even addresses. Borland's run-time (segment 1)
is not counted.

| File | Matching | Functions |
|---|---|---|
| SEG2A.C | 7 of 7 | WinMain, MainWndProc, App_Cleanup, Time_Ticks60, Mem_Lock, Mem_LockResource, Cursor_Show |
| SEG2B.C | 2 of 2 | App_RegisterClass, App_CreateWindow |
| SEG2C.C | 2 of 2 | Pal_Load, Pal_Free |
| SEG2D.C | 12 of 12 | Res_Lock, Res_Free, Img_CellHeight, Img_CellWidth, Img_GetOrigin, Img_GetRect, Img_Draw, Img_DrawOnImage, Dib_Show, Dib_CreateDC, Dib_Create, Dib_Free |
| SEG2E.C | 6 of 6 | Help_Command, DlgAbout, DlgIntroduction, DlgHelp, DlgSplash, Dlg_Centre |
| SEG3A.C | 3 of 3 | DlgReefRulers, Rulers_SelectLine, Rulers_ShowList |
| SEG3B.C | 10 of 10 | Rulers_Load, Rulers_Clear, Rulers_Unload, Rulers_FillListbox, Rulers_ReadListbox, Rulers_IsHighScore, Rulers_SaveScore, Rulers_Save, Rulers_GetList, Rulers_Insert |
| SEG3C.C | 3 of 3 | Rulers_AddScore, DlgCongratulations, DlgEnterName |
| SEG3D.C | 3 of 3 | DlgPickRulerList, Rulers_DrawList, Rulers_Rank |
| SEG3E.C | 3 of 3 | DlgPickAFish, PickFish_Done, PickFish_DrawItem |
| SEG4A.C | 13 of 13 | DlgCreateAFish, CreateFish_LoadForGame, CreateFish_DrawItem, CreateFish_CountPoints, CreateFish_Show, CreateFish_Paint, CreateFish_ChangeShape, CreateFish_Animate, CreateFish_Shape, CreateFish_Layout, CreateFish_Free, CreateFish_DrawColour, CreateFish_Recolour |
| SEG4B.C | 3 of 3 | DlgFieldGuide, DlgFieldGuidePage, DlgGlossary |
| SEG5A.C | 14 of 14 | Game_StartFish, Game_New, Game_PickFish, Game_End, Game_Save, Game_Load, File_Message, File_InitDialog, File_AskOpen, File_AskSave, File_Size, File_Read, File_Write, DlgChooseGame |
| SEG5B.C | 10 of 10 | Sound_Stop, Sound_Play, Music_Pump, Music_Init, Music_Stop, Music_Start, Music_Select, Music_Open, Music_Repeat, Music_Close |
| BLIT.ASM | 4 of 4 | Blit_Copy, Blit_Draw, Blit_DrawFlipped, Blit_DrawDown |
| SEG6.C | 62 of 62 | Reef_Nothing, Reef_Init, Reef_Close, Reef_FishToSave, Reef_Attach, Reef_Tick, Fish_Update, Fish_Notice, Fish_ReactToAttack, Fish_Attack, Fish_Die, Fish_Bite, Fish_Swallow, Fish_Remove, Fish_MakeRoom, Fish_StartCleaning, Fish_Scare, Fish_Flee, Fish_UseSpecial, Fish_UpdateSpecial, Fish_Hunt, Fish_SeekCleaner, Fish_GoToClean, Fish_FollowLure, Fish_SeekHiding, Fish_Wander, Fish_SetIdle, Fish_UpdateScreen, Reef_WrapPoint, Fish_MoveTo, Fish_Chase, Fish_BackAway, Fish_Speed, Fish_SwimTo, Fish_SwimToScreen, Species_ForSpecial, Species_Get, Fish_Get, Fish_SpendEnergy, Reef_Distance, Region_Contains, Region_RandomPoint, Fish_CanCatch, Fish_CanSee, Fish_LookAround, Reef_Populate, Reef_PlaceFixed, Reef_AddCleaners, Reef_RandomSpecies, Species_IsActive, Reef_HasSpecies, Reef_AddWithPrey, Reef_AddPreyOf, Reef_AddPredatorOf, Reef_Restock, Reef_RestockPredatorOf, Reef_FreeSlot, Reef_RandomRestockSpecies, Reef_RestockWithPrey, Reef_RestockPreyOf, Fish_Spawn, Fish_PlaceFixed |
| SEG7A.C | 2 of 2 | Data_Load, Data_Free |
| SEG7B.C | 12 of 12 | Info_ShowAt, Info_ShowSponge, Painted_Load, Painted_Free, Painted_Name, Info_Describe, Info_AddText, Info_Draw, Info_Hide, Stage_SlotAt, Painted_At, Painted_Kind |
| SEG7C.C | 6 of 6 | Mouse_Button, Info_HideOutside, Key_Down, Cursor_Set, Mouse_ToWindow, Mouse_ToReef |
| SEG7D.C | 13 of 13 | GuideFish_Open, GuideFish_Colours, GuideFish_Timer, GuideFish_Species, GuideFish_Paint, GuideFish_Show, GuideFish_Close, GuideFish_Pick, GuideFish_Layout, GuideFish_Start, GuideFish_Animate, GuideFish_DrawStill, GuideFish_Unload |
| SEG7E.C | 2 of 2 | Species_LoadPictures, Species_FreePictures |
| SEG7F.C | 1 of 1 | Screen_LoadBackdrop |
| SEG8A.C | 6 of 6 | Player_Move, Player_Attack, Player_AttackPainted, Player_UseSpecial, Fish_InInk, Player_CheckHiding |
| SEG8B.C | 5 of 5 | Game_Tick, Screen_Enter, Screen_Leave, Bonus_SetText, DlgBonus |
| SEG8C.C | 11 of 11 | Sprite_SetAnim, Sprite_Animate, Sprite_SetTime, Sprite_New, Sprite_SetCell, Sprite_Delete, Sprites_Init, Sprites_Free, SpriteRes_Load, SpriteRes_Free, SpriteRes_SetOwnCentre |
| SEG9A.C | 16 of 16 | Stage_Init, Stage_ReturnOne, Stage_Nothing, Stage_Draw, Stage_Empty, Sprite_Alloc, Stage_MoveFirst, Stage_Add, Stage_Insert, Stage_Unlink, Stage_Remove, Sprite_UpdateRect, Sprite_MoveBy, Sprite_MouthTouches, Sprite_Show, Sprite_Hide |
| SEG9B.C | 6 of 6 | Dirty_Reset, Dirty_Restore, Dirty_RestoreNew, Dirty_Add, Dirty_Merge, Dirty_Show |
| SEG9C.C | 3 of 3 | Status_Draw, Text_Fill, Text_Points |
| SEG10A.C | 10 of 10 | Title_Start, Title_Stop, Title_ShowRulers, Title_Tick, Title_Load, Title_Free, Title_Restart, Title_DrawFigures, Title_DrawImage, Title_DrawRulers |
| SEG10B.C | 1 of 1 | About_ReadProduct |
| SEG11A.C | 20 of 20 | Rect_IsHidden, Stage_Click, Sponge_Load, Sponge_Free, Sponge_Draw, Stage_DropSprites, Stage_StartAnims, Stage_AddFish, Sprite_Update, Sprite_MustTurn, Sprite_SquirtInk, Sprite_StartSpecial, Sprite_EndSpecial, Sprite_NextSpecial, Sprite_ShiftTurned, Grid_Init, Grid_HasFish, Fish_Touches, Grid_ToScreen, Sponge_At |
| SEG11B.C | 1 of 1 | Sprite_Draw |
