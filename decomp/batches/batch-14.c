// ==== FUN_0042af80 @ 0042af80 size=212

void __thiscall FUN_0042af80(void *this,int param_1)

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
        FUN_0042aa50(this,iVar6,2,0,0,(undefined4 *)0x0);
        break;
      }
      iVar6 = iVar6 + 1;
      cVar3 = *(char *)(iVar1 + 0x43);
      iVar1 = iVar1 + 0x3f;
    }
    *(undefined1 *)(*(int *)((int)this + 0x220c) + 1 + iVar5) = 2;
    FUN_0042aa50(this,param_1,2,0,0,(undefined4 *)0x0);
  }
  return;
}


// ==== FUN_0042b060 @ 0042b060 size=57

int __thiscall FUN_0042b060(void *this,uint param_1)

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


// ==== FUN_0042b0a0 @ 0042b0a0 size=19

void __fastcall FUN_0042b0a0(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  return;
}


// ==== FUN_0042b0c0 @ 0042b0c0 size=325

undefined4 __thiscall FUN_0042b0c0(void *this,int param_1,byte *param_2)

{
  int *piVar1;
  int *piVar2;
  FILE *pFVar3;
  undefined4 *puVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int local_c;
  int local_8;
  undefined4 local_4;
  
  FUN_0042b210((int *)this);
  pFVar3 = FUN_0042a170(param_1,param_2);
  if (pFVar3 == (FILE *)0x0) {
    uVar8 = 42000;
    uVar7 = 0x23;
  }
  else {
    piVar1 = (int *)((int)this + 0xc);
    FUN_00438791((char *)piVar1,4,1,(int *)pFVar3);
    piVar2 = (int *)((int)this + 0x10);
    FUN_00438791((char *)piVar2,4,1,(int *)pFVar3);
    FUN_00438791((char *)((int)this + 8),4,1,(int *)pFVar3);
    puVar4 = FUN_00429480(&DAT_00449350,*piVar2 << 3,s_E__WORK_VSS_API_base_strctrl_cpp_00444e10,
                          0x2b);
    *(undefined4 **)this = puVar4;
    if (puVar4 != (undefined4 *)0x0) {
      puVar4 = FUN_00429480(&DAT_00449350,*(uint *)((int)this + 8),
                            s_E__WORK_VSS_API_base_strctrl_cpp_00444e10,0x2c);
      *(undefined4 **)((int)this + 4) = puVar4;
      if (puVar4 != (undefined4 *)0x0) {
                    /* WARNING: Load size is inaccurate */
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
            FUN_00438791((char *)&local_c,0xc,1,(int *)pFVar3);
                    /* WARNING: Load size is inaccurate */
            iVar6 = iVar6 + 1;
            *(int *)(*this + local_c * 8) = *(int *)((int)this + 4) + local_8;
                    /* WARNING: Load size is inaccurate */
            *(undefined4 *)(*this + 4 + local_c * 8) = local_4;
          } while (iVar6 < *piVar1);
        }
        FUN_00438791(*(char **)((int)this + 4),*(uint *)((int)this + 8),1,(int *)pFVar3);
        FUN_004388a8(pFVar3);
        return 1;
      }
    }
    uVar8 = 0xa411;
    uVar7 = 0x2d;
  }
  uVar7 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_base_strctrl_cpp_00444e10,uVar7,uVar8,0);
  return uVar7;
}


// ==== FUN_0042b210 @ 0042b210 size=72

void __fastcall FUN_0042b210(int *param_1)

{
  if (param_1[1] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[1],s_E__WORK_VSS_API_base_strctrl_cpp_00444e10,0x46);
  }
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350,*param_1,s_E__WORK_VSS_API_base_strctrl_cpp_00444e10,0x48);
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  return;
}


// ==== FUN_0042b260 @ 0042b260 size=55

undefined4 * __fastcall FUN_0042b260(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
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


// ==== FUN_0042b2a0 @ 0042b2a0 size=58

void __thiscall FUN_0042b2a0(void *this,char *param_1)

{
  char cVar1;
  uint uVar2;
  char *pcVar3;
  
  _strncpy((char *)this,param_1,0x400);
  uVar2 = 0xffffffff;
  *(undefined1 *)((int)this + 0x3ff) = 0;
  *(undefined4 *)((int)this + 0x800) = 0;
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


// ==== FUN_0042b2e0 @ 0042b2e0 size=209

undefined4 __thiscall FUN_0042b2e0(void *this,undefined1 *param_1,char *param_2)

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


// ==== FUN_0042b3c0 @ 0042b3c0 size=62

void __thiscall FUN_0042b3c0(void *this,char *param_1)

{
  char cVar1;
  uint uVar2;
  char *pcVar3;
  
  _strncpy((char *)((int)this + 0x400),param_1,0x400);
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


// ==== FUN_0042b400 @ 0042b400 size=440

bool __thiscall FUN_0042b400(void *this,uint *param_1)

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
  }
  else {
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
      switch(cVar2) {
      case ',':
        if (iVar4 < 3) {
          return false;
        }
        iVar7 = iVar4 + 1;
        puVar6 = (uint *)0x0;
        if (iVar4 == 3) {
          puVar5 = param_1 + 0x109;
        }
        else if (iVar4 == 4) {
          puVar5 = param_1 + 0x111;
        }
        else {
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
    } while( true );
  }
  iVar4 = 0;
  bVar1 = false;
  do {
    while( true ) {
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
  } while( true );
}


// ==== FUN_0042b5e0 @ 0042b5e0 size=116

uint * __fastcall FUN_0042b5e0(uint *param_1)

{
  DWORD DVar1;
  BOOL BVar2;
  longlong lVar3;
  _FILETIME _Stack_8;
  
  DVar1 = GetTickCount();
  *param_1 = DVar1;
  GetSystemTimeAsFileTime(&_Stack_8);
  lVar3 = __allmul(*param_1,0,10000,0);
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


// ==== FUN_0042b660 @ 0042b660 size=68

longlong __fastcall FUN_0042b660(uint *param_1)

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
  lVar2 = __allmul(DVar1,0,10000,0);
  return lVar2 + *(longlong *)(param_1 + 2);
}


// ==== FUN_0042b6b0 @ 0042b6b0 size=30

LONGLONG __fastcall FUN_0042b6b0(uint *param_1)

{
  LONGLONG LVar1;
  
  if (param_1[8] != 0) {
    QueryPerformanceCounter((LARGE_INTEGER *)(param_1 + 4));
    return ((LARGE_INTEGER *)(param_1 + 4))->QuadPart;
  }
  LVar1 = (LONGLONG)FUN_0042b660(param_1);
  return LVar1;
}


// ==== FUN_0042b6d0 @ 0042b6d0 size=22

undefined8 __fastcall FUN_0042b6d0(int param_1)

{
  if (*(int *)(param_1 + 0x20) != 0) {
    return *(undefined8 *)(param_1 + 0x18);
  }
  return 10000000;
}


// ==== FUN_0042b6f0 @ 0042b6f0 size=49

undefined4 * __fastcall FUN_0042b6f0(undefined4 *param_1)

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


// ==== FUN_0042b730 @ 0042b730 size=316

undefined4 __thiscall FUN_0042b730(void *this,int param_1,byte *param_2)

{
  uint *puVar1;
  FILE *pFVar2;
  undefined4 uVar3;
  char *pcVar4;
  int iVar5;
  
  FUN_0042b870((undefined4 *)this);
  pFVar2 = FUN_0042a170(param_1,param_2);
  if (pFVar2 == (FILE *)0x0) {
    uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_font2dhi_00444e34,0x2b,45000,0);
    return uVar3;
  }
  puVar1 = (uint *)((int)this + 0x28064);
  FUN_00438791((char *)puVar1,4,1,(int *)pFVar2);
  pcVar4 = (char *)FUN_00429480(&DAT_00449350,*puVar1 * 0x118,
                                s_E__WORK_VSS_API_DirectX_font2dhi_00444e34,0x31);
  *(char **)((int)this + 0x28060) = pcVar4;
  if (pcVar4 != (char *)0x0) {
    FUN_00438791(pcVar4,0x118,*puVar1,(int *)pFVar2);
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
      FUN_0042b8c0(this,iVar5,(ushort *)0xff,0xff,(ushort *)0xff,0,0,0);
      iVar5 = iVar5 + 1;
    } while (iVar5 < 0x10);
    return 1;
  }
  uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_font2dhi_00444e34,0x32,0xafc9,0);
  return uVar3;
}


// ==== FUN_0042b870 @ 0042b870 size=77

void __fastcall FUN_0042b870(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  if (param_1[0xa018] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[0xa018],s_E__WORK_VSS_API_DirectX_font2dhi_00444e34,0x49);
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


// ==== FUN_0042b8c0 @ 0042b8c0 size=518

void __thiscall
FUN_0042b8c0(void *this,int param_1,ushort *param_2,uint param_3,ushort *param_4,uint param_5,
            uint param_6,int param_7)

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
     ((puVar1 = (ushort *)((int)this + param_1 * 0x1004), *puVar1 != uVar5 || (puVar1[1] != uVar8)))
     ) {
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
          }
          else {
            uVar7 = uVar5 >> 6 & 0x1f;
          }
          uVar4 = (ushort)((uVar8 & 0x1f) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c60) & 0x1f))
                  | (ushort)(uVar7 << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c5c) & 0x1f)) |
                  (ushort)((uVar5 >> 0xb) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c58) & 0x1f))
          ;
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


// ==== FUN_0042bad0 @ 0042bad0 size=88

int __thiscall FUN_0042bad0(void *this,int param_1,byte *param_2)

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
      iVar3 = iVar3 + (uint)*(byte *)(uVar2 + *(int *)((int)this + 0x28060) + 0x14 + param_1 * 0x118
                                     ) +
                      *(int *)(*(int *)((int)this + 0x28060) + 0xc + param_1 * 0x118);
      param_2 = param_2 + 1;
    } while (bVar1 != 0);
    return iVar3;
  }
  return 0;
}


// ==== FUN_0042bb30 @ 0042bb30 size=3741

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall
FUN_0042bb30(void *this,int param_1,byte *param_2,int param_3,uint param_4,int param_5,uint param_6,
            int param_7)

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
  FUN_0042ca40(this,param_1,(int *)param_2,param_5);
  iVar7 = FUN_0042ce80(this,(char *)&DAT_0044d1b8);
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
      }
      else {
        iVar8 = FUN_0042bad0(this,param_1,&DAT_0044d1b8);
        iVar8 = param_3 - (iVar8 >> 1);
      }
    }
    else {
      iVar8 = FUN_0042bad0(this,param_1,&DAT_0044d1b8);
      iVar8 = param_3 - iVar8;
    }
    pvVar3 = DAT_0044b9fc;
    bVar6 = (byte)param_6;
    if (local_4 == 0) {
      switch(param_6 & 0x1f) {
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
              FUN_0042f260(DAT_0044b9fc,(param_4 - 0x20) + *local_24,iVar8,local_1c,param_6 & 1,
                           (int)this + (uint)(byte)puVar14[0x200] * 0x1004 + 4,0);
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
              FUN_0042f260(DAT_0044b9fc,(param_4 - 0x20) + *local_24,iVar8,local_1c,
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
      case 8:
      case 9:
        local_14 = local_24[0x45];
        if (DAT_0044d1b8 != 0) {
          puVar14 = &DAT_0044d1b8;
          bVar6 = DAT_0044d1b8;
          do {
            param_4 = (uint)bVar6;
            if (0x20 < bVar6) {
              FUN_0042f260(DAT_0044b9fc,(param_4 - 0x20) + *local_24,iVar8,local_1c,param_6 & 1,
                           local_14,0);
            }
            iVar7 = local_18 + *(int *)((int)this + 0x28060);
            bVar6 = puVar14[1];
            iVar8 = iVar8 + (uint)*(byte *)(iVar7 + 0x14 + param_4) + *(int *)(iVar7 + 0xc);
            puVar14 = puVar14 + 1;
          } while (bVar6 != 0);
        }
        break;
      case 10:
      case 0xb:
        local_14 = param_7 * 0x200 + local_24[0x45];
        if (DAT_0044d1b8 != 0) {
          param_2 = &DAT_0044d1b8;
          bVar6 = DAT_0044d1b8;
          do {
            param_4 = (uint)bVar6;
            if (0x20 < bVar6) {
              FUN_0042f260(DAT_0044b9fc,(param_4 - 0x20) + *local_24,iVar8,local_1c,param_6 & 1 | 8,
                           local_14,param_7);
            }
            iVar7 = local_18 + *(int *)((int)this + 0x28060);
            iVar8 = iVar8 + (uint)*(byte *)(iVar7 + 0x14 + param_4) + *(int *)(iVar7 + 0xc);
            param_2 = param_2 + 1;
            bVar6 = *param_2;
          } while (bVar6 != 0);
        }
        break;
      case 0x10:
      case 0x11:
      case 0x14:
      case 0x15:
        uVar10 = _DAT_0044d3b8 & 0xff;
        uVar2 = *(ushort *)((int)this + uVar10 * 0x1004);
        uVar11 = (uint)uVar2;
        if (uVar2 != *(ushort *)((int)DAT_0044b9fc + 0x15e6a)) {
          piVar1 = (int *)((int)DAT_0044b9fc + 0x15c54);
          *(ushort *)((int)DAT_0044b9fc + 0x15e6a) = uVar2;
          if (*piVar1 != 0) {
            local_c = (uint)(uVar2 >> 0xb);
            if (*(int *)((int)pvVar3 + 0x15c64) == 6) {
              uVar11 = uVar2 >> 5 & 0x3f;
            }
            else {
              uVar11 = uVar2 >> 6 & 0x1f;
            }
            uVar11 = ((byte)uVar2 & 0x1f) << ((byte)*(undefined4 *)((int)pvVar3 + 0x15c60) & 0x1f) |
                     uVar11 << ((byte)*(undefined4 *)((int)pvVar3 + 0x15c5c) & 0x1f) |
                     local_c << ((byte)*(undefined4 *)((int)pvVar3 + 0x15c58) & 0x1f);
          }
          _DAT_0044eab4 = uVar11 & 0xffff;
          _DAT_0044ea70 = _DAT_0044eab4 >> 3 & DAT_0044fac0;
          _DAT_0044ea74 = _DAT_0044eab4 >> 2 & DAT_0044fab8;
          _DAT_0044ea78 = _DAT_0044ea74 + _DAT_0044ea70;
          _DAT_0044ea80 = _DAT_0044eab4 >> 1 & DAT_0044fabc;
          _DAT_0044ea84 = _DAT_0044ea80 + _DAT_0044ea70;
          _DAT_0044ea8c = _DAT_0044eab4 - _DAT_0044ea74;
          _DAT_0044eab0 = _DAT_0044eab4 - _DAT_0044ea70;
        }
        if (DAT_0044d1b8 != 0) {
          local_10 = &DAT_0044d3b8;
          bVar5 = DAT_0044d1b8;
          do {
            pvVar3 = DAT_0044b9fc;
            param_4 = (uint)bVar5;
            uVar11 = (uint)*local_10;
            if (uVar11 != uVar10) {
              uVar2 = *(ushort *)((int)this + uVar11 * 0x1004);
              uVar13 = (uint)uVar2;
              uVar10 = uVar11;
              local_14 = uVar11;
              if (uVar2 != *(ushort *)((int)DAT_0044b9fc + 0x15e6a)) {
                piVar1 = (int *)((int)DAT_0044b9fc + 0x15c54);
                *(ushort *)((int)DAT_0044b9fc + 0x15e6a) = uVar2;
                if (*piVar1 != 0) {
                  if (*(int *)((int)pvVar3 + 0x15c64) == 6) {
                    uVar11 = uVar2 >> 5 & 0x3f;
                  }
                  else {
                    uVar11 = uVar2 >> 6 & 0x1f;
                  }
                  uVar13 = ((byte)uVar2 & 0x1f) <<
                           ((byte)*(undefined4 *)((int)pvVar3 + 0x15c60) & 0x1f) |
                           uVar11 << ((byte)*(undefined4 *)((int)pvVar3 + 0x15c5c) & 0x1f) |
                           (uint)(uVar2 >> 0xb) <<
                           ((byte)*(undefined4 *)((int)pvVar3 + 0x15c58) & 0x1f);
                }
                _DAT_0044eab4 = uVar13 & 0xffff;
                _DAT_0044ea70 = _DAT_0044eab4 >> 3 & DAT_0044fac0;
                _DAT_0044ea74 = _DAT_0044eab4 >> 2 & DAT_0044fab8;
                _DAT_0044ea78 = _DAT_0044ea74 + _DAT_0044ea70;
                _DAT_0044ea80 = _DAT_0044eab4 >> 1 & DAT_0044fabc;
                _DAT_0044ea84 = _DAT_0044ea80 + _DAT_0044ea70;
                _DAT_0044ea8c = _DAT_0044eab4 - _DAT_0044ea74;
                _DAT_0044eab0 = _DAT_0044eab4 - _DAT_0044ea70;
              }
            }
            if (0x20 < bVar5) {
              FUN_0042f260(DAT_0044b9fc,(param_4 - 0x20) + *local_24,iVar8,local_1c,
                           (uint)(bVar6 & 1 | 0x10),local_24[0x45],0);
            }
            iVar7 = local_18 + *(int *)((int)this + 0x28060);
            iVar8 = iVar8 + (uint)*(byte *)(iVar7 + 0x14 + param_4) + *(int *)(iVar7 + 0xc);
            pbVar12 = local_10 + 1;
            bVar5 = local_10[-0x1ff];
            local_10 = pbVar12;
          } while (bVar5 != 0);
        }
      }
    }
    else {
      if (DAT_0044d5b8 == 0) {
        local_10 = (byte *)(float)(int)((uint)*(byte *)(local_24 + 0xd) + local_24[3]);
      }
      else {
        param_2 = (byte *)0x0;
        FUN_0042b2a0(&DAT_0044d5c0,(char *)&DAT_0044d1b8);
        iVar9 = FUN_0042b2e0(&DAT_0044d5c0,&DAT_0044c930,&DAT_00444e5c);
        while (iVar9 != 0) {
          iVar9 = FUN_0042bad0(this,param_1,&DAT_0044c930);
          iVar7 = iVar7 + iVar9;
          param_2 = param_2 + 1;
          iVar9 = FUN_0042b2e0(&DAT_0044d5c0,&DAT_0044c930,&DAT_00444e5c);
        }
        local_c = ((param_5 - DAT_0044d5bc) - iVar7) + 1;
        local_10 = (byte *)((float)(int)local_c / (float)(int)(param_2 + -1));
      }
      pvVar3 = DAT_0044b9fc;
      switch(param_6 & 0x1f) {
      case 0:
      case 1:
      case 4:
      case 5:
        local_28 = 0;
        local_2c = 0;
        local_20 = 0.0;
        bVar4 = FUN_0042d200(param_1,0x44d1b8,(int *)&local_28,&local_2c);
        iVar7 = CONCAT31(extraout_var,bVar4);
        uVar10 = local_28;
        while (local_28 = uVar10, iVar7 != 0) {
          uVar11 = uVar10;
          if ((int)uVar10 < (int)(local_2c + uVar10)) {
            do {
              bVar6 = (&DAT_0044d1b8)[uVar11];
              if (0x20 < bVar6) {
                FUN_0042f260(DAT_0044b9fc,(bVar6 - 0x20) + *local_24,iVar8,local_1c,param_6 & 1,
                             (int)this + (uint)(byte)(&DAT_0044d3b8)[uVar11] * 0x1004 + 4,0);
                uVar10 = local_28;
              }
              iVar7 = *(int *)((int)this + 0x28060) + local_18;
              iVar8 = iVar8 + (uint)*(byte *)(iVar7 + 0x14 + (uint)bVar6) + *(int *)(iVar7 + 0xc);
              uVar11 = uVar11 + 1;
            } while ((int)uVar11 < (int)(local_2c + uVar10));
          }
          lVar15 = __ftol();
          iVar8 = iVar8 + (int)lVar15;
          local_20 = (float)(extraout_ST0 - (float10)(int)lVar15);
          bVar4 = FUN_0042d200(param_1,0x44d1b8,(int *)&local_28,&local_2c);
          uVar10 = local_28;
          iVar7 = CONCAT31(extraout_var_00,bVar4);
        }
        break;
      case 2:
      case 3:
      case 6:
      case 7:
        local_28 = 0;
        local_2c = 0;
        local_20 = 0.0;
        bVar4 = FUN_0042d200(param_1,0x44d1b8,(int *)&local_28,&local_2c);
        iVar7 = CONCAT31(extraout_var_01,bVar4);
        uVar10 = local_28;
        while (local_28 = uVar10, iVar7 != 0) {
          uVar11 = uVar10;
          if ((int)uVar10 < (int)(local_2c + uVar10)) {
            do {
              bVar5 = (&DAT_0044d1b8)[uVar11];
              if (0x20 < bVar5) {
                FUN_0042f260(DAT_0044b9fc,(bVar5 - 0x20) + *local_24,iVar8,local_1c,
                             (uint)(bVar6 & 1 | 8),
                             (int)this +
                             (uint)(byte)(&DAT_0044d3b8)[uVar11] * 0x1004 + param_7 * 0x200 + 4,
                             param_7);
                uVar10 = local_28;
              }
              iVar7 = local_18 + *(int *)((int)this + 0x28060);
              iVar8 = iVar8 + (uint)*(byte *)(iVar7 + 0x14 + (uint)bVar5) + *(int *)(iVar7 + 0xc);
              uVar11 = uVar11 + 1;
            } while ((int)uVar11 < (int)(local_2c + uVar10));
          }
          lVar15 = __ftol();
          iVar8 = iVar8 + (int)lVar15;
          local_20 = (float)(extraout_ST0_00 - (float10)(int)lVar15);
          bVar4 = FUN_0042d200(param_1,0x44d1b8,(int *)&local_28,&local_2c);
          uVar10 = local_28;
          iVar7 = CONCAT31(extraout_var_02,bVar4);
        }
        break;
      case 8:
      case 9:
        local_20 = 0.0;
        local_14 = local_24[0x45];
        local_28 = 0;
        local_2c = 0;
        bVar4 = FUN_0042d200(param_1,0x44d1b8,(int *)&local_28,&local_2c);
        iVar7 = CONCAT31(extraout_var_03,bVar4);
        uVar10 = local_28;
        while (local_28 = uVar10, iVar7 != 0) {
          uVar11 = uVar10;
          if ((int)uVar10 < (int)(local_2c + uVar10)) {
            do {
              bVar6 = (&DAT_0044d1b8)[uVar11];
              if (0x20 < bVar6) {
                FUN_0042f260(DAT_0044b9fc,(bVar6 - 0x20) + *local_24,iVar8,local_1c,param_6 & 1,
                             local_14,0);
                uVar10 = local_28;
              }
              iVar7 = local_18 + *(int *)((int)this + 0x28060);
              iVar8 = iVar8 + (uint)*(byte *)(iVar7 + 0x14 + (uint)bVar6) + *(int *)(iVar7 + 0xc);
              uVar11 = uVar11 + 1;
            } while ((int)uVar11 < (int)(local_2c + uVar10));
          }
          lVar15 = __ftol();
          iVar8 = iVar8 + (int)lVar15;
          local_20 = (float)(extraout_ST0_01 - (float10)(int)lVar15);
          bVar4 = FUN_0042d200(param_1,0x44d1b8,(int *)&local_28,&local_2c);
          uVar10 = local_28;
          iVar7 = CONCAT31(extraout_var_04,bVar4);
        }
        break;
      case 10:
      case 0xb:
        local_20 = 0.0;
        local_14 = param_7 * 0x200 + local_24[0x45];
        local_28 = 0;
        local_2c = 0;
        bVar4 = FUN_0042d200(param_1,0x44d1b8,(int *)&local_28,&local_2c);
        iVar7 = CONCAT31(extraout_var_05,bVar4);
        uVar10 = local_28;
        while (local_28 = uVar10, iVar7 != 0) {
          uVar11 = uVar10;
          if ((int)uVar10 < (int)(local_2c + uVar10)) {
            do {
              bVar5 = (&DAT_0044d1b8)[uVar11];
              if (0x20 < bVar5) {
                FUN_0042f260(DAT_0044b9fc,(bVar5 - 0x20) + *local_24,iVar8,local_1c,
                             (uint)(bVar6 & 1 | 8),local_14,param_7);
                uVar10 = local_28;
              }
              iVar7 = local_18 + *(int *)((int)this + 0x28060);
              iVar8 = iVar8 + (uint)*(byte *)(iVar7 + 0x14 + (uint)bVar5) + *(int *)(iVar7 + 0xc);
              uVar11 = uVar11 + 1;
            } while ((int)uVar11 < (int)(local_2c + uVar10));
          }
          lVar15 = __ftol();
          iVar8 = iVar8 + (int)lVar15;
          local_20 = (float)(extraout_ST0_02 - (float10)(int)lVar15);
          bVar4 = FUN_0042d200(param_1,0x44d1b8,(int *)&local_28,&local_2c);
          uVar10 = local_28;
          iVar7 = CONCAT31(extraout_var_06,bVar4);
        }
        break;
      case 0x10:
      case 0x11:
      case 0x14:
      case 0x15:
        local_14 = _DAT_0044d3b8 & 0xff;
        uVar2 = *(ushort *)((int)this + local_14 * 0x1004);
        uVar10 = (uint)uVar2;
        if (uVar2 != *(ushort *)((int)DAT_0044b9fc + 0x15e6a)) {
          piVar1 = (int *)((int)DAT_0044b9fc + 0x15c54);
          *(ushort *)((int)DAT_0044b9fc + 0x15e6a) = uVar2;
          if (*piVar1 != 0) {
            if (*(int *)((int)pvVar3 + 0x15c64) == 6) {
              uVar10 = uVar2 >> 5 & 0x3f;
            }
            else {
              uVar10 = uVar2 >> 6 & 0x1f;
            }
            uVar10 = ((byte)uVar2 & 0x1f) << ((byte)*(undefined4 *)((int)pvVar3 + 0x15c60) & 0x1f) |
                     uVar10 << ((byte)*(undefined4 *)((int)pvVar3 + 0x15c5c) & 0x1f) |
                     (uint)(uVar2 >> 0xb) << ((byte)*(undefined4 *)((int)pvVar3 + 0x15c58) & 0x1f);
          }
          _DAT_0044eab4 = uVar10 & 0xffff;
          _DAT_0044ea70 = _DAT_0044eab4 >> 3 & DAT_0044fac0;
          _DAT_0044ea74 = _DAT_0044eab4 >> 2 & DAT_0044fab8;
          _DAT_0044ea78 = _DAT_0044ea74 + _DAT_0044ea70;
          _DAT_0044ea80 = _DAT_0044eab4 >> 1 & DAT_0044fabc;
          _DAT_0044ea84 = _DAT_0044ea80 + _DAT_0044ea70;
          _DAT_0044ea8c = _DAT_0044eab4 - _DAT_0044ea74;
          _DAT_0044eab0 = _DAT_0044eab4 - _DAT_0044ea70;
        }
        local_28 = 0;
        local_2c = 0;
        local_20 = 0.0;
        bVar4 = FUN_0042d200(param_1,0x44d1b8,(int *)&local_28,&local_2c);
        iVar7 = CONCAT31(extraout_var_07,bVar4);
        uVar10 = local_28;
        while (local_28 = uVar10, iVar7 != 0) {
          local_c = uVar10;
          if ((int)uVar10 < (int)(local_2c + uVar10)) {
            do {
              pvVar3 = DAT_0044b9fc;
              uVar11 = (uint)(byte)(&DAT_0044d3b8)[uVar10];
              if (uVar11 != local_14) {
                uVar2 = *(ushort *)((int)this + uVar11 * 0x1004);
                uVar13 = (uint)uVar2;
                local_14 = uVar11;
                if (uVar2 != *(ushort *)((int)DAT_0044b9fc + 0x15e6a)) {
                  piVar1 = (int *)((int)DAT_0044b9fc + 0x15c54);
                  *(ushort *)((int)DAT_0044b9fc + 0x15e6a) = uVar2;
                  if (*piVar1 != 0) {
                    if (*(int *)((int)pvVar3 + 0x15c64) == 6) {
                      uVar11 = uVar2 >> 5 & 0x3f;
                    }
                    else {
                      uVar11 = uVar2 >> 6 & 0x1f;
                    }
                    uVar13 = ((byte)uVar2 & 0x1f) <<
                             ((byte)*(undefined4 *)((int)pvVar3 + 0x15c60) & 0x1f) |
                             uVar11 << ((byte)*(undefined4 *)((int)pvVar3 + 0x15c5c) & 0x1f) |
                             (uint)(uVar2 >> 0xb) <<
                             ((byte)*(undefined4 *)((int)pvVar3 + 0x15c58) & 0x1f);
                  }
                  _DAT_0044eab4 = uVar13 & 0xffff;
                  _DAT_0044ea70 = _DAT_0044eab4 >> 3 & DAT_0044fac0;
                  _DAT_0044ea74 = _DAT_0044eab4 >> 2 & DAT_0044fab8;
                  _DAT_0044ea78 = _DAT_0044ea74 + _DAT_0044ea70;
                  _DAT_0044ea80 = _DAT_0044eab4 >> 1 & DAT_0044fabc;
                  _DAT_0044ea84 = _DAT_0044ea80 + _DAT_0044ea70;
                  _DAT_0044ea8c = _DAT_0044eab4 - _DAT_0044ea74;
                  _DAT_0044eab0 = _DAT_0044eab4 - _DAT_0044ea70;
                }
              }
              bVar5 = (&DAT_0044d1b8)[uVar10];
              if (0x20 < bVar5) {
                local_c = uVar10;
                FUN_0042f260(DAT_0044b9fc,(bVar5 - 0x20) + *local_24,iVar8,local_1c,
                             (uint)(bVar6 & 1 | 0x10),local_24[0x45],0);
              }
              iVar7 = local_18 + *(int *)((int)this + 0x28060);
              iVar8 = iVar8 + (uint)*(byte *)(iVar7 + 0x14 + (uint)bVar5) + *(int *)(iVar7 + 0xc);
              uVar10 = uVar10 + 1;
              local_c = uVar10;
            } while ((int)uVar10 < (int)(local_2c + local_28));
          }
          lVar15 = __ftol();
          iVar8 = iVar8 + (int)lVar15;
          local_20 = (float)(extraout_ST0_03 - (float10)(int)lVar15);
          bVar4 = FUN_0042d200(param_1,0x44d1b8,(int *)&local_28,&local_2c);
          uVar10 = local_28;
          iVar7 = CONCAT31(extraout_var_08,bVar4);
        }
      }
    }
    local_1c = local_1c + local_24[4];
    iVar7 = FUN_0042ce80(this,(char *)&DAT_0044d1b8);
  } while (iVar7 != 0);
  *(undefined4 *)((int)this + 0x28068) = 0;
  return;
}


// ==== FUN_0042ca40 @ 0042ca40 size=1070

void __thiscall FUN_0042ca40(void *this,int param_1,int *param_2,int param_3)

{
  char *pcVar1;
  int *piVar2;
  char cVar3;
  bool bVar4;
  int iVar5;
  uint uVar6;
  undefined3 extraout_var;
  void *this_00;
  int *piVar7;
  char cVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int local_2c;
  int local_28;
  int local_20;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  if ((DAT_0044e254 & 1) == 0) {
    DAT_0044e254 = DAT_0044e254 | 1;
    FUN_0042b260((undefined4 *)&DAT_0044e258);
    FUN_00438bbd(0x42ce70);
  }
  iVar9 = 0;
  local_4 = 0;
  local_10 = 0;
  local_c = 0;
  local_8 = 0;
  piVar2 = (int *)(*(int *)((int)this + 0x28068) * 0xc010 + 0x10040 + (int)this);
  local_28 = 0;
  local_2c = 0;
  iVar10 = 0;
  local_20 = 0;
  cVar8 = '\0';
  FUN_0042b3c0(&DAT_0044e258,(char *)param_2);
  iVar11 = 0;
  param_2 = piVar2;
LAB_0042cac9:
  do {
    if (cVar8 == '\0') {
      bVar4 = FUN_0042b400(&DAT_0044e258,(uint *)&DAT_0044cd30);
      if (CONCAT31(extraout_var,bVar4) == 0) {
        if (0 < local_c) {
          if (*(char *)((int)piVar2 + iVar11 + 0x4000) == ' ') goto LAB_0042cdfe;
          goto LAB_0042ce0f;
        }
        break;
      }
      local_2c = 0;
      cVar8 = (DAT_0044cd30 != 1) + '\x01';
    }
    else {
      if (cVar8 == '\x01') {
        uVar6 = FUN_0043917d((int)DAT_0044cd34);
        if (uVar6 == 0x43) {
          local_20 = FUN_0043941a(this_00,&DAT_0044d134);
          if (0x10 < local_20) {
            local_20 = 0x10;
          }
        }
        else {
          if (uVar6 == 0x52) {
            iVar5 = iVar11 - iVar9;
            iVar10 = 0;
            *param_2 = iVar9;
            iVar9 = iVar11 + 1;
            param_2[1] = iVar5;
            param_2[2] = local_8;
            param_2[3] = local_4;
            *(undefined1 *)(iVar11 + 0x4000 + (int)piVar2) = 0;
            local_28 = local_28 + 1;
            local_c = 0;
            local_8 = 0;
            local_4 = 0;
            cVar8 = '\0';
            iVar11 = iVar9;
            param_2 = param_2 + 4;
            local_10 = iVar9;
            goto LAB_0042cac9;
          }
          if ((uVar6 == 0x54) && (local_c == 0)) {
            local_4 = FUN_0043941a(this_00,&DAT_0044d134);
            cVar8 = '\0';
            goto LAB_0042cac9;
          }
        }
        cVar8 = '\0';
        goto LAB_0042cac9;
      }
      if (cVar8 == '\x02') {
        if (local_c == 0) {
          cVar3 = (&DAT_0044cd34)[local_2c];
          while (cVar3 == ' ') {
            pcVar1 = &DAT_0044cd35 + local_2c;
            local_2c = local_2c + 1;
            cVar3 = *pcVar1;
          }
        }
        cVar3 = (&DAT_0044cd34)[local_2c];
        if (cVar3 != '\0') {
          do {
            *(char *)((int)piVar2 + iVar11 + 0x4000) = cVar3;
            *(undefined1 *)((int)piVar2 + iVar11 + 0x8000) = (undefined1)local_20;
            iVar10 = iVar10 + (uint)*(byte *)((uint)(byte)(&DAT_0044cd34)[local_2c] +
                                              *(int *)((int)this + 0x28060) + 0x14 + param_1 * 0x118
                                             ) +
                              *(int *)(*(int *)((int)this + 0x28060) + 0xc + param_1 * 0x118);
            iVar9 = local_10;
            if (param_3 < iVar10) {
              local_8 = 1;
              break;
            }
            local_c = local_c + 1;
            iVar5 = local_2c + 1;
            iVar11 = iVar11 + 1;
            cVar3 = (&DAT_0044cd35)[local_2c];
            local_2c = iVar5;
          } while (cVar3 != '\0');
        }
        if ((&DAT_0044cd34)[local_2c] == '\0') {
          cVar8 = '\0';
        }
        else {
          cVar3 = *(char *)((int)piVar2 + iVar11 + 0x4000);
          iVar10 = iVar11;
          while (iVar5 = iVar11, cVar3 != ' ') {
            if (iVar10 <= iVar9) goto LAB_0042cbf8;
            iVar5 = iVar10 + 0x3fff;
            iVar10 = iVar10 + -1;
            cVar3 = *(char *)((int)piVar2 + iVar5);
          }
          if (iVar9 < iVar10) {
            cVar3 = *(char *)((int)piVar2 + iVar10 + 0x4000);
            while (iVar5 = iVar10, cVar3 == ' ') {
              if (iVar10 <= iVar9) goto LAB_0042cbf8;
              iVar5 = iVar10 + 0x3fff;
              iVar10 = iVar10 + -1;
              cVar3 = *(char *)((int)piVar2 + iVar5);
            }
            if (iVar9 < iVar10) {
              iVar5 = iVar10 + 1;
            }
          }
LAB_0042cbf8:
          *param_2 = iVar9;
          param_2[1] = iVar5 - iVar9;
          param_2[2] = local_8;
          param_2[3] = local_4;
          *(undefined1 *)((int)piVar2 + iVar5 + 0x4000) = 0;
          local_2c = local_2c + (iVar5 - iVar11);
          iVar10 = 0;
          cVar3 = *(char *)((int)piVar2 + iVar5 + 0x4001);
          local_28 = local_28 + 1;
          param_2 = param_2 + 4;
          iVar11 = iVar5 + 1;
          for (iVar9 = iVar11; (cVar3 == ' ' && (iVar9 < iVar11)); iVar9 = iVar9 + 1) {
            cVar3 = *(char *)((int)piVar2 + iVar9 + 0x4001);
          }
          local_4 = 0;
          local_c = 0;
          local_8 = 0;
          local_10 = iVar9;
          if (iVar9 < iVar11) {
            iVar5 = iVar9;
            do {
              iVar10 = iVar10 + (uint)*(byte *)((uint)*(byte *)((int)piVar2 + iVar5 + 0x4000) +
                                                *(int *)((int)this + 0x28060) + 0x14 +
                                               param_1 * 0x118) +
                                *(int *)(*(int *)((int)this + 0x28060) + 0xc + param_1 * 0x118);
              iVar5 = iVar5 + 1;
              local_c = local_c + 1;
            } while (iVar5 < iVar11);
          }
        }
        goto LAB_0042cac9;
      }
    }
  } while (cVar8 != '\x03');
  goto LAB_0042ce3c;
  while (iVar10 = iVar11 + 0x3fff, iVar11 = iVar11 + -1, *(char *)((int)piVar2 + iVar10) == ' ') {
LAB_0042cdfe:
    if (iVar11 <= iVar9) break;
  }
  iVar11 = iVar11 + 1;
LAB_0042ce0f:
  *(undefined1 *)((int)piVar2 + iVar11 + 0x4000) = 0;
  piVar7 = piVar2 + local_28 * 4;
  local_28 = local_28 + 1;
  *piVar7 = iVar9;
  piVar7[1] = iVar11 - iVar9;
  piVar7[2] = local_8;
  piVar7[3] = local_4;
LAB_0042ce3c:
  piVar2[0x3001] = 0;
  piVar2[0x3000] = local_28;
  piVar2[0x3002] = param_3;
  piVar2[0x3003] = param_1;
  return;
}


// ==== FUN_0042ce80 @ 0042ce80 size=187

undefined4 __thiscall FUN_0042ce80(void *this,char *param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int *piVar7;
  char *pcVar8;
  char *pcVar9;
  
  iVar6 = *(int *)((int)this + 0x28068) * 0xc010;
  iVar2 = *(int *)(iVar6 + 0x1c044 + (int)this);
  iVar3 = iVar6 + 0x10040;
  piVar7 = (int *)((int)this + iVar2 * 0x10 + iVar3);
  if (iVar2 == *(int *)((int)this + iVar6 + 0x1c040)) {
    for (iVar3 = 0x102; iVar3 != 0; iVar3 = iVar3 + -1) {
      param_1[0] = '\0';
      param_1[1] = '\0';
      param_1[2] = '\0';
      param_1[3] = '\0';
      param_1 = param_1 + 4;
    }
    return 0;
  }
  uVar5 = piVar7[1];
  pcVar8 = (char *)((int)this + *piVar7 + 0x8000 + iVar3);
  pcVar9 = param_1 + 0x200;
  for (uVar4 = uVar5 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
    *(undefined4 *)pcVar9 = *(undefined4 *)pcVar8;
    pcVar8 = pcVar8 + 4;
    pcVar9 = pcVar9 + 4;
  }
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar9 = *pcVar8;
    pcVar8 = pcVar8 + 1;
    pcVar9 = pcVar9 + 1;
  }
  uVar5 = 0xffffffff;
  pcVar8 = (char *)((int)this + *piVar7 + 0x4000 + iVar3);
  do {
    pcVar9 = pcVar8;
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    pcVar9 = pcVar8 + 1;
    cVar1 = *pcVar8;
    pcVar8 = pcVar9;
  } while (cVar1 != '\0');
  uVar5 = ~uVar5;
  pcVar8 = pcVar9 + -uVar5;
  pcVar9 = param_1;
  for (uVar4 = uVar5 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
    *(undefined4 *)pcVar9 = *(undefined4 *)pcVar8;
    pcVar8 = pcVar8 + 4;
    pcVar9 = pcVar9 + 4;
  }
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar9 = *pcVar8;
    pcVar8 = pcVar8 + 1;
    pcVar9 = pcVar9 + 1;
  }
  *(int *)(param_1 + 0x400) = piVar7[2];
  *(int *)(param_1 + 0x404) = piVar7[3];
  *(int *)((int)this + iVar6 + 0x1c044) = *(int *)((int)this + iVar6 + 0x1c044) + 1;
  return 1;
}


// ==== FUN_0042cf40 @ 0042cf40 size=483

void __thiscall FUN_0042cf40(void *this,undefined4 *param_1)

{
  int *piVar1;
  float fVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  int iVar8;
  int local_8;
  
  if ((DAT_0044c118 & 1) == 0) {
    DAT_0044c118 = DAT_0044c118 | 1;
    FUN_0042b260((undefined4 *)&DAT_0044c120);
    FUN_00438bbd(0x42d130);
  }
  puVar7 = param_1;
  for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar7 = 0;
    puVar7 = puVar7 + 1;
  }
  local_8 = 0;
  iVar5 = *(int *)((int)this + 0x28068) * 0xc010;
  piVar1 = (int *)(iVar5 + 0x10040 + (int)this);
  piVar3 = piVar1;
  if (0 < *(int *)(iVar5 + 0x1c040 + (int)this)) {
    do {
      if (piVar3[2] == 0) {
        iVar5 = FUN_0042bad0(this,piVar1[0x3003],(byte *)((int)piVar1 + *piVar3 + 0x4000));
        if ((int)param_1[2] < iVar5) {
          param_1[2] = iVar5;
        }
        fVar2 = (float)(int)((uint)*(byte *)(*(int *)((int)this + 0x28060) + 0x34 +
                                            piVar1[0x3003] * 0x118) +
                            *(int *)(*(int *)((int)this + 0x28060) + piVar1[0x3003] * 0x118 + 0xc));
        if ((float)param_1[5] < fVar2) {
          param_1[5] = fVar2;
        }
      }
      else {
        iVar6 = 0;
        FUN_0042b2a0(&DAT_0044c120,(char *)((int)piVar1 + *piVar3 + 0x4000));
        iVar4 = FUN_0042b2e0(&DAT_0044c120,&DAT_0044cb30,&DAT_00444e5c);
        iVar5 = 0;
        if (iVar4 != 0) {
          do {
            iVar8 = iVar5;
            iVar5 = FUN_0042bad0(this,piVar1[0x3003],&DAT_0044cb30);
            iVar6 = iVar6 + iVar5;
            iVar5 = iVar8 + 1;
            iVar4 = FUN_0042b2e0(&DAT_0044c120,&DAT_0044cb30,&DAT_00444e5c);
          } while (iVar4 != 0);
          if (1 < iVar5) {
            param_1[2] = piVar1[0x3002];
            fVar2 = (float)((piVar1[0x3002] - iVar6) + 1) / (float)iVar8;
            if ((float)param_1[5] < fVar2) {
              param_1[5] = fVar2;
            }
          }
        }
      }
      local_8 = local_8 + 1;
      piVar3 = piVar3 + 4;
    } while (local_8 < piVar1[0x3000]);
  }
  param_1[3] = *(int *)(*(int *)((int)this + 0x28060) + 0x10 + piVar1[0x3003] * 0x118) *
               piVar1[0x3000];
  param_1[4] = piVar1[0x3000];
  return;
}


// ==== FUN_0042d140 @ 0042d140 size=170

undefined4 __thiscall FUN_0042d140(void *this,int param_1,undefined4 param_2)

{
  switch(param_2) {
  case 1:
    return *(undefined4 *)(*(int *)((int)this + 0x28060) + param_1 * 0x118);
  case 2:
    return *(undefined4 *)(*(int *)((int)this + 0x28060) + 4 + param_1 * 0x118);
  case 3:
    return *(undefined4 *)(*(int *)((int)this + 0x28060) + 8 + param_1 * 0x118);
  case 4:
    return *(undefined4 *)(*(int *)((int)this + 0x28060) + 0xc + param_1 * 0x118);
  case 5:
    return *(undefined4 *)(*(int *)((int)this + 0x28060) + 0x10 + param_1 * 0x118);
  default:
    return 0;
  }
}


// ==== FUN_0042d200 @ 0042d200 size=82

bool FUN_0042d200(undefined4 param_1,int param_2,int *param_3,int *param_4)

{
  int iVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  
  iVar3 = *param_3 + *param_4;
  cVar2 = *(char *)(iVar3 + param_2);
  while (cVar2 == ' ') {
    iVar1 = iVar3 + 1;
    iVar3 = iVar3 + 1;
    cVar2 = *(char *)(iVar1 + param_2);
  }
  pcVar4 = (char *)(param_2 + iVar3);
  *param_3 = iVar3;
  *param_4 = 0;
  cVar2 = *pcVar4;
  while ((cVar2 != ' ' && (cVar2 != '\0'))) {
    pcVar4 = pcVar4 + 1;
    *param_4 = *param_4 + 1;
    cVar2 = *pcVar4;
  }
  return *param_4 != 0;
}


// ==== FUN_0042d260 @ 0042d260 size=74

undefined4 * __fastcall FUN_0042d260(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_1 + 1;
  for (iVar1 = 0x5200; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x5201;
  for (iVar1 = 0x510; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *param_1 = 0;
  param_1[0x5711] = 0;
  param_1[0x5712] = 0;
  param_1[0x5713] = 0;
  param_1[0x5714] = 0;
  *(undefined2 *)((int)param_1 + 0x15e6a) = 0;
  *(undefined2 *)(param_1 + 0x579a) = 0xf81f;
  return param_1;
}


// ==== FUN_0042d2b0 @ 0042d2b0 size=133

undefined4 __fastcall FUN_0042d2b0(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined *puVar4;
  
  FUN_0042d340(param_1);
  puVar4 = &DAT_004426b8;
  iVar1 = DirectDrawCreateEx(0,param_1,&DAT_004426b8,0);
  if (iVar1 < 0) {
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x25,39000,iVar1)
    ;
    return uVar2;
  }
  iVar1 = (**(code **)(*(int *)*param_1 + 0x50))((int *)*param_1,puVar4,0x13);
  if (iVar1 < 0) {
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x29,0x9859,iVar1
                        );
    return uVar2;
  }
  piVar3 = param_1 + 0x571a;
  for (iVar1 = 0x80; iVar1 != 0; iVar1 = iVar1 + -1) {
    *piVar3 = 0;
    piVar3 = piVar3 + 1;
  }
  FUN_00431420((byte *)0x0);
  return 1;
}


// ==== FUN_0042d340 @ 0042d340 size=35

void __fastcall FUN_0042d340(int *param_1)

{
  int *piVar1;
  
  FUN_0042e380(param_1);
  FUN_0042d670(param_1);
  piVar1 = (int *)*param_1;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  *param_1 = 0;
  return;
}


// ==== FUN_0042d370 @ 0042d370 size=758

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __thiscall FUN_0042d370(void *this,undefined4 param_1,undefined4 param_2)

{
  ushort uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  uint uVar4;
  int **ppiVar5;
  int *apiStack_a4 [6];
  
  apiStack_a4[5] = (int *)0x42d37e;
  FUN_0042d670(this);
                    /* WARNING: Load size is inaccurate */
  apiStack_a4[0] = *this;
  apiStack_a4[5] = (int *)0x0;
  apiStack_a4[4] = (int *)0x0;
  apiStack_a4[3] = (int *)0x10;
  apiStack_a4[2] = (int *)param_2;
  apiStack_a4[1] = (int *)param_1;
  iVar2 = (**(code **)(*apiStack_a4[0] + 0x54))();
  if (iVar2 < 0) {
    uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x52,0x985a,iVar2
                        );
    return uVar3;
  }
  ppiVar5 = apiStack_a4 + 4;
  for (iVar2 = 0x1f; iVar2 != 0; iVar2 = iVar2 + -1) {
    *ppiVar5 = (int *)0x0;
    ppiVar5 = ppiVar5 + 1;
  }
                    /* WARNING: Load size is inaccurate */
  apiStack_a4[4] = (int *)0x7c;
  apiStack_a4[5] = (int *)0x1;
  iVar2 = (**(code **)(**this + 0x18))(*this,apiStack_a4 + 4,(undefined4 *)((int)this + 4),0);
  if (iVar2 < 0) {
    uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x5a,0x985c,iVar2
                        );
    return uVar3;
  }
  iVar2 = FUN_0042d970(this,0);
  if (iVar2 != 0) {
    ppiVar5 = apiStack_a4;
    for (iVar2 = 0x1f; iVar2 != 0; iVar2 = iVar2 + -1) {
      *ppiVar5 = (int *)0x0;
      ppiVar5 = ppiVar5 + 1;
    }
    apiStack_a4[0] = (int *)0x7c;
    apiStack_a4[3] = (int *)0x100;
    apiStack_a4[2] = (int *)0x100;
                    /* WARNING: Load size is inaccurate */
    apiStack_a4[1] = (int *)0x7;
    iVar2 = (**(code **)(**this + 0x18))(*this,apiStack_a4,(undefined4 *)((int)this + 0x1484),0);
    if (iVar2 < 0) {
      uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x68,0x985d,
                           iVar2);
      return uVar3;
    }
    iVar2 = FUN_0042d970(this,1);
    if (iVar2 != 0) {
      FUN_0042da30((int)this);
      uVar1 = *(ushort *)((int)this + 0x15e68);
      uVar4 = CONCAT22(extraout_var,uVar1);
      if (*(int *)((int)this + 0x15c54) != 0) {
        if (*(int *)((int)this + 0x15c64) == 6) {
          uVar4 = uVar1 >> 5 & 0x3f;
        }
        else {
          uVar4 = uVar1 >> 6 & 0x1f;
        }
        uVar4 = (uVar1 & 0x1f) << ((byte)*(undefined4 *)((int)this + 0x15c60) & 0x1f) |
                uVar4 << ((byte)*(undefined4 *)((int)this + 0x15c5c) & 0x1f) |
                (uint)(uVar1 >> 0xb) << ((byte)*(undefined4 *)((int)this + 0x15c58) & 0x1f);
      }
      iVar2 = FUN_0042ead0(this,*(int **)((int)this + 4),uVar4);
      if (iVar2 != 0) {
        uVar1 = *(ushort *)((int)this + 0x15e68);
        uVar4 = CONCAT22((short)((uint)iVar2 >> 0x10),uVar1);
        if (*(int *)((int)this + 0x15c54) != 0) {
          if (*(int *)((int)this + 0x15c64) == 6) {
            uVar4 = uVar1 >> 5 & 0x3f;
          }
          else {
            uVar4 = uVar1 >> 6 & 0x1f;
          }
          uVar4 = (uVar1 & 0x1f) << ((byte)*(undefined4 *)((int)this + 0x15c60) & 0x1f) |
                  uVar4 << ((byte)*(undefined4 *)((int)this + 0x15c5c) & 0x1f) |
                  (uint)(uVar1 >> 0xb) << ((byte)*(undefined4 *)((int)this + 0x15c58) & 0x1f);
        }
        iVar2 = FUN_0042ead0(this,*(int **)((int)this + 0x1484),uVar4);
        if (iVar2 != 0) {
          uVar4 = 0xffff;
          if (*(short *)((int)this + 0x15e6a) != -1) {
            *(undefined2 *)((int)this + 0x15e6a) = 0xffff;
            if (*(int *)((int)this + 0x15c54) != 0) {
              uVar4 = (-(uint)(*(int *)((int)this + 0x15c64) != 6) & 0xffffffe0) + 0x3f <<
                      ((byte)*(undefined4 *)((int)this + 0x15c5c) & 0x1f) |
                      0x1f << ((byte)*(undefined4 *)((int)this + 0x15c60) & 0x1f) |
                      0x1f << ((byte)*(undefined4 *)((int)this + 0x15c58) & 0x1f);
            }
            _DAT_0044eab4 = uVar4 & 0xffff;
            _DAT_0044ea70 = _DAT_0044eab4 >> 3 & DAT_0044fac0;
            _DAT_0044ea74 = _DAT_0044eab4 >> 2 & DAT_0044fab8;
            _DAT_0044ea78 = _DAT_0044ea74 + _DAT_0044ea70;
            _DAT_0044ea80 = _DAT_0044eab4 >> 1 & DAT_0044fabc;
            _DAT_0044ea84 = _DAT_0044ea80 + _DAT_0044ea70;
            _DAT_0044ea8c = _DAT_0044eab4 - _DAT_0044ea74;
            _DAT_0044eab0 = _DAT_0044eab4 - _DAT_0044ea70;
          }
          return 1;
        }
      }
    }
  }
  return 0;
}


// ==== FUN_0042d670 @ 0042d670 size=97

void __fastcall FUN_0042d670(void *param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  
  piVar1 = *(int **)((int)param_1 + 4);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  piVar1 = *(int **)((int)param_1 + 0x1484);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  iVar2 = 2;
  do {
    FUN_0042d860(param_1,iVar2);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x10);
  puVar3 = (undefined4 *)((int)param_1 + 4);
  for (iVar2 = 0x5200; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = 0;
    puVar3 = puVar3 + 1;
  }
  *(undefined4 *)((int)param_1 + 0x15c44) = 0;
  *(undefined4 *)((int)param_1 + 0x15c4c) = 0;
  *(undefined2 *)((int)param_1 + 0x15e68) = 0xf81f;
  *(undefined2 *)((int)param_1 + 0x15e6a) = 0;
  return;
}


