```c
// SoundEngine_UpdateVoices @ 004358d0 size=200
void __thiscall SoundEngine_UpdateVoices(void *this, int param_1)
{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;

  iVar6 = param_1 * 0x18;
  iVar7 = *(int *)(*(int *)((int)this + 8) + 4 + iVar6);
  piVar1 = (int *)(*(int *)((int)this + 8) + iVar6);
  if (iVar7 != -1) {
    iVar2 = piVar1[2];
    if (iVar2 == -1) {
      piVar1 = *(int **)(*(int *)((int)this + 0x10) + iVar7 * 0x28);
      (**(code **)(*piVar1 + 0x48))(piVar1);
      *(undefined4 *)(*(int *)((int)this + 8) + 4 + iVar6) = 0xffffffff;
      *(undefined4 *)(*(int *)((int)this + 8) + iVar6) = 0;
      return;
    }
    iVar4 = 0;
    iVar7 = *(int *)((int)this + 0xc) + iVar2 * 100;
    iVar3 = *(int *)(iVar7 + 0x50);
    if (0 < iVar3) {
      piVar5 = (int *)(iVar7 + 4);
      while (*piVar5 != *piVar1) {
        iVar4 = iVar4 + 1;
        piVar5 = (int *)((int)piVar5 + 10);
        if (iVar3 <= iVar4) {
          return;
        }
      }
      iVar7 = (iVar4 + iVar2 * 10) * 10;
      piVar1 = *(int **)(iVar7 + *(int *)((int)this + 0xc));
      (**(code **)(*piVar1 + 0x48))(piVar1);
      *(undefined4 *)(*(int *)((int)this + 8) + 4 + iVar6) = 0xffffffff;
      *(undefined4 *)(*(int *)((int)this + 8) + 8 + iVar6) = 0xffffffff;
      *(undefined4 *)(*(int *)((int)this + 8) + iVar6) = 0;
      *(undefined4 *)(*(int *)((int)this + 0xc) + 4 + iVar7) = 0;
    }
  }
  return;
}

// SoundEngine_MixOrFlushBuffers @ 004359a0 size=453
int __thiscall SoundEngine_MixOrFlushBuffers(void *this, int param_1, int param_2, ushort param_3, undefined4 param_4)
{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  ushort uVar5;
  undefined4 *puVar6;
  undefined4 local_44;
  int local_40;
  int local_3c;
  ushort local_38;
  undefined2 uStack_36;
  undefined4 local_24[4];
  undefined4 *local_14;
  undefined4 uStack_4;

  iVar4 = 0;
  piVar2 = (int *)((int)this + 0x14);
  do {
    if (*piVar2 == 0) break;
    iVar4 = iVar4 + 1;
    piVar2 = piVar2 + 2;
  } while (iVar4 < 8);
  if (iVar4 == 8) {
    return 0;
  }
  uVar5 = (short)(param_2 >> 3) * param_3;
  local_3c = (uint)uVar5 * param_1;
  local_40 = param_1;
  _local_38 = CONCAT22((short)param_2, uVar5);
  puVar6 = local_24;
  for (iVar3 = 9; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  puVar6 = (undefined4 *)((int)this + iVar4 * 8 + 0x14);
  local_44 = CONCAT22(param_3 & 0xff, 1);
  local_24[0] = 0x24;
  local_24[1] = 0x101c8;
  local_24[2] = param_4;
  local_14 = &local_44;
  iVar3 = (**(code **)(**(int **)((int)this + 4) + 0xc))(*(int **)((int)this + 4), local_24, puVar6, 0);
  if (iVar3 < 0) {
    iVar4 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c, 0x316, 0xb3be, iVar3);
    return iVar4;
  }
  if (param_1 != 0) {
    puVar1 = (undefined4 *)((int)this + iVar4 * 8 + 0x18);
    iVar3 = (*(code *)**(undefined4 **)*puVar6)((undefined4 *)*puVar6, &DAT_004426a8, puVar1);
    if (iVar3 < 0) {
      (**(code **)(*(int *)*puVar6 + 8))((int *)*puVar6);
      *puVar6 = 0;
      iVar4 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c, 0x321, 0xb3bf, iVar3);
      return iVar4;
    }
    local_44 = uStack_4;
    iVar3 = (**(code **)(*(int *)*puVar1 + 0xc))((int *)*puVar1, 2, &stack0xffffffb0);
    if (iVar3 < 0) {
      (**(code **)(*(int *)*puVar1 + 8))((int *)*puVar1);
      (**(code **)(*(int *)*puVar6 + 8))((int *)*puVar6);
      *puVar1 = 0;
      *puVar6 = 0;
      iVar4 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c, 0x330, 0xb3c0, iVar3);
      return iVar4;
    }
  }
  return iVar4 + 1;
}

// SoundEngine_SmallHelper @ 00435b70 size=74
void __thiscall SoundEngine_SmallHelper(void *this, int param_1)
{
  int *piVar1;

  piVar1 = *(int **)((int)this + param_1 * 8 + 0xc);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x48))(piVar1);
    piVar1 = *(int **)((int)this + param_1 * 8 + 0xc);
    (**(code **)(*piVar1 + 0x34))(piVar1, 0);
    piVar1 = *(int **)((int)this + param_1 * 8 + 0x10);
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 8))(piVar1);
    }
    piVar1 = *(int **)((int)this + param_1 * 8 + 0xc);
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  *(undefined4 *)((int)this + param_1 * 8 + 0x10) = 0;
  *(undefined4 *)((int)this + param_1 * 8 + 0xc) = 0;
  return;
}

// SoundEngine_AdjustVoiceParams @ 00435bc0 size=189
undefined4 __thiscall
SoundEngine_AdjustVoiceParams(void *this, int param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4,
            undefined4 param_5, undefined4 param_6, undefined4 param_7)
{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_EDI;
  undefined4 uVar4;
  undefined4 uVar5;

  uVar5 = 0;
  piVar1 = *(int **)((int)this + param_1 * 8 + 0xc);
  uVar3 = param_6;
  uVar4 = param_7;
  iVar2 = (**(code **)(*piVar1 + 0x2c))(piVar1, param_2, param_3, param_4, param_5, param_6, param_7, 0);
  if (iVar2 == -0x7787ff6a) {
    piVar1 = *(int **)((int)this + param_1 * 8 + 0xc);
    (**(code **)(*piVar1 + 0x50))(piVar1);
    piVar1 = *(int **)((int)this + param_1 * 8 + 0xc);
    iVar2 = (**(code **)(*piVar1 + 0x2c))(piVar1, uVar3, uVar4, uVar5, unaff_EDI, param_6, param_7, 0);
    if (iVar2 < 0) {
      uVar3 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c, 0x35c, 0xb3c1, iVar2);
      return uVar3;
    }
  }
  else if (iVar2 != 0) {
    uVar3 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c, 0x363, 0xb3c1, iVar2);
    return uVar3;
  }
  return 1;
}

// SoundEngine_RecoverFromBufferLoss @ 00435c80 size=539
void __fastcall SoundEngine_RecoverFromBufferLoss(int param_1)
{
  undefined4 *puVar1;
  int *piVar2;
  uint uVar3;
  FILE *pFVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  char *pcStack_18;
  byte local_14[4];
  undefined4 uStack_10;
  FILE *local_c;
  int iStack_8;
  int local_4;

  local_c = (FILE *)FUN_00438ff5(param_1 + 0x80, &DAT_00444578);
  if (local_c != (FILE *)0x0) {
    iVar6 = 0;
    if (0 < *(int *)(param_1 + 400)) {
      iVar8 = 0;
      do {
        piVar2 = *(int **)(*(int *)(param_1 + 0x10) + iVar8);
        if ((piVar2 != (int *)0x0) &&
           ((**(code **)(*piVar2 + 0x24))(piVar2, local_14), (local_14[0] & 2) != 0)) {
          piVar2 = *(int **)(*(int *)(param_1 + 0x10) + iVar8);
          (**(code **)(*piVar2 + 0x50))(piVar2);
          piVar2 = *(int **)(*(int *)(param_1 + 0x10) + iVar8);
          iVar5 = (**(code **)(*piVar2 + 0x2c))
                            (piVar2, 0, *(undefined4 *)(*(int *)(param_1 + 0x10) + iVar8 + 0xe),
                             &stack0xffffffe4, local_14, 0, 0, 2);
          pFVar4 = local_c;
          if (-1 < iVar5) {
            FUN_00438925((int *)local_c, *(int *)(*(int *)(param_1 + 0x10) + 0x1e + iVar8), 0);
            FUN_00438791(pcStack_18, *(uint *)(*(int *)(param_1 + 0x10) + 0xe + iVar8), 1, (int *)pFVar4);
            piVar2 = *(int **)(*(int *)(param_1 + 0x10) + iVar8);
            (**(code **)(*piVar2 + 0x4c))(piVar2, pcStack_18, uStack_10, 0, 0);
          }
        }
        iVar6 = iVar6 + 1;
        iVar8 = iVar8 + 0x28;
      } while (iVar6 < *(int *)(param_1 + 400));
    }
    iVar6 = 0;
    local_4 = 0;
    if (0 < *(int *)(param_1 + 0x18c)) {
      do {
        iVar8 = *(int *)(param_1 + 0xc);
        iVar7 = 0;
        iStack_8 = 0;
        iVar5 = iVar6;
        if (0 < *(int *)(iVar6 + 0x50 + iVar8)) {
          do {
            (**(code **)(**(int **)(iVar8 + iVar5) + 0x24))(*(int **)(iVar8 + iVar5), local_14);
            if ((local_14[0] & 2) != 0) {
              piVar2 = *(int **)(*(int *)(param_1 + 0xc) + iVar5);
              (**(code **)(*piVar2 + 0x50))(piVar2);
              iStack_8 = 1;
            }
            iVar8 = *(int *)(param_1 + 0xc);
            iVar7 = iVar7 + 1;
            iVar5 = iVar5 + 10;
          } while (iVar7 < *(int *)(iVar6 + 0x50 + iVar8));
          if (((iStack_8 != 0) &&
              (puVar1 = (undefined4 *)(iVar6 + *(int *)(param_1 + 0xc)),
              *(int *)(iVar6 + 0x58 + *(int *)(param_1 + 0xc)) != -1)) &&
             (piVar2 = (int *)*puVar1,
             iVar8 = (**(code **)(*piVar2 + 0x2c))
                               (piVar2, 0, puVar1[0x15], &pcStack_18, &uStack_10, 0, 0, 2),
             pFVar4 = local_c, -1 < iVar8)) {
            FUN_00438925((int *)local_c,
                         *(int *)(*(int *)(param_1 + 0x10) + 0x1e +
                                 *(int *)(iVar6 + 0x58 + *(int *)(param_1 + 0xc)) * 0x28), 0);
            uVar3 = *(uint *)(*(int *)(param_1 + 0x10) + 0xe +
                             *(int *)(iVar6 + 0x58 + *(int *)(param_1 + 0xc)) * 0x28);
            FUN_00438791(pcStack_18 + (*(int *)(iVar6 + *(int *)(param_1 + 0xc) + 0x54) - uVar3),
                         uVar3, 1, (int *)pFVar4);
            piVar2 = *(int **)(iVar6 + *(int *)(param_1 + 0xc));
            (**(code **)(*piVar2 + 0x4c))(piVar2, pcStack_18, uStack_10, 0, 0);
          }
        }
        local_4 = local_4 + 1;
        iVar6 = iVar6 + 100;
      } while (local_4 < *(int *)(param_1 + 0x18c));
    }
    FUN_004388a8(local_c);
  }
  return;
}

// SoundEngine_MixerThread @ 00435ea0 size=1823
void __fastcall SoundEngine_MixerThread(void *param_1)
{
  uint *puVar1;
  byte bVar2;
  int *piVar3;
  float fVar4;
  byte bVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined4 *puVar14;
  bool bVar15;
  longlong lVar16;
  undefined8 uVar17;
  int iStack_4c;
  int iStack_48;
  int iStack_40;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int *piStack_28;
  undefined4 uStack_24;
  byte abStack_20[4];
  int iStack_1c;
  uint uStack_18;
  int iStack_14;
  undefined8 uStack_10;
  longlong lStack_8;

  iVar12 = *(int *)((int)param_1 + 0x4e0);
  do {
    if (iVar12 != 0) {
      return;
    }
    iVar12 = *(int *)((int)param_1 + 0x4d8);
    while (iVar12 == 0) {
      WaitForSingleObject(*(HANDLE *)((int)param_1 + 0x4e8), 0xffffffff);
      if (*(int *)((int)param_1 + 0x4e0) != 0) {
        return;
      }
      iVar12 = *(int *)((int)param_1 + 0x4d8);
    }
    EnterCriticalSection((LPCRITICAL_SECTION)((int)param_1 + 0x4ec));
    iVar8 = *(int *)((int)param_1 + (*(int *)((int)param_1 + 0x4d4) + 0x24) * 0x18);
    uStack_18 = *(uint *)((int)param_1 + *(int *)((int)param_1 + 0x4d4) * 0x18 + 0x358);
    iStack_14 = *(int *)((int)param_1 + *(int *)((int)param_1 + 0x4d4) * 0x18 + 0x35c);
    iStack_1c = *(int *)((int)param_1 + *(int *)((int)param_1 + 0x4d4) * 0x18 + 0x350);
    iVar10 = iVar8 * 0x28;
    iVar12 = *(int *)((int)param_1 + 0x10) + iVar10;
    lVar16 = FUN_0042b660(DAT_0044ba00);
    lVar16 = lVar16 - CONCAT44(iStack_14, uStack_18);
    iVar7 = (int)((ulonglong)lVar16 >> 0x20);
    if ((iVar7 < *(int *)(iVar12 + 0x1a)) ||
       ((iVar7 <= *(int *)(iVar12 + 0x1a) && ((uint)lVar16 <= *(uint *)(iVar12 + 0x16))))) {
      iStack_4c = *(int *)(iVar12 + 0x12);
      if (iStack_4c == -1) {
        uStack_10 = FUN_0042b660(DAT_0044ba00);
        uStack_10 = uStack_10 + 1;
        bVar2 = *(byte *)(*(int *)((int)param_1 + 0x10) + 0x26 + iVar10);
        iStack_48 = 0;
        iStack_34 = -1;
        iStack_40 = -1;
        if (*(int *)((int)param_1 + 0x18c) < 1) {
LAB_004360d2:
          iStack_4c = iStack_34;
          if (iStack_34 == -1) goto LAB_00436529;
        }
        else {
          iStack_2c = *(int *)(*(int *)((int)param_1 + 0x10) + 0xe + iVar10);
          do {
            piStack_28 = (int *)(*(int *)((int)param_1 + 0xc) + iStack_48 * 100);
            lVar16 = uStack_10;
            if ((iStack_2c <= piStack_28[0x15]) &&
               (*(int *)(*(int *)((int)param_1 + 0x10) + 10 + iVar10) <= piStack_28[0x14])) {
              iVar12 = piStack_28[0x16];
              if (iVar12 == -1) {
                bVar5 = 0;
              }
              else {
                bVar5 = *(byte *)(*(int *)((int)param_1 + 0x10) + 0x26 + iVar12 * 0x28);
              }
              if (bVar5 < bVar2) {
                iStack_34 = iStack_48;
                bVar2 = bVar5;
              }
              bVar15 = false;
              if (iVar12 != -1) {
                iVar7 = 0;
                if (0 < *(int *)((int)param_1 + 0x188)) {
                  iVar11 = 0;
                  do {
                    if (bVar15) goto LAB_004360b0;
                    bVar15 = *(int *)(*(int *)((int)param_1 + 8) + 4 + iVar11) == iVar12;
                    iVar7 = iVar7 + 1;
                    iVar11 = iVar11 + 0x18;
                  } while (iVar7 < *(int *)((int)param_1 + 0x188));
                  if (bVar15) goto LAB_004360b0;
                }
              }
              if (iStack_40 == -1) {
                iStack_40 = piStack_28[0x15];
              }
              if (piStack_28[0x15] == iStack_40) {
                if ((piStack_28[0x18] <= uStack_10._4_4_) &&
                   ((piStack_28[0x18] < uStack_10._4_4_ ||
                    ((uint)piStack_28[0x17] < (uint)uStack_10)))) {
                  iStack_4c = iStack_48;
                  lVar16 = *(longlong *)(piStack_28 + 0x17);
                }
              }
              else {
                iStack_48 = *(int *)((int)param_1 + 0x18c);
              }
            }
LAB_004360b0:
            uStack_10 = lVar16;
            iStack_48 = iStack_48 + 1;
          } while (iStack_48 < *(int *)((int)param_1 + 0x18c));
          if (iStack_4c == -1) goto