```c
// ==== ResetMoveSubcounter @ 00427230 size=11
void __fastcall ResetMoveSubcounter(int param_1)
{
  *(unsigned int *)(param_1 + 0x306f0) = 0;
  return;
}


// ==== MoveComponent_Destroy @ 00427240 size=299
void __fastcall MoveComponent_Destroy(unsigned int *param_1)
{
  int iVar1;
  unsigned int *puVar2;

  if (param_1[0xc0b0] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[0xc0b0], s_E__WORK_VSS_Game_Components_move_00444c48, 0x49f);
  }
  if (param_1[0xc0b1] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[0xc0b1], s_E__WORK_VSS_Game_Components_move_00444c48, 0x4a1);
  }
  if (param_1[0xc0b2] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[0xc0b2], s_E__WORK_VSS_Game_Components_move_00444c48, 0x4a3);
  }
  if (param_1[0xc0b3] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[0xc0b3], s_E__WORK_VSS_Game_Components_move_00444c48, 0x4a5);
  }
  if (param_1[0xc1b4] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[0xc1b4], s_E__WORK_VSS_Game_Components_move_00444c48, 0x4a7);
  }
  puVar2 = param_1;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 - 1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x40;
  for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 - 1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x50;
  for (iVar1 = 0x60; iVar1 != 0; iVar1 = iVar1 - 1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0xc0b0] = 0;
  param_1[0xc0b1] = 0;
  param_1[0xc0b2] = 0;
  param_1[0xc0b3] = 0;
  param_1[0xc1b4] = 0;
  *(unsigned short *)(param_1 + 0xc1b5) = 0;
  *(unsigned short *)((char *)param_1 + 0x306d6) = 0;
  *(unsigned short *)(param_1 + 0xc1b6) = 0;
  *(unsigned short *)((char *)param_1 + 0x306da) = 0;
  *(unsigned short *)(param_1 + 0xc1b7) = 0;
  *(unsigned short *)((char *)param_1 + 0x306de) = 0;
  param_1[0xc1b9] = 0;
  param_1[0xc1ba] = 0;
  param_1[0xc1bb] = 0;
  param_1[0xc1bc] = 0;
  return;
}


// ==== MoveComponent_Tiny_00427370 @ 00427370 size=19
void __fastcall MoveComponent_Tiny_00427370(unsigned int *param_1)
{
  param_1[1] = 0;
  param_1[2] = 0;
  *param_1 = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  return;
}


// ==== MoveComponent_InitOrLoad @ 00427390 size=733
unsigned int __thiscall MoveComponent_InitOrLoad(void *this, unsigned int param_1, unsigned char *param_2)
{
  unsigned int *puVar1;
  unsigned short uVar2;
  FILE *pFVar3;
  unsigned int *puVar4;
  unsigned int uVar5;
  unsigned int uVar6;
  int iVar7;
  unsigned int local_8;
  unsigned short *local_4;

  Video_FreeBuffers((int *)this);
  pFVar3 = FUN_0042a170(param_1, param_2);
  if (pFVar3 != (FILE *)0) {
    puVar1 = (unsigned int *)((char *)this + 0xc);
    FUN_00438791((char *)puVar1, 4, 1, (int *)pFVar3);
    FUN_00438791((char *)((char *)this + 0x10), 4, 1, (int *)pFVar3);
    FUN_00438791((char *)&local_8, 4, 1, (int *)pFVar3);
    puVar4 = FUN_00429480(&DAT_00449350, *puVar1 * 0xc, s_E__WORK_VSS_Game_Components_vide_00444c70, 0x2b);
    *(unsigned int **)this = puVar4;
    if (puVar4 != (unsigned int *)0) {
      puVar4 = FUN_00429480(&DAT_00449350, local_8, s_E__WORK_VSS_Game_Components_vide_00444c70, 0x2c);
      *(unsigned int **)((char *)this + 4) = puVar4;
      if (puVar4 != (unsigned int *)0) {
        puVar4 = FUN_00429480(&DAT_00449350, *(int *)((char *)this + 0x10) << 10,
                              s_E__WORK_VSS_Game_Components_vide_00444c70, 0x2d);
        iVar7 = 0;
        *(unsigned int **)((char *)this + 8) = puVar4;
        if (puVar4 != (unsigned int *)0) {
          FUN_00438791(*(char **)this, 0xc, *puVar1, (int *)pFVar3);
          param_1 = 0;
          if (*puVar1 != 0) {
            do {
              *(int *)(*(char **)this + iVar7) = *(int *)(*(char **)this + iVar7) + *(int *)((char *)this + 4);
              *(int *)(*(char **)this + 4 + iVar7) =
                   *(int *)(*(char **)this + 4 + iVar7) * 0x400 + *(int *)((char *)this + 8);
              uVar2 = *(unsigned short *)(*(char **)this + 8 + iVar7);
              if (*(int *)(DAT_0044b9fc + 0x15c54) != 0) {
                if (*(int *)(DAT_0044b9fc + 0x15c64) == 6) {
                  uVar5 = uVar2 >> 5 & 0x3f;
                } else {
                  uVar5 = uVar2 >> 6 & 0x1f;
                }
                uVar2 = (unsigned short)((uVar2 & 0x1f) <<
                                ((unsigned char)*(unsigned int *)(DAT_0044b9fc + 0x15c60) & 0x1f)) |
                        (unsigned short)(uVar5 << ((unsigned char)*(unsigned int *)(DAT_0044b9fc + 0x15c5c) & 0x1f)) |
                        (uVar2 >> 0xb) << ((unsigned char)*(unsigned int *)(DAT_0044b9fc + 0x15c58) & 0x1f);
              }
              *(unsigned short *)(*(char **)this + 8 + iVar7) = uVar2;
              local_4 = (unsigned short *)(*(char **)this + 10 + iVar7);
              uVar2 = *local_4;
              if (*(int *)(DAT_0044b9fc + 0x15c54) != 0) {
                if (*(int *)(DAT_0044b9fc + 0x15c64) == 6) {
                  uVar5 = uVar2 >> 5 & 0x3f;
                } else {
                  uVar5 = uVar2 >> 6 & 0x1f;
                }
                uVar2 = (unsigned short)((uVar2 & 0x1f) <<
                                ((unsigned char)*(unsigned int *)(DAT_0044b9fc + 0x15c60) & 0x1f)) |
                        (unsigned short)(uVar5 << ((unsigned char)*(unsigned int *)(DAT_0044b9fc + 0x15c5c) & 0x1f)) |
                        (uVar2 >> 0xb) << ((unsigned char)*(unsigned int *)(DAT_0044b9fc + 0x15c58) & 0x1f);
              }
              *local_4 = uVar2;
              param_1 = param_1 + 1;
              iVar7 = iVar7 + 0xc;
            } while (param_1 < *(unsigned int *)((char *)this + 0xc));
          }
          FUN_00438791(*(char **)((char *)this + 8), *(int *)((char *)this + 0x10) << 10, 1, (int *)pFVar3);
          uVar5 = 0;
          if ((*(unsigned int *)((char *)this + 0x10) & 0x7fffff) != 0) {
            do {
              uVar2 = *(unsigned short *)(*(int *)((char *)this + 8) + uVar5 * 2);
              if (*(int *)(DAT_0044b9fc + 0x15c54) != 0) {
                if (*(int *)(DAT_0044b9fc + 0x15c64) == 6) {
                  uVar6 = uVar2 >> 5 & 0x3f;
                } else {
                  uVar6 = uVar2 >> 6 & 0x1f;
                }
                uVar2 = (unsigned short)((uVar2 & 0x1f) <<
                                ((unsigned char)*(unsigned int *)(DAT_0044b9fc + 0x15c60) & 0x1f)) |
                        (unsigned short)(uVar6 << ((unsigned char)*(unsigned int *)(DAT_0044b9fc + 0x15c5c) & 0x1f)) |
                        (uVar2 >> 0xb) << ((unsigned char)*(unsigned int *)(DAT_0044b9fc + 0x15c58) & 0x1f);
              }
              *(unsigned short *)(*(int *)((char *)this + 8) + uVar5 * 2) = uVar2;
              uVar5 = uVar5 + 1;
            } while (uVar5 < (unsigned int)(*(int *)((char *)this + 0x10) << 9));
          }
          FUN_00438791(*(char **)((char *)this + 4), local_8, 1, (int *)pFVar3);
          FUN_004388a8(pFVar3);
          return 1;
        }
      }
    }
    FUN_004388a8(pFVar3);
    Video_FreeBuffers((int *)this);
  }
  return 0;
}


// ==== Video_BlitRowsA @ 00427670 size=65
void __thiscall Video_BlitRowsA(void *this, int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
  FUN_00429340(*(unsigned char **)(*(char **)this + param_1 * 0xc),
               (unsigned int *)(param_4 + (param_6 + (param_3 * param_5 + param_2 * 4) * 0xc) * 2),
               *(int *)(*(char **)this + 4 + param_1 * 0xc), param_5);
  return;
}


// ==== Video_BlitRowsB @ 004276c0 size=65
void __thiscall Video_BlitRowsB(void *this, int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
  FUN_004293a0(*(unsigned char **)(*(char **)this + param_1 * 0xc),
               param_4 + (param_6 + (param_3 * param_5 + param_2 * 4) * 0xc) * 2,
               *(int *)(*(char **)this + 4 + param_1 * 0xc), param_5);
  return;
}


// ==== Video_FreeBuffers @ 00427710 size=97
void __fastcall Video_FreeBuffers(int *param_1)
{
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350, *param_1, s_E__WORK_VSS_Game_Components_vide_00444c70, 0x6c);
  }
  if (param_1[1] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[1], s_E__WORK_VSS_Game_Components_vide_00444c70, 0x6e);
  }
  if (param_1[2] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[2], s_E__WORK_VSS_Game_Components_vide_00444c70, 0x70);
  }
  param_1[1] = 0;
  param_1[2] = 0;
  *param_1 = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  return;
}


// ==== VideoPlayer_ctor @ 00427780 size=143
void __fastcall VideoPlayer_ctor(unsigned int *param_1)
{
  *param_1 = (unsigned int)&PTR_LAB_00442610;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[0x403] = 0;
  param_1[0x404] = 0;
  param_1[0x405] = 0;
  param_1[0x406] = 0;
  param_1[0x407] = 0;
  param_1[0x408] = 0;
  param_1[0x409] = 0;
  param_1[0x40a] = 0;
  param_1[0x40b] = 0;
  param_1[0x40c] = 0;
  param_1[0x40d] = 0;
  param_1[0x40e] = 0;
  param_1[0x40f] = 0;
  param_1[0x410] = 0;
  param_1[0x411] = 0;
  param_1[0x412] = 0;
  param_1[0x413] = 0;
  param_1[0x414] = 0;
  param_1[0x417] = 0;
  param_1[0x415] = 0;
  param_1[0x416] = 0;
  return;
}


// ==== VideoPlayer_UpdateFrame @ 00427810 size=860
unsigned int __thiscall VideoPlayer_UpdateFrame(void *this, int *param_1)
{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  unsigned int *puVar5;
  unsigned int uVar6;
  int iVar7;

  (**(void (**)(void))(*(char **)this + 0x34))();
  iVar4 = param_1[2];
  *(int *)((char *)this + 0x1044) = iVar4;
  iVar1 = param_1[3];
  *(int *)((char *)this + 0x1048) = iVar1;
  *(int *)((char *)this + 0x103c) = (param_1[2] - iVar4 >> 1) + *param_1;
  *(int *)((char *)this + 0x1040) = (param_1[3] - iVar1 >> 1) + param_1[1];
  iVar1 = *(int *)(DAT_00449598 + 0x20014);
  iVar7 = 0;
  iVar2 = 0;
  if (0 < iVar4) {
    piVar3 = (int *)((char *)this + 0x80c);
    do {
      *piVar3 = iVar2 >> 0x10;
      iVar7 = iVar7 + 1;
      iVar2 = iVar2 + (iVar1 << 0x10) / iVar4;
      piVar3 = piVar3 + 1;
    } while (iVar7 < *(int *)((char *)this + 0x1044));
  }
  iVar4 = *(int *)(DAT_00449598 + 0x20018);
  iVar1 = *(int *)((char *)this + 0x1048);
  iVar2 = 0;
  iVar7 = 0;
  if (0 < iVar1) {
    piVar3 = (int *)((char *)this + 0xc0c);
    do {
      *piVar3 = iVar7 >> 0x10;
      iVar2 = iVar2 + 1;
      iVar7 = iVar7 + (iVar4 << 0x10) / iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)((char *)this + 0x1048));
  }
  iVar4 = *(int *)((char *)this + 0x1044);
  iVar1 = *(int *)(DAT_00449598 + 0x20014);
  iVar2 = 0;
  iVar7 = 0;
  if (0 < iVar1) {
    piVar3 = (int *)((char *)this + 0xc);
    do {
      *piVar3 = iVar7 >> 0x10;
      iVar7 = iVar7 + (iVar4 << 0x10) / iVar1;
      iVar2 = iVar2 + 1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(DAT_00449598 + 0x20014));
  }
  iVar4 = *(int *)((char *)this + 0x1048);
  iVar1 = *(int *)(DAT_00449598 + 0x20018);
  iVar2 = 0;
  iVar7 = 0;
  if (0 < iVar1) {
    piVar3 = (int *)((char *)this + 0x40c);
    do {
      *piVar3 = iVar7 >> 0x10;
      iVar2 = iVar2 + 1;
      iVar7 = iVar7 + (iVar4 << 0x10) / iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(DAT_00449598 + 0x20018));
  }
  iVar4 = FUN_0042d6e0(DAT_0044b9fc, *(unsigned int *)((char *)this + 0x1044),
                       *(unsigned int *)((char *)this + 0x1048), 1, -1);
  *(int *)((char *)this + 0x100c) = iVar4;
  if (iVar4 != 0) {
    iVar4 = FUN_0042d6e0(DAT_0044b9fc, *(unsigned int *)((char *)this + 0x1044),
                         *(unsigned int *)((char *)this + 0x1048), 1, -1);
    *(int *)((char *)this + 0x1010) = iVar4;
    if (iVar4 != 0) {
      (*(void (**)())*(char **)this)();
      *(int *)((char *)this + 0x1024) = param_1[4];
      *(int *)((char *)this + 0x1028) = param_1[5];
      *(int *)((char *)this + 0x102c) = param_1[6];
      *(int *)((char *)this + 0x1030) = param_1[7];
      *(int *)((char *)this + 0x1034) = param_1[8];
      *(int *)((char *)this + 0x1038) = param_1[9];
      *(short *)((char *)this + 0x1060) = (short)param_1[0xe];
      *(int *)((char *)this + 0x101c) =
           ((*(int *)((char *)this + 0x1024) / 0x30 + 2) * *(int *)((char *)this + 0x1044)) /
           *(int *)(DAT_00449598 + 0x20014) + 2;
      iVar4 = *(int *)(DAT_00449598 + 0x20018);
      *(unsigned int *)((char *)this + 0x1014) = 0;
      *(unsigned int *)((char *)this + 0x1018) = 0;
      *(int *)((char *)this + 0x1020) =
           ((*(int *)((char *)this + 0x1028) / 0x18 + 2) * *(int *)((char *)this + 0x1048)) / iVar4 + 2;
      *(int *)((char *)this + 0x104c) = param_1[10];
      *(int *)((char *)this + 0x1050) = param_1[0xb];
      *(int *)((char *)this + 0x105c) = param_1[0xd];
      *(int *)((char *)this + 0x1054) = param_1[0xc];
      puVar5 = FUN_00429480(&DAT_00449350, *(int *)((char *)this + 0x104c) << 2,
                            s_E__WORK_VSS_Game_Components_vide_00444c70, 0xd8);
      *(unsigned int **)((char *)this + 4) = puVar5;
      if (puVar5 != (unsigned int *)0) {
        puVar5 = FUN_00429480(&DAT_00449350, *(int *)((char *)this + 0x104c) << 2,
                              s_E__WORK_VSS_Game_Components_vide_00444c70, 0xd9);
        *(unsigned int **)((char *)this + 8) = puVar5;
        if (puVar5 != (unsigned int *)0) {
          puVar5 = *(unsigned int **)((char *)this + 4);
          for (uVar6 = *(unsigned int *)((char *)this + 0x104c) & 0x3fffffff; uVar6 != 0; uVar6 = uVar6 - 1) {
            *puVar5 = 0;
            puVar5 = puVar5 + 1;
          }
          for (iVar4 = 0; iVar4 != 0; iVar4 = iVar4 - 1) {
            *(unsigned char *)puVar5 = 0;
            puVar5 = (unsigned int *)((char *)puVar5 + 1);
          }
          puVar5 = *(unsigned int **)((char *)this + 8);
          for (uVar6 = *(unsigned int *)((char *)this + 0x104c) & 0x3fffffff; uVar6 != 0; uVar6 = uVar6 - 1) {
            *puVar5 = 0;
            puVar5 = puVar5 + 1;
          }
          for (iVar4 = 0; iVar4 != 0; iVar4 = iVar4 - 1) {
            *(unsigned char *)puVar5 = 0;
            puVar5 = (unsigned int *)((char *)puVar5 + 1);
          }
          iVar4 = 0;
          if (0 < *(int *)((char *)this + 0x104c)) {
            do {
              puVar5 = FUN_00429480(&DAT_00449350, *(int *)((char *)this + 0x1054) * 6,
                                    s_E__WORK_VSS_Game_Components_vide_00444c70, 0xdf);
              *(unsigned int **)(*(int *)((char *)this + 4) + iVar4 * 4) = puVar5;
              if (puVar5 == (unsigned int *)0) {
                return 0;
              }
              iVar4 = iVar4 + 1;
            } while (iVar4 < *(int *)((char *)this + 0x104c));
          }
          return 1;
        }
      }
    }
  }
  return 0;
}
```