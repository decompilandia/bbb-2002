// ==== FUN_00403210 @ 00403210 size=48

void __fastcall FUN_00403210(undefined4 *param_1)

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


// ==== FUN_00403240 @ 00403240 size=531

void __fastcall FUN_00403240(int *param_1)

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
  FUN_00403460(param_1);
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
    FUN_00403460(param_1);
  }
  iVar2 = FUN_00434480(DAT_00448360);
  if (iVar2 == 0) {
    FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0x37,0x325,0);
    FUN_00403460(param_1);
  }
  FUN_004381e5(&DAT_00448364,(byte *)s__s_BBBSOUND_DAT_0044409c);
  iVar2 = FUN_00434700(DAT_00448360,&DAT_00448364,(byte *)s__SOUND__00444094);
  if (iVar2 == 0) {
    FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0x3f,0x321,0);
    FUN_00403460(param_1);
  }
  piVar4 = param_1 + 1;
  iVar2 = 3;
  do {
    pvVar3 = CreateEventA((LPSECURITY_ATTRIBUTES)0x0,1,0,(LPCSTR)0x0);
    *piVar4 = (int)pvVar3;
    if (pvVar3 == (HANDLE)0x0) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0x48,0x322,0);
      FUN_00403460(param_1);
    }
    piVar4 = piVar4 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  pvVar3 = FUN_0043809c(0x403b70,0x1000,(int)param_1);
  param_1[0xd] = (int)pvVar3;
  if (pvVar3 == (HANDLE)0xffffffff) {
    FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0x50,0x323,0);
    FUN_00403460(param_1);
  }
  SetThreadPriority((HANDLE)param_1[0xd],1);
  iVar2 = FUN_004359a0(DAT_00448360,0x5622,0x10,1,0x56220);
  param_1[6] = iVar2;
  if (iVar2 == 0) {
    FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0x58,0x324,0);
    FUN_00403460(param_1);
  }
  FUN_004381e5(&DAT_00448364,(byte *)s__s_BBBMUSIC_DAT_00444084);
  FUN_00403620(param_1,0x448364,(byte *)s__MUSIC__0044407c);
  ExceptionList = pvStack_c;
  return;
}


// ==== FUN_00403460 @ 00403460 size=194

void __fastcall FUN_00403460(int *param_1)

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


// ==== FUN_00403530 @ 00403530 size=115

void __thiscall FUN_00403530(void *this,int param_1)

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


// ==== FUN_004035b0 @ 004035b0 size=66

undefined4 __thiscall FUN_004035b0(void *this,int param_1,int param_2)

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


// ==== FUN_00403600 @ 00403600 size=27

void FUN_00403600(int param_1)

{
  if ((DAT_00448360 != (void *)0x0) && (param_1 != 0)) {
    FUN_004354e0(DAT_00448360,param_1);
  }
  return;
}


// ==== FUN_00403620 @ 00403620 size=219

undefined4 __thiscall FUN_00403620(void *this,int param_1,byte *param_2)

{
  uint *puVar1;
  int iVar2;
  int iVar3;
  FILE *pFVar4;
  undefined4 uVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;
  
  FUN_00403700((int *)this);
  pFVar4 = FUN_0042a170(param_1,param_2);
  *(FILE **)((int)this + 0x10) = pFVar4;
  if (pFVar4 == (FILE *)0x0) {
    uVar5 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0xcb,0x326,0);
    return uVar5;
  }
  puVar1 = (uint *)((int)this + 0x14);
  FUN_00438791((char *)puVar1,4,1,(int *)pFVar4);
  pcVar6 = (char *)FUN_00429480(&DAT_00449350,*puVar1 << 3,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,
                                0xd1);
  *(char **)this = pcVar6;
  if (pcVar6 != (char *)0x0) {
    FUN_00438791(pcVar6,8,*puVar1,*(int **)((int)this + 0x10));
    iVar7 = FUN_0043860e(*(char **)((int)this + 0x10));
    iVar8 = 0;
    if (0 < (int)*puVar1) {
      do {
                    /* WARNING: Load size is inaccurate */
        iVar2 = iVar8 * 8;
        iVar3 = iVar8 * 8;
        iVar8 = iVar8 + 1;
        *(int *)(*this + iVar3) = *(int *)(*this + iVar2) + iVar7;
      } while (iVar8 < (int)*puVar1);
    }
    return 1;
  }
  FUN_00403700((int *)this);
  uVar5 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0xd4,800,0);
  return uVar5;
}


// ==== FUN_00403700 @ 00403700 size=73

void __fastcall FUN_00403700(int *param_1)

{
  FUN_00403830((int)param_1);
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350,*param_1,s_E__WORK_VSS_APP_BBB_Class_cpp_004440ac,0xeb);
  }
  if ((FILE *)param_1[4] != (FILE *)0x0) {
    FUN_004388a8((FILE *)param_1[4]);
  }
  param_1[4] = 0;
  *param_1 = 0;
  param_1[5] = 0;
  return;
}


// ==== FUN_00403750 @ 00403750 size=213

void __thiscall FUN_00403750(void *this,int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  if (((DAT_00448360 != 0) && (*(int *)((int)this + 0x10) != 0)) &&
     (*(int *)((int)this + 0x14) != 0)) {
    FUN_00403830((int)this);
    if (*(int *)((int)this + 0x14) <= param_1) {
      param_1 = *(int *)((int)this + 0x14);
    }
    *(int *)((int)this + 0x2c) = param_1;
    *(int *)((int)this + 0x30) = param_1;
    *(undefined4 *)((int)this + 0x24) = 0xfffd4ef0;
    *(undefined4 *)((int)this + 0x28) = 0;
                    /* WARNING: Load size is inaccurate */
    FUN_00438925(*(int **)((int)this + 0x10),*(int *)(*this + param_1 * 8),0);
    FUN_00403940(this,(char *)0x0);
    iVar3 = DAT_00448360;
    iVar1 = *(int *)((int)this + 0x18);
    piVar2 = *(int **)(DAT_00448360 + 0xc + iVar1 * 8);
    (**(code **)(*piVar2 + 0x3c))
              (piVar2,*(undefined4 *)(DAT_00448360 + 0x1ac + *(int *)((int)this + 0x1c) * 4));
    piVar2 = *(int **)(iVar3 + 0xc + iVar1 * 8);
    (**(code **)(*piVar2 + 0x40))(piVar2,0);
    iVar3 = DAT_00448360;
    iVar1 = *(int *)((int)this + 0x18);
    piVar2 = *(int **)(DAT_00448360 + 0xc + iVar1 * 8);
    iVar4 = (**(code **)(*piVar2 + 0x30))(piVar2,0,0,1);
    if (iVar4 == -0x7787ff6a) {
      piVar2 = *(int **)(iVar3 + 0xc + iVar1 * 8);
      (**(code **)(*piVar2 + 0x50))(piVar2);
      piVar2 = *(int **)(iVar3 + 0xc + iVar1 * 8);
      (**(code **)(*piVar2 + 0x30))(piVar2,0,0,1);
    }
  }
  return;
}


// ==== FUN_00403830 @ 00403830 size=105

void __fastcall FUN_00403830(int param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  if (((DAT_00448360 != 0) && (*(int *)(param_1 + 0x10) != 0)) && (*(int *)(param_1 + 0x2c) != -1))
  {
    iVar2 = *(int *)(param_1 + 0x18);
    iVar1 = DAT_00448360 + 0xc;
    piVar3 = *(int **)(DAT_00448360 + 0xc + iVar2 * 8);
    (**(code **)(*piVar3 + 0x48))(piVar3);
    piVar3 = *(int **)(iVar1 + iVar2 * 8);
    (**(code **)(*piVar3 + 0x34))(piVar3,0);
    ResetEvent(*(HANDLE *)(param_1 + 8));
    ResetEvent(*(HANDLE *)(param_1 + 0xc));
    *(undefined4 *)(param_1 + 0x2c) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x30) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x24) = 0xfffd4ef0;
    *(undefined4 *)(param_1 + 0x28) = 0;
  }
  return;
}


// ==== FUN_004038a0 @ 004038a0 size=26

void __cdecl FUN_004038a0(int param_1,char *param_2,int param_3)

{
  FUN_00429a40(&DAT_00449350,param_1,param_2,param_3);
  return;
}


// ==== FUN_004038c0 @ 004038c0 size=114

void __fastcall FUN_004038c0(void *param_1)

{
  HANDLE *lpHandles;
  DWORD DVar1;
  
  lpHandles = (HANDLE *)((int)param_1 + 4);
  while( true ) {
    WaitForMultipleObjects(3,lpHandles,0,0xffffffff);
    DVar1 = WaitForSingleObject(*lpHandles,0);
    if (DVar1 == 0) break;
    DVar1 = WaitForSingleObject(*(HANDLE *)((int)param_1 + 8),0);
    if (DVar1 == 0) {
      ResetEvent(*(HANDLE *)((int)param_1 + 8));
      FUN_00403940(param_1,(char *)0x2b110);
    }
    DVar1 = WaitForSingleObject(*(HANDLE *)((int)param_1 + 0xc),0);
    if (DVar1 == 0) {
      ResetEvent(*(HANDLE *)((int)param_1 + 0xc));
      FUN_00403940(param_1,(char *)0x0);
    }
  }
  ResetEvent(*lpHandles);
  return;
}


// ==== FUN_00403940 @ 00403940 size=531

void __thiscall FUN_00403940(void *this,char *param_1)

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
                    /* WARNING: Load size is inaccurate */
  iVar4 = *this;
  if (*(int *)((int)this + 0x24) < *(int *)(iVar4 + 4 + *(int *)((int)this + 0x2c) * 8)) {
    *(int *)((int)this + 0x24) = *(int *)((int)this + 0x24) + 0x2b110;
  }
  else {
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
      (**(code **)(*piVar1 + 0x34))(piVar1,0);
      return;
    }
  }
  if (*(int *)((int)this + 0x30) == -1) {
    iVar4 = FUN_00435bc0(DAT_00448360,*(int *)((int)this + 0x18),param_1,0x2b110,&param_1,&local_4,
                         &local_8,&local_c);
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
  }
  else {
    if (*(int *)(iVar4 + 4 + *(int *)((int)this + 0x30) * 8) < *(int *)((int)this + 0x28) + 0x2b110)
    {
      iVar4 = FUN_00435bc0(DAT_00448360,*(int *)((int)this + 0x18),param_1,0x2b110,&param_1,&local_4
                           ,&local_8,&local_c);
      if (iVar4 == 0) {
        return;
      }
                    /* WARNING: Load size is inaccurate */
      uVar6 = *(int *)(*this + 4 + *(int *)((int)this + 0x30) * 8) - *(int *)((int)this + 0x28);
      FUN_00438791(param_1,uVar6,1,*(int **)((int)this + 0x10));
                    /* WARNING: Load size is inaccurate */
      *(int *)((int)this + 0x28) =
           (0x2b110 - *(int *)(*this + 4 + *(int *)((int)this + 0x30) * 8)) +
           *(int *)((int)this + 0x28);
      bVar3 = FUN_00403b60((int)this);
      *(uint *)((int)this + 0x30) = CONCAT31(extraout_var,bVar3);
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
      }
      else {
                    /* WARNING: Load size is inaccurate */
        FUN_00438925(*(int **)((int)this + 0x10),*(int *)(*this + *(int *)((int)this + 0x30) * 8),0)
        ;
        FUN_00438791(param_1 + uVar6,0x2b110 - uVar6,1,*(int **)((int)this + 0x10));
      }
      goto LAB_00403b24;
    }
    iVar4 = FUN_00435bc0(DAT_00448360,*(int *)((int)this + 0x18),param_1,0x2b110,&param_1,&local_4,
                         &local_8,&local_c);
    if (iVar4 == 0) {
      return;
    }
    FUN_00438791(param_1,0x2b110,1,*(int **)((int)this + 0x10));
  }
  *(int *)((int)this + 0x28) = *(int *)((int)this + 0x28) + 0x2b110;
LAB_00403b24:
  piVar1 = *(int **)((int)DAT_00448360 + *(int *)((int)this + 0x18) * 8 + 0xc);
  (**(code **)(*piVar1 + 0x4c))(piVar1,param_1,local_4,local_8,local_c);
  return;
}


// ==== FUN_00403b60 @ 00403b60 size=11

bool __fastcall FUN_00403b60(int param_1)

{
  return *(int *)(param_1 + 0x30) == 0;
}


// ==== FUN_00403b70 @ 00403b70 size=21

void __cdecl FUN_00403b70(void *param_1)

{
  FUN_004038c0(param_1);
  *(undefined4 *)((int)param_1 + 0x34) = 0;
  return;
}


// ==== FUN_00403b90 @ 00403b90 size=680

undefined4 FUN_00403b90(void)

{
  int iVar1;
  FILE *pFVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined4 *puVar6;
  longlong lVar7;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined2 local_4;
  
  DAT_0044920c = 1;
  DAT_00449224 = 1;
  DAT_004491da = 0;
  DAT_004491dc._2_2_ = 0;
  DAT_004491e0 = 0;
  DAT_004491e2 = 0;
  DAT_00449208 = 2;
  DAT_00449210 = 0;
  DAT_00449214 = 900;
  DAT_00449218 = 0;
  DAT_00449220 = 0;
  DAT_0044924c = 100;
  puVar6 = &DAT_00449228;
  for (iVar3 = 9; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  FUN_00423d40(DAT_0044958c);
  pFVar2 = FUN_00404f40(0);
  if (pFVar2 == (FILE *)0x0) {
    return 0;
  }
  iVar3 = 4;
  do {
    iVar1 = *(int *)(*(int *)((int)DAT_0044958c + 0x40) + iVar3);
    iVar4 = 4;
    piVar5 = (int *)(iVar1 + 300);
    do {
      iVar4 = iVar4 + 4;
      *piVar5 = (*(int *)(*(int *)(*(int *)((int)DAT_0044958c + 0x40) + -4 + iVar4) + 0x214) +
                *(int *)(iVar1 + 0x214)) / 2;
      piVar5 = piVar5 + 1;
    } while (iVar4 < 0x31);
    iVar3 = iVar3 + 4;
  } while (iVar3 < 0x31);
  iVar3 = FUN_00401030(DAT_004495bc);
  if (iVar3 == 0) {
    return 0;
  }
  FUN_004010b0(DAT_004495bc,5);
  if (DAT_0044921c != 0) {
    iVar3 = FUN_00421720(DAT_004495c8);
    if (iVar3 != 0) {
      iVar3 = FUN_00421900((int)DAT_004495c8);
      if (iVar3 == 0) {
        return 0;
      }
    }
  }
  DAT_0044921c = 0;
  DAT_00449218 = 0;
  local_34 = (int)*(short *)(*DAT_004495c0 + 0x268);
  local_30 = (int)*(short *)(*DAT_004495c0 + 0x26a);
  local_3c = (int)*(short *)(*DAT_004495c0 + 0x264);
  local_38 = (int)*(short *)(*DAT_004495c0 + 0x266);
  local_2c = 0x280;
  local_8 = 0xffffffff;
  local_10 = 0xffffffff;
  local_28 = 0x160;
  local_24 = 0xffffff68;
  local_1c = 4;
  local_20 = 0x898;
  local_18 = 0x664;
  local_14 = 1;
  local_c = 0x100;
  local_4 = 0x65f;
  iVar3 = (**(code **)(*DAT_0044b9f8 + 0x20))(&local_3c);
  if (iVar3 == 0) {
    return 0;
  }
  (**(code **)(*DAT_0044b9f8 + 0x28))(0);
  FUN_00422600(DAT_0044b7f0);
  FUN_00422680(DAT_0044b7f0);
  iVar3 = FUN_0040a440(0x160);
  if (iVar3 == 0) {
    return 0;
  }
  lVar7 = FUN_0042b660(DAT_0044ba00);
  DAT_004491fc = (undefined4)((ulonglong)lVar7 >> 0x20);
  DAT_004491f8 = (undefined4)lVar7;
  DAT_00449200 = 0;
  DAT_00449204 = 0;
  *(undefined4 *)(DAT_0044b7f0 + 0x2d0) = DAT_004491f8;
  *(undefined4 *)(DAT_0044b7f0 + 0x2d4) = DAT_004491fc;
  *(undefined4 *)(DAT_0044b7f0 + 0x2dc) = 0;
  *(undefined4 *)(DAT_0044b7f0 + 0x2d8) = 0;
  *(undefined4 *)(DAT_0044b7f0 + 0x2c8) = DAT_004491f8;
  *(undefined4 *)(DAT_0044b7f0 + 0x2cc) = DAT_004491fc;
  return 1;
}


// ==== FUN_00403e40 @ 00403e40 size=646

undefined4 FUN_00403e40(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined4 *puVar5;
  longlong lVar6;
  
  iVar3 = 1;
  do {
    if ((&DAT_004491cc)[iVar3] != '\0') {
      FUN_0041fe90(*(void **)(*(int *)((int)DAT_0044958c + 0x40) + iVar3 * 4),
                   (undefined2)DAT_004491e8);
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0xd);
  switch(DAT_004491e8) {
  case 8:
    uVar1 = FUN_004378e0(DAT_004495ac,0xc);
    iVar3 = 1;
    uVar4 = uVar1;
    do {
      uVar4 = uVar4 + 1;
      if ((&DAT_004491cc)[uVar4 - uVar1] != '\0') {
        iVar2 = ((int)uVar4 % 0xc) * 2;
        (**(code **)(**(int **)(*(int *)((int)DAT_0044958c + 0x40) + iVar3 * 4) + 0x7c))
                  ((&DAT_004440cc)[iVar2],(&DAT_004440cd)[iVar2],0);
        FUN_00423940(DAT_0044958c,(ushort)iVar3);
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0xd);
    DAT_004491e2 = 0;
    break;
  case 0xe:
    DAT_004491e0 = 0;
    DAT_004491dc._2_2_ = 0;
  case 10:
  case 0xc:
    if (DAT_004491e8 == 0xc) {
      iVar3 = 4;
      do {
        iVar3 = iVar3 + 4;
        iVar2 = *(int *)(*(int *)((int)DAT_0044958c + 0x40) + -4 + iVar3);
        *(undefined4 *)(iVar2 + 0x1d1) = 0;
        *(undefined4 *)(iVar2 + 0x1d5) = 0;
        *(undefined4 *)(iVar2 + 0x1d9) = 0;
        *(undefined1 *)(iVar2 + 0x1dd) = 0;
        *(undefined2 *)(iVar2 + 600) = 0;
      } while (iVar3 < 0x31);
    }
    uVar1 = FUN_004378e0(DAT_004495ac,0xc);
    iVar3 = 1;
    uVar4 = uVar1;
    do {
      uVar4 = uVar4 + 1;
      if ((&DAT_004491cc)[uVar4 - uVar1] != '\0') {
        iVar2 = ((int)uVar4 % 0xc) * 2;
        (**(code **)(**(int **)(*(int *)((int)DAT_0044958c + 0x40) + iVar3 * 4) + 0x7c))
                  ((&DAT_004440e4)[iVar2],(&DAT_004440e5)[iVar2],0);
        FUN_00423940(DAT_0044958c,(ushort)iVar3);
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0xd);
  }
  FUN_004010b0(DAT_004495bc,DAT_004491e8);
  iVar3 = 4;
  do {
    iVar3 = iVar3 + 4;
    puVar5 = (undefined4 *)(*(int *)(*(int *)((int)DAT_0044958c + 0x40) + -4 + iVar3) + 0xa8);
    for (iVar2 = 0x20; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar5 = 1000;
      puVar5 = puVar5 + 1;
    }
  } while (iVar3 < 0x31);
  puVar5 = (undefined4 *)(*(int *)(*(int *)((int)DAT_0044958c + 0x40) + 0x34) + 0x14);
  for (iVar3 = 0x20; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = 1000;
    puVar5 = puVar5 + 1;
  }
  FUN_00422600(DAT_0044b7f0);
  FUN_00422680(DAT_0044b7f0);
  FUN_004217b0();
  DAT_00449218 = 0;
  iVar3 = FUN_0040a440(0x160);
  if (iVar3 == 0) {
    return 0;
  }
  lVar6 = FUN_0042b660(DAT_0044ba00);
  DAT_004491fc = (undefined4)((ulonglong)lVar6 >> 0x20);
  DAT_004491f8 = (undefined4)lVar6;
  DAT_00449200 = 0;
  DAT_00449204 = 0;
  *(undefined4 *)(DAT_0044b7f0 + 0x2d0) = DAT_004491f8;
  *(undefined4 *)(DAT_0044b7f0 + 0x2d4) = DAT_004491fc;
  *(undefined4 *)(DAT_0044b7f0 + 0x2dc) = 0;
  *(undefined4 *)(DAT_0044b7f0 + 0x2d8) = 0;
  *(undefined4 *)(DAT_0044b7f0 + 0x2c8) = DAT_004491f8;
  *(undefined4 *)(DAT_0044b7f0 + 0x2cc) = DAT_004491fc;
  return 1;
}


// ==== FUN_004040f0 @ 004040f0 size=576

/* WARNING: Removing unreachable block (ram,0x0040423c) */

void FUN_004040f0(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  bool bVar5;
  longlong lVar6;
  
  FUN_00404460();
  if (DAT_00449218 == 0) {
    lVar6 = FUN_0042b660(DAT_0044ba00);
    iVar4 = (int)((ulonglong)lVar6 >> 0x20);
    uVar1 = (uint)((uint)lVar6 < DAT_004491f8);
    uVar2 = iVar4 - DAT_004491fc;
    bVar5 = (int)(uVar2 - uVar1) < 0;
    if ((!bVar5) &&
       ((uVar2 != uVar1 && (SBORROW4(iVar4,DAT_004491fc) != SBORROW4(uVar2,uVar1)) == bVar5 ||
        (0x51615 < (uint)lVar6 - DAT_004491f8)))) {
      do {
        bVar5 = 0xfffae9ea < DAT_004491f8;
        DAT_004491f8 = DAT_004491f8 + 0x51615;
        DAT_004491fc = DAT_004491fc + (uint)bVar5;
        DAT_00449200 = DAT_00449200 + 1;
        if (5 < DAT_00449200) {
          DAT_00449210 = DAT_00449210 + 1;
          DAT_00449200 = 0;
          if (DAT_00449214 <= DAT_00449210) {
            DAT_0044920c = DAT_0044920c + 1;
            DAT_00449210 = 0;
            DAT_00449208 = (DAT_00449208 + 1) % 7;
            FUN_00416fa0(*(int *)(*(int *)((int)DAT_0044958c + 0x40) + 0x34));
            iVar4 = FUN_0040d1d0(DAT_004495a4);
            if (iVar4 != 0) {
              return;
            }
          }
          FUN_00423a20(DAT_0044958c);
          FUN_00423b10((int)DAT_0044958c);
          DAT_00449204 = DAT_00449204 + 1;
          if (4 < DAT_00449204) {
            DAT_00449204 = 0;
            FUN_00401200(DAT_004495bc);
          }
        }
        FUN_00423b50((int)DAT_0044958c);
      } while (0x51615 < lVar6 - CONCAT44(DAT_004491fc,DAT_004491f8));
    }
  }
  if (DAT_004491c4 != 0) {
    FUN_00422600(DAT_0044b7f0);
    lVar6 = FUN_0042b660(DAT_0044ba00);
    iVar4 = (int)((ulonglong)lVar6 >> 0x20);
    uVar1 = *(uint *)(DAT_0044b7f0 + 0x2c8);
    uVar2 = (uint)((uint)lVar6 < uVar1);
    uVar3 = iVar4 - *(int *)(DAT_0044b7f0 + 0x2cc);
    bVar5 = (int)(uVar3 - uVar2) < 0;
    if ((!bVar5) &&
       ((uVar3 != uVar2 &&
         (SBORROW4(iVar4,*(int *)(DAT_0044b7f0 + 0x2cc)) != SBORROW4(uVar3,uVar2)) == bVar5 ||
        (4999999 < (uint)lVar6 - uVar1)))) {
      *(longlong *)(DAT_0044b7f0 + 0x2c8) = lVar6;
      FUN_00422680(DAT_0044b7f0);
    }
    (**(code **)(*DAT_00448fb4 + 0x28))();
  }
  *(int *)(DAT_0044b7f0 + 0x2d8) = *(int *)(DAT_0044b7f0 + 0x2d8) + 1;
  lVar6 = FUN_0042b660(DAT_0044ba00);
  iVar4 = (int)((ulonglong)lVar6 >> 0x20);
  uVar1 = (uint)((uint)lVar6 < *(uint *)(DAT_0044b7f0 + 0x2d0));
  uVar2 = iVar4 - *(int *)(DAT_0044b7f0 + 0x2d4);
  bVar5 = (int)(uVar2 - uVar1) < 0;
  if ((!bVar5) &&
     ((uVar2 != uVar1 &&
       (SBORROW4(iVar4,*(int *)(DAT_0044b7f0 + 0x2d4)) != SBORROW4(uVar2,uVar1)) == bVar5 ||
      (9999999 < (uint)lVar6 - *(uint *)(DAT_0044b7f0 + 0x2d0))))) {
    *(undefined4 *)(DAT_0044b7f0 + 0x2dc) = *(undefined4 *)(DAT_0044b7f0 + 0x2d8);
    *(undefined4 *)(DAT_0044b7f0 + 0x2d8) = 0;
    iVar4 = DAT_0044b7f0;
    uVar1 = *(uint *)(DAT_0044b7f0 + 0x2d0);
    *(uint *)(DAT_0044b7f0 + 0x2d0) = uVar1 + 10000000;
    *(uint *)(iVar4 + 0x2d4) = *(int *)(iVar4 + 0x2d4) + (uint)(0xff67697f < uVar1);
  }
  return;
}


// ==== FUN_00404330 @ 00404330 size=11

void FUN_00404330(void)

{
  DAT_00449218 = 1;
  return;
}


// ==== FUN_00404340 @ 00404340 size=33

void FUN_00404340(void)

{
  longlong lVar1;
  
  DAT_00449218 = 0;
  lVar1 = FUN_0042b660(DAT_0044ba00);
  DAT_004491f8 = (int)lVar1;
  DAT_004491fc = (int)((ulonglong)lVar1 >> 0x20);
  return;
}


// ==== FUN_00404370 @ 00404370 size=88

void FUN_00404370(void)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar2 = 1;
  uVar4 = 1;
  iVar3 = DAT_0044958c;
  if (1 < *(uint *)(DAT_0044958c + 0x38)) {
    do {
      piVar1 = *(int **)(*(int *)(iVar3 + 0x40) + uVar2 * 4);
      if ((((piVar1 != (int *)0x0) && (0x4f < *(ushort *)(piVar1 + 2))) &&
          (*(ushort *)(piVar1 + 2) < 0xeb)) &&
         (((*(byte *)((int)piVar1 + 0x12) & 4) == 0 && ((*(byte *)(piVar1[1] + 0x13) & 0x1e) != 0)))
         ) {
        (**(code **)(*piVar1 + 0x24))();
        iVar3 = DAT_0044958c;
      }
      uVar4 = uVar4 + 1;
      uVar2 = uVar4 & 0xffff;
    } while (uVar2 < *(uint *)(iVar3 + 0x38));
  }
  return;
}


// ==== FUN_004043d0 @ 004043d0 size=85

void FUN_004043d0(void)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar2 = 1;
  uVar4 = 1;
  iVar3 = DAT_0044958c;
  if (1 < *(uint *)(DAT_0044958c + 0x38)) {
    do {
      piVar1 = *(int **)(*(int *)(iVar3 + 0x40) + uVar2 * 4);
      if ((((piVar1 != (int *)0x0) && (0x4f < *(ushort *)(piVar1 + 2))) &&
          (*(ushort *)(piVar1 + 2) < 0xeb)) && ((*(byte *)((int)piVar1 + 0x12) & 4) != 0)) {
        (**(code **)(*piVar1 + 0x78))(0xffffffff,0xffffffff,0xffffffff);
        iVar3 = DAT_0044958c;
      }
      uVar4 = uVar4 + 1;
      uVar2 = uVar4 & 0xffff;
    } while (uVar2 < *(uint *)(iVar3 + 0x38));
  }
  return;
}


// ==== FUN_00404430 @ 00404430 size=33

void FUN_00404430(int param_1)

{
  DAT_00449210 = (DAT_00449210 * param_1) / DAT_00449214;
  DAT_00449214 = param_1;
  return;
}


// ==== FUN_00404460 @ 00404460 size=987

void FUN_00404460(void)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  char cVar6;
  int iVar5;
  int iVar7;
  int iVar8;
  int *piVar9;
  byte *pbVar10;
  ushort local_d4;
  byte bStack_d2;
  byte bStack_d1;
  char cStack_d0;
  byte local_cc;
  undefined2 local_cb;
  byte local_c8;
  undefined1 local_c7;
  undefined1 local_c6;
  char local_c4;
  undefined1 local_c3;
  undefined1 local_c2;
  byte local_c1;
  byte local_c0;
  undefined1 local_bf;
  undefined1 local_be;
  undefined2 local_bd;
  byte local_b8;
  undefined2 local_b7;
  undefined2 local_b5;
  int local_b0;
  int local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  int local_98;
  undefined4 local_94;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  int local_68 [26];
  
  local_b0 = 1;
  iVar8 = 1;
  iVar7 = 1;
  do {
    if (local_b0 == 0) goto LAB_004044cc;
    do {
      local_b0 = FUN_00437ea0(DAT_004495c4,&local_98);
      local_a4 = local_84;
      local_9c = local_7c;
      local_a0 = local_80;
      local_ac = local_98;
      local_a8 = local_94;
      FUN_0042a510(DAT_00449590,&local_ac);
LAB_004044cc:
      if (iVar8 != 0) {
        iVar8 = FUN_00437cb0(DAT_00449594,0,(undefined4 *)&local_d4);
        cVar6 = (char)(local_d4 >> 8);
        switch(local_d4 & 0xff) {
        case 0x21:
          if ((bStack_d2 != 0) && (bStack_d1 != 0)) {
            iVar5 = 4;
            do {
              iVar5 = iVar5 + 4;
              iVar3 = *(int *)(*(int *)((int)DAT_0044958c + 0x40) + -4 + iVar5);
              *(undefined4 *)(iVar3 + 0x20c) = 1000000;
              *(undefined4 *)(iVar3 + 0x208) = 1000000;
              *(undefined4 *)(iVar3 + 0x1fc) = 1000000;
              *(undefined4 *)(iVar3 + 0x200) = 1000000;
              *(undefined4 *)(iVar3 + 0x204) = 1000000;
            } while (iVar5 < 0x31);
          }
          break;
        case 0x23:
          if (((cVar6 == '\x02') && (bStack_d2 != 0)) && ((bStack_d1 != 0 && (DAT_00449218 == 0))))
          {
            DAT_00449210 = DAT_00449214;
          }
          break;
        case 0x2c:
          if (cVar6 == '\x02') {
            FUN_00422590();
          }
          break;
        case 0x2d:
          if (((cVar6 == '\x02') && (bStack_d2 != 0)) && (bStack_d1 != 0)) {
            DAT_00449220 = 1 - DAT_00449220;
            iVar5 = *DAT_004495c0;
            (**(code **)(*DAT_00448fb4 + 0x30))
                      ((int)*(short *)(iVar5 + 600),(int)*(short *)(iVar5 + 0x25a),
                       (int)*(short *)(iVar5 + 0x25c),(int)*(short *)(iVar5 + 0x25e));
          }
        }
        local_c3 = (undefined1)local_d4;
        local_c2 = (undefined1)(local_d4 >> 8);
        local_c4 = '\x01';
        local_c1 = (cStack_d0 << 1 | bStack_d1) << 1 | bStack_d2;
        FUN_0042a7b0(DAT_00449590,&local_c4);
      }
      if ((iVar7 != 0) && (iVar7 = FUN_0042a9f0(DAT_00449590,local_68), iVar7 == 0)) {
        piVar9 = local_68;
        for (iVar5 = 0x1a; iVar5 != 0; iVar5 = iVar5 + -1) {
          *piVar9 = 0;
          piVar9 = piVar9 + 1;
        }
      }
      uVar4 = FUN_0040aa30(DAT_004495a4,&local_98,local_68);
      if (uVar4 == 2) {
        local_c8 = 10;
        uVar4 = 3;
        local_c7 = *(undefined1 *)((int)DAT_004495a4 + 0x3b0);
        local_c6 = *(undefined1 *)((int)DAT_004495a4 + 0x3b4);
        pbVar10 = &local_c8;
LAB_004047f9:
        FUN_004238a0(DAT_0044958c,(ushort)DAT_004491dc,pbVar10,uVar4);
      }
      else {
        if (uVar4 == 3) {
          local_cc = 0x2a;
          pbVar10 = &local_cc;
          uVar4 = 3;
          local_cb = *(undefined2 *)((int)DAT_004495a4 + 0x3b8);
          goto LAB_004047f9;
        }
        if (uVar4 == 4) {
          bVar1 = *(byte *)((int)DAT_004495a4 + 0x3c0);
          switch(bVar1) {
          case 0xb:
          case 0xc:
          case 0xd:
          case 0xe:
          case 0xf:
          case 0x10:
          case 0x11:
          case 0x12:
          case 0x14:
          case 0x15:
          case 0x16:
          case 0x17:
          case 0x19:
          case 0x1b:
          case 0x1c:
          case 0x1d:
          case 0x1e:
          case 0x21:
          case 0x24:
          case 0x25:
          case 0x26:
          case 0x27:
          case 0x28:
            bVar2 = *(byte *)((int)DAT_004495a4 + 0x3c1);
            if (((((bVar2 & 1) != 0) && ((bVar2 & 2) != 0)) && ((bVar2 & 4) != 0)) &&
               (((bVar2 & 8) != 0 && ((bVar2 & 0x10) != 0)))) {
              local_cb = *(undefined2 *)((int)DAT_004495a4 + 0x3b8);
              pbVar10 = &local_cc;
              uVar4 = 3;
              local_cc = bVar1;
              goto LAB_004047f9;
            }
            break;
          case 0x13:
            bVar2 = *(byte *)((int)DAT_004495a4 + 0x3c1);
            if ((((bVar2 & 1) != 0) && ((bVar2 & 2) != 0)) &&
               (((bVar2 & 4) != 0 && (((bVar2 & 8) != 0 && ((bVar2 & 0x10) != 0)))))) {
              local_b7 = *(undefined2 *)((int)DAT_004495a4 + 0x3b8);
              local_b5 = *(undefined2 *)((int)DAT_004495a4 + 0x3ba);
              pbVar10 = &local_b8;
              uVar4 = 5;
              local_b8 = bVar1;
              goto LAB_004047f9;
            }
            break;
          default:
            goto switchD_004046bd_caseD_18;
          case 0x22:
            bVar2 = *(byte *)((int)DAT_004495a4 + 0x3c1);
            if (((((bVar2 & 1) != 0) && ((bVar2 & 2) != 0)) && ((bVar2 & 4) != 0)) &&
               (((bVar2 & 8) != 0 && ((bVar2 & 0x10) != 0)))) {
              local_bd = *(undefined2 *)((int)DAT_004495a4 + 0x3b8);
              local_bf = *(undefined1 *)((int)DAT_004495a4 + 0x3b0);
              local_be = *(undefined1 *)((int)DAT_004495a4 + 0x3b4);
              pbVar10 = &local_c0;
              uVar4 = 5;
              local_c0 = bVar1;
              goto LAB_004047f9;
            }
          }
          FUN_0040ce90((int)DAT_004495a4);
        }
      }
switchD_004046bd_caseD_18:
    } while (local_b0 != 0);
    if ((iVar8 == 0) && (iVar7 == 0)) {
      FUN_0040b4c0(DAT_004495a4,&local_98);
      return;
    }
  } while( true );
}


// ==== FUN_00404890 @ 00404890 size=283

undefined4 FUN_00404890(void)

{
  FILE *pFVar1;
  int iVar2;
  int iVar3;
  int local_c;
  uint local_8;
  int local_4;
  
  pFVar1 = FUN_0042a170(0x4490b8,(byte *)s__TYPES__00444134);
  if (pFVar1 == (FILE *)0x0) {
    return 0;
  }
  FUN_00438791((char *)&local_c,4,1,(int *)pFVar1);
  FUN_00438791((char *)&local_8,4,1,(int *)pFVar1);
  DAT_004491c8 = (char *)FUN_00429480(&DAT_00449350,local_8 * 2,
                                      s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,0x265);
  if (DAT_004491c8 == (char *)0x0) {
    return 0;
  }
  iVar3 = 0;
  if (0 < local_c) {
    do {
      FUN_00438791((char *)&local_4,4,1,(int *)pFVar1);
      if (local_4 < 1) {
LAB_00404952:
        if ((local_4 < 0x50) || (0xea < local_4)) {
          iVar2 = FUN_00404e10(pFVar1,local_4);
        }
        else {
          iVar2 = FUN_00404eb0(pFVar1,local_4);
        }
      }
      else if (local_4 < 0xd) {
        iVar2 = FUN_00404bf0(pFVar1,local_4);
      }
      else {
        if (local_4 != 0xd) goto LAB_00404952;
        iVar2 = FUN_00404d30(pFVar1,0xd);
      }
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < local_c);
  }
  FUN_00438791(DAT_004491c8,2,local_8,(int *)pFVar1);
  FUN_004388a8(pFVar1);
  return 1;
}


// ==== FUN_004049b0 @ 004049b0 size=25

void FUN_004049b0(int *param_1,char *param_2)

{
  FUN_00438791(param_2,1,1,param_1);
  return;
}


// ==== FUN_004049d0 @ 004049d0 size=315

void FUN_004049d0(int *param_1,int param_2)

{
  char *pcVar1;
  int iVar2;
  int *piVar3;
  
  FUN_00438791((char *)(param_2 + 0x4ec),1,1,param_1);
  pcVar1 = (char *)(param_2 + 4);
  FUN_00438791(pcVar1,0x60,1,param_1);
  iVar2 = 0;
  if (*(char *)(param_2 + 0x4ec) != '\0') {
    do {
      iVar2 = iVar2 + 1;
      *(undefined4 *)pcVar1 =
           *(undefined4 *)
            (*(int *)(DAT_0044b9fc + 0x1480c + *(int *)(DAT_0044b9fc + 0x15c50) * 0x144) + 4 +
            (uint)*(ushort *)(pcVar1 + 10) * 0x14);
      pcVar1 = pcVar1 + 0x10;
    } while (iVar2 < (int)(uint)*(byte *)(param_2 + 0x4ec));
  }
  FUN_00438791((char *)(param_2 + 100),0x80,1,param_1);
  FUN_00438791((char *)(param_2 + 0xe4),0x400,1,param_1);
  FUN_00438791((char *)(param_2 + 0x4ee),1,1,param_1);
  FUN_00438791((char *)(param_2 + 0x4ef),1,1,param_1);
  FUN_00438791((char *)(param_2 + 0x4e8),2,1,param_1);
  FUN_00438791((char *)(param_2 + 0x4ea),2,1,param_1);
  FUN_00438791((char *)(param_2 + 0x4f0),1,1,param_1);
  FUN_00438791((char *)(param_2 + 0x4f1),1,1,param_1);
  FUN_00438791((char *)(param_2 + 0x4ed),1,1,param_1);
  piVar3 = (int *)(param_2 + 0x4e4);
  FUN_00438791((char *)piVar3,4,1,param_1);
  *piVar3 = DAT_004491c8 + *piVar3 * 2;
  return;
}


// ==== FUN_00404b10 @ 00404b10 size=123

void FUN_00404b10(int *param_1,int param_2)

{
  FUN_00438791((char *)(param_2 + 0x4f8),1,1,param_1);
  FUN_00438791((char *)(param_2 + 0x4f9),1,1,param_1);
  FUN_00438791((char *)(param_2 + 0x4f4),2,1,param_1);
  FUN_00438791((char *)(param_2 + 0x4f6),2,1,param_1);
  FUN_00438791((char *)(param_2 + 0x4fa),6,1,param_1);
  FUN_00438791((char *)(param_2 + 0x500),6,1,param_1);
  return;
}


// ==== FUN_00404b90 @ 00404b90 size=86

void FUN_00404b90(int *param_1,int param_2)

{
  FUN_00438791((char *)(param_2 + 0x526),1,1,param_1);
  FUN_00438791((char *)(param_2 + 0x524),1,1,param_1);
  FUN_00438791((char *)(param_2 + 0x525),1,1,param_1);
  FUN_00438791((char *)(param_2 + 0x4f4),0x30,1,param_1);
  return;
}


// ==== FUN_00404bf0 @ 00404bf0 size=314

bool FUN_00404bf0(int *param_1,uint param_2)

{
  char *pcVar1;
  int iVar2;
  
  pcVar1 = (char *)FUN_00429480(&DAT_00449350,0x554,s__E__WORK_VSS_APP_BBB_game_cpp_00444113 + 1,
                                0x2e7);
  if (pcVar1 == (char *)0x0) {
    return false;
  }
  FUN_004049b0(param_1,pcVar1);
  FUN_004049d0(param_1,(int)pcVar1);
  FUN_00404b10(param_1,(int)pcVar1);
  FUN_00438791(pcVar1 + 0x508,0x10,1,param_1);
  FUN_00438791(pcVar1 + 0x518,0x20,1,param_1);
  FUN_00438791(pcVar1 + 0x548,1,1,param_1);
  FUN_00438791(pcVar1 + 0x549,1,1,param_1);
  FUN_00438791(pcVar1 + 0x54a,1,1,param_1);
  FUN_00438791(pcVar1 + 0x54b,1,1,param_1);
  FUN_00438791(pcVar1 + 0x54c,1,1,param_1);
  FUN_00438791(pcVar1 + 0x54d,1,1,param_1);
  FUN_00438791(pcVar1 + 0x54e,1,1,param_1);
  FUN_00438791(pcVar1 + 0x54f,1,1,param_1);
  FUN_00438791(pcVar1 + 0x550,1,1,param_1);
  FUN_00438791(pcVar1 + 0x538,0x10,1,param_1);
  iVar2 = FUN_00423b90(DAT_0044958c,(int)pcVar1,param_2);
  return iVar2 != 0;
}


