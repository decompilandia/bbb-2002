// ==== FUN_00420d90 @ 00420d90 size=397

void __fastcall FUN_00420d90(int param_1)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  if (*(int *)(param_1 + 0x1f8) < 1) {
    if (((*(short *)(param_1 + 10) == (short)DAT_004491dc) && (*(int *)(param_1 + 0x220) == 0)) &&
       ((sVar1 = *(short *)(param_1 + 0xe), sVar1 == 0 || ((sVar1 == 10 || (sVar1 == 0x23)))))) {
      iVar3 = *(int *)(param_1 + 0x20c);
      uVar2 = 0xffffffff;
      iVar4 = 0xf4241;
      if ((iVar3 < 250000) && (iVar3 < 0xf4241)) {
        uVar2 = 0;
        iVar4 = iVar3;
      }
      iVar3 = *(int *)(param_1 + 0x208);
      if ((iVar3 < 250000) && (iVar3 < iVar4)) {
        uVar2 = 1;
        iVar4 = iVar3;
      }
      iVar3 = *(int *)(param_1 + 0x1fc);
      if ((iVar3 < 250000) && (iVar3 < iVar4)) {
        uVar2 = 2;
        iVar4 = iVar3;
      }
      iVar3 = *(int *)(param_1 + 0x200);
      if ((iVar3 < 250000) && (iVar3 < iVar4)) {
        uVar2 = 3;
        iVar4 = iVar3;
      }
      if (((*(int *)(param_1 + 0x204) < 250000) && (*(int *)(param_1 + 0x204) < iVar4)) ||
         (uVar2 < 5)) {
        switch(uVar2) {
        case 0:
          *(undefined4 *)(param_1 + 0x21c) = 0;
          uVar2 = FUN_004378e0(DAT_004495ac,100);
          iVar3 = *(int *)(param_1 + 0x21c);
          iVar4 = 10 - (uint)(uVar2 < 0x32);
          break;
        case 1:
          iVar4 = -1;
          *(undefined4 *)(param_1 + 0x21c) = 8;
          iVar3 = 8;
          break;
        case 2:
          iVar4 = -1;
          *(undefined4 *)(param_1 + 0x21c) = 9;
          iVar3 = 9;
          break;
        case 3:
          iVar4 = -1;
          *(undefined4 *)(param_1 + 0x21c) = 10;
          iVar3 = 10;
          break;
        default:
          iVar4 = -1;
          *(undefined4 *)(param_1 + 0x21c) = 0xb;
          iVar3 = 0xb;
        }
        iVar3 = FUN_004214c0(DAT_004495cc,iVar3,iVar4);
        *(int *)(param_1 + 0x218) = iVar3;
        iVar3 = *(int *)(*DAT_004495c0 + 0xcdc);
        *(undefined4 *)(param_1 + 0x224) = 1;
        *(int *)(param_1 + 0x220) = -iVar3;
        *(undefined4 *)(param_1 + 0x1f8) = *(undefined4 *)(*DAT_004495c0 + 0xc10);
      }
    }
    return;
  }
  *(int *)(param_1 + 0x1f8) = *(int *)(param_1 + 0x1f8) + -1;
  return;
}


// ==== FUN_00420f40 @ 00420f40 size=262

void __fastcall FUN_00420f40(void *param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  
  iVar4 = 0;
  iVar1 = 1;
  do {
    iVar4 = iVar4 + (uint)(byte)(&DAT_004491cc)[iVar1];
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0xd);
  uVar6 = 1;
  piVar5 = (int *)((int)param_1 + 300);
  do {
    if (((uVar6 != *(ushort *)((int)param_1 + 10)) && ((&DAT_004491cc)[uVar6] != '\0')) &&
       ((iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (-0x128 - (int)param_1) + (int)piVar5),
        uVar2 = (int)*(short *)((int)param_1 + 0x54) - (int)*(short *)(iVar1 + 0x54),
        uVar3 = (int)uVar2 >> 0x1f, 6 < (int)((uVar2 ^ uVar3) - uVar3) ||
        (uVar2 = (int)*(short *)((int)param_1 + 0x56) - (int)*(short *)(iVar1 + 0x56),
        uVar3 = (int)uVar2 >> 0x1f, 6 < (int)((uVar2 ^ uVar3) - uVar3))))) {
      if (*piVar5 < 200000) {
        iVar8 = 199999;
        iVar7 = 0;
        iVar1 = *(int *)(*DAT_004495c0 + 0x7e4);
      }
      else if (*piVar5 < 800000) {
        iVar8 = 799999;
        iVar7 = 200000;
        iVar1 = *(int *)(*DAT_004495c0 + 0x7e4);
      }
      else {
        iVar8 = 1000000;
        iVar7 = 800000;
        iVar1 = *(int *)(*DAT_004495c0 + 0x7e4);
      }
      FUN_00419f70(param_1,iVar1 / iVar4,uVar6,iVar7,iVar8);
    }
    uVar6 = uVar6 + 1;
    piVar5 = piVar5 + 1;
  } while ((int)uVar6 < 0xd);
  return;
}


// ==== FUN_00421050 @ 00421050 size=71

void __fastcall FUN_00421050(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  piVar2 = (int *)(param_1 + 0xa8);
  iVar3 = 0x20;
  do {
    if ((1000 < *piVar2) &&
       (iVar1 = *piVar2 - (int)(1000 / (longlong)*(int *)(*DAT_004495c0 + 0x4b4)), *piVar2 = iVar1,
       iVar1 < 1000)) {
      *piVar2 = 1000;
    }
    piVar2 = piVar2 + 1;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  return;
}


// ==== FUN_004210a0 @ 004210a0 size=115

void __thiscall FUN_004210a0(void *this,int param_1,short param_2)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  
  if ((*(short *)((int)this + 10) == (short)DAT_004491dc) || (param_2 == (short)DAT_004491dc)) {
    iVar4 = 100;
  }
  else {
    iVar4 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (DAT_004491dc & 0xffff) * 4);
    uVar1 = (int)*(short *)((int)this + 0x58) - (int)*(short *)(iVar4 + 0x58);
    uVar3 = (int)uVar1 >> 0x1f;
    if (6 < (int)((uVar1 ^ uVar3) - uVar3)) {
      return;
    }
    uVar1 = (int)*(short *)((int)this + 0x5a) - (int)*(short *)(iVar4 + 0x5a);
    uVar3 = (int)uVar1 >> 0x1f;
    if (6 < (int)((uVar1 ^ uVar3) - uVar3)) {
      return;
    }
    iVar4 = 0x32;
  }
  uVar2 = FUN_004035b0(DAT_004495b0,param_1,iVar4);
  *(undefined4 *)((int)this + 0x260) = uVar2;
  return;
}


// ==== FUN_00421120 @ 00421120 size=37

undefined4 * __thiscall FUN_00421120(void *this,ushort param_1,short param_2,short param_3)

{
  FUN_00424fa0(this,param_1,param_2,param_3);
  *(undefined ***)this = &PTR_LAB_00442294;
  return (undefined4 *)this;
}


// ==== FUN_00421150 @ 00421150 size=62

undefined4 * __thiscall FUN_00421150(void *this,ushort param_1,short param_2,short param_3)

{
  FUN_00424fa0(this,param_1,param_2,param_3);
  *(undefined ***)this = &PTR_LAB_00442310;
  *(undefined2 *)((int)this + 0x44) = 0;
  *(undefined4 *)((int)this + 0x48) = 0;
  *(undefined4 *)((int)this + 0x4c) = 0;
  *(undefined4 *)((int)this + 0x50) = 0;
  *(undefined4 *)((int)this + 0x54) = 0;
  *(undefined4 *)((int)this + 0x58) = 1;
  return (undefined4 *)this;
}


// ==== FUN_004212a0 @ 004212a0 size=90

undefined4 __thiscall FUN_004212a0(void *this,int param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = FUN_00424450(this,param_1,param_2);
  if (iVar1 != 0) {
    if (0 < param_1) {
      param_2[1] = *(int *)(*(int *)(DAT_0044b9fc + 0x1480c +
                                    *(int *)(DAT_0044b9fc + 0x15c50) * 0x144) + 4 + *param_2 * 0x14)
                   + (uint)*(ushort *)(param_2 + 8) * 0x200;
    }
    return 1;
  }
  return 0;
}


// ==== FUN_00421300 @ 00421300 size=140

void __fastcall FUN_00421300(int *param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = param_1[0x14];
  if (iVar1 != 0) {
    if (iVar1 != 1) {
      if (iVar1 == 2) {
        (**(code **)(*param_1 + 0x54))(2,1);
        (**(code **)(*param_1 + 0x54))(3,1);
      }
      if (0 < param_1[0x14]) {
        param_1[0x14] = param_1[0x14] + -1;
        return;
      }
      (**(code **)(*param_1 + 0x2c))(2);
      (**(code **)(*param_1 + 0x2c))(3);
      (**(code **)(*param_1 + 0x54))(2,0);
      (**(code **)(*param_1 + 0x54))(3,0);
      param_1[0x14] = -param_1[0x14];
      return;
    }
    uVar2 = (**(code **)(*param_1 + 0x44))(2);
    if ((uVar2 & 0x20) != 0) {
      (**(code **)(*param_1 + 0x30))(2);
      (**(code **)(*param_1 + 0x30))(3);
      param_1[0x14] = 0;
    }
  }
  return;
}


// ==== FUN_00421390 @ 00421390 size=16

void __fastcall FUN_00421390(undefined4 *param_1)

{
  param_1[1] = 0;
  *param_1 = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  return;
}


// ==== FUN_004213a0 @ 004213a0 size=274

undefined4 __thiscall FUN_004213a0(void *this,int param_1,byte *param_2)

{
  int *piVar1;
  uint *puVar2;
  FILE *pFVar3;
  undefined4 *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  FUN_00421690((int *)this);
  pFVar3 = FUN_0042a170(param_1,param_2);
  if (pFVar3 != (FILE *)0x0) {
    piVar1 = (int *)((int)this + 8);
    FUN_00438791((char *)piVar1,4,1,(int *)pFVar3);
    puVar2 = (uint *)((int)this + 0xc);
    FUN_00438791((char *)puVar2,4,1,(int *)pFVar3);
    puVar4 = FUN_00429480(&DAT_00449350,*piVar1 << 4,s_E__WORK_VSS_APP_BBB_object_cpp_00444548,
                          0x1832);
    *(undefined4 **)((int)this + 4) = puVar4;
    if (puVar4 != (undefined4 *)0x0) {
      puVar4 = FUN_00429480(&DAT_00449350,*puVar2 << 4,s_E__WORK_VSS_APP_BBB_object_cpp_00444548,
                            0x1833);
      *(undefined4 **)this = puVar4;
      if (puVar4 != (undefined4 *)0x0) {
        puVar4 = *(undefined4 **)((int)this + 4);
        for (uVar6 = (uint)(*piVar1 << 4) >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
          *puVar4 = 0;
          puVar4 = puVar4 + 1;
        }
        for (iVar7 = 0; iVar7 != 0; iVar7 = iVar7 + -1) {
          *(undefined1 *)puVar4 = 0;
          puVar4 = (undefined4 *)((int)puVar4 + 1);
        }
                    /* WARNING: Load size is inaccurate */
        FUN_00438791(*this,0x10,*puVar2,(int *)pFVar3);
        iVar7 = 0;
        if (0 < (int)*puVar2) {
          iVar9 = 0;
          do {
                    /* WARNING: Load size is inaccurate */
            iVar5 = 0;
            iVar8 = *this + iVar9;
            if (0 < *(int *)(iVar8 + 0xc)) {
              do {
                iVar8 = *(int *)(iVar8 + 8) + iVar5;
                iVar5 = iVar5 + 1;
                *(int *)(iVar8 * 0x10 + 8 + *(int *)((int)this + 4)) = iVar7;
                    /* WARNING: Load size is inaccurate */
                iVar8 = *this + iVar9;
              } while (iVar5 < *(int *)(iVar8 + 0xc));
            }
            iVar7 = iVar7 + 1;
            iVar9 = iVar9 + 0x10;
          } while (iVar7 < (int)*puVar2);
        }
        FUN_004388a8(pFVar3);
        return 1;
      }
    }
  }
  return 0;
}


// ==== FUN_004214c0 @ 004214c0 size=288

int __thiscall FUN_004214c0(void *this,int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined4 *puVar10;
  longlong lVar11;
  longlong lVar12;
  undefined4 local_10;
  undefined4 local_c;
  
  iVar4 = param_1;
  lVar11 = FUN_0042b660(DAT_0044ba00);
  if (param_2 == -1) {
    lVar12 = __allmul(*(uint *)(*DAT_004495c0 + 0x4b0),(int)*(uint *)(*DAT_004495c0 + 0x4b0) >> 0x1f
                      ,10000000,0);
    iVar9 = (int)((ulonglong)(lVar11 - lVar12) >> 0x20);
                    /* WARNING: Load size is inaccurate */
    iVar8 = param_1 * 0x10;
    uVar5 = FUN_004378e0(DAT_004495ac,*(uint *)(iVar8 + 0xc + *this));
                    /* WARNING: Load size is inaccurate */
    param_1 = 0;
    iVar1 = *(int *)(iVar8 + 8 + *this);
    iVar7 = iVar1 + uVar5;
    iVar2 = *(int *)(iVar8 + *this + 0xc);
    iVar8 = iVar7;
    if (0 < iVar2) {
      while( true ) {
        iVar8 = (int)(param_1 + uVar5) % iVar2 + iVar1;
        puVar6 = (uint *)(iVar8 * 0x10 + *(int *)((int)this + 4));
        uVar3 = puVar6[1];
        if ((int)uVar3 < iVar9) break;
        if ((((int)uVar3 <= iVar9) && (*puVar6 < (uint)(lVar11 - lVar12))) ||
           (param_1 = param_1 + 1, iVar8 = iVar7, iVar2 <= param_1)) break;
      }
    }
  }
  else {
                    /* WARNING: Load size is inaccurate */
    iVar8 = param_2 + *(int *)(param_1 * 0x10 + 8 + *this);
  }
  local_10 = (undefined4)lVar11;
  local_c = (undefined4)((ulonglong)lVar11 >> 0x20);
  puVar10 = (undefined4 *)(iVar8 * 0x10 + *(int *)((int)this + 4));
  *puVar10 = local_10;
  puVar10[1] = local_c;
                    /* WARNING: Load size is inaccurate */
  puVar10 = (undefined4 *)(iVar4 * 0x10 + *this);
  *puVar10 = local_10;
  puVar10[1] = local_c;
  return iVar8;
}


// ==== FUN_004215e0 @ 004215e0 size=163

uint __fastcall FUN_004215e0(int *param_1)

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
  lVar9 = __allmul(uVar3,(int)uVar3 >> 0x1f,10000000,0);
  iVar6 = (int)((ulonglong)(lVar8 - lVar9) >> 0x20);
  uVar2 = FUN_004378e0(DAT_004495ac,param_1[3] - 0xc);
  iVar5 = 0;
  iVar7 = param_1[3] + -0xc;
  uVar3 = uVar2;
  if (0 < iVar7) {
    while( true ) {
      uVar3 = (int)(uVar2 + iVar5) % iVar7 + 0xc;
      puVar4 = (uint *)(uVar3 * 0x10 + *param_1);
      uVar1 = puVar4[1];
      if (((int)uVar1 < iVar6) || (((int)uVar1 <= iVar6 && (*puVar4 < (uint)(lVar8 - lVar9)))))
      break;
      iVar5 = iVar5 + 1;
      if (iVar7 <= iVar5) {
        return uVar3;
      }
    }
  }
  return uVar3;
}


// ==== FUN_00421690 @ 00421690 size=87

void __fastcall FUN_00421690(int *param_1)

{
  if (param_1[1] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[1],s_E__WORK_VSS_APP_BBB_object_cpp_00444548,0x1884);
  }
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350,*param_1,s_E__WORK_VSS_APP_BBB_object_cpp_00444548,0x1886);
  }
  param_1[1] = 0;
  *param_1 = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  return;
}


// ==== FUN_004216f0 @ 004216f0 size=36

undefined1 * __fastcall FUN_004216f0(undefined1 *param_1)

{
  FUN_004381e5(param_1,(byte *)s__s_Savegame_sav_00444568);
  *(undefined4 *)(param_1 + 0x100) = 0xabc00def;
  return param_1;
}


// ==== FUN_00421720 @ 00421720 size=141

undefined4 __fastcall FUN_00421720(LPCSTR param_1)

{
  HANDLE pvVar1;
  FILE *pFVar2;
  int iStack_144;
  _WIN32_FIND_DATAA local_140;
  
  pvVar1 = FindFirstFileA(param_1,&local_140);
  if (pvVar1 == (HANDLE)0xffffffff) {
    return 0;
  }
  pFVar2 = (FILE *)FUN_00438ff5(param_1,&DAT_00444578);
  if (pFVar2 == (FILE *)0x0) {
    return 0;
  }
  FUN_00438791((char *)&iStack_144,4,1,(int *)pFVar2);
  if (iStack_144 != *(int *)(param_1 + 0x100)) {
    FUN_004388a8(pFVar2);
    return 0;
  }
  FUN_004388a8(pFVar2);
  return 1;
}


// ==== FUN_004217b0 @ 004217b0 size=332

undefined4 __fastcall FUN_004217b0(int param_1)

{
  int iVar1;
  FILE *pFVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  pFVar2 = (FILE *)FUN_00438ff5(param_1,&DAT_0044457c);
  if (pFVar2 == (FILE *)0x0) {
    return 0;
  }
  FUN_00439008((char *)(param_1 + 0x100),4,1,(int *)pFVar2);
  FUN_00439008((char *)&DAT_004491c8,0x88,1,(int *)pFVar2);
  iVar4 = DAT_0044958c;
  iVar5 = 0;
  do {
    iVar3 = iVar5 + 4;
    iVar1 = *(int *)(*(int *)(iVar4 + 0x40) + iVar3);
    *(int *)((int)&DAT_0044befc + iVar5) = (int)*(short *)(iVar1 + 0x54);
    *(int *)((int)&DAT_0044bf30 + iVar5) = (int)*(short *)(iVar1 + 0x56);
    iVar5 = iVar3;
  } while (iVar3 < 0x2d);
  FUN_00439008(&DAT_0044bef8,0x34,1,(int *)pFVar2);
  FUN_00439008(&DAT_0044bf2c,0x34,1,(int *)pFVar2);
  iVar4 = FUN_00421bc0(DAT_004495bc,(int *)pFVar2);
  if (iVar4 == 0) {
    FUN_004388a8(pFVar2);
    return 0;
  }
  iVar4 = FUN_00421c60(*(void **)(*(int *)(DAT_0044958c + 0x40) + 0x34),(int *)pFVar2);
  if (iVar4 == 0) {
    FUN_004388a8(pFVar2);
    return 0;
  }
  iVar4 = FUN_00421d20(*(void **)(*(int *)(DAT_0044958c + 0x40) + 0x54),(int *)pFVar2);
  if (iVar4 == 0) {
    FUN_004388a8(pFVar2);
    return 0;
  }
  iVar4 = FUN_00421d20(*(void **)(*(int *)(DAT_0044958c + 0x40) + 0xcc),(int *)pFVar2);
  if (iVar4 != 0) {
    iVar4 = 4;
    while( true ) {
      iVar5 = FUN_00421da0(*(void **)(*(int *)(DAT_0044958c + 0x40) + iVar4),(int *)pFVar2);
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


// ==== FUN_00421900 @ 00421900 size=702

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __fastcall FUN_00421900(int param_1)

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
  char local_88 [4];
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
  undefined4 local_28 [9];
  undefined4 local_4;
  
  pFVar1 = (FILE *)FUN_00438ff5(param_1,&DAT_00444578);
  if (pFVar1 == (FILE *)0x0) {
    return 0;
  }
  FUN_00438791((char *)&local_8c,4,1,(int *)pFVar1);
  if (local_8c != *(int *)(param_1 + 0x100)) {
    FUN_004388a8(pFVar1);
    return 0;
  }
  FUN_00438791(local_88,0x88,1,(int *)pFVar1);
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
  FUN_00438791(&DAT_0044bf60,0x34,1,(int *)pFVar1);
  FUN_00438791(&DAT_0044bf94,0x34,1,(int *)pFVar1);
  iVar3 = FUN_00421c10(DAT_004495bc,(int *)pFVar1);
  if (iVar3 == 0) {
    FUN_004388a8(pFVar1);
    return 0;
  }
  iVar3 = FUN_00421cc0(*(void **)(*(int *)((int)DAT_0044958c + 0x40) + 0x34),(int *)pFVar1);
  if (iVar3 == 0) {
    FUN_004388a8(pFVar1);
    return 0;
  }
  iVar3 = FUN_00421d60(*(void **)(*(int *)((int)DAT_0044958c + 0x40) + 0x54),(int *)pFVar1);
  if (iVar3 == 0) {
    FUN_004388a8(pFVar1);
    return 0;
  }
  iVar3 = FUN_00421d60(*(void **)(*(int *)((int)DAT_0044958c + 0x40) + 0xcc),(int *)pFVar1);
  if (iVar3 != 0) {
    iVar3 = 1;
    iVar6 = 0;
    while( true ) {
      this = *(int **)(*(int *)((int)DAT_0044958c + 0x40) + 4 + iVar6);
      iVar2 = FUN_00422080(this,(int *)pFVar1);
      if (iVar2 == 0) break;
      if ((&DAT_004491cc)[iVar3] == '\0') {
        (**(code **)(*this + 0x24))();
      }
      else {
        (**(code **)(*this + 0x24))();
        (**(code **)(*this + 0x7c))
                  (*(undefined4 *)((int)&DAT_0044bf64 + iVar6),
                   *(undefined4 *)((int)&DAT_0044bf98 + iVar6),0);
        FUN_00423940(DAT_0044958c,(ushort)iVar3);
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


// ==== FUN_00421bc0 @ 00421bc0 size=77

undefined4 __thiscall FUN_00421bc0(void *this,int *param_1)

{
  FUN_00439008((char *)this,0x34,1,param_1);
  FUN_00439008((char *)((int)this + 0x34),0x34,1,param_1);
  FUN_00439008((char *)((int)this + 0x68),0x1a,1,param_1);
  FUN_00439008((char *)((int)this + 0x84),4,1,param_1);
  return 1;
}


// ==== FUN_00421c10 @ 00421c10 size=77

undefined4 __thiscall FUN_00421c10(void *this,int *param_1)

{
  FUN_00438791((char *)this,0x34,1,param_1);
  FUN_00438791((char *)((int)this + 0x34),0x34,1,param_1);
  FUN_00438791((char *)((int)this + 0x68),0x1a,1,param_1);
  FUN_00438791((char *)((int)this + 0x84),4,1,param_1);
  return 1;
}


// ==== FUN_00421c60 @ 00421c60 size=89

undefined4 __thiscall FUN_00421c60(void *this,int *param_1)

{
  FUN_00439008((char *)((int)this + 0x14),0x80,1,param_1);
  FUN_00439008((char *)((int)this + 0x94),0x34,1,param_1);
  FUN_00439008((char *)((int)this + 200),0x34,1,param_1);
  FUN_00439008((char *)((int)this + 0xfc),0x34,1,param_1);
  return 1;
}


// ==== FUN_00421cc0 @ 00421cc0 size=89

undefined4 __thiscall FUN_00421cc0(void *this,int *param_1)

{
  FUN_00438791((char *)((int)this + 0x14),0x80,1,param_1);
  FUN_00438791((char *)((int)this + 0x94),0x34,1,param_1);
  FUN_00438791((char *)((int)this + 200),0x34,1,param_1);
  FUN_00438791((char *)((int)this + 0xfc),0x34,1,param_1);
  return 1;
}


// ==== FUN_00421d20 @ 00421d20 size=49

undefined4 __thiscall FUN_00421d20(void *this,int *param_1)

{
  FUN_00439008((char *)((int)this + 0x44),2,1,param_1);
  FUN_00439008((char *)((int)this + 0x58),4,1,param_1);
  return 1;
}


// ==== FUN_00421d60 @ 00421d60 size=49

undefined4 __thiscall FUN_00421d60(void *this,int *param_1)

{
  FUN_00438791((char *)((int)this + 0x44),2,1,param_1);
  FUN_00438791((char *)((int)this + 0x58),4,1,param_1);
  return 1;
}


// ==== FUN_00421da0 @ 00421da0 size=728

undefined4 __thiscall FUN_00421da0(void *this,int *param_1)

{
  FUN_00439008((char *)((int)this + 0x68),0x40,1,param_1);
  FUN_00439008((char *)((int)this + 0xa8),0x80,1,param_1);
  FUN_00439008((char *)((int)this + 0x128),0x34,1,param_1);
  FUN_00439008((char *)((int)this + 0x15c),0x34,1,param_1);
  FUN_00439008((char *)((int)this + 400),0x34,1,param_1);
  FUN_00439008((char *)((int)this + 0x1c4),0xd,1,param_1);
  FUN_00439008((char *)((int)this + 0x1d1),0xd,1,param_1);
  FUN_00439008((char *)((int)this + 0x1e0),0x10,1,param_1);
  FUN_00439008((char *)((int)this + 0x1f0),4,1,param_1);
  FUN_00439008((char *)((int)this + 500),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x1f8),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x1fc),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x200),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x204),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x208),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x20c),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x210),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x214),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x218),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x21c),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x220),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x224),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x228),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x22c),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x230),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x234),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x238),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x23c),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x240),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x244),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x248),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x24c),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x250),4,1,param_1);
  FUN_00439008((char *)((int)this + 0x254),2,1,param_1);
  FUN_00439008((char *)((int)this + 0x256),2,1,param_1);
  FUN_00439008((char *)((int)this + 600),2,1,param_1);
  FUN_00439008((char *)((int)this + 0x25a),1,1,param_1);
  FUN_00439008((char *)((int)this + 0x25b),1,1,param_1);
  FUN_00439008((char *)((int)this + 0x25c),1,1,param_1);
  FUN_00439008((char *)((int)this + 0x260),4,1,param_1);
  return 1;
}


// ==== FUN_00422080 @ 00422080 size=728

undefined4 __thiscall FUN_00422080(void *this,int *param_1)

{
  FUN_00438791((char *)((int)this + 0x68),0x40,1,param_1);
  FUN_00438791((char *)((int)this + 0xa8),0x80,1,param_1);
  FUN_00438791((char *)((int)this + 0x128),0x34,1,param_1);
  FUN_00438791((char *)((int)this + 0x15c),0x34,1,param_1);
  FUN_00438791((char *)((int)this + 400),0x34,1,param_1);
  FUN_00438791((char *)((int)this + 0x1c4),0xd,1,param_1);
  FUN_00438791((char *)((int)this + 0x1d1),0xd,1,param_1);
  FUN_00438791((char *)((int)this + 0x1e0),0x10,1,param_1);
  FUN_00438791((char *)((int)this + 0x1f0),4,1,param_1);
  FUN_00438791((char *)((int)this + 500),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x1f8),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x1fc),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x200),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x204),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x208),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x20c),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x210),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x214),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x218),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x21c),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x220),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x224),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x228),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x22c),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x230),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x234),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x238),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x23c),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x240),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x244),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x248),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x24c),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x250),4,1,param_1);
  FUN_00438791((char *)((int)this + 0x254),2,1,param_1);
  FUN_00438791((char *)((int)this + 0x256),2,1,param_1);
  FUN_00438791((char *)((int)this + 600),2,1,param_1);
  FUN_00438791((char *)((int)this + 0x25a),1,1,param_1);
  FUN_00438791((char *)((int)this + 0x25b),1,1,param_1);
  FUN_00438791((char *)((int)this + 0x25c),1,1,param_1);
  FUN_00438791((char *)((int)this + 0x260),4,1,param_1);
  return 1;
}


// ==== FUN_00422360 @ 00422360 size=18

undefined4 * __fastcall FUN_00422360(undefined4 *param_1)

{
  FUN_00427780(param_1);
  *param_1 = &PTR_LAB_0044238c;
  return param_1;
}


// ==== FUN_00422380 @ 00422380 size=146

void __fastcall FUN_00422380(int *param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  FUN_004282d0((int)param_1);
  uVar2 = 1;
  do {
    if (((&DAT_004491cc)[uVar2] != '\0') && (uVar2 != (DAT_004491dc & 0xffff))) {
      iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + uVar2 * 4);
      if ((int)uVar2 < 7) {
        uVar3 = 0x1f;
      }
      else {
        uVar3 = 0xf800;
      }
      (**(code **)(*param_1 + 0x1c))
                (0,(int)*(short *)(iVar1 + 0x54),(int)*(short *)(iVar1 + 0x56),uVar3,2,2);
    }
    uVar2 = uVar2 + 1;
  } while ((int)uVar2 < 0xd);
  iVar1 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (DAT_004491dc & 0xffff) * 4);
  (**(code **)(*param_1 + 0x1c))
            (0,(int)*(short *)(iVar1 + 0x54),(int)*(short *)(iVar1 + 0x56),0xffff,2,2);
  return;
}


// ==== FUN_00422420 @ 00422420 size=54

undefined4 * __fastcall FUN_00422420(undefined4 *param_1)

{
  FUN_00428510(param_1);
  *param_1 = &PTR_LAB_004423c4;
  param_1[0xb4] = 0;
  param_1[0xb5] = 0;
  param_1[0xb6] = 0;
  param_1[0xb7] = 0;
  param_1[0xb8] = 1;
  return param_1;
}


// ==== FUN_00422590 @ 00422590 size=106

void FUN_00422590(void)

{
  HANDLE pvVar1;
  int iVar2;
  _WIN32_FIND_DATAA local_140;
  
  iVar2 = 0;
  do {
    FUN_004381e5(&DAT_0044bfc8,(byte *)s__s_Shot_04d_bmp_00444a1c);
    pvVar1 = FindFirstFileA(&DAT_0044bfc8,&local_140);
    if (pvVar1 == (HANDLE)0xffffffff) break;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 10000);
  FUN_0042d8c0(DAT_0044b9fc,0);
  FUN_0042f570(DAT_0044b9fc,&DAT_0044bfc8,(int *)0x0);
  return;
}


// ==== FUN_00422600 @ 00422600 size=120

void __fastcall FUN_00422600(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (DAT_004491dc & 0xffff) * 4);
  iVar1 = (int)*(short *)(iVar3 + 0x38);
  iVar2 = iVar1 + -0x128;
  *(int *)(param_1 + 0x2b8) = iVar2;
  *(int *)(param_1 + 700) = *(short *)(iVar3 + 0x3a) + -0xa4;
  if (iVar2 < 0) {
    iVar2 = iVar1 + -0x158;
  }
  *(int *)(param_1 + 0x2c0) = iVar2 / 0x30;
  iVar3 = *(int *)(param_1 + 700);
  if (iVar3 < 0) {
    iVar3 = iVar3 + -0x18;
  }
  *(int *)(param_1 + 0x2c4) = iVar3 / 0x18;
  return;
}


