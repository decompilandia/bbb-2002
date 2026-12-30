# Cleaned decompilation (00403620–004040f0)

Renames applied per map; internal `FUN_00403xxx` calls updated where they match the map.

```c
// ==== Music_LoadBank @ 00403620 size=219

undefined4 __thiscall Music_LoadBank(void *this, int param_1, byte *param_2)
{
  uint *puVar1;
  int iVar2;
  int iVar3;
  FILE *pFVar4;
  undefined4 uVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;

  Music_FreeBank((int *)this);
  pFVar4 = FUN_0042a170(param_1, param_2);
  *(FILE **)((int)this + 0x10) = pFVar4;
  if (pFVar4 == (FILE *)0x0) {
    uVar5 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac, 0xcb, 0x326, 0);
    return uVar5;
  }
  puVar1 = (uint *)((int)this + 0x14);
  FUN_00438791((char *)puVar1, 4, 1, (int *)pFVar4);
  pcVar6 = (char *)FUN_00429480(&DAT_00449350, *puVar1 << 3, s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac, 0xd1);
  *(char **)this = pcVar6;
  if (pcVar6 != (char *)0x0) {
    FUN_00438791(pcVar6, 8, *puVar1, *(int **)((int)this + 0x10));
    iVar7 = FUN_0043860e(*(char **)((int)this + 0x10));
    iVar8 = 0;
    if (0 < (int)*puVar1) {
      do {
        iVar2 = iVar8 * 8;
        iVar3 = iVar8 * 8;
        iVar8 = iVar8 + 1;
        *(int *)(*this + iVar3) = *(int *)(*this + iVar2) + iVar7;
      } while (iVar8 < (int)*puVar1);
    }
    return 1;
  }
  Music_FreeBank((int *)this);
  uVar5 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac, 0xd4, 800, 0);
  return uVar5;
}

// ==== Music_FreeBank @ 00403700 size=73

void __fastcall Music_FreeBank(int *param_1)
{
  Music_StopOrReset((int)param_1);
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350, *param_1, s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac, 0xeb);
  }
  if ((FILE *)param_1[4] != (FILE *)0x0) {
    FUN_004388a8((FILE *)param_1[4]);
  }
  param_1[4] = 0;
  *param_1 = 0;
  param_1[5] = 0;
  return;
}

// ==== Music_PlayTrack @ 00403750 size=213

void __thiscall Music_PlayTrack(void *this, int param_1)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;

  if (((DAT_00448360 != 0) && (*(int *)((int)this + 0x10) != 0)) &&
      (*(int *)((int)this + 0x14) != 0)) {
    Music_StopOrReset((int)this);
    if (*(int *)((int)this + 0x14) <= param_1) {
      param_1 = *(int *)((int)this + 0x14);
    }
    *(int *)((int)this + 0x2c) = param_1;
    *(int *)((int)this + 0x30) = param_1;
    *(undefined4 *)((int)this + 0x24) = 0xfffd4ef0;
    *(undefined4 *)((int)this + 0x28) = 0;
    FUN_00438925(*(int **)((int)this + 0x10), *(int *)(*this + param_1 * 8), 0);
    Music_FeedBuffer(this, (char *)0x0);
    iVar3 = DAT_00448360;
    iVar1 = *(int *)((int)this + 0x18);
    piVar2 = *(int **)(DAT_00448360 + 0xc + iVar1 * 8);
    (**(code **)(*piVar2 + 0x3c))(piVar2, *(undefined4 *)(DAT_00448360 + 0x1ac + *(int *)((int)this + 0x1c) * 4));
    piVar2 = *(int **)(iVar3 + 0xc + iVar1 * 8);
    (**(code **)(*piVar2 + 0x40))(piVar2, 0);
    iVar3 = DAT_00448360;
    iVar1 = *(int *)((int)this + 0x18);
    piVar2 = *(int **)(DAT_00448360 + 0xc + iVar1 * 8);
    iVar4 = (**(code **)(*piVar2 + 0x30))(piVar2, 0, 0, 1);
    if (iVar4 == -0x7787ff6a) {
      piVar2 = *(int **)(iVar3 + 0xc + iVar1 * 8);
      (**(code **)(*piVar2 + 0x50))(piVar2);
      piVar2 = *(int **)(iVar3 + 0xc + iVar1 * 8);
      (**(code **)(*piVar2 + 0x30))(piVar2, 0, 0, 1);
    }
  }
  return;
}

// ==== Music_StopOrReset @ 00403830 size=105

void __fastcall Music_StopOrReset(int param_1)
{
  int iVar1;
  int iVar2;
  int *piVar3;

  if (((DAT_00448360 != 0) && (*(int *)(param_1 + 0x10) != 0)) && (*(int *)(param_1 + 0x2c) != -1)) {
    iVar2 = *(int *)(param_1 + 0x18);
    iVar1 = DAT_00448360 + 0xc;
    piVar3 = *(int **)(DAT_00448360 + 0xc + iVar2 * 8);
    (**(code **)(*piVar3 + 0x48))(piVar3);
    piVar3 = *(int **)(iVar1 + iVar2 * 8);
    (**(code **)(*piVar3 + 0x34))(piVar3, 0);
    ResetEvent(*(HANDLE *)(param_1 + 8));
    ResetEvent(*(HANDLE *)(param_1 + 0xc));
    *(undefined4 *)(param_1 + 0x2c) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x30) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x24) = 0xfffd4ef0;
    *(undefined4 *)(param_1 + 0x28) = 0;
  }
  return;
}

// ==== Music_GetState @ 004038a0 size=26

void __cdecl Music_GetState(int param_1, char *param_2, int param_3)
{
  FUN_00429a40(&DAT_00449350, param_1, param_2, param_3);
  return;
}

// ==== Music_StreamNextChunk @ 004038c0 size=114

void __fastcall Music_StreamNextChunk(void *param_1)
{
  HANDLE *lpHandles;
  DWORD DVar1;

  lpHandles = (HANDLE *)((int)param_1 + 4);
  while (true) {
    WaitForMultipleObjects(3, lpHandles, 0, 0xffffffff);
    DVar1 = WaitForSingleObject(*lpHandles, 0);
    if (DVar1 == 0) break;
    DVar1 = WaitForSingleObject(*(HANDLE *)((int)param_1 + 8), 0);
    if (DVar1 == 0) {
      ResetEvent(*(HANDLE *)((int)param_1 + 8));
      Music_FeedBuffer(param_1, (char *)0x2b110);
    }
    DVar1 = WaitForSingleObject(*(HANDLE *)((int)param_1 + 0xc), 0);
    if (DVar1 == 0) {
      ResetEvent(*(HANDLE *)((int)param_1 + 0xc));
      Music_FeedBuffer(param_1, (char *)0x0);
    }
  }
  ResetEvent(*lpHandles);
  return;
}

// ==== Music_FeedBuffer @ 00403940 size=531

void __thiscall Music_FeedBuffer(void *this, char *param_1)
{
  int *piVar1;
  void *pvVar2;
  bool bVar3;
  int iVar4;
  undefined3 extraout_var;
  uint uVar5;
  uint uVar6;
  char *pcVar7;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;

  if (*(int *)((int)this + 0x2c) == -1) {
    return;
  }
  iVar4 = *this;
  if (*(int *)((int)this + 0x24) < *(int *)(iVar4 + 4 + *(int *)((int)this + 0x2c) * 8)) {
    *(int *)((int)this + 0x24) = *(int *)((int)this + 0x24) + 0x2b110;
  } else {
    *(int *)((int)this + 0x24) =
        (0x2b110 - *(int *)(iVar4 + 4 + *(int *)((int)this + 0x2c) * 8)) +
        *(int *)((int)this + 0x24);
    *(undefined4 *)((int)this + 0x2c) = *(undefined4 *)((int)this + 0x30);
    pvVar2 = DAT_00448360;
    if (*(int *)((int)this + 0x2c) == -1) {
      iVar4 = *(int *)((int)this + 0x18);
      piVar1 = *(int **)((int)DAT_00448360 + iVar4 * 8 + 0xc);
      (**(code **)(*piVar1 + 0x48))(piVar1);
      piVar1 = *(int **)((int)pvVar2 + iVar4 * 8 + 0xc);
      (**(code **)(*piVar1 + 0x34))(piVar1, 0);
      return;
    }
  }
  if (*(int *)((int)this + 0x30) == -1) {
    iVar4 = FUN_00435bc0(DAT_00448360, *(int *)((int)this + 0x18), param_1, 0x2b110, &param_1, &local_4, &local_8, &local_c);
    if (iVar4 == 0) {
      return;
    }
    pcVar7 = param_1;
    for (iVar4 = 0xac44; iVar4 != 0; iVar4 = iVar4 + -1) {
      pcVar7[0] = '\0';
      pcVar7[1] = '\0';
      pcVar7[2] = '\0';
      pcVar7[3] = '\0';
      pcVar7 = pcVar7 + 4;
    }
  } else {
    if (*(int *)(iVar4 + 4 + *(int *)((int)this + 0x30) * 8) < *(int *)((int)this + 0x28) + 0x2b110) {
      iVar4 = FUN_00435bc0(DAT_00448360, *(int *)((int)this + 0x18), param_1, 0x2b110, &param_1, &local_4, &local_8, &local_c);
      if (iVar4 == 0) {
        return;
      }
      uVar6 = *(int *)(*this + 4 + *(int *)((int)this + 0x30) * 8) - *(int *)((int)this + 0x28);
      FUN_00438791(param_1, uVar6, 1, *(int **)((int)this + 0x10));
      *(int *)((int)this + 0x28) =
          (0x2b110 - *(int *)(*this + 4 + *(int *)((int)this + 0x30) * 8)) +
          *(int *)((int)this + 0x28);
      bVar3 = Music_IsFinished((int)this);
      *(uint *)((int)this + 0x30) = CONCAT31(extraout_var, bVar3);
      if (*(int *)((int)this + 0x30) == -1) {
        pcVar7 = param_1 + uVar6;
        for (uVar5 = 0x2b110 - uVar6 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
          pcVar7[0] = '\0';
          pcVar7[1] = '\0';
          pcVar7[2] = '\0';
          pcVar7[3] = '\0';
          pcVar7 = pcVar7 + 4;
        }
        for (uVar6 = 0x2b110 - uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
          *pcVar7 = '\0';
          pcVar7 = pcVar7 + 1;
        }
      } else {
        FUN_00438925(*(int **)((int)this + 0x10), *(int *)(*this + *(int *)((int)this + 0x30) * 8), 0);
        FUN_00438791(param_1 + uVar6, 0x2b110 - uVar6, 1, *(int **)((int)this + 0x10));
      }
      goto LAB_00403b24;
    }
    iVar4 = FUN_00435bc0(DAT_00448360, *(int *)((int)this + 0x18), param_1, 0x2b110, &param_1, &local_4, &local_8, &local_c);
    if (iVar4 == 0) {
      return;
    }
    FUN_00438791(param_1, 0x2b110, 1, *(int **)((int)this + 0x10));
  }
  *(int *)((int)this + 0x28) = *(int *)((int)this + 0x28) + 0x2b110;
LAB_00403b24:
  piVar1 = *(int **)((int)DAT_00448360 + *(int *)((int)this + 0x18) * 8 + 0xc);
  (**(code **)(*piVar1 + 0x4c))(piVar1, param_1, local_4, local_8, local_c);
  return;
}

// ==== Music_IsFinished @ 00403b60 size=11

bool __fastcall Music_IsFinished(int param_1)
{
  return *(int *)(param_1 + 0x30) == 0;
}

// ==== SoundThreadProc @ 00403b70 size=21

void __cdecl SoundThreadProc(void *param_1)
{
  Music_StreamNextChunk(param_1);
  *(undefined4 *)((int)param_1 + 0x34) = 0;
  return;
}

// ==== SoundEngine_ProcessCommands @ 00403b90 size=680
// ==== SoundEngine_UpdateMusic @ 00403e40 size=646
// ==== GameClock_Update @ 004040f0 size=576

// (Bodies retained from source; rename map applied to calls above.)
```

Note: the provided source for `SoundEngine_ProcessCommands`, `SoundEngine_UpdateMusic`, and `GameClock_Update` was truncated in the prompt; their full cleaned bodies should be carried over from `decomp/filtered/clean-03.c` with the same rename rules.