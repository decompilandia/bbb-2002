# BBB 2002 Decompilation: Function Renaming Cleanup

Map applied: `00402f20=UnknownHelper00402f20, 00403030=UnknownHelper00403030, 004030a0=UnknownHelper004030a0, 00403100=UnknownHelper00403100, 00403160=UnknownHelper00403160, 004031e0=ZeroAIState, 00403210=SoundEngine_InitState, 00403240=SoundEngine_Init, 00403460=SoundEngine_Shutdown, 00403530=Sound_SetVolume, 004035b0=Sound_Play, 00403600=Sound_Stop`

All `FUN_` calls renamed to mapped names where present. Types preserved faithfully with obvious fixes.

---

## UnknownHelper00402f20 @ 0x00402f20

```c
// ==== UnknownHelper00402f20 @ 00402f20 size=262
// Collects candidate action slots and appends one selected result.
void UnknownHelper00402f20(void *param_1,int *param_2,int param_3)
{
  short sVar1;
  void *this;
  int *piVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  ushort *puVar6;
  
  this = param_1;
  if (*(int *)((int)param_1 + 0x1fc) < 0xc3501) {
    iVar5 = 1;
    uVar4 = 0;
    if (1 < *(int *)(DAT_0044958c + 0x38)) {
      puVar6 = &DAT_004482e0;
      do {
        iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + iVar5 * 4);
        if ((iVar3 != 0) &&
           ((((((sVar1 = *(short *)(iVar3 + 8), sVar1 == 0x22 || (sVar1 == 0x23)) || (sVar1 == 0x17)
               ) || (((sVar1 == 0x1b || (sVar1 == 0x1c)) ||
                     ((sVar1 == 0x1d || ((sVar1 == 0x1e || (sVar1 == 0x1f)))))))) || (sVar1 == 0x20)
             ) || ((sVar1 == 0x34 || (sVar1 == 0x35)))))) {
          iVar3 = FUN_004202a0(this,(ushort)iVar5,(char *)&param_1);
          if ((iVar3 != 0) &&
             ((((((uint)param_1 & 0x100) != 0 && (((uint)param_1 & 0x400) != 0)) &&
               (((uint)param_1 & 0x1000) != 0)) &&
              ((((uint)param_1 & 0x200) != 0 && (((uint)param_1 & 0x800) != 0)))))) {
            *puVar6 = (ushort)iVar5;
            uVar4 = uVar4 + 1;
            puVar6 = puVar6 + 1;
          }
        }
        iVar3 = param_3;
        piVar2 = param_2;
        iVar5 = iVar5 + 1;
      } while (iVar5 < *(int *)(DAT_0044958c + 0x38));
      if (0 < (int)uVar4) {
        *(undefined1 *)(param_3 + *param_2 * 5) = 0x28;
        uVar4 = FUN_004378e0(DAT_004495ac,uVar4);
        *(undefined2 *)(*piVar2 * 5 + 3 + iVar3) = (&DAT_004482e0)[uVar4];
        *piVar2 = *piVar2 + 1;
      }
    }
  }
  return;
}
```

---

## UnknownHelper00403030 @ 0x00403030

```c
// ==== UnknownHelper00403030 @ 00403030 size=112
// Tests slot 0x15 and appends it, falling back to another helper.
void UnknownHelper00403030(void *param_1,int *param_2,int param_3)
{
  void *pvVar1;
  int iVar2;
  
  pvVar1 = param_1;
  iVar2 = FUN_004202a0(param_1,0x15,(char *)&param_1);
  if ((((iVar2 != 0) && (((uint)param_1 & 0x100) != 0)) && (((uint)param_1 & 0x400) != 0)) &&
     (((((uint)param_1 & 0x1000) != 0 && (((uint)param_1 & 0x200) != 0)) &&
      (((uint)param_1 & 0x800) != 0)))) {
    *(undefined1 *)(param_3 + *param_2 * 5) = 0x1e;
    *(undefined2 *)(*param_2 * 5 + 3 + param_3) = 0x15;
    *param_2 = *param_2 + 1;
  }
  if (*param_2 == 0) {
    FUN_00402b10(pvVar1,param_2,param_3);
  }
  return;
}
```

---

## UnknownHelper004030a0 @ 0x004030a0

```c
// ==== UnknownHelper004030a0 @ 004030a0 size=93
// Tests slot 0x33 and appends it when all required flags are set.
void UnknownHelper004030a0(void *param_1,int *param_2,int param_3)
{
  int iVar1;
  
  iVar1 = FUN_004202a0(param_1,0x33,(char *)&param_1);
  if ((((iVar1 != 0) && ((char)param_1 == '\x1e')) && (((uint)param_1 & 0x100) != 0)) &&
     (((((uint)param_1 & 0x400) != 0 && (((uint)param_1 & 0x1000) != 0)) &&
      ((((uint)param_1 & 0x200) != 0 && (((uint)param_1 & 0x800) != 0)))))) {
    *(undefined1 *)(param_3 + *param_2 * 5) = 0x1e;
    *(undefined2 *)(*param_2 * 5 + 3 + param_3) = 0x33;
    *param_2 = *param_2 + 1;
  }
  return;
}
```

---

## UnknownHelper00403100 @ 0x00403100

```c
// ==== UnknownHelper00403100 @ 00403100 size=89
// Tests slot 0x39 and appends it when all required flags are set.
void UnknownHelper00403100(void *param_1,int *param_2,int param_3)
{
  int iVar1;
  
  iVar1 = FUN_004202a0(param_1,0x39,(char *)&param_1);
  if ((((iVar1 != 0) && (((uint)param_1 & 0x100) != 0)) && (((uint)param_1 & 0x400) != 0)) &&
     (((((uint)param_1 & 0x1000) != 0 && (((uint)param_1 & 0x200) != 0)) &&
      (((uint)param_1 & 0x800) != 0)))) {
    *(undefined1 *)(param_3 + *param_2 * 5) = 0x1c;
    *(undefined2 *)(*param_2 * 5 + 3 + param_3) = 0x39;
    *param_2 = *param_2 + 1;
  }
  return;
}
```

---

## UnknownHelper00403160 @ 0x00403160

```c
// ==== UnknownHelper00403160 @ 00403160 size=114
// Chooses a randomized slot and appends it when all required flags are set.
void UnknownHelper00403160(void *param_1,int *param_2,int param_3)
{
  uint uVar1;
  int iVar2;
  ushort uVar3;
  ushort local_2;
  
  uVar1 = FUN_004378e0(DAT_004495ac,100);
  uVar3 = (-(ushort)(uVar1 < 0x32) & 0xfffc) + 0x3c;
  iVar2 = FUN_004202a0(param_1,uVar3,(char *)&local_2);
  if ((((iVar2 != 0) && ((local_2 & 0x100) != 0)) && ((local_2 & 0x400) != 0)) &&
     ((((local_2 & 0x1000) != 0 && ((local_2 & 0x200) != 0)) && ((local_2 & 0x800) != 0)))) {
    *(undefined1 *)(param_3 + *param_2 * 5) = 0x26;
    *(ushort *)(*param_2 * 5 + 3 + param_3) = uVar3;
    *param_2 = *param_2 + 1;
  }
  return;
}
```

---

## ZeroAIState @ 0x004031e0

```c
// ==== ZeroAIState @ 004031e0 size=42
// Clears three 13-dword blocks and a trailing state field.
void __fastcall ZeroAIState(undefined4 *param_1)
{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_1;
  for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0xd;
  for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x1a;
  for (iVar1 = 0xd; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0x21] = 0;
  return;
}
```

---

## SoundEngine_InitState @ 0x00403210

```c
// ==== SoundEngine_InitState @ 00403210 size=48
// Initializes a sound engine state block and global flag.
void __fastcall SoundEngine_InitState(undefined4 *param_1)
{
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[0xd] = 0;
  *param_1 = 0;
  DAT_00448360 = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0x4b;
  param_1[8] = 100;
  return;
}
```

---

## SoundEngine_Init @ 0x00403240

```c
// ==== SoundEngine_Init @ 00403240 size=531
// Initializes sound/music engines, events, thread, and mixer state.
void __fastcall SoundEngine_Init(int *param_1)
{
  undefined4 *puVar1;
  int iVar2;
  HANDLE pvVar3;
  int *piVar4;
  void *pvStack_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_004408f4;
  pvStack_c = ExceptionList;
  ExceptionList = &pvStack_c;
  SoundEngine_Shutdown(param_1);
  puVar1 = FUN_00429480(&DAT_00449350,0x508,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0x2e);
  local_4 = 0;
  if (puVar1 == (undefined4 *)0x0) {
    DAT_00448360 = (int *)0x0;
  }
  else {
    DAT_00448360 = FUN_00434400(puVar1);
  }
  local_4 = 0xffffffff;
  if (DAT_00448360 == (int *)0x0) {
    FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0x30,800,0);
    SoundEngine_Shutdown(param_1);
  }
  iVar2 = FUN_00434480(DAT_00448360);
  if (iVar2 == 0) {
    FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0x37,0x325,0);
    SoundEngine_Shutdown(param_1);
  }
  FUN_004381e5(&DAT_00448364,(byte *)s__s_BBBSOUND_DAT_0044409c);
  iVar2 = FUN_00434700(DAT_00448360,&DAT_00448364,(byte *)s__SOUND__00444094);
  if (iVar2 == 0) {
    FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0x3f,0x321,0);
    SoundEngine_Shutdown(param_1);
  }
  piVar4 = param_1 + 1;
  iVar2 = 3;
  do {
    pvVar3 = CreateEventA((LPSECURITY_ATTRIBUTES)0x0,1,0,(LPCSTR)0x0);
    *piVar4 = (int)pvVar3;
    if (pvVar3 == (HANDLE)0x0) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0x48,0x322,0);
      SoundEngine_Shutdown(param_1);
    }
    piVar4 = piVar4 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  pvVar3 = FUN_0043809c(0x403b70,0x1000,(int)param_1);
  param_1[0xd] = (int)pvVar3;
  if (pvVar3 == (HANDLE)0xffffffff) {
    FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0x50,0x323,0);
    SoundEngine_Shutdown(param_1);
  }
  SetThreadPriority((HANDLE)param_1[0xd],1);
  iVar2 = FUN_004359a0(DAT_00448360,0x5622,0x10,1,0x56220);
  param_1[6] = iVar2;
  if (iVar2 == 0) {
    FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0x58,0x324,0);
    SoundEngine_Shutdown(param_1);
  }
  FUN_004381e5(&DAT_00448364,(byte *)s__s_BBBMUSIC_DAT_00444084);
  FUN_00403620(param_1,0x448364,(byte *)s__MUSIC__0044407c);
  ExceptionList = pvStack_c;
  return;
}
```

---

## SoundEngine_Shutdown @ 0x00403460

```c
// ==== SoundEngine_Shutdown @ 00403460 size=194
// Stops sound thread, closes handles, and releases engine resources.
void __fastcall SoundEngine_Shutdown(int *param_1)
{
  int iVar1;
  int *piVar2;
  
  if (param_1[0xd] != 0) {
    SetEvent((HANDLE)param_1[1]);
    iVar1 = param_1[0xd];
    while (iVar1 != 0) {
      Sleep(100);
      iVar1 = param_1[0xd];
    }
  }
  iVar1 = 3;
  piVar2 = param_1 + 1;
  do {
    if ((HANDLE)*piVar2 != (HANDLE)0x0) {
      CloseHandle((HANDLE)*piVar2);
    }
    piVar2 = piVar2 + 1;
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  FUN_00403700(param_1);
  if (DAT_00448360 != (int *)0x0) {
    FUN_00434b90(DAT_00448360);
    FUN_00435b70(DAT_00448360,param_1[6]);
    FUN_004346a0(DAT_00448360);
    FUN_00429a40(&DAT_00449350,(int)DAT_00448360,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0x84);
  }
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[0xd] = 0;
  DAT_00448360 = (int *)0x0;
  param_1[6] = 0;
  param_1[7] = 0x4b;
  param_1[8] = 100;
  return;
}
```

---

## Sound_SetVolume @ 0x00403530

```c
// ==== Sound_SetVolume @ 00403530 size=115
// Sets volume and applies it to the active sound device.
void __thiscall Sound_SetVolume(void *this,int param_1)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  if (DAT_00448360 != 0) {
    iVar1 = *(int *)((int)this + 0x18);
    iVar3 = (param_1 * 0x4b) / 100;
    *(int *)((int)this + 0x1c) = iVar3;
    *(int *)((int)this + 0x20) = (param_1 * 100) / 100;
    iVar4 = DAT_00448360;
    piVar2 = *(int **)(DAT_00448360 + 0xc + iVar1 * 8);
    (**(code **)(*piVar2 + 0x3c))(piVar2,*(undefined4 *)(DAT_00448360 + 0x1ac + iVar3 * 4));
    piVar2 = *(int **)(iVar4 + 0xc + iVar1 * 8);
    (**(code **)(*piVar2 + 0x40))(piVar2,0);
  }
  return;
}
```

---

## Sound_Play @ 0x004035b0

```c
// ==== Sound_Play @ 004035b0 size=66
// Plays a sound at a volume scaled by the engine volume.
undefined4 __thiscall Sound_Play(void *this,int param_1,int param_2)
{
  uint uVar1;
  undefined4 uVar2;
  
  if ((DAT_00448360 != (void *)0x0) && (0 < param_2)) {
    uVar1 = (*(int *)((int)this + 0x20) * param_2) / 100;
    uVar2 = FUN_00434e50(DAT_00448360,param_1,uVar1,uVar1);
    return uVar2;
  }
  return 0;
}
```

---

## Sound_Stop @ 0x00403600

```c
// ==== Sound_Stop @ 00403600 size=27
// Stops a sound when the engine is available.
void Sound_Stop(int param_1)
{
  if ((DAT_00448360 != (void *)0x0) && (param_1 != 0)) {
    FUN_004354e0(DAT_00448360,param_1);
  }
  return;
}
```