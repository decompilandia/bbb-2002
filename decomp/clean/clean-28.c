```c
// ==== ErrorLog_Copy @ 0x00429ef0 size=51
// Copies 0x880 DWORDs from this+0x18 into param_1 and returns the stored handle.
HANDLE __thiscall ErrorLog_Copy(void *this, uint32_t *param_1)
{
  HANDLE pvVar1;
  int iVar2;
  uint32_t *puVar3;

  EnterCriticalSection((LPCRITICAL_SECTION)this);
  if (param_1 != (uint32_t *)0x0) {
    puVar3 = (uint32_t *)((int)this + 0x18);
    for (iVar2 = 0x880; iVar2 != 0; iVar2 = iVar2 + -1) {
      *param_1 = *puVar3;
      puVar3 = puVar3 + 1;
      param_1 = param_1 + 1;
    }
  }
  pvVar1 = *(HANDLE *)((int)this + 0x2218);
  LeaveCriticalSection((LPCRITICAL_SECTION)this);
  return pvVar1;
}

// ==== ErrorLog_DumpToFile @ 0x00429f30 size=247
// Dumps the error log to a file.
undefined4 __thiscall ErrorLog_DumpToFile(LPCRITICAL_SECTION param_1, const char *fileName)
{
  FILE *pFVar1;
  int iVar2;

  pFVar1 = (FILE *)FUN_00438ff5(fileName, &DAT_00444db4);
  if (pFVar1 != (FILE *)0x0) {
    FUN_00439141((int *)pFVar1, (byte *)s_______________________00444d9c);
    FUN_00439141((int *)pFVar1, (byte *)s_Application_Error_Log_00444d84);
    FUN_00439141((int *)pFVar1, (byte *)s_______________________00444d6c);
    FUN_00439141((int *)pFVar1, (byte *)s__________________________________00444d24);
    FUN_00439141((int *)pFVar1, (byte *)s_Code_Code_Aux_Line_Source_File_00444cf8);
    FUN_00439141((int *)pFVar1, (byte *)s__________________________________00444d24);
    EnterCriticalSection(param_1);
    iVar2 = 0;
    if (0 < (int)param_1[0x16b].LockSemaphore) {
      do {
        FUN_00439141((int *)pFVar1, (byte *)s__8d__8d__6d__s_00444ce0);
        iVar2 = iVar2 + 1;
      } while (iVar2 < (int)param_1[0x16b].LockSemaphore);
    }
    if ((int)param_1[0x16b].SpinCount < 1) {
      FUN_00439141((int *)pFVar1, &DAT_00444cb4);
    } else {
      FUN_00439141((int *)pFVar1, (byte *)s_Error_Overflow___d_errors_discar_00444cb8);
    }
    LeaveCriticalSection(param_1);
    FUN_004388a8(pFVar1);
    return 1;
  }
  return 0;
}

// ==== Unknown_0042a040 @ 0x0042a040 size=16
// Clears two DWORDs.
void __fastcall Unknown_0042a040(uint32_t *param_1)
{
  *param_1 = 0;
  param_1[1] = 0;
  return;
}

// ==== Hotspot_LoadData @ 0x0042a050 size=190
// Loads hotspot data from a file.
undefined4 __thiscall Hotspot_LoadData(void *this, int param_1, byte *param_2)
{
  uint *puVar1;
  FILE *pFVar2;
  DWORD DVar3;
  undefined4 uVar4;
  char *pcVar5;

  Hotspot_Helper((uint32_t *)this);
  pFVar2 = FUN_0042a170(param_1, param_2);
  if (pFVar2 == (FILE *)0x0) {
    DVar3 = GetLastError();
    uVar4 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_API_base_General_cpp_00444db8, 0x20, 43000, DVar3);
    return uVar4;
  }
  puVar1 = (uint *)((int)this + 4);
  FUN_00438791((char *)puVar1, 4, 1, (int *)pFVar2);
  pcVar5 = (char *)FUN_00429480(&DAT_00449350, *puVar1 << 2,
                                s_E__WORK_VSS_API_base_General_cpp_00444db8, 0x24);
  *(char **)this = pcVar5;
  if (pcVar5 == (char *)0x0) {
    FUN_004388a8(pFVar2);
    DVar3 = GetLastError();
    uVar4 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_API_base_General_cpp_00444db8, 0x27, 0xa7f9, DVar3);
    return uVar4;
  }
  FUN_00438791(pcVar5, 4, *puVar1, (int *)pFVar2);
  FUN_004388a8(pFVar2);
  return 1;
}

// ==== Hotspot_Helper @ 0x0042a110 size=42
// Frees and clears hotspot state.
void __fastcall Hotspot_Helper(uint32_t *param_1)
{
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350, *param_1, s_E__WORK_VSS_API_base_General_cpp_00444db8, 0x38);
    *param_1 = 0;
  }
  param_1[1] = 0;
  return;
}

// ==== Hotspot_GetField @ 0x0042a210 size=72
// Zero-initializes hotspot fields.
uint32_t * __fastcall Hotspot_GetField(uint32_t *param_1)
{
  int iVar1;
  uint32_t *puVar2;

  puVar2 = param_1;
  for (iVar1 = 0x683; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x683;
  for (iVar1 = 0x200; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0x885] = 0;
  param_1[0x883] = 0;
  param_1[0x884] = 0;
  param_1[0x886] = 0;
  param_1[0x887] = 0xffff;
  param_1[0x888] = 0xffff;
  return param_1;
}

// ==== Hotspot_Load @ 0x0042a260 size=524
// Loads hotspot records and fixes up offsets.
undefined4 __thiscall Hotspot_Load(void *this, int param_1, byte *param_2)
{
  uint *puVar1;
  FILE *pFVar2;
  undefined4 uVar3;
  char *pcVar4;
  uint32_t *puVar5;
  int *piVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  uint local_8;
  uint local_4;

  Hotspot_Reset((uint32_t *)this);
  pFVar2 = FUN_0042a170(param_1, param_2);
  if (pFVar2 == (FILE *)0x0) {
    uVar3 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_API_base_hotspot_cpp_00444dec, 0x25, 44000, 0);
    return uVar3;
  }
  puVar1 = (uint *)((int)this + 0x2218);
  FUN_00438791((char *)puVar1, 4, 1, (int *)pFVar2);
  FUN_00438791((char *)&local_8, 4, 1, (int *)pFVar2);
  FUN_00438791((char *)&local_4, 4, 1, (int *)pFVar2);
  if (0 < (int)*puVar1) {
    pcVar4 = (char *)FUN_00429480(&DAT_00449350, *puVar1 * 0x3f,
                                  s_E__WORK_VSS_API_base_hotspot_cpp_00444dec, 0x30);
    *(char **)((int)this + 0x220c) = pcVar4;
    if (pcVar4 == (char *)0x0) {
      uVar3 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_API_base_hotspot_cpp_00444dec, 0x31, 0xabe1, 0);
      return uVar3;
    }
    FUN_00438791(pcVar4, 0x3f, *puVar1, (int *)pFVar2);
  }
  if (0 < (int)local_8) {
    pcVar4 = (char *)FUN_00429480(&DAT_00449350, local_8 << 2,
                                  s_E__WORK_VSS_API_base_hotspot_cpp_00444dec, 0x3b);
    *(char **)((int)this + 0x2210) = pcVar4;
    if (pcVar4 == (char *)0x0) {
      uVar3 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_API_base_hotspot_cpp_00444dec, 0x3c, 0xabe1, 0);
      return uVar3;
    }
    FUN_00438791(pcVar4, 4, local_8, (int *)pFVar2);
  }
  FUN_00438791((char *)((int)this + 0x1a0c), 8, 0x100, (int *)pFVar2);
  if (0 < (int)local_4) {
    puVar5 = FUN_00429480(&DAT_00449350, local_4, s_E__WORK_VSS_API_base_hotspot_cpp_00444dec, 0x49);
    *(uint32_t **)((int)this + 0x2214) = puVar5;
    if (puVar5 == (uint32_t *)0x0) {
      uVar3 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_API_base_hotspot_cpp_00444dec, 0x4a, 0xabe1, 0);
      return uVar3;
    }
    for (uVar7 = local_4 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
    for (local_4 = local_4 & 3; local_4 != 0; local_4 = local_4 - 1) {
      *(unsigned char *)puVar5 = 0;
      puVar5 = (uint32_t *)((int)puVar5 + 1);
    }
  }
  FUN_004388a8(pFVar2);
  iVar9 = 0;
  if (0 < (int)*puVar1) {
    iVar8 = 0;
    do {
      pcVar4 = (char *)(*(int *)((int)this + 0x220c) + iVar8);
      if (*pcVar4 == '\x04') {
        *(int *)(pcVar4 + 7) = *(int *)(pcVar4 + 7) + *(int *)((int)this + 0x2214);
      }
      iVar9 = iVar9 + 1;
      iVar8 = iVar8 + 0x3f;
    } while (iVar9 < (int)*puVar1);
  }
  piVar6 = (int *)((int)this + 0x1a0c);
  iVar9 = 0x100;
  do {
    if (0 < piVar6[1]) {
      *piVar6 = *piVar6 + *(int *)((int)this + 0x2210);
    }
    piVar6 = piVar6 + 2;
    iVar9 = iVar9 + -1;
  } while (iVar9 != 0);
  return 1;
}

// ==== Hotspot_Reset @ 0x0042a470 size=160
// Frees and zeroes hotspot state.
void __fastcall Hotspot_Reset(uint32_t *param_1)
{
  int iVar1;
  uint32_t *puVar2;

  if (param_1[0x883] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[0x883], s_E__WORK_VSS_API_base_hotspot_cpp_00444dec, 0x6a);
  }
  if (param_1[0x884] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[0x884], s_E__WORK_VSS_API_base_hotspot_cpp_00444dec, 0x6c);
  }
  if (param_1[0x885] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[0x885], s_E__WORK_VSS_API_base_hotspot_cpp_00444dec, 0x6e);
  }
  puVar2 = param_1;
  for (iVar1 = 0x683; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x683;
  for (iVar1 = 0x200; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0x885] = 0;
  param_1[0x883] = 0;
  param_1[0x884] = 0;
  param_1[0x886] = 0;
  param_1[0x887] = 0xffff;
  param_1[0x888] = 0xffff;
  return;
}

// ==== Hotspot_Process @ 0x0042a510 size=630
// Processes a hotspot action.
void __thiscall Hotspot_Process(void *this, int *param_1)
{
  char cVar1;
  char cVar2;
  int iVar3;
  unsigned char *puVar4;
  int iVar5;
  uint uVar6;
  uint local_4;

  uVar6 = 0;
  cVar2 = '\0';
  local_4 = 0;
  iVar3 = FUN_0042ab60(this, *param_1, param_1[1]);
  if (iVar3 != 0xffff) {
    puVar4 = (unsigned char *)(*(int *)((int)this + 0x220c) + iVar3 * 0x3f);
    cVar1 = (char)puVar4[1];
    if (cVar1 != '\x03') {
      switch (*puVar4) {
      case 0:
        cVar2 = (char)(&DAT_00444ddc)[param_1[2]];
        uVar6 = (uint)(unsigned char)(&DAT_00444de0)[param_1[2]] & (uint)*(unsigned short *)(puVar4 + 5);
        break;
      case 1:
        cVar2 = (char)(&DAT_00444ddc)[param_1[2]];
        uVar6 = (uint)(unsigned char)(&DAT_00444de0)[param_1[2]] & (uint)*(unsigned short *)(puVar4 + 5);
        if ((uVar6 & 2) != 0) {
          local_4 = 4;
        }
        if ((uVar6 & 8) != 0) {
          local_4 = local_4 | 8;
        }
        break;
      case 2:
        if (cVar1 == '\x02') {
LAB_0042a699:
          cVar2 = '\x02';
        } else {
          if (((&DAT_00444de0)[param_1[2]] & 2) != 0) {
            uVar6 = 2;
            cVar2 = '\x02';
            iVar5 = FUN_0042b060(this, (uint)(unsigned char)puVar4[4]);
            if (iVar5 != 0xffff) {
              *(unsigned char *)(iVar5 * 0x3f + 1 + *(int *)((int)this + 0x220c)) = 0;
              FUN_0042aa50(this, iVar5, 2, 0, 0, (undefined4 *)0x0);
            }
            break;
          }
LAB_0042a64f:
          cVar2 = '\x01';
        }
        uVar6 = 0;
        break;
      case 3:
        if (cVar1 == '\x02') {
          if (((&DAT_00444de0)[param_1[2]] & 2) == 0) {
            goto LAB_0042a699;
          }
          cVar2 = '\x01';
          uVar6 = 2;
        } else {
          if (((&DAT_00444de0)[param_1[2]] & 2) == 0) {
            goto LAB_0042a64f;
          }
          uVar6 = 2;
          cVar2 = '\x02';
        }
        break;
      case 4:
        if (cVar1 == '\x02') {
          goto LAB_0042a699;
        }
        cVar2 = (char)(&DAT_00444ddc)[param_1[2]];
        uVar6 = (uint)(unsigned char)(&DAT_00444de0)[param_1[2]] & (uint)*(unsigned short *)(puVar4 + 5) & 2;
      }
    }
  }
  iVar5 = *(int *)((int)this + 0x2220);
  if ((iVar5 != 0xffff) && (iVar5 != iVar3)) {
    puVar4 = (unsigned char *)(iVar5 * 0x3f + *(int *)((int)this + 0x220c));
    switch (*puVar4) {
    case 0:
    case 1:
      if (puVar4[1] == '\x03') {
        goto switchD_0042a6cd_default;
      }
      puVar4[1] = 0;
      iVar5 = *(int *)((int)this + 0x2220);
      break;
    case 2:
    case 3:
    case 4:
      if ((puVar4[1] == '\x03') || (puVar4[1] == '\x02')) {
        goto switchD_0042a6cd_default;
      }
      puVar4[1] = 0;
      iVar5 = *(int *)((int)this + 0x2220);
      break;
    default:
      goto switchD_0042a6cd_default;
    }
    FUN_0042aa50(this, iVar5, 2, 0, 1, param_1);
  }
switchD_0042a6cd_default:
  if (iVar3 != 0xffff) {
    cVar1 = *(char *)(*(int *)((int)this + 0x220c) + 1 + iVar3 * 0x3f);
    if (cVar1 != '\x03') {
      if ((iVar3 != *(int *)((int)this + 0x2220)) || (cVar2 != cVar1)) {
        local_4 = local_4 | 2;
      }
      local_4 = local_4 | (uVar6 != 0);
      if (local_4 != 0) {
        *(char *)(*(int *)((int)this + 0x220c) + 1 + iVar3 * 0x3f) = cVar2;
        FUN_0042aa50(this, iVar3, local_4, uVar6, 1, param_1);
      }
    }
  }
  *(int *)((int)this + 0x2220) = iVar3;
  return;
}

// ==== Hotspot_FindOrUpdate @ 0x0042a7b0 size=508
// Finds or updates a hotspot entry.
void __thiscall Hotspot_FindOrUpdate(void *this, char *param_1)
{
 