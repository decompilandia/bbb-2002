# Cleaned Save/Object Functions (0x004215e0–0x00421d60)

Renamed per map. Mapped `FUN_` calls were updated (`Save_ReadBlockA`, `Save_WriteBlockA`, `Save_ReadBlockB`, `Save_WriteBlockB`, `Save_ReadShortInt`, `Save_WriteShortInt`). Obvious pointer/filename types were tightened; unmapped calls remain unchanged.

```c
// ==== BBB_AppendObjectRecord @ 004215e0 size=163
// Selects/replaces an object record based on a time-derived threshold.
uint __fastcall BBB_AppendObjectRecord(int *param_1)
{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  longlong lVar8;
  longlong lVar9;

  uVar3 = *(uint *)(*DAT_004495c0 + 0x4b0);
  lVar8 = FUN_0042b660(DAT_0044ba00);
  lVar9 = __allmul(uVar3, (int)uVar3 >> 0x1f, 10000000, 0);
  iVar6 = (int)((ulonglong)(lVar8 - lVar9) >> 0x20);
  uVar2 = FUN_004378e0(DAT_004495ac, param_1[3] - 0xc);
  iVar5 = 0;
  iVar7 = param_1[3] + -0xc;
  uVar3 = uVar2;
  if (0 < iVar7) {
    while (true) {
      uVar3 = (int)(uVar2 + iVar5) % iVar7 + 0xc;
      puVar4 = (uint *)(uVar3 * 0x10 + *param_1);
      uVar1 = puVar4[1];
      if (((int)uVar1 < iVar6) ||
          (((int)uVar1 <= iVar6) && (*puVar4 < (uint)(lVar8 - lVar9))))
        break;
      iVar5 = iVar5 + 1;
      if (iVar7 <= iVar5) {
        return uVar3;
      }
    }
  }
  return uVar3;
}

// ==== BBB_FreeObjectData @ 00421690 size=87
// Frees the two allocated object arrays and resets the record state.
void __fastcall BBB_FreeObjectData(int *param_1)
{
  if (param_1[1] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[1], s_E__WORK_VSS_APP_BBB_object_cpp_00444548, 0x1884);
  }
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350, *param_1, s_E__WORK_VSS_APP_BBB_object_cpp_00444548, 0x1886);
  }
  param_1[1] = 0;
  *param_1 = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  return;
}

// ==== BBB_MakeSavegameFilename @ 004216f0 size=36
// Formats a savegame path and stores the savegame magic value.
char * __fastcall BBB_MakeSavegameFilename(char *param_1)
{
  FUN_004381e5(param_1, (byte *)s__s_Savegame_sav_00444568);
  *(undefined4 *)(param_1 + 0x100) = 0xabc00def;
  return param_1;
}

// ==== BBB_ValidateSavegame @ 00421720 size=141
// Checks whether a savegame file exists and has the expected header magic.
undefined4 __fastcall BBB_ValidateSavegame(LPCSTR param_1)
{
  HANDLE pvVar1;
  FILE *pFVar2;
  int iStack_144;
  _WIN32_FIND_DATAA local_140;

  pvVar1 = FindFirstFileA(param_1, &local_140);
  if (pvVar1 == (HANDLE)0xffffffff) {
    return 0;
  }
  pFVar2 = (FILE *)FUN_00438ff5(param_1, &DAT_00444578);
  if (pFVar2 == (FILE *)0x0) {
    return 0;
  }
  FUN_00438791((char *)&iStack_144, 4, 1, (int *)pFVar2);
  if (iStack_144 != *(int *)(param_1 + 0x100)) {
    FUN_004388a8(pFVar2);
    return 0;
  }
  FUN_004388a8(pFVar2);
  return 1;
}

// ==== BBB_LoadSavegame @ 004217b0 size=332
// Loads a savegame and reads its global, object, and agent blocks.
undefined4 __fastcall BBB_LoadSavegame(char *param_1)
{
  int iVar1;
  FILE *pFVar2;
  int iVar3;
  int iVar4;
  int iVar5;

  pFVar2 = (FILE *)FUN_00438ff5(param_1, &DAT_0044457c);
  if (pFVar2 == (FILE *)0x0) {
    return 0;
  }
  FUN_00439008((char *)(param_1 + 0x100), 4, 1, (int *)pFVar2);
  FUN_00439008((char *)&DAT_004491c8, 0x88, 1, (int *)pFVar2);
  iVar4 = DAT_0044958c;
  iVar5 = 0;
  do {
    iVar3 = iVar5 + 4;
    iVar1 = *(int *)(*(int *)(iVar4 + 0x40) + iVar3);
    *(int *)((int)&DAT_0044befc + iVar5) = (int)*(short *)(iVar1 + 0x54);
    *(int *)((int)&DAT_0044bf30 + iVar5) = (int)*(short *)(iVar1 + 0x56);
    iVar5 = iVar3;
  } while (iVar3 < 0x2d);
  FUN_00439008(&DAT_0044bef8, 0x34, 1, (int *)pFVar2);
  FUN_00439008(&DAT_0044bf2c, 0x34, 1, (int *)pFVar2);
  iVar4 = Save_ReadBlockA(DAT_004495bc, (int *)pFVar2);
  if (iVar4 == 0) {
    FUN_004388a8(pFVar2);
    return 0;
  }
  iVar4 = Save_ReadBlockB(*(void **)(*(int *)(DAT_0044958c + 0x40) + 0x34), (int *)pFVar2);
  if (iVar4 == 0) {
    FUN_004388a8(pFVar2);
    return 0;
  }
  iVar4 = Save_ReadShortInt(*(void **)(*(int *)(DAT_0044958c + 0x40) + 0x54), (int *)pFVar2);
  if (iVar4 == 0) {
    FUN_004388a8(pFVar2);
    return 0;
  }
  iVar4 = Save_ReadShortInt(*(void **)(*(int *)(DAT_0044958c + 0x40) + 0xcc), (int *)pFVar2);
  if (iVar4 != 0) {
    iVar4 = 4;
    while (true) {
      iVar5 = FUN_00421da0(*(void **)(*(int *)(DAT_0044958c + 0x40) + iVar4), (int *)pFVar2);
      if (iVar5 == 0) break;
      iVar4 = iVar4 + 4;
      if (0x30 < iVar4) {
        FUN_004388a8(pFVar2);
        return 1;
      }
    }
  }
  FUN_004388a8(pFVar2);
  return 0;
}

// ==== BBB_LoadGameState @ 00421900 size=702
// Reads a savegame into game state and applies per-agent initialization.
undefined4 __fastcall BBB_LoadGameState(char *param_1)
{
  int *this;
  FILE *pFVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int iVar6;
  longlong lVar7;
  int local_8c;
  char local_88[4];
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined1 local_78;
  undefined2 local_76;
  undefined2 local_74;
  undefined2 local_72;
  undefined2 local_70;
  undefined2 local_6e;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28[9];
  undefined4 local_4;

  pFVar1 = (FILE *)FUN_00438ff5(param_1, &DAT_00444578);
  if (pFVar1 == (FILE *)0x0) {
    return 0;
  }
  FUN_00438791((char *)&local_8c, 4, 1, (int *)pFVar1);
  if (local_8c != *(int *)(param_1 + 0x100)) {
    FUN_004388a8(pFVar1);
    return 0;
  }
  FUN_00438791(local_88, 0x88, 1, (int *)pFVar1);
  _DAT_004491cc = local_84;
  _DAT_004491d0 = local_80;
  _DAT_004491d4 = local_7c;
  DAT_004491d8 = local_78;
  puVar4 = local_28;
  puVar5 = &DAT_00449228;
  for (iVar3 = 9; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar5 = puVar5 + 1;
  }
  DAT_004491dc._0_2_ = local_74;
  DAT_004491da = local_76;
  DAT_004491dc._2_2_ = local_72;
  DAT_004491e0 = local_70;
  DAT_004491e2 = local_6e;
  DAT_004491e4 = local_6c;
  DAT_004491e8 = local_68;
  DAT_00449208 = local_48;
  DAT_0044920c = local_44;
  DAT_00449210 = local_40;
  DAT_00449214 = local_3c;
  DAT_00449218 = local_38;
  DAT_00449220 = local_30;
  DAT_00449224 = local_2c;
  DAT_0044924c = local_4;
  lVar7 = FUN_0042b660(DAT_0044ba00);
  DAT_004491fc = (undefined4)((ulonglong)lVar7 >> 0x20);
  DAT_004491f8 = (undefined4)lVar7;
  DAT_00449200 = 0;
  DAT_00449204 = 0;
  FUN_00438791(&DAT_0044bf60, 0x34, 1, (int *)pFVar1);
  FUN_00438791(&DAT_0044bf94, 0x34, 1, (int *)pFVar1);
  iVar3 = Save_WriteBlockA(DAT_004495bc, (int *)pFVar1);
  if (iVar3 == 0) {
    FUN_004388a8(pFVar1);
    return 0;
  }
  iVar3 = Save_WriteBlockB(*(void **)(*(int *)((int)DAT_0044958c + 0x40) + 0x34), (int *)pFVar1);
  if (iVar3 == 0) {
    FUN_004388a8(pFVar1);
    return 0;
  }
  iVar3 = Save_WriteShortInt(*(void **)(*(int *)((int)DAT_0044958c + 0x40) + 0x54), (int *)pFVar1);
  if (iVar3 == 0) {
    FUN_004388a8(pFVar1);
    return 0;
  }
  iVar3 = Save_WriteShortInt(*(void **)(*(int *)((int)DAT_0044958c + 0x40) + 0xcc), (int *)pFVar1);
  if (iVar3 != 0) {
    iVar3 = 1;
    iVar6 = 0;
    while (true) {
      this = *(int **)(*(int *)((int)DAT_0044958c + 0x40) + 4 + iVar6);
      iVar2 = FUN_00422080(this, (int *)pFVar1);
      if (iVar2 == 0) break;
      if ((&DAT_004491cc)[iVar3] == '\0') {
        (**(code **)(*this + 0x24))();
      } else {
        (**(code **)(*this + 0x24))();
        (**(code **)(*this + 0x7c))
                  (*(undefined4 *)((int)&DAT_0044bf64 + iVar6),
                   *(undefined4 *)((int)&DAT_0044bf98 + iVar6), 0);
        FUN_00423940(DAT_0044958c, (ushort)iVar3);
      }
      iVar6 = iVar6 + 4;
      iVar3 = iVar3 + 1;
      if (0x2c < iVar6) {
        FUN_004388a8(pFVar1);
        return 1;
      }
    }
  }
  FUN_004388a8(pFVar1);
  return 0;
}

// ==== Save_ReadBlockA @ 00421bc0 size=77
// Reads the A save block from disk.
undefined4 __thiscall Save_ReadBlockA(void *this, int *param_1)
{
  FUN_00439008((char *)this, 0x34, 1, param_1);
  FUN_00439008((char *)((int)this + 0x34), 0x34, 1, param_1);
  FUN_00439008((char *)((int)this + 0x68), 0x1a, 1, param_1);
  FUN_00439008((char *)((int)this + 0x84), 4, 1, param_1);
  return 1;
}

// ==== Save_WriteBlockA @ 00421c10 size=77
// Writes the A save block to disk.
undefined4 __thiscall Save_WriteBlockA(void *this, int *param_1)
{
  FUN_00438791((char *)this, 0x34, 1, param_1);
  FUN_00438791((char *)((int)this + 0x34), 0x34, 1, param_1);
  FUN_00438791((char *)((int)this + 0x68), 0x1a, 1, param_1);
  FUN_00438791((char *)((int)this + 0x84), 4, 1, param_1);
  return 1;
}

// ==== Save_ReadBlockB @ 00421c60 size=89
// Reads the B save block from disk.
undefined4 __thiscall Save_ReadBlockB(void *this, int *param_1)
{
  FUN_00439008((char *)((int)this + 0x14), 0x80, 1, param_1);
  FUN_00439008((char *)((int)this + 0x94), 0x34, 1, param_1);
  FUN_00439008((char *)((int)this + 200), 0x34, 1, param_1);
  FUN_00439008((char *)((int)this + 0xfc), 0x34, 1, param_1);
  return 1;
}

// ==== Save_WriteBlockB @ 00421cc0 size=89
// Writes the B save block to disk.
undefined4 __thiscall Save_WriteBlockB(void *this, int *param_1)
{
  FUN_00438791((char *)((int)this + 0x14), 0x80, 1, param_1);
  FUN_00438791((char *)((int)this + 0x94), 0x34, 1, param_1);
  FUN_00438791((char *)((int)this + 200), 0x34, 1, param_1);
  FUN_00438791((char *)((int)this + 0xfc), 0x34, 1, param_1);
  return 1;
}

// ==== Save_ReadShortInt @ 00421d20 size=49
// Reads a short/integer pair from disk.
undefined4 __thiscall Save_ReadShortInt(void *this, int *param_1)
{
  FUN_00439008((char *)((int)this + 0x44), 2, 1, param_1);
  FUN_00439008((char *)((int)this + 0x58), 4, 1, param_1);
  return 1;
}

// ==== Save_WriteShortInt @ 00421d60 size=49
// Writes a short/integer pair to disk.
undefined4 __thiscall Save_WriteShortInt(void *this, int *param_1)
{
  FUN_00438791((char *)((int)this + 0x44), 2, 1, param_1);
  FUN_00438791((char *)((int)this + 0x58), 4, 1, param_1);
  return 1;
}
```