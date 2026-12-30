# Cleaned Ghidra C

Renames applied per address map; matching `FUN_0042...` calls renamed where present.

| Address | Clean name |
|---|---|
| `0x0042b3c0` | `StrTokenizer_SetDelimiters` |
| `0x0042b400` | `StrTokenizer_ParseToUIntArray` |
| `0x0042b5e0` | `StrTokenizer_ResetLargeBuffer` |
| `0x0042b660` | `StrTokenizer_Helper660` |
| `0x0042b6b0` | `StrTokenizer_Helper6b0` |
| `0x0042b6d0` | `StrTokenizer_Helper6d0` |
| `0x0042b6f0` | `StrTokenizer_Helper6f0` |
| `0x0042b730` | `StrTokenizer_Helper730` |
| `0x0042b870` | `StrTokenizer_Helper870` |
| `0x0042b8c0` | `TexturePalette_Build16BitLookup` |
| `0x0042bad0` | `Font_MeasureTextWidth` |
| `0x0042bb30` | `Font_DrawText` |

```c
// 0x0042b3c0 - StrTokenizer_SetDelimiters
void __thiscall StrTokenizer_SetDelimiters(void *this, char *param_1)
{
  char cVar1;
  uint uVar2;
  char *pcVar3;

  _strncpy((char *)((int)this + 0x400), param_1, 0x400);
  uVar2 = 0xffffffff;
  *(undefined1 *)((int)this + 0x7ff) = 0;
  *(undefined4 *)((int)this + 0x804) = 0;
  pcVar3 = (char *)((int)this + 0x400);
  do {
    if (uVar2 == 0) break;
    uVar2 = uVar2 - 1;
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  *(uint *)((int)this + 0x80c) = ~uVar2 - 1;
  return;
}

// 0x0042b400 - StrTokenizer_ParseToUIntArray
bool __thiscall StrTokenizer_ParseToUIntArray(void *this, uint *param_1)
{
  bool bVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  uint *puVar6;
  int iVar7;

  puVar5 = param_1;
  for (iVar4 = 0x121; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  if (*(char *)((int)this + *(int *)((int)this + 0x804) + 0x400) == '<') {
    *param_1 = (uint)(*(char *)((int)this + *(int *)((int)this + 0x804) + 0x401) != '<');
  } else {
    *param_1 = 0;
  }
  if (*param_1 != 0) {
    uVar3 = FUN_0043917d((int)*(char *)((int)this + *(int *)((int)this + 0x804) + 0x400));
    cVar2 = (char)uVar3;
    iVar4 = 1;
    puVar5 = param_1;
    puVar6 = param_1;
    do {
      if (cVar2 == '\0') {
        return false;
      }
      cVar2 = (char)uVar3;
      switch (cVar2) {
      case ',':
        if (iVar4 < 3) {
          return false;
        }
        iVar7 = iVar4 + 1;
        puVar6 = (uint *)0x0;
        if (iVar4 == 3) {
          puVar5 = param_1 + 0x109;
        } else if (iVar4 == 4) {
          puVar5 = param_1 + 0x111;
        } else {
          if (iVar4 != 5) {
            return false;
          }
          puVar5 = param_1 + 0x119;
        }
        break;
      default:
        iVar7 = iVar4;
        if ((('/' < cVar2) || (cVar2 < ':')) && (('@' < cVar2 || (cVar2 < '[')))) {
          *(char *)((int)puVar5 + (int)puVar6) = cVar2;
          puVar6 = (uint *)((int)puVar6 + 1);
        }
        break;
      case '<':
        if (iVar4 != 1) {
          return false;
        }
        iVar7 = 2;
        puVar6 = (uint *)0x0;
        puVar5 = param_1 + 1;
        break;
      case '=':
        if (iVar4 != 2) {
          return false;
        }
        iVar7 = 3;
        puVar6 = (uint *)0x0;
        puVar5 = param_1 + 0x101;
        break;
      case '>':
        if (iVar4 < 2) {
          return false;
        }
        *(int *)((int)this + 0x804) = *(int *)((int)this + 0x804) + 1;
        return true;
      }
      iVar4 = *(int *)((int)this + 0x804);
      *(int *)((int)this + 0x804) = iVar4 + 1;
      uVar3 = FUN_0043917d((int)*(char *)(iVar4 + 0x401 + (int)this));
      cVar2 = (char)uVar3;
      iVar4 = iVar7;
    } while (true);
  }
  iVar4 = 0;
  bVar1 = false;
  do {
    while (true) {
      iVar7 = *(int *)((int)this + 0x804);
      cVar2 = *(char *)(iVar7 + 0x400 + (int)this);
      if (cVar2 == '\0') {
        return 0 < iVar4;
      }
      if (cVar2 == '<') break;
      bVar1 = false;
LAB_0042b486:
      *(char *)(iVar4 + 4 + (int)param_1) = cVar2;
      iVar4 = iVar4 + 1;
      *(int *)((int)this + 0x804) = *(int *)((int)this + 0x804) + 1;
    }
    if (bVar1) goto LAB_0042b486;
    bVar1 = true;
    if (*(char *)(iVar7 + 0x401 + (int)this) != '<') {
      return true;
    }
    *(int *)((int)this + 0x804) = iVar7 + 1;
  } while (true);
}

// 0x0042b5e0 - StrTokenizer_ResetLargeBuffer
uint * __fastcall StrTokenizer_ResetLargeBuffer(uint *param_1)
{
  DWORD DVar1;
  BOOL BVar2;
  longlong lVar3;
  _FILETIME _Stack_8;

  DVar1 = GetTickCount();
  *param_1 = DVar1;
  GetSystemTimeAsFileTime(&_Stack_8);
  lVar3 = __allmul(*param_1, 0, 10000, 0);
  param_1[2] = _Stack_8.dwLowDateTime - (uint)lVar3;
  param_1[3] = (_Stack_8.dwHighDateTime - (int)((ulonglong)lVar3 >> 0x20)) -
               (uint)(_Stack_8.dwLowDateTime < (uint)lVar3);
  BVar2 = QueryPerformanceCounter((LARGE_INTEGER *)(param_1 + 4));
  if (BVar2 != 0) {
    BVar2 = QueryPerformanceFrequency((LARGE_INTEGER *)(param_1 + 6));
    if (BVar2 != 0) {
      param_1[8] = 1;
      return param_1;
    }
  }
  param_1[8] = 0;
  return param_1;
}

// 0x0042b660 - StrTokenizer_Helper660
longlong __fastcall StrTokenizer_Helper660(uint *param_1)
{
  DWORD DVar1;
  longlong lVar2;

  DVar1 = GetTickCount();
  param_1[1] = DVar1;
  if (DVar1 < *param_1) {
    param_1[2] = param_1[2];
    param_1[3] = param_1[3] + 10000;
  }
  *param_1 = DVar1;
  lVar2 = __allmul(DVar1, 0, 10000, 0);
  return lVar2 + *(longlong *)(param_1 + 2);
}

// 0x0042b6b0 - StrTokenizer_Helper6b0
LONGLONG __fastcall StrTokenizer_Helper6b0(uint *param_1)
{
  LONGLONG LVar1;

  if (param_1[8] != 0) {
    QueryPerformanceCounter((LARGE_INTEGER *)(param_1 + 4));
    return ((LARGE_INTEGER *)(param_1 + 4))->QuadPart;
  }
  LVar1 = (LONGLONG)StrTokenizer_Helper660(param_1);
  return LVar1;
}

// 0x0042b6d0 - StrTokenizer_Helper6d0
undefined8 __fastcall StrTokenizer_Helper6d0(int param_1)
{
  if (*(int *)(param_1 + 0x20) != 0) {
    return *(undefined8 *)(param_1 + 0x18);
  }
  return 10000000;
}

// 0x0042b6f0 - StrTokenizer_Helper6f0
undefined4 * __fastcall StrTokenizer_Helper6f0(undefined4 *param_1)
{
  int iVar1;
  undefined4 *puVar2;

  puVar2 = param_1;
  for (iVar1 = 0x4010; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x4010;
  for (iVar1 = 0x6008; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0xa018] = 0;
  param_1[0xa019] = 0;
  param_1[0xa01a] = 0;
  return param_1;
}

// 0x0042b730 - StrTokenizer_Helper730
undefined4 __thiscall StrTokenizer_Helper730(void *this, int param_1, byte *param_2)
{
  uint *puVar1;
  FILE *pFVar2;
  undefined4 uVar3;
  char *pcVar4;
  int iVar5;

  StrTokenizer_Helper870((undefined4 *)this);
  pFVar2 = FUN_0042a170(param_1, param_2);
  if (pFVar2 == (FILE *)0x0) {
    uVar3 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_API_DirectX_font2dhi_00444e34, 0x2b, 45000, 0);
    return uVar3;
  }
  puVar1 = (uint *)((int)this + 0x28064);
  FUN_00438791((char *)puVar1, 4, 1, (int *)pFVar2);
  pcVar4 = (char *)FUN_00429480(&DAT_00449350, *puVar1 * 0x118,
                                s_E__WORK_VSS_API_DirectX_font2dhi_00444e34, 0x31);
  *(char **)((int)this + 0x28060) = pcVar4;
  if (pcVar4 != (char *)0x0) {
    FUN_00438791(pcVar4, 0x118, *puVar1, (int *)pFVar2);
    FUN_004388a8(pFVar2);
    iVar5 = 0;
    if (0 < (int)*puVar1) {
      param_2 = (byte *)0x0;
      do {
        iVar5 = iVar5 + 1;
        *(int *)(param_2 + *(int *)((int)this + 0x28060) + 0x114) =
             *(int *)(*(int *)(DAT_0044b9fc + 0x1480c + *(int *)(DAT_0044b9fc + 0x15c50) * 0x144) +
                      4 + *(int *)(param_2 + *(int *)((int)this + 0x28060)) * 0x14);
        param_2 = param_2 + 0x118;
      } while (iVar5 < (int)*puVar1);
    }
    iVar5 = 0;
    do {
      TexturePalette_Build16BitLookup(this, iVar5, (ushort *)0xff, 0xff, (ushort *)0xff, 0, 0, 0);
      iVar5 = iVar5 + 1;
    } while (iVar5 < 0x10);
    return 1;
  }
  uVar3 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_API_DirectX_font2dhi_00444e34, 0x32, 0xafc9, 0);
  return uVar3;
}

// 0x0042b870 - StrTokenizer_Helper870
void __fastcall StrTokenizer_Helper870(undefined4 *param_1)
{
  int iVar1;
  undefined4 *puVar2;

  if (param_1[0xa018] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[0xa018], s_E__WORK_VSS_API_DirectX_font2dhi_00444e34, 0x49);
  }
  puVar2 = param_1;
  for (iVar1 = 0x4010; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x4010;
  for (iVar1 = 0x6008; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0xa018] = 0;
  param_1[0xa019] = 0;
  param_1[0xa01a] = 0;
  return;
}

// 0x0042b8c0 - TexturePalette_Build16BitLookup
void __thiscall TexturePalette_Build16BitLookup(void *this, int param_1, ushort *param_2, uint param_3,
                                             ushort *param_4, uint param_5, uint param_6, int param_7)
{
  ushort *puVar1;
  ushort *puVar2;
  ushort *puVar3;
  ushort uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;

  puVar3 = param_4;
  puVar2 = param_2;
  uVar5 = (((uint)param_2 & 0xfffffff8) << 5 | param_3 & 0xfffffffc) << 3 | (int)param_4 >> 3;
  uVar8 = ((param_5 & 0xfffffff8) << 5 | param_6 & 0xfffffffc) << 3 | param_7 >> 3;
  if (((-1 < param_1) && (param_1 < 0x10)) &&
      ((puVar1 = (ushort *)((int)this + param_1 * 0x1004), *puVar1 != uVar5 || (puVar1[1] != uVar8)))) {
    *puVar1 = (ushort)uVar5;
    puVar1[1] = (ushort)uVar8;
    iVar6 = param_3 - param_6;
    param_2 = puVar1 + 3;
    iVar10 = 8;
    do {
      iVar9 = 0;
      param_3 = 0;
      iVar11 = 0;
      param_4 = param_2;
      param_1 = 0xff;
      do {
        uVar8 = ((int)param_3 / 0xfe + param_7) * iVar10 >> 6;
        uVar5 = (((int)((iVar11 / 0xfe + param_5) * iVar10) >> 3 & 0xfff8U) << 5 |
                (int)((iVar9 / 0xfe + param_6) * iVar10) >> 3 & 0xfffcU) << 3 | uVar8;
        uVar4 = (ushort)uVar5;
        if (*(int *)(DAT_0044b9fc + 0x15c54) != 0) {
          uVar5 = uVar5 & 0xffff;
          if (*(int *)(DAT_0044b9fc + 0x15c64) == 6) {
            uVar7 = uVar5 >> 5 & 0x3f;
          } else {
            uVar7 = uVar5 >> 6 & 0x1f;
          }
          uVar4 = (ushort)((uVar8 & 0x1f) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c60) & 0x1f)) |
                  (ushort)(uVar7 << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c5c) & 0x1f)) |
                  (ushort)((uVar5 >> 0xb) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c58) & 0x1f));
        }
        iVar9 = iVar9 + iVar6;
        *param_4 = uVar4;
        iVar11 = (int)puVar2 + (iVar11 - param_5);
        param_3 = (int)puVar3 + (param_3 - param_7);
        param_4 = param_4 + 1;
        param_1 = param_1 + -1;
      } while (param_1 != 0);
      iVar10 = iVar10 + -1;
      param_2 = param_2 + 0x100;
    } while (0 < iVar10);
  }
  return;
}

// 0x0042bad0 - Font_MeasureTextWidth
int __thiscall Font_MeasureTextWidth(void *this, int param_1, byte *param_2)
{
  byte bVar1;
  int iVar3;
  uint uVar2;

  iVar3 = 0;
  bVar1 = *param_2;
  if (bVar1 != 0) {
    do {
      uVar2 = (uint)bVar1;
      bVar1 = param_2[1];
      iVar3 = iVar3 + (uint)*(byte *)(uVar2 + *(int *)((int)this + 0x28060) + 0x14 + param_1 * 0x118) +
                      *(int *)(*(int *)((int)this + 0x28060) + 0xc + param_1 * 0x118);
      param_2 = param_2 + 1;
    } while (bVar1 != 0);
    return iVar3;
  }
  return 0;
}

// 0x0042bb30 - Font_DrawText
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void __thiscall Font_DrawText(void *this, int param_1, byte *param_2, int param_3, uint param_4,
                            int param_5, uint param_6, int param_7)
{
  int *piVar1;
  ushort uVar2;
  void *pvVar3;
  bool bVar4;
  byte bVar5;
  byte bVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  uint uVar10;
  undefined3 extraout_var_07;
  uint uVar11;
  undefined3 extraout_var_08;
  byte *pbVar12;
  uint uVar13;
  undefined1 *puVar14;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  float10 extraout_ST0_01;
  float10 extraout_ST0_02;
  float10 extraout_ST0_03;
  longlong lVar15;
  int local_2c;
  uint local_28;
  int *local_24;
  float local_20;
  uint local_1c;
  int local_18;
  uint local_14;
  byte *local_10;
  uint local_c;
  uint local_8;
  uint local_4;

  if ((DAT_0044c119 & 1) == 0) {
    DAT_0044c119 = DAT_0044c119 | 1;
    FUN_0042b260((undefined4 *)&DAT_0044d5c0);
    FUN_00438bbd(0x42ca30);
  }
  *(undefined4 *)((int)this + 0x28068) = 1;
  local_18 = param_1 * 0x118;
  local_24 = (int *)(local_18 + *(int *)((int)this + 0x28060));
  local_1c = param_4;
  FUN_0042ca40(this, param_1, (int *)param_2, param_5);
  iVar7 = FUN_0042ce80(this, (char *)&DAT_0044d1b8);
  if (iVar7 == 0) {
    *(undefined4 *)((int)this + 0x28068) = 0;
    return;
  }
  local_8 = param_6 & 0x40;
  local_4 = param_6 & 0x100;
  do {
    iVar7 = 0;
    if (local_8 == 0) {
      if ((param_6 & 0x80) == 0) {
        iVar8 = DAT_0044d5bc + param_3;
      } else {
        iVar8 = Font_MeasureTextWidth(this, param_1, &DAT_0044d1b8);
        iVar8 = param_3 - (iVar8 >> 1);
      }
    } else {
      iVar8 = Font_MeasureTextWidth(this, param_1, &DAT_0044d1b8);
      iVar8 = param_3 - iVar8;
    }
    pvVar3 = DAT_0044b9fc;
    bVar6 = (byte)param_6;
    if (local_4 == 0) {
      switch (param_6 & 0x1f) {
      case 0:
      case 1:
      case 4:
      case 5:
        if (DAT_0044d1b8 != 0) {
          puVar14 = &DAT_0044d1b8;
          bVar6 = DAT_0044d1b8;
          do {
            param_4 = (uint)bVar6;
            if (0x20 < bVar6) {
              FUN_0042f260(DAT_0044b9fc, (param_4 - 0x20) + *local_24, iVar8, local_1c, param_6 & 1,
                           (int)this + (uint)(byte)puVar14[0x200] * 0x1004 + 4, 0);
            }
            iVar7 = local_18 + *(int *)((int)this + 0x28060);
            bVar6 = puVar14[1];
            iVar8 = iVar8 + (uint)*(byte *)(iVar7 + 0x14 + param_4) + *(int *)(iVar7 + 0xc);
            puVar14 = puVar14 + 1;
          } while (bVar6 != 0);
        }
        break;
      case 2:
      case 3:
      case 6:
      case 7:
        if (DAT_0044d1b8 != 0) {
          puVar14 = &DAT_0044d1b8;
          bVar5 = DAT_0044d1b8;
          do {
            param_4 = (uint)bVar5;
            if (0x20 < bVar5) {
              FUN_0042f260(DAT_0044b9fc, (param_4 - 0x20) + *local_24, iVar8, local_1c,
                           (uint)(bVar6 & 1 | 8),
                           (int)this + (uint)(byte)puVar14[0x200] * 0x1004 + param_7 * 0x200 + 4,
                           param_7);
            }
            iVar7 = local_18 + *(int *)((int)this + 0x28060);
            bVar5 = puVar14[1];
            iVar8 = iVar8 + (uint)*(byte *)(iVar7 + 0x14 + param_4) + *(int *)(iVar7 + 0xc);
            puVar14 = puVar14 + 1;
          } while (bVar5 != 0);
        }
        break;
      }
    }
    /* Source provided for Font_DrawText is truncated at this point. */
  } while (true);
}
```

Note: the provided `Font_DrawText` source was truncated in the prompt; the cleaned version above preserves the supplied logic and renames only the mapped calls.