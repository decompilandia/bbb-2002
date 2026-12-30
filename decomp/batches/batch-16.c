// ==== FUN_00430ea0 @ 00430ea0 size=1367

/* WARNING (jumptable): Unable to track spacebase fully for stack */

void FUN_00430ea0(uint *param_1,uint *param_2,undefined4 param_3)

{
  undefined2 *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  switch(param_3) {
  case 1:
    uVar3 = (uint)(byte)param_1[1];
    uVar4 = *param_1;
    while (uVar4 != 0xffffffff) {
      uVar2 = (&DAT_0044eab8)[uVar4 & 0xffff];
      param_2 = (uint *)((int)param_2 + (uVar2 - ((int)uVar4 >> 0x10)));
      param_1 = (uint *)((int)param_1 + uVar3 + 5);
      if (uVar3 != 0) {
        if (((uint)param_2 & 3) != 0) {
          puVar1 = (undefined2 *)((int)param_2 + -2);
          param_2 = (uint *)((int)param_2 + -2);
          uVar2 = CONCAT22((short)(uVar2 >> 0x10),*puVar1) >> 3 & DAT_0044fac0;
          uVar3 = uVar3 - 1;
          *(short *)param_2 = (short)uVar2;
        }
        while (3 < uVar3) {
          uVar2 = param_2[-1] >> 3 & DAT_0044fac0;
          uVar4 = param_2[-2] >> 3 & DAT_0044fac0;
          param_2[-1] = uVar2;
          param_2[-2] = uVar4;
          param_2 = param_2 + -2;
          uVar3 = uVar3 - 4;
        }
        for (; uVar3 != 0; uVar3 = uVar3 - 1) {
          puVar1 = (undefined2 *)((int)param_2 + -2);
          param_2 = (uint *)((int)param_2 + -2);
          uVar2 = CONCAT22((short)(uVar2 >> 0x10),*puVar1) >> 3 & DAT_0044fac0;
          *(short *)param_2 = (short)uVar2;
        }
      }
      uVar3 = CONCAT31((int3)(uVar3 >> 8),(char)param_1[1]);
      uVar4 = *param_1;
    }
    break;
  case 2:
    uVar3 = (uint)(byte)param_1[1];
    uVar4 = *param_1;
    while (uVar4 != 0xffffffff) {
      uVar2 = (&DAT_0044eab8)[uVar4 & 0xffff];
      param_2 = (uint *)((int)param_2 + (uVar2 - ((int)uVar4 >> 0x10)));
      param_1 = (uint *)((int)param_1 + uVar3 + 5);
      if (uVar3 != 0) {
        if (((uint)param_2 & 3) != 0) {
          puVar1 = (undefined2 *)((int)param_2 + -2);
          param_2 = (uint *)((int)param_2 + -2);
          uVar2 = CONCAT22((short)(uVar2 >> 0x10),*puVar1) >> 2 & DAT_0044fab8;
          uVar3 = uVar3 - 1;
          *(short *)param_2 = (short)uVar2;
        }
        while (3 < uVar3) {
          uVar2 = param_2[-1] >> 2 & DAT_0044fab8;
          uVar4 = param_2[-2] >> 2 & DAT_0044fab8;
          param_2[-1] = uVar2;
          param_2[-2] = uVar4;
          param_2 = param_2 + -2;
          uVar3 = uVar3 - 4;
        }
        for (; uVar3 != 0; uVar3 = uVar3 - 1) {
          puVar1 = (undefined2 *)((int)param_2 + -2);
          param_2 = (uint *)((int)param_2 + -2);
          uVar2 = CONCAT22((short)(uVar2 >> 0x10),*puVar1) >> 2 & DAT_0044fab8;
          *(short *)param_2 = (short)uVar2;
        }
      }
      uVar3 = CONCAT31((int3)(uVar3 >> 8),(char)param_1[1]);
      uVar4 = *param_1;
    }
    break;
  case 3:
    uVar3 = (uint)(byte)param_1[1];
    uVar4 = *param_1;
    while (uVar4 != 0xffffffff) {
      uVar2 = (&DAT_0044eab8)[uVar4 & 0xffff];
      param_2 = (uint *)((int)param_2 + (uVar2 - ((int)uVar4 >> 0x10)));
      param_1 = (uint *)((int)param_1 + uVar3 + 5);
      if (uVar3 != 0) {
        if (((uint)param_2 & 3) != 0) {
          uVar4 = CONCAT22((short)(uVar2 >> 0x10),*(undefined2 *)((int)param_2 + -2));
          param_2 = (uint *)((int)param_2 + -2);
          uVar2 = (uVar4 >> 2 & DAT_0044fab8) + (uVar4 >> 3 & DAT_0044fac0);
          uVar3 = uVar3 - 1;
          *(short *)param_2 = (short)uVar2;
        }
        while (3 < uVar3) {
          uVar5 = param_2[-2] >> 3 & DAT_0044fac0;
          uVar4 = param_2[-2] >> 2 & DAT_0044fab8;
          uVar2 = (param_2[-1] >> 2 & DAT_0044fab8) + (param_2[-1] >> 3 & DAT_0044fac0);
          param_2[-1] = uVar2;
          param_2[-2] = uVar4 + uVar5;
          param_2 = param_2 + -2;
          uVar3 = uVar3 - 4;
        }
        for (; uVar3 != 0; uVar3 = uVar3 - 1) {
          uVar4 = CONCAT22((short)(uVar2 >> 0x10),*(undefined2 *)((int)param_2 + -2));
          param_2 = (uint *)((int)param_2 + -2);
          uVar2 = (uVar4 >> 2 & DAT_0044fab8) + (uVar4 >> 3 & DAT_0044fac0);
          *(short *)param_2 = (short)uVar2;
        }
      }
      uVar3 = CONCAT31((int3)(uVar3 >> 8),(char)param_1[1]);
      uVar4 = *param_1;
    }
    break;
  case 4:
    uVar3 = (uint)(byte)param_1[1];
    uVar4 = *param_1;
    while (uVar4 != 0xffffffff) {
      uVar2 = (&DAT_0044eab8)[uVar4 & 0xffff];
      param_2 = (uint *)((int)param_2 + (uVar2 - ((int)uVar4 >> 0x10)));
      param_1 = (uint *)((int)param_1 + uVar3 + 5);
      if (uVar3 != 0) {
        if (((uint)param_2 & 3) != 0) {
          puVar1 = (undefined2 *)((int)param_2 + -2);
          param_2 = (uint *)((int)param_2 + -2);
          uVar2 = CONCAT22((short)(uVar2 >> 0x10),*puVar1) >> 1 & DAT_0044fabc;
          uVar3 = uVar3 - 1;
          *(short *)param_2 = (short)uVar2;
        }
        while (3 < uVar3) {
          uVar2 = param_2[-1] >> 1 & DAT_0044fabc;
          uVar4 = param_2[-2] >> 1 & DAT_0044fabc;
          param_2[-1] = uVar2;
          param_2[-2] = uVar4;
          param_2 = param_2 + -2;
          uVar3 = uVar3 - 4;
        }
        for (; uVar3 != 0; uVar3 = uVar3 - 1) {
          puVar1 = (undefined2 *)((int)param_2 + -2);
          param_2 = (uint *)((int)param_2 + -2);
          uVar2 = CONCAT22((short)(uVar2 >> 0x10),*puVar1) >> 1 & DAT_0044fabc;
          *(short *)param_2 = (short)uVar2;
        }
      }
      uVar3 = CONCAT31((int3)(uVar3 >> 8),(char)param_1[1]);
      uVar4 = *param_1;
    }
    break;
  case 5:
    uVar3 = (uint)(byte)param_1[1];
    uVar4 = *param_1;
    while (uVar4 != 0xffffffff) {
      uVar2 = (&DAT_0044eab8)[uVar4 & 0xffff];
      param_2 = (uint *)((int)param_2 + (uVar2 - ((int)uVar4 >> 0x10)));
      param_1 = (uint *)((int)param_1 + uVar3 + 5);
      if (uVar3 != 0) {
        if (((uint)param_2 & 3) != 0) {
          uVar4 = CONCAT22((short)(uVar2 >> 0x10),*(undefined2 *)((int)param_2 + -2));
          param_2 = (uint *)((int)param_2 + -2);
          uVar2 = (uVar4 >> 1 & DAT_0044fabc) + (uVar4 >> 3 & DAT_0044fac0);
          uVar3 = uVar3 - 1;
          *(short *)param_2 = (short)uVar2;
        }
        while (3 < uVar3) {
          uVar5 = param_2[-2] >> 3 & DAT_0044fac0;
          uVar4 = param_2[-2] >> 1 & DAT_0044fabc;
          uVar2 = (param_2[-1] >> 1 & DAT_0044fabc) + (param_2[-1] >> 3 & DAT_0044fac0);
          param_2[-1] = uVar2;
          param_2[-2] = uVar4 + uVar5;
          param_2 = param_2 + -2;
          uVar3 = uVar3 - 4;
        }
        for (; uVar3 != 0; uVar3 = uVar3 - 1) {
          uVar4 = CONCAT22((short)(uVar2 >> 0x10),*(undefined2 *)((int)param_2 + -2));
          param_2 = (uint *)((int)param_2 + -2);
          uVar2 = (uVar4 >> 1 & DAT_0044fabc) + (uVar4 >> 3 & DAT_0044fac0);
          *(short *)param_2 = (short)uVar2;
        }
      }
      uVar3 = CONCAT31((int3)(uVar3 >> 8),(char)param_1[1]);
      uVar4 = *param_1;
    }
    break;
  case 6:
    uVar3 = (uint)(byte)param_1[1];
    uVar4 = *param_1;
    while (uVar4 != 0xffffffff) {
      uVar2 = (&DAT_0044eab8)[uVar4 & 0xffff];
      param_2 = (uint *)((int)param_2 + (uVar2 - ((int)uVar4 >> 0x10)));
      param_1 = (uint *)((int)param_1 + uVar3 + 5);
      if (uVar3 != 0) {
        if (((uint)param_2 & 3) != 0) {
          uVar2 = CONCAT22((short)(uVar2 >> 0x10),*(undefined2 *)((int)param_2 + -2));
          param_2 = (uint *)((int)param_2 + -2);
          uVar2 = uVar2 - (uVar2 >> 2 & DAT_0044fab8);
          uVar3 = uVar3 - 1;
          *(short *)param_2 = (short)uVar2;
        }
        while (3 < uVar3) {
          uVar4 = param_2[-2] >> 2 & DAT_0044fab8;
          uVar2 = param_2[-1] - (param_2[-1] >> 2 & DAT_0044fab8);
          param_2[-1] = uVar2;
          param_2[-2] = param_2[-2] - uVar4;
          param_2 = param_2 + -2;
          uVar3 = uVar3 - 4;
        }
        for (; uVar3 != 0; uVar3 = uVar3 - 1) {
          uVar2 = CONCAT22((short)(uVar2 >> 0x10),*(undefined2 *)((int)param_2 + -2));
          param_2 = (uint *)((int)param_2 + -2);
          uVar2 = uVar2 - (uVar2 >> 2 & DAT_0044fab8);
          *(short *)param_2 = (short)uVar2;
        }
      }
      uVar3 = CONCAT31((int3)(uVar3 >> 8),(char)param_1[1]);
      uVar4 = *param_1;
    }
    break;
  case 7:
    uVar3 = (uint)(byte)param_1[1];
    uVar4 = *param_1;
    while (uVar4 != 0xffffffff) {
      uVar2 = (&DAT_0044eab8)[uVar4 & 0xffff];
      param_2 = (uint *)((int)param_2 + (uVar2 - ((int)uVar4 >> 0x10)));
      param_1 = (uint *)((int)param_1 + uVar3 + 5);
      if (uVar3 != 0) {
        if (((uint)param_2 & 3) != 0) {
          uVar2 = CONCAT22((short)(uVar2 >> 0x10),*(undefined2 *)((int)param_2 + -2));
          param_2 = (uint *)((int)param_2 + -2);
          uVar2 = uVar2 - (uVar2 >> 3 & DAT_0044fac0);
          uVar3 = uVar3 - 1;
          *(short *)param_2 = (short)uVar2;
        }
        while (3 < uVar3) {
          uVar4 = param_2[-2] >> 3 & DAT_0044fac0;
          uVar2 = param_2[-1] - (param_2[-1] >> 3 & DAT_0044fac0);
          param_2[-1] = uVar2;
          param_2[-2] = param_2[-2] - uVar4;
          param_2 = param_2 + -2;
          uVar3 = uVar3 - 4;
        }
        for (; uVar3 != 0; uVar3 = uVar3 - 1) {
          uVar2 = CONCAT22((short)(uVar2 >> 0x10),*(undefined2 *)((int)param_2 + -2));
          param_2 = (uint *)((int)param_2 + -2);
          uVar2 = uVar2 - (uVar2 >> 3 & DAT_0044fac0);
          *(short *)param_2 = (short)uVar2;
        }
      }
      uVar3 = CONCAT31((int3)(uVar3 >> 8),(char)param_1[1]);
      uVar4 = *param_1;
    }
  }
  return;
}


// ==== FUN_00431420 @ 00431420 size=179

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00431420(byte *param_1)

{
  byte *pbVar1;
  
  if (param_1 == (byte *)0x0) {
    _DAT_0044ea90 = &DAT_00431473;
    _DAT_0044ea94 = &DAT_00431499;
    _DAT_0044ea98 = &DAT_004314c2;
    _DAT_0044ea9c = &DAT_004314f7;
    _DAT_0044eaa0 = &DAT_0043151f;
    _DAT_0044eaa4 = &DAT_00431555;
    _DAT_0044eaa8 = &DAT_0043157e;
    _DAT_0044eaac = &DAT_004315a7;
  }
  else {
    while (pbVar1 = param_1 + 4, *(int *)param_1 != -1) {
      param_1 = param_1 + 5;
      if (*pbVar1 != 0) {
                    /* WARNING: Could not recover jumptable at 0x0043146c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (**(code **)(&DAT_0044ea90 + (uint)(*param_1 >> 5) * 4))();
        return;
      }
    }
  }
  return;
}


// ==== FUN_00431630 @ 00431630 size=130

int __fastcall FUN_00431630(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  
  *(undefined4 *)(param_1 + 0x40f9c) = 0;
  *(undefined4 *)(param_1 + 0x40fa0) = 0;
  *(undefined4 *)(param_1 + 0x40f98) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x40fa4) = 0;
  *(undefined4 *)(param_1 + 0x40fa8) = 0;
  puVar2 = (undefined4 *)(param_1 + 0x81c0);
  iVar3 = 8;
  do {
    puVar4 = puVar2 + -0x2070;
    for (iVar1 = 0x207c; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar4 = 0;
      puVar4 = puVar4 + 1;
    }
    puVar2[-4] = 1;
    *puVar2 = 0xffffffff;
    puVar2[1] = 0xffffffff;
    puVar2 = puVar2 + 0x207c;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  InitializeCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x40f80));
  FUN_004335a0(0,(int *)0x0,0,0,0);
  return param_1;
}


// ==== FUN_004316c0 @ 004316c0 size=79

undefined4 __fastcall FUN_004316c0(void *param_1)

{
  int iVar1;
  undefined4 uVar2;
  HANDLE pvVar3;
  
  FUN_00431710(param_1);
  iVar1 = FUN_0042d9f0(DAT_0044b9fc,0,3);
  if (iVar1 != 0x10) {
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Paf_cpp_0044515c,0x3d,47000,0);
    return uVar2;
  }
  pvVar3 = CreateEventA((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCSTR)0x0);
  *(HANDLE *)((int)param_1 + 0x40fa0) = pvVar3;
  return 1;
}


// ==== FUN_00431710 @ 00431710 size=142

void __fastcall FUN_00431710(void *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  
  iVar4 = 0;
  piVar3 = (int *)((int)param_1 + 0x81b0);
  do {
    if (*piVar3 == 2) {
      FUN_00431ba0(param_1);
    }
    else if (*piVar3 == 3) {
      FUN_00431ca0(param_1,iVar4 + 1);
    }
    iVar4 = iVar4 + 1;
    piVar3 = piVar3 + 0x207c;
  } while (iVar4 < 8);
  if (*(int *)((int)param_1 + 0x40fa0) != 0) {
    CloseHandle(*(HANDLE *)((int)param_1 + 0x40fa0));
  }
  *(undefined4 *)((int)param_1 + 0x40fa0) = 0;
  puVar2 = (undefined4 *)((int)param_1 + 0x81c0);
  iVar4 = 8;
  do {
    puVar5 = puVar2 + -0x2070;
    for (iVar1 = 0x207c; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
    puVar2[-4] = 1;
    *puVar2 = 0xffffffff;
    puVar2[1] = 0xffffffff;
    puVar2 = puVar2 + 0x207c;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  return;
}


// ==== FUN_004317a0 @ 004317a0 size=1015

int __thiscall FUN_004317a0(void *this,LPCSTR param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  HANDLE pvVar3;
  DWORD DVar4;
  undefined4 *puVar5;
  int *piVar6;
  int iVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  longlong lVar11;
  DWORD DStack_4;
  
  FUN_00431ba0(this);
  iVar2 = 0;
  piVar6 = (int *)((int)this + 0x81b0);
  while (*piVar6 != 1) {
    iVar2 = iVar2 + 1;
    piVar6 = piVar6 + 0x207c;
    if (7 < iVar2) {
      return 0;
    }
  }
  if (iVar2 == -1) {
    return 0;
  }
  puVar8 = (undefined4 *)(iVar2 * 0x81f0 + (int)this);
  puVar8[0x206c] = 2;
  pvVar3 = CreateFileA(param_1,0x80000000,0,(LPSECURITY_ATTRIBUTES)0x0,3,0x20000000,(HANDLE)0x0);
  *(HANDLE *)((int)this + 0x40f98) = pvVar3;
  if (pvVar3 == (HANDLE)0xffffffff) {
    DVar4 = GetLastError();
    iVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Paf_cpp_0044515c,0x84,0xb799,DVar4)
    ;
    return iVar2;
  }
  puVar5 = FUN_00429480(&DAT_00449350,0x8000,s_E__WORK_VSS_API_DirectX_Paf_cpp_0044515c,0x87);
  if (puVar5 == (undefined4 *)0x0) {
    iVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Paf_cpp_0044515c,0x88,0xb79a,0);
    return iVar2;
  }
  ReadFile(*(HANDLE *)((int)this + 0x40f98),(undefined4 *)((uint)(puVar5 + 0x1000) & 0xffffc000),
           0x4000,&DStack_4,(LPOVERLAPPED)0x0);
  SetFilePointer(*(HANDLE *)((int)this + 0x40f98),0,(PLONG)0x0,0);
  puVar9 = (undefined4 *)((uint)(puVar5 + 0x1000) & 0xffffc000);
  puVar10 = puVar8;
  for (iVar7 = 0x20; iVar7 != 0; iVar7 = iVar7 + -1) {
    *puVar10 = *puVar9;
    puVar9 = puVar9 + 1;
    puVar10 = puVar10 + 1;
  }
  FUN_00429a40(&DAT_00449350,(int)puVar5,s_E__WORK_VSS_API_DirectX_Paf_cpp_0044515c,0x8d);
  if (((int)puVar8[7] <= param_2) || (param_2 < -1)) {
    param_2 = -1;
  }
  if (((int)puVar8[8] <= param_3) || (param_3 < -1)) {
    param_3 = -1;
  }
  iVar7 = FUN_0042d6e0(DAT_0044b9fc,puVar8[3],puVar8[4],1,-1);
  *(short *)(puVar8 + 0x2064) = (short)iVar7;
  if ((short)iVar7 == 0) {
    iVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Paf_cpp_0044515c,0x97,0xb79b,0);
    return iVar2;
  }
  if ((int)(puVar8[0xc] + puVar8[6] + puVar8[0xb]) < puVar8[6] * 4) {
    iVar7 = puVar8[6] << 2;
  }
  else {
    iVar7 = puVar8[0xc] + puVar8[6] + puVar8[0xb];
  }
  puVar8[0x2076] = iVar7;
  iVar1 = puVar8[0xb] * 3;
  iVar7 = puVar8[0x2076];
  if (iVar7 == iVar1 || SBORROW4(iVar7,iVar1) != iVar7 + puVar8[0xb] * -3 < 0) {
    iVar7 = puVar8[0xb] * 3;
  }
  else {
    iVar7 = puVar8[0x2076];
  }
  puVar8[0x2076] = iVar7;
  lVar11 = __ftol();
  puVar8[0x2076] = (int)lVar11;
  puVar8[0x2076] = puVar8[0x2076] + 0x4000 & 0xffffc000;
  puVar5 = FUN_00429480(&DAT_00449350,puVar8[0x2076] + 0x4000 + puVar8[0xb],
                        s_E__WORK_VSS_API_DirectX_Paf_cpp_0044515c,0x9e);
  puVar8[0x2062] = puVar5;
  if (puVar5 == (undefined4 *)0x0) {
    iVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Paf_cpp_0044515c,0x9f,0xb79a,0);
    return iVar2;
  }
  puVar8[0x2063] = puVar8[0x2062] + 0x4000 & 0xffffc000;
  if (((puVar8[0xd] == 0xffff) || (param_2 == -1)) || (DAT_00448360 == (void *)0x0)) {
    puVar8[0x2070] = 0xffffffff;
  }
  else {
    pvVar3 = CreateEventA((LPSECURITY_ATTRIBUTES)0x0,1,0,(LPCSTR)0x0);
    puVar8[0x20] = pvVar3;
    pvVar3 = CreateEventA((LPSECURITY_ATTRIBUTES)0x0,1,0,(LPCSTR)0x0);
    puVar8[0x21] = pvVar3;
    iVar7 = FUN_004359a0(DAT_00448360,*(int *)(&DAT_0044503c + puVar8[0xd] * 4),
                         *(int *)(&DAT_0044506c + puVar8[0xd] * 4),
                         (ushort)*(undefined4 *)(&DAT_0044509c + puVar8[0xd] * 4),puVar8[0xe] << 1);
    puVar8[0x2075] = iVar7;
    if (iVar7 == 0) {
      iVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Paf_cpp_0044515c,0xac,0xb79c,0);
      return iVar2;
    }
    puVar8[0x2070] = param_2;
  }
  puVar8[0x206e] = 0;
  puVar8[0x2071] = param_3;
  *(undefined1 *)(puVar8 + 0x2022) = 0;
  iVar7 = *(int *)((int)DAT_0044b9fc + 0x15c4c);
  FUN_0042d8c0(DAT_0044b9fc,(uint)*(ushort *)(puVar8 + 0x2064));
  FUN_0042ece0(DAT_0044b9fc,0,0);
  FUN_0042d8c0(DAT_0044b9fc,iVar7);
  *(int *)((int)this + 0x40fa8) = iVar2 + 1;
  return iVar2 + 1;
}


// ==== FUN_00431ba0 @ 00431ba0 size=249

void __fastcall FUN_00431ba0(void *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  
  if (*(int *)((int)param_1 + 0x40fa8) != 0) {
    iVar2 = *(int *)((int)param_1 + 0x40fa8) + -1;
    puVar1 = (undefined4 *)(iVar2 * 0x81f0 + (int)param_1);
    if (puVar1[0x206c] == 2) {
      FUN_00431fd0(param_1,iVar2);
      if (*(int *)((int)param_1 + 0x40f98) != -1) {
        CloseHandle(*(HANDLE *)((int)param_1 + 0x40f98));
      }
      if (*(short *)(puVar1 + 0x2064) != 0) {
        FUN_0042d860(DAT_0044b9fc,iVar2);
      }
      if (puVar1[0x2062] != 0) {
        FUN_00429a40(&DAT_00449350,puVar1[0x2062],s_E__WORK_VSS_API_DirectX_Paf_cpp_0044515c,0xde);
      }
      if (puVar1[0x2070] != -1) {
        FUN_00435b70(DAT_00448360,puVar1[0x2075]);
        CloseHandle((HANDLE)puVar1[0x20]);
        CloseHandle((HANDLE)puVar1[0x21]);
      }
    }
    puVar3 = puVar1;
    for (iVar2 = 0x207c; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    puVar1[0x206c] = 1;
    puVar1[0x2070] = 0xffffffff;
    puVar1[0x2071] = 0xffffffff;
    *(undefined4 *)((int)param_1 + 0x40fa8) = 0;
  }
  return;
}


// ==== FUN_00431ca0 @ 00431ca0 size=180

void __thiscall FUN_00431ca0(void *this,int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  
  if ((0 < param_1) && (param_1 < 9)) {
    puVar1 = (undefined4 *)(param_1 * 0x81f0 + (int)this);
    if (puVar1[0x206c] == 2) {
      FUN_00431fd0(this,param_1);
      if (*(short *)(puVar1 + 0x2064) != 0) {
        FUN_0042d860(DAT_0044b9fc,param_1);
      }
      if (puVar1[0x2070] != -1) {
        FUN_00435b70(DAT_00448360,puVar1[0x2075]);
        CloseHandle((HANDLE)puVar1[0x20]);
        CloseHandle((HANDLE)puVar1[0x21]);
      }
    }
    puVar3 = puVar1;
    for (iVar2 = 0x207c; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    puVar1[0x206c] = 1;
    puVar1[0x2070] = 0xffffffff;
    puVar1[0x2071] = 0xffffffff;
  }
  return;
}


// ==== FUN_00431d60 @ 00431d60 size=487

undefined4 __thiscall FUN_00431d60(void *this,int param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  HANDLE pvVar3;
  undefined8 uVar4;
  LONGLONG LVar5;
  uint local_8;
  uint local_4;
  
  if ((((0 < param_1) && (param_1 < 9)) &&
      (iVar2 = param_1 * 0x81f0, *(int *)((int)this + iVar2 + -0x40) != 1)) &&
     (*(int *)((int)this + iVar2 + -0x38) == 0)) {
    uVar4 = FUN_0042b6d0((int)DAT_0044ba00);
    uVar1 = *(uint *)((int)this + iVar2 + -0x81dc);
    local_8 = (uint)uVar4;
    local_4 = (uint)((ulonglong)uVar4 >> 0x20);
    uVar4 = __alldiv(local_8,local_4,uVar1,(int)uVar1 >> 0x1f);
    *(undefined8 *)((int)this + iVar2 + -0x48) = uVar4;
    *(undefined4 *)((int)this + iVar2 + -0x24) = 0;
    *(undefined4 *)((int)this + iVar2 + -0x20) = 0;
    if (*(int *)((int)this + iVar2 + -0x40) == 2) {
      *(undefined4 *)((int)this + iVar2 + -0x14) = 0;
      *(undefined4 *)((int)this + iVar2 + -0x10) = 0;
      *(undefined4 *)((int)this + iVar2 + -0xc) = 0;
      *(undefined4 *)((int)this + iVar2 + -8) = 0;
      *(undefined4 *)((int)this + iVar2 + -4) = 0;
      pvVar3 = FUN_0043809c(0x4321e0,0x1000,(int)this);
      *(HANDLE *)((int)this + 0x40f9c) = pvVar3;
      if (pvVar3 == (HANDLE)0xffffffff) {
        return 0;
      }
      SetThreadPriority(*(HANDLE *)((int)this + 0x40f9c),1);
    }
    else {
      *(undefined4 *)((int)this + 0x40f9c) = 0;
      *(undefined4 *)((int)this + iVar2 + -0x10) = 0x80;
      *(undefined4 *)((int)this + iVar2 + -0xc) = 0x80;
      *(int *)((int)this + iVar2 + -0x14) = *(int *)((int)this + iVar2 + -0x81c8) + 0x80;
      *(int *)((int)this + iVar2 + -8) = *(int *)((int)this + iVar2 + -0x81c8) + 0x80;
      *(int *)((int)this + iVar2 + -4) = *(int *)((int)this + iVar2 + -0x81c8) + 0x80;
    }
    if (*(int *)((int)this + iVar2 + -4) <
        *(int *)((int)this + iVar2 + -0x81d8) + 0x80 + *(int *)((int)this + iVar2 + -0x81c0)) {
      do {
        Sleep(100);
      } while (*(int *)((int)this + iVar2 + -4) <
               *(int *)((int)this + iVar2 + -0x81d8) + 0x80 + *(int *)((int)this + iVar2 + -0x81c0))
      ;
    }
    if (*(int *)((int)this + iVar2 + -0x30) != -1) {
      FUN_004333c0(this,param_1);
    }
    LVar5 = FUN_0042b6b0(DAT_0044ba00);
    *(longlong *)((int)this + iVar2 + -0x58) =
         (longlong)LVar5 - *(longlong *)((int)this + iVar2 + -0x48);
    *(undefined4 *)((int)this + iVar2 + -0x50) = *(undefined4 *)((int)this + iVar2 + -0x58);
    *(undefined4 *)((int)this + iVar2 + -0x4c) = *(undefined4 *)((int)this + iVar2 + -0x54);
    *(undefined4 *)((int)this + iVar2 + -0x34) = 0;
    *(undefined4 *)((int)this + iVar2 + -0x3c) = param_2;
    *(undefined4 *)((int)this + iVar2 + -0x38) = 1;
    return 1;
  }
  return 0;
}


// ==== FUN_00431f50 @ 00431f50 size=123

void __thiscall FUN_00431f50(void *this,int param_1)

{
  int iVar1;
  
  if (((0 < param_1) && (param_1 < 9)) &&
     (iVar1 = param_1 * 0x81f0, *(int *)((int)this + iVar1 + -0x40) != 1)) {
    if (*(int *)((int)this + iVar1 + -0x38) != 0) {
      FUN_00431fd0(this,param_1);
    }
    SetFilePointer(*(HANDLE *)((int)this + 0x40f98),0,(PLONG)0x0,0);
    *(undefined4 *)((int)this + iVar1 + -4) = 0;
    *(undefined4 *)((int)this + iVar1 + -0x24) = 0;
    *(undefined4 *)((int)this + iVar1 + -0x20) = 0;
  }
  return;
}


// ==== FUN_00431fd0 @ 00431fd0 size=205

void __thiscall FUN_00431fd0(void *this,int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = DAT_00448360;
  if (((0 < param_1) && (param_1 < 9)) &&
     (iVar4 = param_1 * 0x81f0, *(int *)((int)this + iVar4 + -0x40) != 1)) {
    if (*(int *)((int)this + iVar4 + -0x30) != -1) {
      iVar1 = *(int *)((int)this + iVar4 + -0x1c);
      piVar2 = *(int **)(DAT_00448360 + 0xc + iVar1 * 8);
      (**(code **)(*piVar2 + 0x48))(piVar2);
      piVar2 = *(int **)(iVar3 + 0xc + iVar1 * 8);
      (**(code **)(*piVar2 + 0x34))(piVar2,0);
    }
    if ((*(int *)((int)this + 0x40f9c) != 0) && (*(int *)((int)this + iVar4 + -0x40) == 2)) {
      *(undefined4 *)((int)this + 0x40fa4) = 1;
      SetEvent(*(HANDLE *)((int)this + 0x40fa0));
      iVar3 = *(int *)((int)this + 0x40f9c);
      while (iVar3 != 0) {
        Sleep(100);
        iVar3 = *(int *)((int)this + 0x40f9c);
      }
      *(undefined4 *)((int)this + 0x40fa4) = 0;
    }
    *(undefined4 *)((int)this + iVar4 + -0x38) = 0;
  }
  return;
}


// ==== FUN_004320a0 @ 004320a0 size=41

undefined4 __thiscall FUN_004320a0(void *this,int param_1)

{
  if ((0 < param_1) && (param_1 < 9)) {
    return *(undefined4 *)(param_1 * 0x81f0 + -0x38 + (int)this);
  }
  return 0;
}


// ==== FUN_004320d0 @ 004320d0 size=122

void __thiscall FUN_004320d0(void *this,int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = DAT_00448360;
  if ((((0 < param_1) && (param_1 < 9)) &&
      (iVar1 = param_1 * 0x81f0, *(int *)((int)this + iVar1 + -0x40) != 1)) &&
     ((*(int *)((int)this + iVar1 + -0x30) != -1 &&
      (*(int *)((int)this + iVar1 + -0x81bc) != 0xffff)))) {
    iVar1 = *(int *)((int)this + iVar1 + -0x1c);
    piVar2 = *(int **)(DAT_00448360 + 0xc + iVar1 * 8);
    (**(code **)(*piVar2 + 0x3c))(piVar2,*(undefined4 *)(DAT_00448360 + 0x1ac + param_2 * 4));
    piVar2 = *(int **)(iVar3 + 0xc + iVar1 * 8);
    (**(code **)(*piVar2 + 0x40))(piVar2,0);
  }
  return;
}


// ==== FUN_00432150 @ 00432150 size=138

undefined4 __thiscall FUN_00432150(void *this,int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  if (((0 < param_1) && (param_1 < 9)) &&
     (iVar2 = param_1 * 0x81f0, *(int *)((int)this + iVar2 + -0x40) != 1)) {
    iVar1 = *(int *)((int)DAT_0044b9fc + 0x15c4c);
    FUN_0042d8c0(DAT_0044b9fc,param_2);
    FUN_0042ee50(DAT_0044b9fc,(uint)*(ushort *)((int)this + iVar2 + -0x60),(int *)0x0,param_3,
                 param_4,0);
    FUN_0042d8c0(DAT_0044b9fc,iVar1);
    return *(undefined4 *)((int)this + iVar2 + -0x24);
  }
  return 0;
}


// ==== FUN_004321e0 @ 004321e0 size=24

void __cdecl FUN_004321e0(DWORD param_1)

{
  FUN_00432200(param_1);
  *(undefined4 *)(param_1 + 0x40f9c) = 0;
  return;
}


// ==== FUN_00432200 @ 00432200 size=499

void __fastcall FUN_00432200(DWORD param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  int iVar1;
  int iVar2;
  int iVar3;
  DWORD DStack_4;
  
  lpCriticalSection = (LPCRITICAL_SECTION)(param_1 + 0x40f80);
  iVar1 = *(int *)(param_1 + 0x40fa8) * 0x81f0 + -0x81f0 + param_1;
  DStack_4 = param_1;
  do {
    EnterCriticalSection(lpCriticalSection);
    iVar3 = FUN_00432d00(param_1);
    LeaveCriticalSection(lpCriticalSection);
    if (iVar3 < 0x4000) {
      WaitForSingleObject(*(HANDLE *)(param_1 + 0x40fa0),0x9c4);
    }
    else {
      if ((uint)((0x80 - *(int *)(iVar1 + 0x81ec)) + *(int *)(iVar1 + 0x28)) < 0x4001) {
        iVar3 = (0x80 - *(int *)(iVar1 + 0x81ec)) + *(int *)(iVar1 + 0x28);
      }
      else {
        iVar3 = 0x4000;
      }
      ReadFile(*(HANDLE *)(param_1 + 0x40f98),
               (LPVOID)(*(int *)(iVar1 + 0x818c) + *(int *)(iVar1 + 0x81dc)),0x4000,&DStack_4,
               (LPOVERLAPPED)0x0);
      EnterCriticalSection(lpCriticalSection);
      if (*(int *)(iVar1 + 0x81ec) == 0) {
        *(undefined4 *)(iVar1 + 0x81e8) = 0x80;
        *(undefined4 *)(iVar1 + 0x81e0) = 0x80;
        *(undefined4 *)(iVar1 + 0x81e4) = 0x80;
      }
      *(int *)(iVar1 + 0x81ec) = *(int *)(iVar1 + 0x81ec) + iVar3;
      *(int *)(iVar1 + 0x81dc) = *(int *)(iVar1 + 0x81dc) + iVar3;
      if (*(int *)(iVar1 + 0x81dc) == *(int *)(iVar1 + 0x81d8)) {
        *(undefined4 *)(iVar1 + 0x81dc) = 0;
      }
      if (*(int *)(iVar1 + 0x81dc) < *(int *)(iVar1 + 0x81e8)) {
        iVar3 = (*(int *)(iVar1 + 0x81d8) - *(int *)(iVar1 + 0x81e8)) + *(int *)(iVar1 + 0x81dc);
      }
      else {
        iVar3 = *(int *)(iVar1 + 0x81dc) - *(int *)(iVar1 + 0x81e8);
      }
      while ((7 < iVar3 &&
             (iVar2 = *(int *)(*(int *)(iVar1 + 0x818c) +
                              (*(int *)(iVar1 + 0x81e8) + 4) % *(int *)(iVar1 + 0x81d8)),
             iVar2 + 8 <= iVar3))) {
        *(int *)(iVar1 + 0x81e8) = (*(int *)(iVar1 + 0x81e8) + 8 + iVar2) % *(int *)(iVar1 + 0x81d8)
        ;
        if (*(int *)(iVar1 + 0x81dc) < *(int *)(iVar1 + 0x81e8)) {
          iVar3 = (*(int *)(iVar1 + 0x81d8) - *(int *)(iVar1 + 0x81e8)) + *(int *)(iVar1 + 0x81dc);
        }
        else {
          iVar3 = *(int *)(iVar1 + 0x81dc) - *(int *)(iVar1 + 0x81e8);
        }
      }
      LeaveCriticalSection(lpCriticalSection);
    }
  } while ((*(int *)(iVar1 + 0x81ec) < *(int *)(iVar1 + 0x28) + 0x80) &&
          (*(int *)(param_1 + 0x40fa4) == 0));
  return;
}


// ==== FUN_00432400 @ 00432400 size=2295

/* WARNING: Removing unreachable block (ram,0x0043293b) */
/* WARNING: Removing unreachable block (ram,0x004324be) */

void __thiscall FUN_00432400(void *this,ushort *param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  int *piVar1;
  int iVar2;
  void *pvVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  DWORD DVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  void *pvVar11;
  undefined4 *puVar12;
  char *pcVar13;
  undefined4 *puVar14;
  LONGLONG LVar15;
  longlong lVar16;
  longlong lVar17;
  HANDLE hEvent;
  uint uStack_20;
  char *pcStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  void *local_10;
  int iStack_c;
  int iStack_4;
  
  if ((int)param_1 < 1) {
    return;
  }
  if (8 < (int)param_1) {
    return;
  }
  iVar2 = (int)param_1 * 0x81f0;
  if (*(int *)((int)this + iVar2 + -0x40) == 1) {
    return;
  }
  if (*(int *)((int)this + iVar2 + -0x38) == 0) {
    return;
  }
  local_10 = this;
  EnterCriticalSection((LPCRITICAL_SECTION)((int)this + 0x40f80));
  if (*(int *)((int)this + iVar2 + -0x30) != -1) {
    FUN_00432db0(this,(int)param_1);
  }
  FUN_00432e80(this,param_1);
  pvVar11 = this;
  if (*(int *)((int)this + iVar2 + -0x34) == 0) {
LAB_0043257a:
    if (*(int *)((int)this + iVar2 + -0x30) == -1) goto LAB_0043290a;
    DVar7 = WaitForSingleObject(*(HANDLE *)((int)this + iVar2 + -0x8170),0);
    if (DVar7 != 0) {
      DVar7 = WaitForSingleObject(*(HANDLE *)((int)this + iVar2 + -0x816c),0);
      if (DVar7 == 0) {
        if (*(int *)((int)this + iVar2 + -0x10) == *(int *)((int)this + iVar2 + -8)) {
          if (*(int *)((int)this + iVar2 + -4) < *(int *)((int)this + iVar2 + -0x81c8) + 0x80) {
            iVar5 = FUN_00432d00((int)this);
            if ((0x3fff < iVar5) && (*(int *)((int)this + 0x40f9c) != 0)) goto LAB_00432b66;
            iVar5 = FUN_00435bc0(DAT_00448360,*(int *)((int)this + iVar2 + -0x1c),0,
                                 *(undefined4 *)((int)this + iVar2 + -0x81b8),&pcStack_1c,&uStack_20
                                 ,&uStack_14,&uStack_18);
          }
          else {
            iVar5 = FUN_00435bc0(DAT_00448360,*(int *)((int)this + iVar2 + -0x1c),0,
                                 *(undefined4 *)((int)this + iVar2 + -0x81b8),&pcStack_1c,&uStack_20
                                 ,&uStack_14,&uStack_18);
          }
          if (iVar5 != 0) {
            hEvent = *(HANDLE *)((int)this + iVar2 + -0x816c);
            goto LAB_004328a1;
          }
        }
        else {
          iVar5 = FUN_00435bc0(DAT_00448360,*(int *)((int)this + iVar2 + -0x1c),0,
                               *(undefined4 *)((int)this + iVar2 + -0x81b8),&pcStack_1c,&uStack_20,
                               &uStack_14,&uStack_18);
          if (iVar5 != 0) {
            ResetEvent(*(HANDLE *)((int)this + iVar2 + -0x816c));
            FUN_00433310(this,(int)param_1,(undefined4 *)pcStack_1c,
                         (*(int *)((int)this + iVar2 + -0x10) + 0xc) %
                         *(int *)((int)this + iVar2 + -0x18),uStack_20);
            *(int *)((int)this + iVar2 + -0x10) =
                 (*(int *)((int)this + iVar2 + -0x10) + 0xc + *(int *)((int)this + iVar2 + -0x81b8))
                 % *(int *)((int)this + iVar2 + -0x18);
            *(int *)((int)this + iVar2 + -0x20) = *(int *)((int)this + iVar2 + -0x20) + 1;
            piVar1 = *(int **)((int)DAT_00448360 + *(int *)((int)this + iVar2 + -0x1c) * 8 + 0xc);
            (**(code **)(*piVar1 + 0x4c))(piVar1,pcStack_1c,uStack_20,uStack_14,uStack_18);
          }
        }
      }
      goto LAB_0043290a;
    }
    if (*(int *)((int)this + iVar2 + -0x10) != *(int *)((int)this + iVar2 + -8)) {
      iVar5 = FUN_00435bc0(DAT_00448360,*(int *)((int)this + iVar2 + -0x1c),
                           *(undefined4 *)((int)this + iVar2 + -0x81b8),
                           *(undefined4 *)((int)this + iVar2 + -0x81b8),&pcStack_1c,&uStack_20,
                           &uStack_14,&uStack_18);
      if (iVar5 != 0) {
        ResetEvent(*(HANDLE *)((int)this + iVar2 + -0x8170));
        FUN_00433310(this,(int)param_1,(undefined4 *)pcStack_1c,
                     (*(int *)((int)this + iVar2 + -0x10) + 0xc) %
                     *(int *)((int)this + iVar2 + -0x18),uStack_20);
        *(int *)((int)this + iVar2 + -0x10) =
             (*(int *)((int)this + iVar2 + -0x10) + 0xc + *(int *)((int)this + iVar2 + -0x81b8)) %
             *(int *)((int)this + iVar2 + -0x18);
        *(int *)((int)this + iVar2 + -0x20) = *(int *)((int)this + iVar2 + -0x20) + 1;
        piVar1 = *(int **)((int)DAT_00448360 + *(int *)((int)this + iVar2 + -0x1c) * 8 + 0xc);
        (**(code **)(*piVar1 + 0x4c))(piVar1,pcStack_1c,uStack_20,uStack_14,uStack_18);
      }
      goto LAB_0043290a;
    }
    if (*(int *)((int)this + iVar2 + -0x81c8) + 0x80 <= *(int *)((int)this + iVar2 + -4)) {
      iVar5 = FUN_00435bc0(DAT_00448360,*(int *)((int)this + iVar2 + -0x1c),
                           *(undefined4 *)((int)this + iVar2 + -0x81b8),
                           *(undefined4 *)((int)this + iVar2 + -0x81b8),&pcStack_1c,&uStack_20,
                           &uStack_14,&uStack_18);
      if (iVar5 != 0) {
        hEvent = *(HANDLE *)((int)this + iVar2 + -0x8170);
LAB_004328a1:
        ResetEvent(hEvent);
        cVar4 = ((*(int *)((int)this + iVar2 + -0x81bc) < 6) - 1U & 0x80) + 0x80;
        pcVar13 = pcStack_1c;
        for (uVar9 = uStack_20 >> 2; uVar9 != 0; uVar9 = uVar9 - 1) {
          *(uint *)pcVar13 = CONCAT22(CONCAT11(cVar4,cVar4),CONCAT11(cVar4,cVar4));
          pcVar13 = pcVar13 + 4;
        }
        for (uVar9 = uStack_20 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
          *pcVar13 = cVar4;
          pcVar13 = pcVar13 + 1;
        }
        piVar1 = *(int **)((int)DAT_00448360 + *(int *)((int)this + iVar2 + -0x1c) * 8 + 0xc);
        (**(code **)(*piVar1 + 0x4c))(piVar1,pcStack_1c,uStack_20,uStack_14,uStack_18);
      }
      goto LAB_0043290a;
    }
    iVar5 = FUN_00432d00((int)this);
    if ((iVar5 < 0x4000) || (*(int *)((int)this + 0x40f9c) == 0)) {
      iVar5 = FUN_00435bc0(DAT_00448360,*(int *)((int)this + iVar2 + -0x1c),
                           *(undefined4 *)((int)this + iVar2 + -0x81b8),
                           *(undefined4 *)((int)this + iVar2 + -0x81b8),&pcStack_1c,&uStack_20,
                           &uStack_14,&uStack_18);
      if (iVar5 != 0) {
        hEvent = *(HANDLE *)((int)this + iVar2 + -0x8170);
        goto LAB_004328a1;
      }
      goto LAB_0043290a;
    }
LAB_00432b66:
    piVar1 = *(int **)((int)DAT_00448360 + *(int *)((int)this + iVar2 + -0x1c) * 8 + 0xc);
    (**(code **)(*piVar1 + 0x48))(piVar1);
  }
  else {
    LVar15 = FUN_0042b6b0(DAT_0044ba00);
    lVar17 = (longlong)LVar15 - *(longlong *)((int)this + iVar2 + -0x50);
    iStack_c = (int)lVar17;
    lVar16 = FUN_0042b6d0((int)DAT_0044ba00);
    if (CONCAT44((int)((ulonglong)lVar17 >> 0x20),iStack_c) < lVar16) {
      LeaveCriticalSection((LPCRITICAL_SECTION)((int)this + 0x40f80));
      SetEvent(*(HANDLE *)((int)this + 0x40fa0));
      return;
    }
    iVar5 = FUN_00432d00((int)this);
    if ((0x3fff < iVar5) && (*(int *)((int)this + 0x40f9c) != 0)) {
      lVar17 = FUN_0042b6d0((int)DAT_0044ba00);
      LVar15 = (LONGLONG)(lVar17 + *(longlong *)((int)this + iVar2 + -0x50));
      goto LAB_00432b91;
    }
    *(undefined4 *)((int)this + iVar2 + -0x34) = 0;
    pvVar3 = DAT_00448360;
    if (*(int *)((int)this + iVar2 + -0x30) != -1) {
      iVar5 = *(int *)((int)this + iVar2 + -0x1c);
      piVar1 = *(int **)((int)DAT_00448360 + iVar5 * 8 + 0xc);
      iVar6 = (**(code **)(*piVar1 + 0x30))(piVar1,0,0,1);
      if (iVar6 == -0x7787ff6a) {
        piVar1 = *(int **)((int)pvVar3 + iVar5 * 8 + 0xc);
        (**(code **)(*piVar1 + 0x50))(piVar1);
        piVar1 = *(int **)((int)pvVar3 + iVar5 * 8 + 0xc);
        (**(code **)(*piVar1 + 0x30))(piVar1,0,0,1);
      }
      goto LAB_0043257a;
    }
LAB_0043290a:
    LVar15 = FUN_0042b6b0(DAT_0044ba00);
    if ((longlong)LVar15 - *(longlong *)((int)this + iVar2 + -0x58) <
        *(longlong *)((int)this + iVar2 + -0x48)) {
LAB_00432c6d:
      if (*(int *)((int)this + iVar2 + -0x40) == 2) {
        iVar5 = FUN_00432d00((int)pvVar11);
        LeaveCriticalSection((LPCRITICAL_SECTION)((int)pvVar11 + 0x40f80));
        if ((0x3fff < iVar5) && (*(int *)((int)pvVar11 + 0x40f9c) != 0)) {
          SetEvent(*(HANDLE *)((int)pvVar11 + 0x40fa0));
        }
      }
      else {
        LeaveCriticalSection((LPCRITICAL_SECTION)((int)pvVar11 + 0x40f80));
      }
      if ((*(int *)((int)this + iVar2 + -0x81e8) <= *(int *)((int)this + iVar2 + -0x24)) &&
         (FUN_00431fd0(pvVar11,(int)param_1), *(int *)((int)this + iVar2 + -0x3c) == 0)) {
        FUN_00431f50(pvVar11,(int)param_1);
        FUN_00431d60(pvVar11,(int)param_1,0);
      }
      return;
    }
    iStack_c = 0;
    if (*(int *)((int)this + iVar2 + -0xc) != *(int *)((int)this + iVar2 + -8)) {
      do {
        if (iStack_c != 0) goto LAB_00432c6d;
        iVar5 = *(int *)(*(int *)((int)this + iVar2 + -0xc) + *(int *)((int)this + iVar2 + -100));
        if (iVar5 == 3) {
          iVar5 = *(int *)(*(int *)((int)this + iVar2 + -100) +
                          (*(int *)((int)this + iVar2 + -0xc) + 4) %
                          *(int *)((int)this + iVar2 + -0x18));
          *(undefined4 *)((int)this + iVar2 + -0x28) =
               *(undefined4 *)
                (*(int *)((int)this + iVar2 + -100) +
                (*(int *)((int)this + iVar2 + -0xc) + 0xc) % *(int *)((int)this + iVar2 + -0x18));
          FUN_00433310(pvVar11,(int)param_1,(undefined4 *)((int)this + iVar2 + -0x168),
                       (*(int *)((int)this + iVar2 + -0xc) + 0x10) %
                       *(int *)((int)this + iVar2 + -0x18),iVar5 - 8);
          *(int *)((int)this + iVar2 + -0xc) =
               (*(int *)((int)this + iVar2 + -0xc) + 8 + iVar5) %
               *(int *)((int)this + iVar2 + -0x18);
          *(int *)((int)this + iVar2 + -0x20) = *(int *)((int)this + iVar2 + -0x20) + 1;
        }
        else if (iVar5 == 4) {
          iVar6 = *(int *)(*(int *)((int)this + iVar2 + -100) +
                          (*(int *)((int)this + iVar2 + -0xc) + 4) %
                          *(int *)((int)this + iVar2 + -0x18));
          iVar10 = (*(int *)((int)this + iVar2 + -0xc) + 8) % *(int *)((int)this + iVar2 + -0x18);
          iVar5 = iVar6 + iVar10;
          if (*(int *)((int)this + iVar2 + -0x18) < iVar5) {
            uVar8 = iVar5 - *(int *)((int)this + iVar2 + -0x18);
            puVar12 = *(undefined4 **)((int)this + iVar2 + -100);
            puVar14 = (undefined4 *)
                      (*(int *)((int)this + iVar2 + -0x18) + *(int *)((int)this + iVar2 + -100));
            for (uVar9 = uVar8 >> 2; uVar9 != 0; uVar9 = uVar9 - 1) {
              *puVar14 = *puVar12;
              puVar12 = puVar12 + 1;
              puVar14 = puVar14 + 1;
            }
            for (uVar8 = uVar8 & 3; uVar8 != 0; uVar8 = uVar8 - 1) {
              *(undefined1 *)puVar14 = *(undefined1 *)puVar12;
              puVar12 = (undefined4 *)((int)puVar12 + 1);
              puVar14 = (undefined4 *)((int)puVar14 + 1);
            }
          }
          lpCriticalSection = (LPCRITICAL_SECTION)((int)local_10 + 0x40f80);
          iStack_c = iVar6;
          LeaveCriticalSection(lpCriticalSection);
          iVar5 = FUN_0042eb70(DAT_0044b9fc,(uint)*(ushort *)((int)this + iVar2 + -0x60),&iStack_4,0
                              );
          if (iVar5 != 0) {
            if (iStack_4 == *(int *)((int)this + iVar2 + -0x81e4) * 2) {
              FUN_004335a0(iVar5,(int *)(*(int *)((int)this + iVar2 + -100) + iVar10),
                           (int)this + iVar2 + -0x8168,*(int *)((int)this + iVar2 + -0x81e4),
                           *(int *)((int)this + iVar2 + -0x81e0));
            }
            else {
              FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Paf_cpp_0044515c,0x328,0xb79d,0);
            }
            FUN_0042ec70(DAT_0044b9fc,(uint)*(ushort *)((int)this + iVar2 + -0x60),0);
          }
          EnterCriticalSection(lpCriticalSection);
          *(int *)((int)this + iVar2 + -0xc) =
               (*(int *)((int)this + iVar2 + -0xc) + 8 + iVar6) %
               *(int *)((int)this + iVar2 + -0x18);
          *(int *)((int)this + iVar2 + -0x20) = *(int *)((int)this + iVar2 + -0x20) + 1;
          uVar9 = *(uint *)((int)this + iVar2 + -0x48);
          uVar8 = *(uint *)((int)this + iVar2 + -0x58);
          *(uint *)((int)this + iVar2 + -0x58) = uVar9 + uVar8;
          *(uint *)((int)this + iVar2 + -0x54) =
               *(int *)((int)this + iVar2 + -0x44) + *(int *)((int)this + iVar2 + -0x54) +
               (uint)CARRY4(uVar9,uVar8);
          *(int *)((int)this + iVar2 + -0x24) = *(int *)((int)this + iVar2 + -0x24) + 1;
          iStack_c = 1;
          pvVar11 = local_10;
          if (*(int *)((int)this + iVar2 + -0x28) < *(int *)((int)this + iVar2 + -0x24)) {
            *(undefined1 *)((int)this + iVar2 + -0x168) = 0;
          }
        }
        FUN_00432e80(pvVar11,param_1);
      } while (*(int *)((int)this + iVar2 + -0xc) != *(int *)((int)this + iVar2 + -8));
      if (iStack_c != 0) goto LAB_00432c6d;
    }
    iVar5 = FUN_00432d00((int)pvVar11);
    if ((iVar5 < 0x4000) || (*(int *)((int)pvVar11 + 0x40f9c) == 0)) goto LAB_00432c6d;
    if (*(int *)((int)this + iVar2 + -0x30) != -1) goto LAB_00432b66;
  }
  *(undefined4 *)((int)this + iVar2 + -0x34) = 1;
  LVar15 = FUN_0042b6b0(DAT_0044ba00);
LAB_00432b91:
  *(LONGLONG *)((int)this + iVar2 + -0x50) = LVar15;
  lVar17 = FUN_0042b6d0((int)DAT_0044ba00);
  *(longlong *)((int)this + iVar2 + -0x58) = lVar17 + *(longlong *)((int)this + iVar2 + -0x58);
  LeaveCriticalSection((LPCRITICAL_SECTION)((int)pvVar11 + 0x40f80));
  SetEvent(*(HANDLE *)((int)pvVar11 + 0x40fa0));
  return;
}


// ==== FUN_00432d00 @ 00432d00 size=170

int __fastcall FUN_00432d00(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x40fa8) * 0x81f0 + -0x81f0 + param_1;
  if (*(int *)(iVar2 + 0x81c0) == -1) {
    iVar1 = *(int *)(iVar2 + 0x81d8);
  }
  else if (*(int *)(iVar2 + 0x81dc) < *(int *)(iVar2 + 0x81e0)) {
    iVar1 = (*(int *)(iVar2 + 0x81e0) - *(int *)(iVar2 + 0x81dc)) + -1;
  }
  else {
    iVar1 = (*(int *)(iVar2 + 0x81d8) - *(int *)(iVar2 + 0x81dc)) + -1 + *(int *)(iVar2 + 0x81e0);
  }
  if (*(int *)(iVar2 + 0x81dc) < *(int *)(iVar2 + 0x81e4)) {
    iVar2 = (*(int *)(iVar2 + 0x81e4) - *(int *)(iVar2 + 0x81dc)) + -1;
  }
  else {
    iVar2 = (*(int *)(iVar2 + 0x81d8) - *(int *)(iVar2 + 0x81dc)) + -1 + *(int *)(iVar2 + 0x81e4);
  }
  if (iVar2 <= iVar1) {
    iVar1 = iVar2;
  }
  return iVar1;
}


// ==== FUN_00432db0 @ 00432db0 size=201

undefined4 __thiscall FUN_00432db0(void *this,int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_1 * 0x81f0;
  if (*(int *)((int)this + iVar2 + -0x10) != *(int *)((int)this + iVar2 + -8)) {
    do {
      iVar1 = *(int *)(*(int *)((int)this + iVar2 + -100) +
                      (*(int *)((int)this + iVar2 + -0x10) + 4) %
                      *(int *)((int)this + iVar2 + -0x18));
      if (*(int *)(*(int *)((int)this + iVar2 + -0x10) + *(int *)((int)this + iVar2 + -100)) == 2) {
        if (*(int *)(*(int *)((int)this + iVar2 + -100) +
                    (*(int *)((int)this + iVar2 + -0x10) + 8) % *(int *)((int)this + iVar2 + -0x18))
            == *(int *)((int)this + iVar2 + -0x30)) {
          return 1;
        }
        *(int *)((int)this + iVar2 + -0x20) = *(int *)((int)this + iVar2 + -0x20) + 1;
      }
      *(int *)((int)this + iVar2 + -0x10) =
           (*(int *)((int)this + iVar2 + -0x10) + 8 + iVar1) % *(int *)((int)this + iVar2 + -0x18);
    } while (*(int *)((int)this + iVar2 + -0x10) != *(int *)((int)this + iVar2 + -8));
  }
  return 0;
}


// ==== FUN_00432e80 @ 00432e80 size=263

undefined4 __thiscall FUN_00432e80(void *this,ushort *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = (int)param_1 * 0x81f0;
  if (*(int *)((int)this + iVar3 + -0xc) != *(int *)((int)this + iVar3 + -8)) {
    do {
      iVar1 = *(int *)(*(int *)((int)this + iVar3 + -0xc) + *(int *)((int)this + iVar3 + -100));
      iVar2 = *(int *)(*(int *)((int)this + iVar3 + -100) +
                      (*(int *)((int)this + iVar3 + -0xc) + 4) % *(int *)((int)this + iVar3 + -0x18)
                      );
      if (iVar1 == 1) {
        FUN_00432f90(this,param_1,
                     (*(int *)((int)this + iVar3 + -0xc) + 8) % *(int *)((int)this + iVar3 + -0x18))
        ;
        *(int *)((int)this + iVar3 + -0x20) = *(int *)((int)this + iVar3 + -0x20) + 1;
      }
      else if (iVar1 == 3) {
        if (*(int *)(*(int *)((int)this + iVar3 + -100) +
                    (*(int *)((int)this + iVar3 + -0xc) + 8) % *(int *)((int)this + iVar3 + -0x18))
            == *(int *)((int)this + iVar3 + -0x2c)) {
          return 1;
        }
        *(int *)((int)this + iVar3 + -0x20) = *(int *)((int)this + iVar3 + -0x20) + 1;
      }
      else if (iVar1 == 4) {
        return 1;
      }
      *(int *)((int)this + iVar3 + -0xc) =
           (*(int *)((int)this + iVar3 + -0xc) + 8 + iVar2) % *(int *)((int)this + iVar3 + -0x18);
    } while (*(int *)((int)this + iVar3 + -0xc) != *(int *)((int)this + iVar3 + -8));
  }
  return 0;
}


// ==== FUN_00432f90 @ 00432f90 size=895

void __thiscall FUN_00432f90(void *this,ushort *param_1,int param_2)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int local_4;
  
  iVar6 = (int)param_1 * 0x81f0;
  local_4 = 0x1000;
  param_1 = (ushort *)((int)this + iVar6 + -0x8168);
  do {
    uVar3 = (uint)*(byte *)(*(int *)((int)this + iVar6 + -100) + param_2);
    iVar7 = (param_2 + 1) % *(int *)((int)this + iVar6 + -0x18);
    uVar9 = (uint)*(byte *)(*(int *)((int)this + iVar6 + -100) + iVar7);
    iVar7 = (iVar7 + 1) % *(int *)((int)this + iVar6 + -0x18);
    uVar5 = (uint)*(byte *)(*(int *)((int)this + iVar6 + -100) + iVar7);
    param_2 = (iVar7 + 1) % *(int *)((int)this + iVar6 + -0x18);
    uVar2 = uVar3 + 7;
    if (0xff < uVar2) {
      uVar2 = 0xff;
    }
    uVar8 = uVar9 + 7;
    if (0xff < uVar8) {
      uVar8 = 0xff;
    }
    uVar4 = uVar5 + 7;
    if (0xff < uVar4) {
      uVar4 = 0xff;
    }
    uVar2 = (uVar2 & 0xfff8) << 5;
    uVar4 = (int)uVar4 >> 3;
    uVar1 = (ushort)((uVar2 | uVar8 & 0xfffc) << 3) | (ushort)uVar4;
    if (*(int *)(DAT_0044b9fc + 0x15c54) != 0) {
      uVar2 = (uVar2 & 0x1fff | uVar8 & 0xfffc) << 3;
      if (*(int *)(DAT_0044b9fc + 0x15c64) == 6) {
        uVar8 = (uVar2 | uVar4) >> 5 & 0x3f;
      }
      else {
        uVar8 = uVar2 >> 6 & 0x1f;
      }
      uVar1 = (ushort)((uVar4 & 0x1f) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c60) & 0x1f)) |
              (ushort)(uVar8 << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c5c) & 0x1f)) |
              (ushort)((uVar2 >> 0xb) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c58) & 0x1f));
    }
    *param_1 = uVar1;
    uVar2 = uVar3 + 3;
    if (0xff < uVar2) {
      uVar2 = 0xff;
    }
    uVar8 = uVar9 + 3;
    if (0xff < uVar8) {
      uVar8 = 0xff;
    }
    uVar4 = uVar5 + 3;
    if (0xff < uVar4) {
      uVar4 = 0xff;
    }
    uVar2 = (uVar2 & 0xfff8) << 5;
    uVar4 = (int)uVar4 >> 3;
    uVar1 = (ushort)((uVar2 | uVar8 & 0xfffc) << 3) | (ushort)uVar4;
    if (*(int *)(DAT_0044b9fc + 0x15c54) != 0) {
      uVar2 = (uVar2 & 0x1fff | uVar8 & 0xfffc) << 3;
      if (*(int *)(DAT_0044b9fc + 0x15c64) == 6) {
        uVar8 = (uVar2 | uVar4) >> 5 & 0x3f;
      }
      else {
        uVar8 = uVar2 >> 6 & 0x1f;
      }
      uVar1 = (ushort)((uVar4 & 0x1f) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c60) & 0x1f)) |
              (ushort)(uVar8 << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c5c) & 0x1f)) |
              (ushort)((uVar2 >> 0xb) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c58) & 0x1f));
    }
    param_1[1] = uVar1;
    uVar2 = uVar3 + 1;
    if (0xff < uVar2) {
      uVar2 = 0xff;
    }
    uVar8 = uVar9 + 1;
    if (0xff < uVar8) {
      uVar8 = 0xff;
    }
    uVar4 = uVar5 + 1;
    if (0xff < uVar4) {
      uVar4 = 0xff;
    }
    uVar2 = (uVar2 & 0xfff8) << 5;
    uVar4 = (int)uVar4 >> 3;
    uVar1 = (ushort)((uVar2 | uVar8 & 0xfffc) << 3) | (ushort)uVar4;
    if (*(int *)(DAT_0044b9fc + 0x15c54) != 0) {
      uVar2 = (uVar2 & 0x1fff | uVar8 & 0xfffc) << 3;
      if (*(int *)(DAT_0044b9fc + 0x15c64) == 6) {
        uVar8 = (uVar2 | uVar4) >> 5 & 0x3f;
      }
      else {
        uVar8 = uVar2 >> 6 & 0x1f;
      }
      uVar1 = (ushort)((uVar4 & 0x1f) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c60) & 0x1f)) |
              (ushort)(uVar8 << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c5c) & 0x1f)) |
              (ushort)((uVar2 >> 0xb) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c58) & 0x1f));
    }
    param_1[2] = uVar1;
    uVar3 = uVar3 + 5;
    if (0xff < uVar3) {
      uVar3 = 0xff;
    }
    uVar9 = uVar9 + 5;
    if (0xff < uVar9) {
      uVar9 = 0xff;
    }
    uVar5 = uVar5 + 5;
    if (0xff < uVar5) {
      uVar5 = 0xff;
    }
    uVar2 = (uVar3 & 0xfff8) << 5;
    uVar5 = (int)uVar5 >> 3;
    uVar1 = (ushort)((uVar2 | uVar9 & 0xfffc) << 3) | (ushort)uVar5;
    if (*(int *)(DAT_0044b9fc + 0x15c54) != 0) {
      uVar2 = (uVar2 & 0x1fff | uVar9 & 0xfffc) << 3;
      if (*(int *)(DAT_0044b9fc + 0x15c64) == 6) {
        uVar3 = (uVar2 | uVar5) >> 5 & 0x3f;
      }
      else {
        uVar3 = uVar2 >> 6 & 0x1f;
      }
      uVar1 = (ushort)((uVar5 & 0x1f) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c60) & 0x1f)) |
              (ushort)(uVar3 << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c5c) & 0x1f)) |
              (ushort)((uVar2 >> 0xb) << ((byte)*(undefined4 *)(DAT_0044b9fc + 0x15c58) & 0x1f));
    }
    param_1[3] = uVar1;
    param_1 = param_1 + 4;
    local_4 = local_4 + -1;
  } while (local_4 != 0);
  return;
}


// ==== FUN_00433310 @ 00433310 size=171

void __thiscall FUN_00433310(void *this,int param_1,undefined4 *param_2,int param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  iVar1 = param_1 * 0x81f0;
  if (*(int *)((int)this + iVar1 + -0x18) < (int)(param_3 + param_4)) {
    uVar2 = *(int *)((int)this + iVar1 + -0x18) - param_3;
    puVar4 = (undefined4 *)(*(int *)((int)this + iVar1 + -100) + param_3);
    puVar5 = param_2;
    for (uVar3 = uVar2 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
    for (uVar2 = uVar2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
      *(undefined1 *)puVar5 = *(undefined1 *)puVar4;
      puVar4 = (undefined4 *)((int)puVar4 + 1);
      puVar5 = (undefined4 *)((int)puVar5 + 1);
    }
    uVar2 = (param_3 + param_4) - *(int *)((int)this + iVar1 + -0x18);
    puVar4 = *(undefined4 **)((int)this + iVar1 + -100);
    puVar5 = (undefined4 *)((int)param_2 + (*(int *)((int)this + iVar1 + -0x18) - param_3));
    for (uVar3 = uVar2 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
      puVar5 = puVar5 + 1;
    }
    for (uVar2 = uVar2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
      *(undefined1 *)puVar5 = *(undefined1 *)puVar4;
      puVar4 = (undefined4 *)((int)puVar4 + 1);
      puVar5 = (undefined4 *)((int)puVar5 + 1);
    }
    return;
  }
  puVar4 = (undefined4 *)(*(int *)((int)this + iVar1 + -100) + param_3);
  for (uVar3 = param_4 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
    *param_2 = *puVar4;
    puVar4 = puVar4 + 1;
    param_2 = param_2 + 1;
  }
  for (uVar3 = param_4 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
    *(undefined1 *)param_2 = *(undefined1 *)puVar4;
    puVar4 = (undefined4 *)((int)puVar4 + 1);
    param_2 = (undefined4 *)((int)param_2 + 1);
  }
  return;
}


// ==== FUN_004333c0 @ 004333c0 size=473

void __thiscall FUN_004333c0(void *this,int param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  int *piVar1;
  int iVar2;
  bool bVar3;
  void *pvVar4;
  int iVar5;
  uint uStack_10;
  undefined4 *puStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  bVar3 = true;
  lpCriticalSection = (LPCRITICAL_SECTION)((int)this + 0x40f80);
  iVar2 = param_1 * 0x81f0;
  do {
    EnterCriticalSection(lpCriticalSection);
    iVar5 = FUN_00432db0(this,param_1);
    if (iVar5 != 0) {
      bVar3 = false;
    }
    if ((*(int *)((int)this + iVar2 + -0x40) == 3) ||
       (*(int *)((int)this + iVar2 + -0x81c8) + 0x80 <= *(int *)((int)this + iVar2 + -4))) {
LAB_00433432:
      bVar3 = false;
    }
    else {
      iVar5 = FUN_00432d00((int)this);
      if (iVar5 < 0x4000) goto LAB_00433432;
    }
    LeaveCriticalSection(lpCriticalSection);
    if (!bVar3) break;
    Sleep(100);
  } while( true );
  iVar5 = FUN_00435bc0(DAT_00448360,*(int *)((int)this + iVar2 + -0x1c),0,
                       *(undefined4 *)((int)this + iVar2 + -0x81b8),&puStack_c,&uStack_10,&uStack_4,
                       &uStack_8);
  if (iVar5 != 0) {
    FUN_00433310(this,param_1,puStack_c,
                 (*(int *)((int)this + iVar2 + -0x10) + 0xc) % *(int *)((int)this + iVar2 + -0x18),
                 uStack_10);
    piVar1 = *(int **)((int)DAT_00448360 + *(int *)((int)this + iVar2 + -0x1c) * 8 + 0xc);
    (**(code **)(*piVar1 + 0x4c))(piVar1,puStack_c,uStack_10,uStack_4,uStack_8);
  }
  *(int *)((int)this + iVar2 + -0x10) =
       (*(int *)((int)this + iVar2 + -0x10) + 0xc + *(int *)((int)this + iVar2 + -0x81b8)) %
       *(int *)((int)this + iVar2 + -0x18);
  *(int *)((int)this + iVar2 + -0x20) = *(int *)((int)this + iVar2 + -0x20) + 1;
  bVar3 = true;
  do {
    EnterCriticalSection(lpCriticalSection);
    iVar5 = FUN_00432db0(this,param_1);
    if (iVar5 != 0) {
      bVar3 = false;
    }
    if ((*(int *)((int)this + iVar2 + -0x40) == 3) ||
       (*(int *)((int)this + iVar2 + -0x81c8) + 0x80 <= *(int *)((int)this + iVar2 + -4))) {
LAB_0043353b:
      bVar3 = false;
    }
    else {
      iVar5 = FUN_00432d00((int)this);
      if (iVar5 < 0x4000) goto LAB_0043353b;
    }
    LeaveCriticalSection(lpCriticalSection);
    pvVar4 = DAT_00448360;
    if (!bVar3) {
      iVar2 = *(int *)((int)this + iVar2 + -0x1c);
      piVar1 = *(int **)((int)DAT_00448360 + iVar2 * 8 + 0xc);
      iVar5 = (**(code **)(*piVar1 + 0x30))(piVar1,0,0,1);
      if (iVar5 == -0x7787ff6a) {
        piVar1 = *(int **)((int)pvVar4 + iVar2 * 8 + 0xc);
        (**(code **)(*piVar1 + 0x50))(piVar1);
        piVar1 = *(int **)((int)pvVar4 + iVar2 * 8 + 0xc);
        (**(code **)(*piVar1 + 0x30))(piVar1,0,0,1);
      }
      return;
    }
    Sleep(100);
  } while( true );
}


// ==== FUN_004335a0 @ 004335a0 size=369

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004335a0(int param_1,int *param_2,undefined4 param_3,int param_4,int param_5)

{
  byte bVar1;
  
  _DAT_0044fedc = param_1;
  _DAT_0044fed8 = param_1;
  DAT_0044fee4 = param_2;
  _DAT_0044fed4 = param_2;
  if (param_1 == 0) {
    _DAT_0044fee8 = &DAT_00433651;
    _DAT_0044feec = &DAT_00433767;
    _DAT_0044fef0 = &DAT_004337a0;
    _DAT_0044fef4 = &DAT_00433825;
    _DAT_0044fef8 = &DAT_00433894;
    _DAT_0044fefc = &DAT_00433907;
    _DAT_0044ff00 = &DAT_00433976;
    _DAT_0044ff04 = &DAT_00433a49;
    _DAT_0044ff08 = &DAT_00433b1c;
    _DAT_0044ff0c = &DAT_00433bef;
    _DAT_0044ff10 = &DAT_00433cc2;
    _DAT_0044ff14 = &DAT_00433de3;
    _DAT_0044ff18 = &DAT_00433f04;
    _DAT_0044ff1c = &DAT_00434025;
    _DAT_0044ff20 = &DAT_00434146;
    _DAT_0044ff24 = &DAT_00434303;
  }
  else {
    DAT_0044fee0 = 8;
    if (*param_2 != 0) {
      _DAT_0044fedc = param_1 + param_4 * 2;
      DAT_0044fee4 = (int *)((int)param_2 + *param_2);
      DAT_0045012c = 0;
      _DAT_0044fed8 = param_1 + param_4 * 2 * (param_5 + -3);
      FUN_00433683();
      FUN_00433683();
      if ((DAT_0045012c & 0x100) != 0) {
        FUN_00433683();
      }
      bVar1 = *(byte *)((DAT_0044fee0 >> 1) + (int)_DAT_0044fed4);
      if ((DAT_0044fee0 & 1) != 0) {
        bVar1 = bVar1 >> 4;
      }
                    /* WARNING: Jumptable at 0x0043364a did not pass sanity check. */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(&DAT_0044fee8 + (bVar1 & 0xf) * 4))();
      return;
    }
  }
  return;
}


// ==== FUN_00433683 @ 00433683 size=228

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00433683(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  
  _DAT_00450128 = 8;
  DAT_00450130 = unaff_EDI;
  DAT_00450134 = unaff_ESI;
  do {
    uVar1 = *DAT_0044fee4;
    *(uint *)(&DAT_0044ff28 + DAT_0045012c) = uVar1 & 0xfff;
    *(uint *)(&DAT_0044ff2c + DAT_0045012c) = uVar1 >> 0xc & 0xfff;
    uVar2 = DAT_0044fee4[1];
    *(uint *)(&DAT_0044ff30 + DAT_0045012c) = uVar2 & 0xfff;
    *(uint *)(&DAT_0044ff34 + DAT_0045012c) = uVar2 >> 0xc & 0xfff;
    uVar3 = DAT_0044fee4[2];
    *(uint *)(&DAT_0044ff38 + DAT_0045012c) = uVar3 & 0xfff;
    *(uint *)(&DAT_0044ff3c + DAT_0045012c) = uVar3 >> 0xc & 0xfff;
    *(uint *)(&DAT_0044ff40 + DAT_0045012c) = (uVar2 >> 0x18 & 0xf) << 8 | uVar3 >> 0x18;
    *(uint *)(&DAT_0044ff44 + DAT_0045012c) = (((uVar1 >> 0x18) << 8 | uVar2 >> 0x18) << 8) >> 0xc;
    DAT_0044fee4 = DAT_0044fee4 + 3;
    DAT_0045012c = DAT_0045012c + 0x20;
    _DAT_00450128 = _DAT_00450128 + -1;
  } while (_DAT_00450128 != 0);
  DAT_0045012c = DAT_0045012c & 0x1ff;
  return;
}


// ==== FUN_00434400 @ 00434400 size=114

undefined4 * __fastcall FUN_00434400(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = param_1 + 0xd4;
  for (iVar1 = 100; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x16;
  for (iVar1 = 10; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = param_1 + 0x20;
  for (iVar1 = 0x49; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  param_1[1] = 0;
  *param_1 = 0;
  param_1[0x69] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[0x6a] = 0;
  param_1[0x13a] = 0;
  param_1[0x139] = 0;
  param_1[0x138] = 0;
  param_1[0xd2] = 1;
  InitializeCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x13b));
  return param_1;
}


// ==== FUN_00434480 @ 00434480 size=534

undefined4 __fastcall FUN_00434480(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined4 *puVar4;
  longlong lVar5;
  int iStack_10;
  int iStack_c;
  int iStack_8;
  
  FUN_004346a0(param_1);
  iVar1 = Ordinal_1();
  if (iVar1 < 0) {
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0x3c,46000,iVar1)
    ;
    return uVar2;
  }
  iVar1 = (**(code **)(*(int *)param_1[1] + 0x18))();
  if (iVar1 < 0) {
    FUN_004346a0(param_1);
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0x42,0xb3b1,iVar1
                        );
    return uVar2;
  }
  param_1[0x69] = iStack_8;
  puVar4 = (undefined4 *)&stack0xffffffc4;
  for (iVar1 = 9; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  param_1[0xd0] = iStack_10;
  param_1[0xd1] = iStack_c;
  iVar1 = (**(code **)(*(int *)param_1[1] + 0xc))((int *)param_1[1],&stack0xffffffc4,param_1,0);
  if (iVar1 < 0) {
    FUN_004346a0(param_1);
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0x55,0xb3b2,iVar1
                        );
    return uVar2;
  }
  iVar1 = (**(code **)(*(int *)*param_1 + 0x38))((int *)*param_1,&stack0xffffffa4);
  if (iVar1 < 0) {
    FUN_004346a0(param_1);
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0x65,0xb3b3,iVar1
                        );
    return uVar2;
  }
  iVar1 = (**(code **)(*(int *)*param_1 + 0x30))((int *)*param_1,0,0,1);
  if (iVar1 < 0) {
    FUN_004346a0(param_1);
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0x6c,0xb3b4,iVar1
                        );
    return uVar2;
  }
  iVar1 = 1;
  piVar3 = param_1 + 0x6c;
  do {
    lVar5 = __ftol();
    *piVar3 = (int)lVar5;
    iVar1 = iVar1 + 1;
    piVar3 = piVar3 + 1;
  } while (iVar1 < 0x65);
  param_1[0x6b] = -10000;
  return 1;
}


// ==== FUN_004346a0 @ 004346a0 size=82

void __fastcall FUN_004346a0(int *param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar2 = iVar2 + 1;
    FUN_00435b70(param_1,iVar2);
  } while (iVar2 < 8);
  FUN_00434b90(param_1);
  piVar1 = (int *)*param_1;
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x48))(piVar1);
  }
  piVar1 = (int *)param_1[1];
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  param_1[1] = 0;
  *param_1 = 0;
  param_1[0x69] = 0;
  return;
}


// ==== FUN_00434700 @ 00434700 size=1156

undefined4 __thiscall FUN_00434700(void *this,char *param_1,byte *param_2)

{
  char cVar1;
  int *piVar2;
  FILE *pFVar3;
  undefined4 *puVar4;
  DWORD DVar5;
  int iVar6;
  HANDLE pvVar7;
  int *piVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  char *pcVar12;
  int iVar13;
  char *pcVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  int local_20;
  char *pcStack_1c;
  undefined4 uStack_18;
  undefined4 local_14;
  uint local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  FUN_00434b90(this);
  pFVar3 = FUN_0042a170((int)param_1,param_2);
  *(FILE **)((int)this + 0x1a8) = pFVar3;
  if (pFVar3 == (FILE *)0x0) {
    uVar16 = 0xb3b5;
    uVar15 = 0xa3;
    DVar5 = 0;
  }
  else {
    FUN_00438791((char *)((int)this + 0x80),0x124,1,(int *)pFVar3);
    puVar4 = FUN_00429480(&DAT_00449350,*(int *)((int)this + 400) * 0x28,
                          s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0xa9);
    *(undefined4 **)((int)this + 0x10) = puVar4;
    if (puVar4 != (undefined4 *)0x0) {
      puVar4 = FUN_00429480(&DAT_00449350,*(int *)((int)this + 0x18c) * 100,
                            s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0xaa);
      *(undefined4 **)((int)this + 0xc) = puVar4;
      if (puVar4 != (undefined4 *)0x0) {
        puVar4 = FUN_00429480(&DAT_00449350,*(int *)((int)this + 0x188) * 0x18,
                              s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0xab);
        *(undefined4 **)((int)this + 8) = puVar4;
        if (puVar4 != (undefined4 *)0x0) {
          FUN_00438791(*(char **)((int)this + 0x10),0x28,*(uint *)((int)this + 400),
                       *(int **)((int)this + 0x1a8));
          FUN_00438791(*(char **)((int)this + 0xc),100,*(uint *)((int)this + 0x18c),
                       *(int **)((int)this + 0x1a8));
          iVar13 = 0;
          if (0 < *(int *)((int)this + 400)) {
            iVar11 = 0;
            do {
              if (*(int *)(iVar11 + 10 + *(int *)((int)this + 0x10)) == 1) {
                uVar15 = FUN_00434d80(this,*(int *)((int)this + 0x194),*(int *)((int)this + 0x198),1
                                      ,*(undefined4 *)(iVar11 + *(int *)((int)this + 0x10) + 0xe),
                                      0xc2);
                *(undefined4 *)(iVar11 + *(int *)((int)this + 0x10)) = uVar15;
                if (*(int *)(iVar11 + *(int *)((int)this + 0x10)) == 0) {
                  return 0;
                }
                local_14 = 0x14;
                local_10 = 0;
                local_c = 0;
                local_8 = 0;
                local_4 = 0;
                piVar2 = *(int **)(iVar11 + *(int *)((int)this + 0x10));
                DVar5 = (**(code **)(*piVar2 + 0xc))(piVar2,&local_14);
                if ((int)DVar5 < 0) {
                  uVar16 = 0xb3b7;
                  uVar15 = 0xc2;
                  goto LAB_00434b6b;
                }
                if ((*(char *)(iVar11 + 0x27 + *(int *)((int)this + 0x10)) == '\0') &&
                   ((local_10 & 4) == 0)) {
                  piVar2 = *(int **)(iVar11 + *(int *)((int)this + 0x10));
                  (**(code **)(*piVar2 + 8))(piVar2);
                  *(undefined4 *)(iVar11 + *(int *)((int)this + 0x10)) = 0;
                }
                else {
                  *(int *)((int)this + 0x58) = *(int *)((int)this + 0x58) + 1;
                }
              }
              iVar13 = iVar13 + 1;
              iVar11 = iVar11 + 0x28;
            } while (iVar13 < *(int *)((int)this + 400));
          }
          iVar13 = 0;
          local_20 = 0;
          if (0 < *(int *)((int)this + 0x18c)) {
            do {
              uVar15 = FUN_00434d80(this,*(int *)((int)this + 0x194),*(int *)((int)this + 0x198),1,
                                    *(undefined4 *)(iVar13 + 0x54 + *(int *)((int)this + 0xc)),0xca)
              ;
              *(undefined4 *)(iVar13 + *(int *)((int)this + 0xc)) = uVar15;
              iVar11 = *(int *)((int)this + 0xc);
              if (*(int *)(iVar13 + iVar11) == 0) {
                return 0;
              }
              param_2 = (byte *)0x1;
              iVar6 = iVar13;
              if (1 < *(int *)(iVar13 + 0x50 + iVar11)) {
                do {
                  DVar5 = (**(code **)(**(int **)((int)this + 4) + 0x14))
                                    (*(int **)((int)this + 4),*(undefined4 *)(iVar13 + iVar11),
                                     iVar6 + 10 + iVar11);
                  if ((int)DVar5 < 0) {
                    uVar16 = 0xb3b9;
                    uVar15 = 0xda;
                    goto LAB_00434b6b;
                  }
                  iVar11 = *(int *)((int)this + 0xc);
                  param_2 = param_2 + 1;
                  iVar6 = iVar6 + 10;
                } while ((int)param_2 < *(int *)(iVar13 + 0x50 + iVar11));
              }
              local_20 = local_20 + 1;
              iVar13 = iVar13 + 100;
            } while (local_20 < *(int *)((int)this + 0x18c));
          }
          iVar13 = 0;
          if (0 < *(int *)((int)this + 400)) {
            iVar11 = 0;
            do {
              iVar6 = FUN_0043860e(*(char **)((int)this + 0x1a8));
              *(int *)(iVar11 + 0x1e + *(int *)((int)this + 0x10)) = iVar6;
              *(undefined4 *)(iVar11 + 0x12 + *(int *)((int)this + 0x10)) = 0xffffffff;
              piVar8 = (int *)(*(int *)((int)this + 0x10) + iVar11);
              piVar2 = (int *)*piVar8;
              if (piVar2 == (int *)0x0) {
                FUN_00438925(*(int **)((int)this + 0x1a8),*(int *)((int)piVar8 + 0xe),1);
              }
              else {
                iVar6 = (**(code **)(*piVar2 + 0x2c))
                                  (piVar2,0,*(undefined4 *)((int)piVar8 + 0xe),&pcStack_1c,
                                   &uStack_18,0,0,2);
                if (iVar6 < 0) {
                  DVar5 = 0;
                  uVar16 = 0xb3ba;
                  uVar15 = 0xea;
                  goto LAB_00434b6b;
                }
                FUN_00438791(pcStack_1c,*(uint *)(iVar11 + 0xe + *(int *)((int)this + 0x10)),1,
                             *(int **)((int)this + 0x1a8));
                piVar2 = *(int **)(iVar11 + *(int *)((int)this + 0x10));
                iVar6 = (**(code **)(*piVar2 + 0x4c))(piVar2,pcStack_1c,uStack_18,0,0);
                if (iVar6 < 0) {
                  DVar5 = 0;
                  uVar16 = 0xb3bb;
                  uVar15 = 0xed;
                  goto LAB_00434b6b;
                }
              }
              iVar13 = iVar13 + 1;
              iVar11 = iVar11 + 0x28;
            } while (iVar13 < *(int *)((int)this + 400));
          }
          iVar13 = 0;
          if (0 < *(int *)((int)this + 0x188)) {
            iVar11 = 0;
            do {
              iVar13 = iVar13 + 1;
              *(undefined4 *)(iVar11 + *(int *)((int)this + 8)) = 0;
              *(undefined4 *)(iVar11 + 4 + *(int *)((int)this + 8)) = 0xffffffff;
              *(undefined4 *)(iVar11 + 8 + *(int *)((int)this + 8)) = 0xffffffff;
              iVar6 = *(int *)((int)this + 8);
              *(undefined4 *)(iVar11 + 0x10 + iVar6) = 0;
              *(undefined4 *)(iVar11 + 0x14 + iVar6) = 0;
              iVar11 = iVar11 + 0x18;
            } while (iVar13 < *(int *)((int)this + 0x188));
          }
          uVar9 = 0xffffffff;
          do {
            pcVar12 = param_1;
            if (uVar9 == 0) break;
            uVar9 = uVar9 - 1;
            pcVar12 = param_1 + 1;
            cVar1 = *param_1;
            param_1 = pcVar12;
          } while (cVar1 != '\0');
          uVar9 = ~uVar9;
          pcVar12 = pcVar12 + -uVar9;
          pcVar14 = (char *)((int)this + 0x80);
          for (uVar10 = uVar9 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
            *(undefined4 *)pcVar14 = *(undefined4 *)pcVar12;
            pcVar12 = pcVar12 + 4;
            pcVar14 = pcVar14 + 4;
          }
          for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
            *pcVar14 = *pcVar12;
            pcVar12 = pcVar12 + 1;
            pcVar14 = pcVar14 + 1;
          }
          *(undefined4 *)((int)this + 0x5c) = *(undefined4 *)((int)this + 400);
          pvVar7 = CreateEventA((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCSTR)0x0);
          *(HANDLE *)((int)this + 0x4e8) = pvVar7;
          if (pvVar7 == (HANDLE)0x0) {
            DVar5 = GetLastError();
            uVar16 = 0xb3bc;
            uVar15 = 0x105;
          }
          else {
            pvVar7 = FUN_0043809c(0x4365c0,0x1000,(int)this);
            *(HANDLE *)((int)this + 0x4e4) = pvVar7;
            if (pvVar7 != (HANDLE)0xffffffff) {
              return 1;
            }
            DVar5 = 0;
            uVar16 = 0xb3bd;
            uVar15 = 0x107;
          }
          goto LAB_00434b6b;
        }
      }
    }
    DVar5 = 0;
    uVar16 = 0xb3b6;
    uVar15 = 0xac;
  }
LAB_00434b6b:
  uVar15 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,uVar15,uVar16,
                        DVar5);
  return uVar15;
}


// ==== FUN_00434b90 @ 00434b90 size=493

void __fastcall FUN_00434b90(void *param_1)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  int local_8;
  int local_4;
  
  if (*(int *)((int)param_1 + 0x4e4) != 0) {
    *(undefined4 *)((int)param_1 + 0x4e0) = 1;
    SetEvent(*(HANDLE *)((int)param_1 + 0x4e8));
    iVar3 = *(int *)((int)param_1 + 0x4e4);
    while (iVar3 != 0) {
      iVar3 = *(int *)((int)param_1 + 0x4e4);
    }
    CloseHandle(*(HANDLE *)((int)param_1 + 0x4e8));
  }
  if (*(int *)((int)param_1 + 8) != 0) {
    iVar3 = 0;
    if (0 < *(int *)((int)param_1 + 0x188)) {
      iVar4 = 0;
      do {
        if ((*(int *)(iVar4 + 4 + *(int *)((int)param_1 + 8)) != -1) &&
           (uVar2 = FUN_004353e0(param_1,*(int *)(iVar4 + *(int *)((int)param_1 + 8))), uVar2 != 0))
        {
          FUN_004354e0(param_1,*(int *)(iVar4 + *(int *)((int)param_1 + 8)));
        }
        iVar3 = iVar3 + 1;
        iVar4 = iVar4 + 0x18;
      } while (iVar3 < *(int *)((int)param_1 + 0x188));
    }
    FUN_00429a40(&DAT_00449350,*(int *)((int)param_1 + 8),
                 s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0x12d);
  }
  iVar3 = 0;
  if (*(int *)((int)param_1 + 0xc) != 0) {
    local_4 = 0;
    if (0 < *(int *)((int)param_1 + 0x18c)) {
      local_8 = 0;
      do {
        iVar4 = *(int *)(local_8 + 0x50 + *(int *)((int)param_1 + 0xc));
        if (-1 < iVar4 + -1) {
          iVar5 = (iVar4 + -1 + iVar3) * 10;
          do {
            piVar1 = *(int **)(iVar5 + *(int *)((int)param_1 + 0xc));
            (**(code **)(*piVar1 + 8))(piVar1);
            iVar5 = iVar5 + -10;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
        }
        local_4 = local_4 + 1;
        local_8 = local_8 + 100;
        iVar3 = iVar3 + 10;
      } while (local_4 < *(int *)((int)param_1 + 0x18c));
    }
    FUN_00429a40(&DAT_00449350,*(int *)((int)param_1 + 0xc),
                 s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0x13b);
  }
  if (*(int *)((int)param_1 + 0x10) != 0) {
    iVar3 = 0;
    if (0 < *(int *)((int)param_1 + 400)) {
      iVar4 = 0;
      do {
        piVar1 = *(int **)(iVar4 + *(int *)((int)param_1 + 0x10));
        if (piVar1 != (int *)0x0) {
          (**(code **)(*piVar1 + 8))(piVar1);
        }
        iVar3 = iVar3 + 1;
        iVar4 = iVar4 + 0x28;
      } while (iVar3 < *(int *)((int)param_1 + 400));
    }
    FUN_00429a40(&DAT_00449350,*(int *)((int)param_1 + 0x10),
                 s_E__WORK_VSS_API_DirectX_Sound_cp_0044517c,0x149);
  }
  if (*(FILE **)((int)param_1 + 0x1a8) != (FILE *)0x0) {
    FUN_004388a8(*(FILE **)((int)param_1 + 0x1a8));
  }
  puVar6 = (undefined4 *)((int)param_1 + 0x350);
  for (iVar3 = 100; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  puVar6 = (undefined4 *)((int)param_1 + 0x58);
  for (iVar3 = 10; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  puVar6 = (undefined4 *)((int)param_1 + 0x80);
  for (iVar3 = 0x49; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  *(undefined4 *)((int)param_1 + 8) = 0;
  *(undefined4 *)((int)param_1 + 0xc) = 0;
  *(undefined4 *)((int)param_1 + 0x10) = 0;
  *(undefined4 *)((int)param_1 + 0x1a8) = 0;
  *(undefined4 *)((int)param_1 + 0x4e8) = 0;
  *(undefined4 *)((int)param_1 + 0x4e4) = 0;
  *(undefined4 *)((int)param_1 + 0x4e0) = 0;
  *(undefined4 *)((int)param_1 + 0x348) = 1;
  return;
}


