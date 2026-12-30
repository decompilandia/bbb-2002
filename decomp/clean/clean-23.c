```c
// 0x00424a60 (size=89)
void __thiscall sub_00424a60(void *this, char *param_1)
{
  undefined2 extraout_var;

  if (*param_1 != '\0') {
    FUN_00423f40(this, param_1);
    FUN_00425540(DAT_004495b8, CONCAT22(extraout_var, *(undefined2 *)((int)this + 10)));
    return;
  }
  *(undefined2 *)((int)this + 0xe) = 0;
  *(ushort *)((int)this + 0x5c) = (ushort)(byte)param_1[1];
  *(ushort *)((int)this + 0x5e) = (ushort)(byte)param_1[2];
  FUN_00425540(DAT_004495b8, CONCAT22((short)((uint)this >> 0x10), *(undefined2 *)((int)this + 10)));
  return;
}

// 0x00424cc0 (size=43)
int __fastcall sub_00424cc0(int param_1)
{
  int result;

  if (*(short *)(param_1 + 0xe) != 0) {
    result = FUN_00423fe0();
    return result;
  }
  result = 1;
  if ((*(short *)(param_1 + 0x58) != *(short *)(param_1 + 0x5c)) ||
      (*(short *)(param_1 + 0x5a) != *(short *)(param_1 + 0x5e))) {
    result = 3;
  }
  return result;
}

// 0x00424cf0 (size=182)
void __fastcall sub_00424cf0(int *param_1, undefined4 param_2)
{
  undefined2 extraout_var;
  undefined4 uStack_10;

  if ((*(byte *)((int)param_1 + 0x12) & 4) == 0) {
    uStack_10 = CONCAT22((short)((uint)param_2 >> 0x10), *(undefined2 *)((int)param_1 + 10));
    (**(code **)(*DAT_00449598 + 0x48))();
    FUN_00426f40(DAT_004495b8, CONCAT22(extraout_var, *(undefined2 *)((int)param_1 + 10)));
    (**(code **)(*param_1 + 4))(&stack0xfffffff8, 3);
    (**(code **)(*param_1 + 8))(&uStack_10, 3);
    param_1[0x10] = 0;
    *(byte *)(param_1 + 0x12) = *(byte *)(param_1 + 0x12) & 0xf0;
    *(short *)(param_1 + 0x17) = (short)param_1[0x15];
    *(short *)(param_1 + 0x16) = (short)param_1[0x15];
    param_1[0x11] = 0;
    *(undefined1 *)((int)param_1 + 0x49) = 0;
    *(undefined1 *)((int)param_1 + 0x4a) = 0;
    *(undefined2 *)(param_1 + 0x13) = 0;
    *(undefined2 *)((int)param_1 + 0x4e) = 0;
    *(undefined2 *)(param_1 + 0x14) = 0;
    *(undefined1 *)((int)param_1 + 0x52) = 0;
    *(undefined2 *)((int)param_1 + 0x62) = 0;
    *(undefined2 *)(param_1 + 0x18) = 0;
    *(undefined2 *)(param_1 + 0x19) = 0;
    *(byte *)((int)param_1 + 0x12) = *(byte *)((int)param_1 + 0x12) & 0xfc | 4;
    *(undefined2 *)((int)param_1 + 0x5e) = *(undefined2 *)((int)param_1 + 0x56);
    *(undefined2 *)((int)param_1 + 0x5a) = *(undefined2 *)((int)param_1 + 0x56);
  }
  return;
}

// 0x00424db0 (size=263)
void __thiscall SetScrollOffset(void *this, int param_1, int param_2, int param_3)
{
  ushort uVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  uint uVar2;

  if ((*(byte *)((int)this + 0x12) & 4) != 0) {
    if ((param_1 == -1) || (param_2 == -1)) {
      param_1 = (int)*(short *)((int)this + 0x54);
      param_2 = (int)*(short *)((int)this + 0x56);
    }
    if (param_3 == 0) {
      (**(code **)(*DAT_00449598 + 0x4c))
                (*(undefined1 *)(*(int *)((int)this + 4) + 0x4f8), &param_1, &param_2);
    } else if (param_3 == 1) {
      (**(code **)(*DAT_00449598 + 0x4c))(0xffffffff, &param_1, &param_2);
    }
    uVar1 = (ushort)param_1 & 0xff;
    *(ushort *)((int)this + 0x5c) = uVar1;
    *(ushort *)((int)this + 0x58) = uVar1;
    *(ushort *)((int)this + 0x54) = uVar1;
    uVar1 = (ushort)param_2 & 0xff;
    *(ushort *)((int)this + 0x5e) = uVar1;
    *(ushort *)((int)this + 0x5a) = uVar1;
    *(ushort *)((int)this + 0x56) = uVar1;
    uVar2 = CONCAT31((int3)((uint)param_1 >> 8), *(undefined1 *)((int)this + 0x12)) & 0xfffffffb;
    *(ushort *)((int)this + 0x38) = (ushort)param_1 * 0x30;
    *(ushort *)((int)this + 0x3a) = (ushort)param_2 * 0x18;
    *(byte *)((int)this + 0x12) = (byte)uVar2 | 3;
    (**(code **)(*DAT_00449598 + 0x44))
              (CONCAT22((short)(uVar2 >> 0x10), *(undefined2 *)((int)this + 10)));
    FUN_00426e90(DAT_004495b8, CONCAT22(extraout_var, *(undefined2 *)((int)this + 10)));
    FUN_00425540(DAT_004495b8, CONCAT22(extraout_var_00, *(undefined2 *)((int)this + 10)));
    /* WARNING: Load size is inaccurate */
    (**(code **)(*this + 0x84))();
  }
  return;
}

// 0x00424ed0 (size=94)
void __fastcall SyncTilesFromDataA(int *param_1)
{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;

  iVar4 = 0;
  iVar2 = param_1[1];
  if (*(char *)(iVar2 + 0x4ec) != '\0') {
    do {
      bVar1 = *(byte *)(iVar2 + 0x4fa + iVar4);
      uVar3 = (**(code **)(*param_1 + 0x40))(iVar4);
      if (uVar3 != bVar1) {
        (**(code **)(*param_1 + 0x50))(iVar4, *(undefined1 *)(iVar4 + 0x4fa + param_1[1]));
      }
      iVar2 = param_1[1];
      iVar4 = iVar4 + 1;
    } while (iVar4 < (int)(uint)*(byte *)(iVar2 + 0x4ec));
  }
  return;
}

// 0x00424f30 (size=94)
void __fastcall SyncTilesFromDataB(int *param_1)
{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;

  iVar4 = 0;
  iVar2 = param_1[1];
  if (*(char *)(iVar2 + 0x4ec) != '\0') {
    do {
      bVar1 = *(byte *)(iVar2 + 0x500 + iVar4);
      uVar3 = (**(code **)(*param_1 + 0x40))(iVar4);
      if (uVar3 != bVar1) {
        (**(code **)(*param_1 + 0x50))(iVar4, *(undefined1 *)(iVar4 + 0x500 + param_1[1]));
      }
      iVar2 = param_1[1];
      iVar4 = iVar4 + 1;
    } while (iVar4 < (int)(uint)*(byte *)(iVar2 + 0x4ec));
  }
  return;
}

// 0x00424f90 (size=11)
void __fastcall dtor_MapView(undefined4 *param_1)
{
  *param_1 = &PTR_FUN_00442508;
  FUN_00424910(param_1);
  return;
}

// 0x00424fa0 (size=61)
undefined4 * __thiscall sub_00424fa0(void *this, ushort param_1, short param_2, short param_3)
{
  FUN_00424020(this, param_1, param_2 * 0x30, param_3 * 0x18);
  *(short *)((int)this + 0x42) = param_3;
  *(undefined ***)this = &PTR_LAB_00442594;
  *(short *)((int)this + 0x40) = param_2;
  return (undefined4 *)this;
}

// 0x00425100 (size=219)
void __thiscall sub_00425100(void *this, int param_1, int param_2, int param_3)
{
  uint uVar1;
  undefined2 extraout_var;

  if ((*(byte *)((int)this + 0x12) & 4) != 0) {
    if ((param_1 == -1) || (param_2 == -1)) {
      param_1 = (int)*(short *)((int)this + 0x40);
      param_2 = (int)*(short *)((int)this + 0x42);
    }
    if (param_3 == 0) {
      (**(code **)(*DAT_00449598 + 0x4c))
                (*(undefined1 *)(*(int *)((int)this + 4) + 0x526), &param_1, &param_2);
    } else if (param_3 == 1) {
      (**(code **)(*DAT_00449598 + 0x4c))(0xffffffff, &param_1, &param_2);
    }
    *(ushort *)((int)this + 0x40) = (ushort)param_1 & 0xff;
    *(ushort *)((int)this + 0x42) = (ushort)param_2 & 0xff;
    uVar1 = CONCAT31((int3)((uint)param_2 >> 8), *(undefined1 *)((int)this + 0x12)) & 0xfffffffb;
    *(ushort *)((int)this + 0x38) = (ushort)param_1 * 0x30;
    *(ushort *)((int)this + 0x3a) = (ushort)param_2 * 0x18;
    *(byte *)((int)this + 0x12) = (byte)uVar1 | 3;
    (**(code **)(*DAT_00449598 + 0x44))
              (CONCAT22((short)(uVar1 >> 0x10), *(undefined2 *)((int)this + 10)));
    FUN_00426e90(DAT_004495b8, CONCAT22(extraout_var, *(undefined2 *)((int)this + 10)));
  }
  return;
}

// 0x004251e0 (size=140)
undefined4 * __fastcall sub_004251e0(undefined4 *param_1)
{
  int iVar1;
  undefined4 *puVar2;

  puVar2 = param_1;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x40;
  for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x50;
  for (iVar1 = 0x60; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0xc0b0] = 0;
  param_1[0xc0b1] = 0;
  param_1[0xc0b2] = 0;
  param_1[0xc0b3] = 0;
  param_1[0xc1b4] = 0;
  *(undefined2 *)(param_1 + 0xc1b5) = 0;
  *(undefined2 *)((int)param_1 + 0x306d6) = 0;
  *(undefined2 *)(param_1 + 0xc1b6) = 0;
  *(undefined2 *)((int)param_1 + 0x306da) = 0;
  *(undefined2 *)(param_1 + 0xc1b7) = 0;
  *(undefined2 *)((int)param_1 + 0x306de) = 0;
  param_1[0xc1b9] = 0;
  param_1[0xc1ba] = 0;
  param_1[0xc1bb] = 0;
  param_1[0xc1bc] = 0;
  return param_1;
}

// 0x00425270 (size=646)
undefined4 __thiscall sub_00425270(void *this, int param_1, undefined2 param_2, undefined2 param_3,
                                 undefined2 param_4, int param_5, byte *param_6)
{
  undefined4 *puVar1;
  FILE *pFVar2;
  char *pcVar3;
  int *piVar4;
  ushort uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  void *local_4;

  local_4 = this;
  FUN_00427240((undefined4 *)this);
  *(short *)((int)this + 0x306d4) = (short)param_1;
  *(undefined2 *)((int)this + 0x306d6) = param_2;
  *(undefined2 *)((int)this + 0x306da) = param_4;
  *(undefined2 *)((int)this + 0x306d8) = param_3;
  puVar1 = FUN_00429480(&DAT_00449350, param_1 << 0x11,
                        s_E__WORK_VSS_Game_Components_move_00444c48, 0x38);
  *(undefined4 **)((int)this + 0x302c0) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    puVar1 = FUN_00429480(&DAT_00449350, (uint)*(ushort *)((int)this + 0x306d6) << 2,
                          s_E__WORK_VSS_Game_Components_move_00444c48, 0x39);
    *(undefined4 **)((int)this + 0x302c4) = puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      puVar1 = FUN_00429480(&DAT_00449350, (uint)*(ushort *)((int)this + 0x306d8) << 1,
                            s_E__WORK_VSS_Game_Components_move_00444c48, 0x3a);
      *(undefined4 **)((int)this + 0x302c8) = puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        puVar1 = FUN_00429480(&DAT_00449350, (uint)*(ushort *)((int)this + 0x306da) << 2,
                              s_E__WORK_VSS_Game_Components_move_00444c48, 0x3b);
        *(undefined4 **)((int)this + 0x302cc) = puVar1;
        if (puVar1 != (undefined4 *)0x0) {
          uVar6 = (uint)*(ushort *)((int)this + 0x306d8) << 1;
          iVar10 = 0;
          puVar1 = *(undefined4 **)((int)this + 0x302c8);
          for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
            *puVar1 = 0;
            puVar1 = puVar1 + 1;
          }
          for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
            *(undefined1 *)puVar1 = 0;
            puVar1 = (undefined4 *)((int)puVar1 + 1);
          }
          if (*(short *)((int)this + 0x306d4) != 0) {
            do {
              iVar9 = iVar10 * 0x20000;
              puVar1 = (undefined4 *)(*(int *)((int)this + 0x302c0) + iVar9);
              for (iVar8 = 0x4000; iVar8 != 0; iVar8 = iVar8 + -1) {
                *puVar1 = 0xffffffff;
                puVar1 = puVar1 + 1;
              }
              iVar10 = iVar10 + 1;
              puVar1 = (undefined4 *)(*(int *)((int)this + 0x302c0) + 0x10000 + iVar9);
              for (iVar8 = 0x4000; iVar8 != 0; iVar8 = iVar8 + -1) {
                *puVar1 = 0x1010101;
                puVar1 = puVar1 + 1;
              }
            } while ((ushort)iVar10 < *(ushort *)((int)this + 0x306d4));
          }
          uVar5 = 1;
          if (1 < (int)(*(ushort *)((int)this + 0x306d6) - 1)) {
            uVar7 = 1;
            do {
              uVar5 = uVar5 + 1;
              *(ushort *)(*(int *)((int)this + 0x302c4) + 2 + uVar7 * 4) = uVar5;
              uVar7 = (uint)uVar5;
            } while ((int)uVar7 < (int)(*(ushort *)((int)this + 0x306d6) - 1));
          }
          *(undefined2 *)
           (*(int *)((int)this + 0x302c4) + -2 + (uint)*(ushort *)((int)this + 0x306d6) * 4) = 0;
          *(undefined2 *)((int)this + 0x306dc) = 1;
          *(undefined4 *)((int)this + 0x306e4) = 0;
          pFVar2 = FUN_0042a170(param_5, param_6);
          if (pFVar2 != (FILE *)0x0) {
            FUN_00438791((char *)&local_4, 4, 1, (int *)pFVar2);
            FUN_00438791((char *)this, 0x100, 1, (int *)pFVar2);
            FUN_00438791((char *)((int)this + 0x100), 0x40, 1, (int *)pFVar2);
            FUN_00438791((char *)((int)this + 0x140), 0x180, 1, (int *)pFVar2);
            pcVar3 = (char *)FUN_00429480(&DAT_00449350, (uint)local_4,
                                          s_E__WORK_VSS_Game_Components_move_00444c48, 0x58);
            *(char **)((int)this + 0x306d0) = pcVar3;
            if (pcVar3 != (char *)0x0) {
              FUN_00438791(pcVar3, (uint)local_4, 1, (int *)pFVar2);
              FUN_004388a8(pFVar2);
              iVar10 = 8;
              piVar4 = (int *)this;
              do {
                iVar8 = 8;
                do {
                  if (*piVar4 != 0) {
                    *piVar4 = *(int *)((int)this + 0x306d0) + *piVar4;
                  }
                  piVar4 = piVar4 + 1;
                  iVar8 = iVar8 + -1;
                } while (iVar8 != 0);
                iVar10 = iVar10 + -1;
              } while (iVar10 != 0);
              return 1;
            }
            FUN_004388a8(pFVar2);
          }
        }
      }
    }
  }
  return 0;
}

// 0x00425500 (size=61)
void __thiscall sub_00425500(void *this, uint param_1)
{
  int iVar1;

  iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  *(undefined1 *)(iVar1 + 0x52) = 0;
  *(undefined2 *)(iVar1 + 0x62) = 0;
  *(undefined2 *)(iVar1 + 0x60) = 0;
  *(byte *)(iVar1 + 0x48) = *(byte *)(iVar1 + 0x48) | 4;
  FUN_00426f40(this, param_1);
  return;
}
```