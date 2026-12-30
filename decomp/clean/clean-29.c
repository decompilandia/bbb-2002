```c
// ==== Hotspot_DoOperation @ 0042aa50 size=267
void __thiscall
Hotspot_DoOperation(void *this, int param_1, int param_2, int param_3, int param_4,
                   int *param_5)
{
  uint uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;

  if (*(int *)((int)this + 0x1a08) < 0x40) {
    puVar3 = (undefined4 *)((int)this + *(int *)((int)this + 0x1a00) * 0x68);
    for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    *(int *)((int)this + *(int *)((int)this + 0x1a00) * 0x68) = param_1;
    *(int *)((int)this + *(int *)((int)this + 0x1a00) * 0x68 + 4) = param_2;
    *(int *)((int)this + *(int *)((int)this + 0x1a00) * 0x68 + 8) = param_3;
    *(int *)((int)this + *(int *)((int)this + 0x1a00) * 0x68 + 0xc) = param_4;
    puVar3 = (undefined4 *)(*(int *)((int)this + 0x220c) + param_1 * 0x3f);
    puVar4 = (undefined4 *)((int)this + *(int *)((int)this + 0x1a00) * 0x68 + 0x10);
    for (iVar2 = 0xf; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
    *(undefined2 *)puVar4 = *(undefined2 *)puVar3;
    *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
    if (param_4 == 1) {
      puVar3 = (undefined4 *)((int)this + *(int *)((int)this + 0x1a00) * 0x68 + 0x50);
      for (iVar2 = 5; iVar2 != 0; iVar2 = iVar2 + -1) {
        *puVar3 = *param_5;
        param_5 = param_5 + 1;
        puVar3 = puVar3 + 1;
      }
    }
    else if (param_4 == 2) {
      *(int *)((int)this + *(int *)((int)this + 0x1a00) * 0x68 + 100) = *param_5;
    }
    uVar1 = *(int *)((int)this + 0x1a00) + 1U & 0x8000003f;
    if ((int)uVar1 < 0) {
      uVar1 = (uVar1 - 1 | 0xffffffc0) + 1;
    }
    *(uint *)((int)this + 0x1a00) = uVar1;
    *(int *)((int)this + 0x1a08) = *(int *)((int)this + 0x1a08) + 1;
  }
  return;
}

// ==== Hotspot_GetIndex @ 0042ab60 size=83
int __thiscall Hotspot_GetIndex(void *this, int param_1, int param_2)
{
  int iVar1;
  char *pcVar2;

  iVar1 = 0;
  if (0 < *(int *)((int)this + 0x2218)) {
    pcVar2 = (char *)(*(int *)((int)this + 0x220c) + 3);
    do {
      if ((((pcVar2[-1] == '\0') && (*pcVar2 == '\0')) && (*(int *)(pcVar2 + 0x2c) <= param_1)) &&
         (((param_1 < *(int *)(pcVar2 + 0x34) && (*(int *)(pcVar2 + 0x30) <= param_2)) &&
          (param_2 < *(int *)(pcVar2 + 0x38))))) {
        return iVar1;
      }
      iVar1 = iVar1 + 1;
      pcVar2 = pcVar2 + 0x3f;
    } while (iVar1 < *(int *)((int)this + 0x2218));
  }
  return 0xffff;
}

// ==== Hotspot_UpdateAll @ 0042abc0 size=482
uint __thiscall Hotspot_UpdateAll(void *this, int param_1, int param_2)
{
  switch (param_2) {
  case 1:
    return (uint)*(byte *)(*(int *)((int)this + 0x220c) + param_1 * 0x3f);
  case 2:
    return (uint)*(ushort *)(*(int *)((int)this + 0x220c) + 5 + param_1 * 0x3f);
  case 3:
    return (uint)*(byte *)(*(int *)((int)this + 0x220c) + 1 + param_1 * 0x3f);
  case 4:
    return (uint)*(byte *)(*(int *)((int)this + 0x220c) + 2 + param_1 * 0x3f);
  case 5:
    return (uint)*(byte *)(*(int *)((int)this + 0x220c) + 3 + param_1 * 0x3f);
  case 6:
    return (uint)*(byte *)(*(int *)((int)this + 0x220c) + 4 + param_1 * 0x3f);
  case 7:
    return *(uint *)(*(int *)((int)this + 0x220c) + 7 + param_1 * 0x3f);
  case 8:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0xb + param_1 * 0x3f);
  case 9:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0xf + param_1 * 0x3f);
  case 10:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x13 + param_1 * 0x3f);
  case 0xb:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x17 + param_1 * 0x3f);
  case 0xc:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x1b + param_1 * 0x3f);
  case 0xd:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x1f + param_1 * 0x3f);
  case 0xe:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x23 + param_1 * 0x3f);
  case 0xf:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x2f + param_1 * 0x3f);
  case 0x10:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x33 + param_1 * 0x3f);
  case 0x11:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x27 + param_1 * 0x3f);
  case 0x12:
    return *(uint *)(*(int *)((int)this + 0x220c) + 0x2b + param_1 * 0x3f);
  default:
    return 0;
  }
}

// ==== Hotspot_SetField @ 0042adf0 size=330
void __thiscall Hotspot_SetField(void *this, int param_1, int param_2, int param_3)
{
  int iVar1;

  switch (param_2) {
  case 2:
    *(undefined2 *)(*(int *)((int)this + 0x220c) + 5 + param_1 * 0x3f) = (undefined2)param_3;
    return;
  case 3:
    *(undefined1 *)(*(int *)((int)this + 0x220c) + 1 + param_1 * 0x3f) = (undefined1)param_3;
    return;
  case 4:
    *(undefined1 *)(*(int *)((int)this + 0x220c) + 2 + param_1 * 0x3f) = (undefined1)param_3;
    return;
  case 5:
    *(undefined1 *)(*(int *)((int)this + 0x220c) + 3 + param_1 * 0x3f) = (undefined1)param_3;
    return;
  case 0xf:
    *(int *)(*(int *)((int)this + 0x220c) + 0x2f + param_1 * 0x3f) = param_3;
    iVar1 = param_1 * 0x3f + *(int *)((int)this + 0x220c);
    *(int *)(iVar1 + 0x37) = *(int *)(iVar1 + 0x27) + param_3;
    return;
  case 0x10:
    *(int *)(*(int *)((int)this + 0x220c) + 0x33 + param_1 * 0x3f) = param_3;
    iVar1 = param_1 * 0x3f + *(int *)((int)this + 0x220c);
    *(int *)(iVar1 + 0x3b) = *(int *)(iVar1 + 0x2b) + param_3;
    return;
  case 0x11:
    *(int *)(*(int *)((int)this + 0x220c) + 0x27 + param_1 * 0x3f) = param_3;
    iVar1 = param_1 * 0x3f + *(int *)((int)this + 0x220c);
    *(int *)(iVar1 + 0x37) = *(int *)(iVar1 + 0x2f) + param_3;
    return;
  case 0x12:
    *(int *)(*(int *)((int)this + 0x220c) + 0x2b + param_1 * 0x3f) = param_3;
    iVar1 = param_1 * 0x3f + *(int *)((int)this + 0x220c);
    *(int *)(iVar1 + 0x3b) = *(int *)(iVar1 + 0x33) + param_3;
  }
  return;
}

// ==== GameBBB_SlotMarkState2AndResolveRun @ 0042af80 size=212
void __thiscall GameBBB_SlotMarkState2AndResolveRun(void *this, int param_1)
{
  int iVar1;
  char cVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;

  iVar4 = *(int *)((int)this + 0x220c);
  iVar5 = param_1 * 0x3f;
  cVar2 = *(char *)(iVar4 + 4 + iVar5);
  pcVar7 = (char *)(iVar4 + 4 + iVar5);
  if ((cVar2 != '\0') && (*(char *)(iVar4 + 1 + iVar5) != '\x02')) {
    iVar6 = param_1;
    if (0 < param_1) {
      do {
        if (*pcVar7 != cVar2) break;
        iVar6 = iVar6 + -1;
        pcVar7 = pcVar7 + -0x3f;
      } while (0 < iVar6);
    }
    if (*(char *)(iVar6 * 0x3f + 4 + iVar4) != cVar2) {
      iVar6 = iVar6 + 1;
    }
    iVar1 = iVar6 * 0x3f + iVar4;
    cVar3 = *(char *)(iVar1 + 4);
    while (cVar3 == cVar2) {
      if (*(char *)(iVar1 + 1) == '\x02') {
        *(undefined1 *)(iVar6 * 0x3f + 1 + iVar4) = 0;
        Hotspot_DoOperation(this, iVar6, 2, 0, 0, (undefined4 *)0x0);
        break;
      }
      iVar6 = iVar6 + 1;
      cVar3 = *(char *)(iVar1 + 0x43);
      iVar1 = iVar1 + 0x3f;
    }
    *(undefined1 *)(*(int *)((int)this + 0x220c) + 1 + iVar5) = 2;
    Hotspot_DoOperation(this, param_1, 2, 0, 0, (undefined4 *)0x0);
  }
  return;
}

// ==== GameBBB_FindSlotByValueState2 @ 0042b060 size=57
int __thiscall GameBBB_FindSlotByValueState2(void *this, uint param_1)
{
  int iVar1;
  char *pcVar2;

  iVar1 = 0;
  if (0 < *(int *)((int)this + 0x2218)) {
    pcVar2 = (char *)(*(int *)((int)this + 0x220c) + 1);
    do {
      if (((byte)pcVar2[3] == param_1) && (*pcVar2 == '\x02')) {
        return iVar1;
      }
      iVar1 = iVar1 + 1;
      pcVar2 = pcVar2 + 0x3f;
    } while (iVar1 < *(int *)((int)this + 0x2218));
  }
  return 0xffff;
}

// ==== ZeroFiveDwords @ 0042b0a0 size=19
void __fastcall ZeroFiveDwords(unsigned int *param_1)
{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  return;
}

// ==== StrCtrl_LoadFromFile @ 0042b0c0 size=325
unsigned int __thiscall StrCtrl_LoadFromFile(void *this, int param_1, char *param_2)
{
  int *piVar1;
  int *piVar2;
  FILE *pFVar3;
  undefined4 *puVar4;
  uint uVar5;
  int iVar6;
  unsigned int uVar7;
  unsigned int uVar8;
  int local_c;
  int local_8;
  unsigned int local_4;

  StrCtrl_Free((int *)this);
  pFVar3 = FUN_0042a170(param_1, param_2);
  if (pFVar3 == (FILE *)0x0) {
    uVar8 = 42000;
    uVar7 = 0x23;
  }
  else {
    piVar1 = (int *)((int)this + 0xc);
    FUN_00438791((char *)piVar1, 4, 1, (int *)pFVar3);
    piVar2 = (int *)((int)this + 0x10);
    FUN_00438791((char *)piVar2, 4, 1, (int *)pFVar3);
    FUN_00438791((char *)((int)this + 8), 4, 1, (int *)pFVar3);
    puVar4 = FUN_00429480(&DAT_00449350, *piVar2 << 3, s_E__WORK_VSS_API_base_strctrl_cpp_00444e10,
                          0x2b);
    *(undefined4 **)this = puVar4;
    if (puVar4 != (undefined4 *)0x0) {
      puVar4 = FUN_00429480(&DAT_00449350, *(uint *)((int)this + 8),
                            s_E__WORK_VSS_API_base_strctrl_cpp_00444e10, 0x2c);
      *(undefined4 **)((int)this + 4) = puVar4;
      if (puVar4 != (undefined4 *)0x0) {
        puVar4 = *this;
        for (uVar5 = (uint)(*piVar2 << 3) >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
          *puVar4 = 0;
          puVar4 = puVar4 + 1;
        }
        for (iVar6 = 0; iVar6 != 0; iVar6 = iVar6 + -1) {
          *(undefined1 *)puVar4 = 0;
          puVar4 = (undefined4 *)((int)puVar4 + 1);
        }
        iVar6 = 0;
        if (0 < *piVar1) {
          do {
            FUN_00438791((char *)&local_c, 0xc, 1, (int *)pFVar3);
            iVar6 = iVar6 + 1;
            *(int *)(*this + local_c * 8) = *(int *)((int)this + 4) + local_8;
            *(unsigned int *)(*this + 4 + local_c * 8) = local_4;
          } while (iVar6 < *piVar1);
        }
        FUN_00438791(*(char **)((int)this + 4), *(uint *)((int)this + 8), 1, (int *)pFVar3);
        FUN_004388a8(pFVar3);
        return 1;
      }
    }
    uVar8 = 0xa411;
    uVar7 = 0x2d;
  }
  uVar7 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_API_base_strctrl_cpp_00444e10, uVar7, uVar8, 0);
  return uVar7;
}

// ==== StrCtrl_Free @ 0042b210 size=72
void __fastcall StrCtrl_Free(int *param_1)
{
  if (param_1[1] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[1], s_E__WORK_VSS_API_base_strctrl_cpp_00444e10, 0x46);
  }
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350, *param_1, s_E__WORK_VSS_API_base_strctrl_cpp_00444e10, 0x48);
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  return;
}

// ==== StrTokenizer_InitBuffers @ 0042b260 size=55
unsigned int * __fastcall StrTokenizer_InitBuffers(unsigned int *param_1)
{
  int iVar1;
  unsigned int *puVar2;

  puVar2 = param_1;
  for (iVar1 = 0x100; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x100;
  for (iVar1 = 0x100; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[0x200] = 0;
  param_1[0x201] = 0;
  param_1[0x202] = 0;
  param_1[0x203] = 0;
  return param_1;
}

// ==== StrTokenizer_SetInput @ 0042b2a0 size=58
void __thiscall StrTokenizer_SetInput(void *this, char *param_1)
{
  char cVar1;
  uint uVar2;
  char *pcVar3;

  _strncpy((char *)this, param_1, 0x400);
  uVar2 = 0xffffffff;
  *(undefined1 *)((int)this + 0x3ff) = 0;
  *(unsigned int *)((int)this + 0x800) = 0;
  pcVar3 = (char *)this;
  do {
    if (uVar2 == 0) break;
    uVar2 = uVar2 - 1;
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  *(uint *)((int)this + 0x808) = ~uVar2 - 1;
  return;
}

// ==== StrTokenizer_GetNextToken @ 0042b2e0 size=209
int __thiscall StrTokenizer_GetNextToken(void *this, char *param_1, char *param_2)
{
  char cVar1;
  int iVar2;
  int iVar3;

  cVar1 = *(char *)((int)this + *(int *)((int)this + 0x800));
  while (cVar1 != '\0') {
    cVar1 = *param_2;
    iVar2 = 0;
    if (cVar1 != '\0') {
      do {
        if (*(char *)((int)this + *(int *)((int)this + 0x800)) == cVar1) break;
        cVar1 = param_2[iVar2 + 1];
        iVar2 = iVar2 + 1;
      } while (cVar1 != '\0');
    }
    if (param_2[iVar2] == '\0') break;
    iVar2 = *(int *)((int)this + 0x800) + 1;
    *(int *)((int)this + 0x800) = iVar2;
    cVar1 = *(char *)(iVar2 + (int)this);
  }
  iVar2 = 0;
  *param_1 = 0;
  cVar1 = *(char *)((int)this + *(int *)((int)this + 0x800));
  while (cVar1 != '\0') {
    cVar1 = *param_2;
    iVar3 = 0;
    if (cVar1 != '\0') {
      do {
        if (*(char *)((int)this + *(int *)((int)this + 0x800)) == cVar1) break;
        cVar1 = param_2[iVar3 + 1];
        iVar3 = iVar3 + 1;
      } while (cVar1 != '\0');
    }
    if (param_2[iVar3] != '\0') break;
    param_1[iVar2] = *(undefined1 *)((int)this + *(int *)((int)this + 0x800));
    iVar3 = *(int *)((int)this + 0x800) + 1;
    iVar2 = iVar2 + 1;
    *(int *)((int)this + 0x800) = iVar3;
    cVar1 = *(char *)(iVar3 + (int)this);
  }
  if ((*(char *)((int)this + *(int *)((int)this + 0x800)) == '\0') && (iVar2 == 0)) {
    return 0;
  }
  param_1[iVar2] = 0;
  return 1;
}
```