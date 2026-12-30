// ==== FUN_00416770 @ 00416770 size=90

void __thiscall FUN_00416770(void *this,int param_1)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  
  pcVar2 = (char *)((int)this + 0x8d0);
  iVar4 = 0;
  do {
    iVar3 = 0;
    pcVar1 = pcVar2;
    do {
      if (*pcVar1 != '\0') {
        FUN_0042f020(DAT_0044b9fc,iVar3 + param_1,iVar3 << 5,iVar4 << 5,0);
      }
      iVar3 = iVar3 + 1;
      pcVar1 = pcVar1 + 0xf;
    } while (iVar3 < 0x14);
    iVar4 = iVar4 + 1;
    pcVar2 = pcVar2 + 1;
    param_1 = param_1 + 0x14;
  } while (iVar4 < 0xf);
  return;
}


// ==== FUN_004167d0 @ 004167d0 size=501

void __fastcall FUN_004167d0(void *param_1)

{
  uint uVar1;
  uint uVar2;
  byte bVar3;
  undefined3 extraout_var;
  int iVar4;
  uint uVar5;
  int iVar6;
  char cVar7;
  undefined4 *puVar8;
  int iVar9;
  undefined4 *puVar10;
  char *pcVar11;
  int local_48;
  undefined1 local_40 [2];
  undefined1 auStack_3e [13];
  int local_31;
  int local_29 [4];
  int local_19;
  int local_15;
  uint local_11;
  uint local_d;
  
  local_48 = 0;
  do {
    puVar8 = (undefined4 *)(*(int *)(DAT_00449590 + 0x220c) + local_48 * 0x3f);
    puVar10 = (undefined4 *)local_40;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar10 = *puVar8;
      puVar8 = puVar8 + 1;
      puVar10 = puVar10 + 1;
    }
    *(undefined2 *)puVar10 = *(undefined2 *)puVar8;
    uVar1 = stack0xffffffc1;
    *(undefined1 *)((int)puVar10 + 2) = *(undefined1 *)((int)puVar8 + 2);
    uVar5 = local_d;
    uVar2 = local_11;
    iVar6 = local_15;
    if (((char)(stack0xffffffc1 >> 8) == '\0') &&
       (bVar3 = FUN_00412350(param_1,local_11,local_d,local_19,local_15),
       CONCAT31(extraout_var,bVar3) != 0)) {
      cVar7 = (char)uVar1;
      if ((cVar7 == '\x01') || (cVar7 == '\x02')) {
        FUN_0042f020(DAT_0044b9fc,local_29[uVar1 & 0xff],uVar2,uVar5,0x20);
      }
      if (cVar7 == '\x03') {
        iVar4 = local_29[3];
        if ((local_48 < 6) || (0x11 < local_48)) {
LAB_0041688d:
          FUN_0042f020(DAT_0044b9fc,iVar4,uVar2,uVar5,0x20);
        }
      }
      else if ((cVar7 == '\0') && (iVar4 = local_29[0], local_48 == 0x24)) goto LAB_0041688d;
      if (local_31 != -1) {
        if ((cVar7 == '\x01') || (cVar7 == '\x02')) {
          if (*(int *)(DAT_004495b4 + 0x10) <= local_31) {
            FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                         local_31);
          }
          pcVar11 = s_<C_1>_s_00444390;
        }
        else if (cVar7 == '\x03') {
          if (local_31 < *(int *)(DAT_004495b4 + 0x10)) {
            pcVar11 = s_<C_5>_s_0044423c;
          }
          else {
            FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                         local_31);
            pcVar11 = s_<C_5>_s_0044423c;
          }
        }
        else if (local_31 < *(int *)(DAT_004495b4 + 0x10)) {
          pcVar11 = &DAT_00444508;
        }
        else {
          FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                       local_31);
          pcVar11 = &DAT_00444508;
        }
        FUN_004381e5(&DAT_0044bddc,(byte *)pcVar11);
        iVar9 = local_19 / 2 + local_11;
        iVar4 = FUN_0042d140(DAT_00448fb0,4,3);
        uVar5 = (iVar6 - iVar4) / 2 + uVar5;
        if (cVar7 == '\x02') {
          iVar9 = iVar9 + 1;
          uVar5 = uVar5 + 1;
        }
        FUN_0042bb30(DAT_00448fb0,4,&DAT_0044bddc,iVar9,uVar5,local_19,0x84,0);
      }
    }
    local_48 = local_48 + 1;
    if (0x24 < local_48) {
      return;
    }
  } while( true );
}


// ==== FUN_004169d0 @ 004169d0 size=122

void __fastcall FUN_004169d0(int param_1)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  FUN_0042d8c0(DAT_0044b9fc,0);
  iVar1 = 0;
  pcVar2 = (char *)(param_1 + 0x8d0);
  do {
    iVar3 = 0;
    pcVar4 = pcVar2;
    do {
      if (*pcVar4 != '\0') {
        local_10 = iVar3 * 0x20;
        local_c = iVar1 * 0x20;
        local_8 = local_10 + 0x20;
        local_4 = local_c + 0x20;
        FUN_0042ee50(DAT_0044b9fc,DAT_004491c0,&local_10,local_10,local_c,0);
      }
      iVar3 = iVar3 + 1;
      pcVar4 = pcVar4 + 0xf;
    } while (iVar3 < 0x14);
    iVar1 = iVar1 + 1;
    pcVar2 = pcVar2 + 1;
  } while (iVar1 < 0xf);
  return;
}


// ==== FUN_00416a50 @ 00416a50 size=13

void __fastcall FUN_00416a50(undefined4 *param_1)

{
  param_1[1] = 0;
  *param_1 = 0;
  param_1[2] = 0;
  return;
}


// ==== FUN_00416a60 @ 00416a60 size=243

undefined4 __thiscall FUN_00416a60(void *this,int param_1,byte *param_2)

{
  uint *puVar1;
  FILE *pFVar2;
  undefined4 *puVar3;
  char *pcVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  void *local_4;
  
  local_4 = this;
  FUN_00416e30((int *)this);
  pFVar2 = FUN_0042a170(param_1,param_2);
  if (pFVar2 != (FILE *)0x0) {
    puVar1 = (uint *)((int)this + 8);
    FUN_00438791((char *)puVar1,4,1,(int *)pFVar2);
    FUN_00438791((char *)&local_4,4,1,(int *)pFVar2);
    puVar3 = FUN_00429480(&DAT_00449350,*puVar1 * 0xe,s_E__WORK_VSS_APP_BBB_menu_cpp_00444528,0xb7f)
    ;
    *(undefined4 **)this = puVar3;
    if (puVar3 != (undefined4 *)0x0) {
      pcVar4 = (char *)FUN_00429480(&DAT_00449350,(uint)local_4,
                                    s_E__WORK_VSS_APP_BBB_menu_cpp_00444528,0xb80);
      *(char **)((int)this + 4) = pcVar4;
      if (pcVar4 != (char *)0x0) {
        FUN_00438791(pcVar4,(uint)local_4,1,(int *)pFVar2);
                    /* WARNING: Load size is inaccurate */
        FUN_00438791(*this,0xe,*puVar1,(int *)pFVar2);
        FUN_004388a8(pFVar2);
        iVar6 = 0;
        if (0 < (int)*puVar1) {
          iVar7 = 0;
          do {
                    /* WARNING: Load size is inaccurate */
            piVar5 = (int *)(*this + iVar7);
            iVar7 = iVar7 + 0xe;
            iVar6 = iVar6 + 1;
            *piVar5 = *piVar5 + *(int *)((int)this + 4);
          } while (iVar6 < (int)*puVar1);
        }
        FUN_00416b60((int *)this);
        return 1;
      }
    }
  }
  return 0;
}


// ==== FUN_00416b60 @ 00416b60 size=152

void __fastcall FUN_00416b60(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  longlong lVar6;
  
  iVar3 = 0;
  iVar4 = 0x1e0;
  if (0 < param_1[2]) {
    iVar5 = 0;
    do {
      *(undefined4 *)(iVar5 + 6 + *param_1) = 0x140;
      *(int *)(iVar5 + 10 + *param_1) = iVar4;
      *(undefined1 *)(iVar5 + 5 + *param_1) = 0;
      iVar1 = *(int *)(*DAT_004495c0 + 0x1e8);
      iVar2 = FUN_0042d140(DAT_00448fb0,(uint)*(byte *)(iVar5 + 4 + *param_1),3);
      iVar5 = iVar5 + 0xe;
      iVar4 = iVar4 + iVar2 + iVar1;
      iVar3 = iVar3 + 1;
    } while (iVar3 < param_1[2]);
  }
  lVar6 = FUN_0042b660(DAT_0044ba00);
  *(longlong *)(param_1 + 4) = lVar6;
  FUN_00412290(DAT_004495a0,0,0,0x280,0x1e0);
  return;
}


// ==== FUN_00416c00 @ 00416c00 size=462

bool __fastcall FUN_00416c00(int *param_1)

{
  int iVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  undefined1 uVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  bool bVar10;
  longlong lVar11;
  int local_8;
  
  if (*(int *)(*param_1 + -4 + param_1[2] * 0xe) < 0) {
    return false;
  }
  lVar11 = FUN_0042b660(DAT_0044ba00);
  uVar3 = (uint)((uint)lVar11 < (uint)param_1[4]);
  uVar4 = (int)((ulonglong)lVar11 >> 0x20) - param_1[5];
  bVar10 = (int)(uVar4 - uVar3) < 0;
  if ((uVar4 == uVar3 || bVar10) && ((bVar10 || ((uint)lVar11 - param_1[4] < 250000)))) {
    return true;
  }
  *(longlong *)(param_1 + 4) = lVar11;
  local_8 = 0;
  if (0 < param_1[2]) {
    iVar9 = 0;
    do {
      puVar6 = (undefined4 *)(*param_1 + iVar9);
      if (*(char *)((int)puVar6 + 5) != '\0') {
        iVar7 = FUN_0042bad0(DAT_00448fb0,(uint)*(byte *)(puVar6 + 1),(byte *)*puVar6);
        iVar1 = iVar9 + *param_1;
        iVar8 = FUN_0042d140(DAT_00448fb0,(uint)*(byte *)(iVar9 + 4 + *param_1),3);
        FUN_00412290(DAT_004495a0,*(int *)(iVar1 + 6) - iVar7 / 2,*(uint *)(iVar1 + 10),iVar7,iVar8)
        ;
      }
      *(int *)(iVar9 + 10 + *param_1) =
           *(int *)(iVar9 + 10 + *param_1) - *(int *)(*DAT_004495c0 + 0x1ec);
      iVar1 = *param_1;
      cVar2 = *(char *)(iVar9 + 5 + iVar1);
      iVar7 = *(int *)(iVar9 + 10 + iVar1);
      iVar8 = FUN_0042d140(DAT_00448fb0,(uint)*(byte *)(iVar9 + iVar1 + 4),3);
      if ((iVar7 < 0x1e0 - iVar8) && (-1 < iVar7)) {
        uVar5 = 1;
      }
      else {
        uVar5 = 0;
      }
      *(undefined1 *)(iVar9 + iVar1 + 5) = uVar5;
      puVar6 = (undefined4 *)(iVar9 + *param_1);
      if ((*(char *)(iVar9 + 5 + *param_1) != '\0') || (cVar2 != '\0')) {
        iVar7 = FUN_0042bad0(DAT_00448fb0,(uint)*(byte *)(puVar6 + 1),(byte *)*puVar6);
        iVar1 = iVar9 + *param_1;
        iVar8 = FUN_0042d140(DAT_00448fb0,(uint)*(byte *)(iVar9 + 4 + *param_1),3);
        FUN_00412290(DAT_004495a0,*(int *)(iVar1 + 6) - iVar7 / 2,*(uint *)(iVar1 + 10),iVar7,iVar8)
        ;
      }
      local_8 = local_8 + 1;
      iVar9 = iVar9 + 0xe;
    } while (local_8 < param_1[2]);
  }
  return -1 < *(int *)(*param_1 + -4 + param_1[2] * 0xe);
}


// ==== FUN_00416dd0 @ 00416dd0 size=82

void __fastcall FUN_00416dd0(int *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  if (0 < param_1[2]) {
    iVar3 = 0;
    do {
      puVar1 = (undefined4 *)(*param_1 + iVar3);
      if (*(char *)((int)puVar1 + 5) != '\0') {
        FUN_0042bb30(DAT_00448fb0,(uint)*(byte *)(puVar1 + 1),(byte *)*puVar1,
                     *(int *)((int)puVar1 + 6),*(uint *)((int)puVar1 + 10),0x280,0x90,0);
      }
      iVar2 = iVar2 + 1;
      iVar3 = iVar3 + 0xe;
    } while (iVar2 < param_1[2]);
  }
  return;
}


// ==== FUN_00416e30 @ 00416e30 size=67

void __fastcall FUN_00416e30(int *param_1)

{
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350,*param_1,s_E__WORK_VSS_APP_BBB_menu_cpp_00444528,0xbed);
  }
  if (param_1[1] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[1],s_E__WORK_VSS_APP_BBB_menu_cpp_00444528,0xbef);
  }
  param_1[2] = 0;
  return;
}


// ==== FUN_00416e80 @ 00416e80 size=74

undefined4 * __thiscall FUN_00416e80(void *this,ushort param_1)

{
  undefined4 *puVar1;
  int iVar2;
  
  FUN_00423ec0(this,param_1);
  *(undefined ***)this = &PTR_FUN_004421d8;
  puVar1 = (undefined4 *)((int)this + 0x14);
  for (iVar2 = 0x20; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar1 = 1000;
    puVar1 = puVar1 + 1;
  }
  puVar1 = (undefined4 *)((int)this + 0xcc);
  iVar2 = 0xc;
  do {
    puVar1[-0xd] = 0x41055555;
    *puVar1 = 0;
    puVar1[0xd] = 0;
    puVar1 = puVar1 + 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return (undefined4 *)this;
}


// ==== FUN_00416fa0 @ 00416fa0 size=436

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_00416fa0(int param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  float *pfVar6;
  int iVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  int local_8;
  int *local_4;
  
  if (DAT_0044920c == 2) {
    puVar8 = (undefined4 *)(param_1 + 0xfc);
    puVar9 = (undefined4 *)(param_1 + 200);
    for (iVar4 = 0xd; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar9 = *puVar8;
      puVar8 = puVar8 + 1;
      puVar9 = puVar9 + 1;
    }
    puVar8 = (undefined4 *)(param_1 + 0xfc);
    for (iVar4 = 0xd; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar8 = 0;
      puVar8 = puVar8 + 1;
    }
  }
  else {
    iVar4 = 0xc;
    piVar3 = (int *)(param_1 + 0x100);
    do {
      iVar2 = *(int *)(*(int *)(param_1 + 4) + 8);
      iVar1 = *(int *)(*(int *)(param_1 + 4) + 4);
      iVar4 = iVar4 + -1;
      piVar3[-0xd] = (iVar1 * piVar3[-0xd] + iVar2 * *piVar3) / (iVar1 + iVar2);
      *piVar3 = 0;
      piVar3 = piVar3 + 1;
    } while (iVar4 != 0);
  }
  local_4 = (int *)(param_1 + 0xcc);
  local_8 = 0;
  iVar4 = 1;
  do {
    if ((&DAT_004491cc)[iVar4] == '\0') {
      *(undefined4 *)(iVar4 * 4 + 0x44be5c) = 0;
    }
    else {
      iVar1 = 0;
      iVar7 = 0;
      iVar5 = 1;
      iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + iVar4 * 4);
      piVar3 = (int *)(iVar2 + 300);
      do {
        if (((&DAT_004491cc)[iVar5] != '\0') && (iVar4 != iVar5)) {
          iVar1 = iVar1 + *piVar3;
          iVar7 = iVar7 + 1;
        }
        iVar5 = iVar5 + 1;
        piVar3 = piVar3 + 1;
      } while (iVar5 < 0xd);
      iVar5 = *(int *)(param_1 + 4);
      iVar2 = (iVar1 / iVar7) * *(int *)(iVar5 + 0x24) +
              *(int *)(iVar5 + 0x20) * *(int *)(iVar2 + 0x204) +
              *(int *)(iVar5 + 0x10) * *(int *)(iVar2 + 0x20c) +
              *(int *)(iVar5 + 0x14) * *(int *)(iVar2 + 0x208) +
              *(int *)(iVar5 + 0x1c) * *(int *)(iVar2 + 0x200) +
              *(int *)(iVar5 + 0x18) * *(int *)(iVar2 + 0x1fc) + *(int *)(iVar5 + 0xc) * *local_4;
      *(int *)(iVar4 * 4 + 0x44be5c) = iVar2;
      if (iVar2 < 0) {
        *(undefined4 *)(iVar4 * 4 + 0x44be5c) = 0;
      }
      local_8 = local_8 + *(int *)(iVar4 * 4 + 0x44be5c);
    }
    iVar4 = iVar4 + 1;
    local_4 = local_4 + 1;
  } while (iVar4 < 0xd);
  if (local_8 != 0) {
    piVar3 = &DAT_0044be60;
    pfVar6 = (float *)(param_1 + 0x98);
    do {
      iVar4 = *piVar3;
      piVar3 = piVar3 + 1;
      *pfVar6 = ((float)iVar4 * _DAT_00442204) / (float)local_8;
      pfVar6 = pfVar6 + 1;
    } while ((int)piVar3 < 0x44be8d);
    return;
  }
  puVar8 = (undefined4 *)(param_1 + 0x98);
  for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar8 = 0x41055555;
    puVar8 = puVar8 + 1;
  }
  return;
}


// ==== FUN_00417160 @ 00417160 size=34

void __thiscall FUN_00417160(void *this,int param_1,uint param_2)

{
  *(int *)((int)this + (param_2 & 0xffff) * 4 + 0xfc) =
       *(int *)((int)this + (param_2 & 0xffff) * 4 + 0xfc) + param_1;
  return;
}


// ==== FUN_00417190 @ 00417190 size=136

int FUN_00417190(uint param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  longlong lVar5;
  
  iVar1 = *(int *)(*DAT_004495c0 + 0x4d4);
  iVar2 = *(int *)(*DAT_004495c0 + 0x4d8);
  iVar3 = *(int *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4) + 4);
  uVar4 = FUN_004378e0(DAT_004495ac,0x65);
  lVar5 = __ftol();
  return uVar4 * iVar2 + (int)lVar5 + (uint)*(byte *)(iVar3 + 0x550) * iVar1 * 0x14;
}


// ==== FUN_00417220 @ 00417220 size=1154

undefined4 * __thiscall FUN_00417220(void *this,ushort param_1,short param_2,short param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined4 *puVar12;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_00441108;
  local_c = ExceptionList;
  ExceptionList = &local_c;
  FUN_00424920(this,param_1,param_2,param_3);
  *(undefined ***)this = &PTR_LAB_00442208;
  puVar12 = (undefined4 *)((int)this + 0x128);
  for (iVar11 = 0xd; iVar11 != 0; iVar11 = iVar11 + -1) {
    *puVar12 = 0;
    puVar12 = puVar12 + 1;
  }
  puVar12 = (undefined4 *)((int)this + 0x15c);
  for (iVar11 = 0xd; iVar11 != 0; iVar11 = iVar11 + -1) {
    *puVar12 = 0;
    puVar12 = puVar12 + 1;
  }
  puVar12 = (undefined4 *)((int)this + 400);
  for (iVar11 = 0xd; iVar11 != 0; iVar11 = iVar11 + -1) {
    *puVar12 = 0;
    puVar12 = puVar12 + 1;
  }
  *(undefined4 *)((int)this + 0x1e0) = 0;
  local_4 = 0;
  *(undefined4 *)((int)this + 0x1e4) = 0;
  *(undefined4 *)((int)this + 0x1e8) = 0;
  *(undefined4 *)((int)this + 0x1ec) = 0;
  *(undefined4 *)((int)this + 0x1c4) = 0;
  *(undefined4 *)((int)this + 0x1c8) = 0;
  *(undefined4 *)((int)this + 0x1cc) = 0;
  *(undefined1 *)((int)this + 0x1d0) = 0;
  *(undefined4 *)((int)this + 0x1d1) = 0;
  *(undefined4 *)((int)this + 0x1d5) = 0;
  *(undefined4 *)((int)this + 0x1d9) = 0;
  *(undefined1 *)((int)this + 0x1dd) = 0;
  *(undefined4 *)((int)this + 500) = 0;
  *(undefined4 *)((int)this + 0x220) = 0;
  *(undefined4 *)((int)this + 0x21c) = 0xc;
  *(undefined4 *)((int)this + 0x218) = 0;
  *(undefined4 *)((int)this + 0x224) = 0;
  *(undefined4 *)((int)this + 0x1f8) = 0;
  *(undefined2 *)((int)this + 0x254) = 0;
  *(undefined2 *)((int)this + 0x256) = 0;
  *(undefined2 *)((int)this + 600) = 0;
  *(undefined1 *)((int)this + 0x25a) = 0;
  iVar11 = FUN_00437960(DAT_004495ac,850000,950000);
  *(int *)((int)this + 0x1fc) = iVar11;
  iVar11 = FUN_00437960(DAT_004495ac,850000,950000);
  *(int *)((int)this + 0x200) = iVar11;
  iVar11 = FUN_00437960(DAT_004495ac,850000,950000);
  *(int *)((int)this + 0x204) = iVar11;
  *(undefined4 *)((int)this + 0x228) = 0;
  *(undefined4 *)((int)this + 0x22c) = 0;
  *(undefined4 *)((int)this + 0x230) = 0;
  *(undefined4 *)((int)this + 0x234) = 0;
  *(undefined4 *)((int)this + 0x238) = 0;
  *(undefined4 *)((int)this + 0x23c) = 0;
  *(undefined4 *)((int)this + 0x240) = 0;
  *(undefined4 *)((int)this + 0x244) = 0;
  *(undefined4 *)((int)this + 0x248) = 0;
  *(undefined4 *)((int)this + 0x24c) = 0;
  *(undefined4 *)((int)this + 0x250) = 0;
  *(undefined4 *)((int)this + 0x260) = 0;
  uVar8 = FUN_004378e0(DAT_004495ac,0x10);
  FUN_00424190(this,0,uVar8);
  puVar12 = (undefined4 *)((int)this + 0xa8);
  for (iVar11 = 0x20; iVar11 != 0; iVar11 = iVar11 + -1) {
    *puVar12 = 1000;
    puVar12 = puVar12 + 1;
  }
  iVar11 = *(int *)((int)this + 4);
  iVar10 = *DAT_004495c0;
  iVar9 = *(int *)(iVar10 + 0x644);
  iVar1 = *(int *)(iVar10 + 0x648);
  iVar2 = *(int *)(iVar10 + 0x640);
  iVar3 = *(int *)(iVar10 + 0x658);
  iVar4 = *(int *)(iVar10 + 0x64c);
  iVar5 = *(int *)(iVar10 + 0x650);
  iVar6 = *(int *)(iVar10 + 0x654);
  iVar7 = *(int *)(iVar10 + 0x65c);
  iVar10 = *(int *)(iVar10 + 0x660);
  uVar8 = FUN_004378e0(DAT_004495ac,0xf4241);
  iVar9 = ((uint)*(byte *)(iVar11 + 0x550) * iVar7 + (uint)*(byte *)(iVar11 + 0x54b) * iVar3 +
           (uint)*(byte *)(iVar11 + 0x54c) * iVar6 + (uint)*(byte *)(iVar11 + 0x54d) * iVar5 +
           (uint)*(byte *)(iVar11 + 0x54e) * iVar4 + (uint)*(byte *)(iVar11 + 0x549) * iVar1 +
           (uint)*(byte *)(iVar11 + 0x54f) * iVar9 + (uint)*(byte *)(iVar11 + 0x54a) * iVar2) *
          200000 + uVar8 * iVar10;
  *(int *)((int)this + 0x210) = iVar9;
  iVar11 = *DAT_004495c0;
  iVar10 = *(int *)((int)this + 4);
  *(int *)((int)this + 0x210) =
       iVar9 / (*(int *)(iVar11 + 0x660) + *(int *)(iVar11 + 0x65c) + *(int *)(iVar11 + 0x658) +
                *(int *)(iVar11 + 0x654) + *(int *)(iVar11 + 0x650) + *(int *)(iVar11 + 0x64c) +
                *(int *)(iVar11 + 0x648) + *(int *)(iVar11 + 0x644) + *(int *)(iVar11 + 0x640));
  iVar11 = *DAT_004495c0;
  iVar9 = *(int *)(iVar11 + 0x668);
  iVar1 = *(int *)(iVar11 + 0x66c);
  iVar2 = *(int *)(iVar11 + 0x664);
  iVar3 = *(int *)(iVar11 + 0x67c);
  iVar4 = *(int *)(iVar11 + 0x670);
  iVar5 = *(int *)(iVar11 + 0x674);
  iVar6 = *(int *)(iVar11 + 0x678);
  iVar7 = *(int *)(iVar11 + 0x680);
  iVar11 = *(int *)(iVar11 + 0x684);
  uVar8 = FUN_004378e0(DAT_004495ac,0xf4241);
  iVar10 = ((uint)*(byte *)(iVar10 + 0x550) * iVar7 + (uint)*(byte *)(iVar10 + 0x54b) * iVar3 +
            (uint)*(byte *)(iVar10 + 0x54c) * iVar6 + (uint)*(byte *)(iVar10 + 0x54d) * iVar5 +
            (uint)*(byte *)(iVar10 + 0x54e) * iVar4 + (uint)*(byte *)(iVar10 + 0x549) * iVar1 +
            (uint)*(byte *)(iVar10 + 0x54f) * iVar9 + (uint)*(byte *)(iVar10 + 0x54a) * iVar2) *
           200000 + uVar8 * iVar11;
  *(int *)((int)this + 0x214) = iVar10;
  iVar11 = *DAT_004495c0;
  iVar10 = iVar10 / (*(int *)(iVar11 + 0x684) + *(int *)(iVar11 + 0x680) + *(int *)(iVar11 + 0x67c)
                     + *(int *)(iVar11 + 0x678) + *(int *)(iVar11 + 0x674) +
                     *(int *)(iVar11 + 0x670) + *(int *)(iVar11 + 0x66c) + *(int *)(iVar11 + 0x668)
                    + *(int *)(iVar11 + 0x664));
  *(undefined4 *)((int)this + 0x208) = *(undefined4 *)((int)this + 0x210);
  *(int *)((int)this + 0x214) = iVar10;
  *(int *)((int)this + 0x20c) = iVar10;
  ExceptionList = local_c;
  return (undefined4 *)this;
}


// ==== FUN_004194c0 @ 004194c0 size=853

uint __fastcall FUN_004194c0(int param_1)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  undefined2 uVar5;
  uint uVar6;
  int iVar7;
  short sVar8;
  bool bVar9;
  
  uVar6 = 0;
  switch(*(undefined2 *)(param_1 + 0xe)) {
  case 10:
    if (*(short *)(param_1 + 0x58) != *(short *)(param_1 + 0x5c)) {
      return 2;
    }
    if (*(short *)(param_1 + 0x5a) != *(short *)(param_1 + 0x5e)) {
      return 2;
    }
    return 4;
  case 0xb:
    iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x254) * 4);
    cVar1 = *(char *)(param_1 + 0x25a);
    if (((cVar1 == '\x11') || (cVar1 == '\x14')) || (iVar7 = 2, cVar1 == '\x13')) {
      iVar7 = 1;
    }
    sVar8 = *(short *)(iVar3 + 0x58);
    uVar6 = (int)*(short *)(param_1 + 0x58) - (int)sVar8;
    uVar4 = (int)uVar6 >> 0x1f;
    if (((int)((uVar6 ^ uVar4) - uVar4) < 2) &&
       (uVar6 = (int)*(short *)(param_1 + 0x5a) - (int)*(short *)(iVar3 + 0x5a),
       uVar4 = (int)uVar6 >> 0x1f, (int)((uVar6 ^ uVar4) - uVar4) <= iVar7)) {
      if ((*(byte *)(param_1 + 0x48) & 1) != 0) {
        return 0;
      }
      if ((*(byte *)(iVar3 + 0x48) & 1) != 0) {
        return 0;
      }
      bVar9 = *(short *)(iVar3 + 0xe) == 0;
      goto LAB_0041970f;
    }
    break;
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x18:
  case 0x19:
  case 0x1a:
  case 0x20:
  case 0x25:
  case 0x27:
  case 0x29:
  case 0x2b:
  case 0x2d:
  case 0x2f:
  case 0x31:
  case 0x33:
  case 0x35:
    goto switchD_004194e2_caseD_c;
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
    iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x254) * 4);
    sVar8 = *(short *)(iVar3 + 0x58);
    uVar6 = (int)*(short *)(param_1 + 0x58) - (int)sVar8;
    uVar4 = (int)uVar6 >> 0x1f;
    if ((1 < (int)((uVar6 ^ uVar4) - uVar4)) ||
       (uVar6 = (int)*(short *)(param_1 + 0x5a) - (int)*(short *)(iVar3 + 0x5a),
       uVar4 = (int)uVar6 >> 0x1f, 2 < (int)((uVar6 ^ uVar4) - uVar4))) {
      uVar5 = (undefined2)(uVar4 >> 0x10);
      if ((*(short *)(param_1 + 0x5c) == sVar8) &&
         (*(short *)(param_1 + 0x5e) == *(short *)(iVar3 + 0x5a))) {
        return 2;
      }
      goto LAB_00419647;
    }
    goto LAB_0041970b;
  case 0x1f:
  case 0x24:
  case 0x26:
  case 0x28:
  case 0x2a:
  case 0x2c:
  case 0x2e:
  case 0x34:
    if (*(short *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x254) * 4)
                  + 0x44) != 0) {
      return 4;
    }
    FUN_00419cf0(param_1);
    if (*(short *)(param_1 + 0x58) != *(short *)(param_1 + 0x5c)) {
      return 2;
    }
    bVar9 = *(short *)(param_1 + 0x5a) == *(short *)(param_1 + 0x5e);
    goto LAB_00419705;
  case 0x21:
  case 0x22:
    iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x254) * 4);
    sVar8 = *(short *)(iVar3 + 0x44);
    if ((sVar8 != 0) && (sVar8 != *(short *)(param_1 + 10))) {
      return 4;
    }
    if ((*(byte *)(iVar3 + 0x12) & 4) == 0) {
      FUN_00419cf0(param_1);
    }
    if (*(short *)(param_1 + 0x58) != *(short *)(param_1 + 0x5c)) {
      return 2;
    }
    bVar9 = *(short *)(param_1 + 0x5a) == *(short *)(param_1 + 0x5e);
LAB_00419705:
    if (!bVar9) {
      return 2;
    }
LAB_0041970b:
    bVar9 = (*(byte *)(param_1 + 0x48) & 1) == 0;
LAB_0041970f:
    if (!bVar9) {
      return 0;
    }
    return 1;
  case 0x23:
    iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x254) * 4);
    sVar8 = *(short *)(iVar3 + 0x58);
    uVar6 = (int)*(short *)(param_1 + 0x58) - (int)sVar8;
    uVar4 = (int)uVar6 >> 0x1f;
    if (((int)((uVar6 ^ uVar4) - uVar4) < 2) &&
       (uVar6 = (int)*(short *)(param_1 + 0x5a) - (int)*(short *)(iVar3 + 0x5a),
       uVar4 = (int)uVar6 >> 0x1f, (int)((uVar6 ^ uVar4) - uVar4) < 3)) {
      return 4;
    }
    break;
  case 0x30:
  case 0x32:
    piVar2 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x254) * 4);
    if ((short)piVar2[2] == 0x15) {
      iVar3 = (**(code **)(*piVar2 + 0x34))(1);
      if ((((iVar3 != 0) || (iVar3 = (**(code **)(*piVar2 + 0x34))(2), iVar3 != 0)) ||
          (iVar3 = (**(code **)(*piVar2 + 0x34))(3), iVar3 != 0)) ||
         (iVar3 = (**(code **)(*piVar2 + 0x34))(4), iVar3 != 0)) goto LAB_00419787;
    }
    else if (((short)piVar2[2] == 0x33) && (piVar2[0x16] == 0)) goto LAB_00419787;
    uVar6 = 4;
LAB_00419787:
    FUN_00419cf0(param_1);
    if ((*(short *)(param_1 + 0x58) == *(short *)(param_1 + 0x5c)) &&
       (*(short *)(param_1 + 0x5a) == *(short *)(param_1 + 0x5e))) {
      if ((*(byte *)(param_1 + 0x48) & 1) != 0) {
        return uVar6;
      }
      return uVar6 | 1;
    }
    return uVar6 | 2;
  case 0x36:
    FUN_00419cf0(param_1);
    if (*(short *)(param_1 + 0x58) != *(short *)(param_1 + 0x5c)) {
      return 2;
    }
    bVar9 = *(short *)(param_1 + 0x5a) == *(short *)(param_1 + 0x5e);
    goto LAB_004197f1;
  case 0x37:
    if (*(short *)(param_1 + 0x58) != *(short *)(param_1 + 0x5c)) {
      return 2;
    }
    bVar9 = *(short *)(param_1 + 0x5a) == *(short *)(param_1 + 0x5e);
LAB_004197f1:
    if (!bVar9) {
      return 2;
    }
    if ((*(byte *)(param_1 + 0x48) & 1) != 0) {
      return 0;
    }
switchD_004194e2_caseD_c:
    return 1;
  default:
    uVar6 = FUN_00424cc0(param_1);
    return uVar6;
  }
  uVar5 = (undefined2)(uVar4 >> 0x10);
  if ((*(short *)(param_1 + 0x5c) == sVar8) &&
     (*(short *)(param_1 + 0x5e) == *(short *)(iVar3 + 0x5a))) {
    return 2;
  }
LAB_00419647:
  *(short *)(param_1 + 0x5c) = sVar8;
  *(undefined2 *)(param_1 + 0x5e) = *(undefined2 *)(iVar3 + 0x5a);
  FUN_00425540(DAT_004495b8,CONCAT22(uVar5,*(undefined2 *)(param_1 + 10)));
  return 2;
}


// ==== FUN_00419870 @ 00419870 size=110

void __fastcall FUN_00419870(int param_1)

{
  int iVar1;
  undefined4 local_4;
  
  if (*(short *)(param_1 + 10) == (short)DAT_004491dc) {
    iVar1 = *(int *)(*(int *)((int)DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x254) * 4);
    switch(*(undefined2 *)(iVar1 + 0xe)) {
    case 10:
    case 0xb:
    case 0x1b:
    case 0x1d:
    case 0x1f:
    case 0x21:
    case 0x23:
    case 0x24:
    case 0x26:
    case 0x28:
    case 0x2a:
    case 0x2c:
    case 0x2e:
    case 0x30:
    case 0x32:
    case 0x34:
      local_4._3_1_ = (undefined1)((uint)param_1 >> 0x18);
      local_4 = (uint)CONCAT12(local_4._3_1_,
                               CONCAT11(*(undefined1 *)(iVar1 + 0x56),*(undefined1 *)(iVar1 + 0x54))
                              ) << 8;
      FUN_004238a0(DAT_0044958c,*(ushort *)(param_1 + 0x254),(byte *)&local_4,3);
    }
  }
  return;
}


// ==== FUN_00419920 @ 00419920 size=38

void __fastcall FUN_00419920(int *param_1)

{
  undefined4 extraout_EDX;
  
  param_1[0x88] = 0;
  (**(code **)(*param_1 + 0x30))(1);
  (**(code **)(*param_1 + 0x30))(2);
  FUN_00424cf0(param_1,extraout_EDX);
  return;
}


// ==== FUN_00419950 @ 00419950 size=443

void __fastcall FUN_00419950(int param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_10;
  int iStack_c;
  
  iVar2 = (**(code **)(*DAT_00449598 + 0x38))
                    ((int)*(short *)(param_1 + 0x5c),(int)*(short *)(param_1 + 0x5e));
  if (iVar2 != 0) {
    iStack_1c = 0xffff;
    bVar1 = false;
    iStack_24 = 1;
    iStack_20 = -1;
    do {
      iStack_18 = iStack_24 * 8;
      iVar2 = 1;
      iVar10 = 1;
      iVar11 = 0;
      iStack_2c = iStack_20;
      iStack_28 = iStack_20;
      if (0 < iStack_18) {
        do {
          iVar8 = *(short *)(param_1 + 0x5c) + iStack_2c;
          iVar9 = *(short *)(param_1 + 0x5e) + iStack_28;
          if (((((iVar8 < DAT_00449598[0x8005] + -1) && (0 < iVar8)) &&
               (iVar9 < DAT_00449598[0x8006] + -1)) &&
              ((0 < iVar9 && (iVar3 = (**(code **)(*DAT_00449598 + 0x38))(iVar8,iVar9), iVar3 == 0))
              )) && (iVar2 = iVar10,
                    iVar3 = (**(code **)(*DAT_00449598 + 4))
                                      (*(undefined1 *)(*(int *)(param_1 + 4) + 0x4f8),iVar8,iVar9),
                    iVar10 = iVar2, iVar3 != 0)) {
            bVar1 = true;
            uVar4 = iVar9 - *(short *)(param_1 + 0x56);
            uVar6 = (int)uVar4 >> 0x1f;
            uVar5 = iVar8 - *(short *)(param_1 + 0x54);
            uVar7 = (int)uVar5 >> 0x1f;
            iVar3 = ((uVar4 ^ uVar6) - uVar6) + ((uVar5 ^ uVar7) - uVar7);
            if (iVar3 < iStack_1c) {
              iStack_1c = iVar3;
              iStack_10 = iVar8;
              iStack_c = iVar9;
            }
          }
          if ((iStack_24 < iStack_2c + iVar2) ||
             (iVar8 = iVar2, iVar9 = iVar11, iStack_2c + iVar2 < iStack_20)) {
            iVar10 = 0;
            iVar8 = 0;
            iVar9 = iVar2;
          }
          iVar2 = iVar8;
          if ((iStack_24 < iStack_28 + iVar9) || (iVar11 = iVar9, iStack_28 + iVar9 < iStack_20)) {
            iVar11 = 0;
            iVar2 = -iVar9;
            iVar10 = iVar2;
          }
          iStack_2c = iStack_2c + iVar2;
          iStack_28 = iStack_28 + iVar11;
          iStack_18 = iStack_18 + -1;
        } while (iStack_18 != 0);
      }
      iStack_24 = iStack_24 + 1;
      iStack_20 = iStack_20 + -1;
    } while (!bVar1);
    *(undefined2 *)(param_1 + 0x5c) = (undefined2)iStack_10;
    *(undefined2 *)(param_1 + 0x5e) = (undefined2)iStack_c;
  }
  return;
}


// ==== FUN_00419b60 @ 00419b60 size=34

void __fastcall FUN_00419b60(int *param_1)

{
  int iVar1;
  
  FUN_00424400(param_1);
  iVar1 = (**(code **)(*param_1 + 0x40))(0);
  if (iVar1 == 0x3f) {
    (**(code **)(*param_1 + 0x84))();
  }
  return;
}


// ==== FUN_00419b90 @ 00419b90 size=91

undefined4 __thiscall FUN_00419b90(void *this,int param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = FUN_00424450(this,param_1,param_2);
  if (iVar1 != 0) {
    if (param_1 == 2) {
      param_2[1] = *(int *)(*(int *)(DAT_0044b9fc + 0x1480c +
                                    *(int *)(DAT_0044b9fc + 0x15c50) * 0x144) + 4 + *param_2 * 0x14)
                   + (uint)*(ushort *)(param_2 + 8) * 0x200;
    }
    return 1;
  }
  return 0;
}


// ==== FUN_00419c10 @ 00419c10 size=91

void __fastcall FUN_00419c10(int *param_1)

{
  int iVar1;
  
  if (*(short *)((int)param_1 + 0xe) == 0x22) {
    iVar1 = (**(code **)(*param_1 + 0x40))(0);
    if (iVar1 != 0x10) {
      (**(code **)(*param_1 + 0x50))(0,0x10);
      FUN_004210a0(param_1,0x21,0);
      return;
    }
  }
  else if (*(short *)((int)param_1 + 0xe) == 0x37) {
    iVar1 = (**(code **)(*param_1 + 0x40))(0);
    if (iVar1 != 0x14) {
      (**(code **)(*param_1 + 0x50))(0,0x14);
      return;
    }
  }
  else {
    FUN_00424ed0(param_1);
  }
  return;
}


// ==== FUN_00419c70 @ 00419c70 size=115

void __fastcall FUN_00419c70(int *param_1)

{
  short sVar1;
  int iVar2;
  
  sVar1 = *(short *)((int)param_1 + 0xe);
  if ((sVar1 == 0x22) ||
     ((sVar1 == 0x21 &&
      ((*(byte *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4) +
                 0x12) & 4) != 0)))) {
    iVar2 = (**(code **)(*param_1 + 0x40))(0);
    if (iVar2 != 0xf) {
      (**(code **)(*param_1 + 0x50))(0,0xf);
    }
  }
  else {
    if (sVar1 != 0x37) {
      FUN_00424f30(param_1);
      return;
    }
    iVar2 = (**(code **)(*param_1 + 0x40))(0);
    if (iVar2 != 0x14) {
      (**(code **)(*param_1 + 0x50))(0,0x14);
      return;
    }
  }
  return;
}


// ==== FUN_00419cf0 @ 00419cf0 size=313

void __fastcall FUN_00419cf0(int param_1)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  local_c = 0x7fffffff;
  local_10 = 0;
  piVar1 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x254) * 4);
  local_8 = (int)(short)piVar1[0x10];
  local_4 = (int)*(short *)((int)piVar1 + 0x42);
  if (0 < *(int *)(piVar1[1] + 0x538)) {
    do {
      if (((short)piVar1[2] != 0x15) ||
         (iVar2 = (**(code **)(*piVar1 + 0x34))(local_10 + 1), iVar2 != 0)) {
        iVar8 = (int)*(short *)(piVar1[1] + 0x53e + local_10 * 4) +
                (int)*(short *)((int)piVar1 + 0x42);
        iVar7 = (int)*(short *)(piVar1[1] + 0x53c + local_10 * 4) + (int)(short)piVar1[0x10];
        iVar2 = (**(code **)(*DAT_00449598 + 4))(0,iVar7,iVar8);
        if ((((iVar2 != 0) && (iVar2 = (**(code **)*DAT_00449598)(0,iVar7,iVar8), iVar2 == 0)) ||
            ((*(short *)(param_1 + 0x58) == iVar7 && (*(short *)(param_1 + 0x5a) == iVar8)))) &&
           (uVar3 = *(short *)(param_1 + 0x5a) - iVar8, uVar5 = (int)uVar3 >> 0x1f,
           uVar4 = *(short *)(param_1 + 0x58) - iVar7, uVar6 = (int)uVar4 >> 0x1f,
           iVar2 = ((uVar3 ^ uVar5) - uVar5) + ((uVar4 ^ uVar6) - uVar6), iVar2 < local_c)) {
          local_c = iVar2;
          local_8 = iVar7;
          local_4 = iVar8;
        }
      }
      local_10 = local_10 + 1;
    } while (local_10 < *(int *)(piVar1[1] + 0x538));
  }
  if ((*(short *)(param_1 + 0x5c) != local_8) || (*(short *)(param_1 + 0x5e) != local_4)) {
    *(short *)(param_1 + 0x5c) = (short)local_8;
    *(short *)(param_1 + 0x5e) = (short)local_4;
    FUN_00425540(DAT_004495b8,CONCAT22((short)((uint)local_8 >> 0x10),*(undefined2 *)(param_1 + 10))
                );
  }
  return;
}


// ==== FUN_00419e30 @ 00419e30 size=55

void __thiscall FUN_00419e30(void *this,int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)this + 0x1fc) + param_1;
  *(int *)((int)this + 0x1fc) = iVar1;
  if (iVar1 < 0) {
    *(undefined4 *)((int)this + 0x1fc) = 0;
    return;
  }
  if (1000000 < iVar1) {
    *(undefined4 *)((int)this + 0x1fc) = 1000000;
  }
  return;
}


// ==== FUN_00419e70 @ 00419e70 size=55

void __thiscall FUN_00419e70(void *this,int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)this + 0x200) + param_1;
  *(int *)((int)this + 0x200) = iVar1;
  if (iVar1 < 0) {
    *(undefined4 *)((int)this + 0x200) = 0;
    return;
  }
  if (1000000 < iVar1) {
    *(undefined4 *)((int)this + 0x200) = 1000000;
  }
  return;
}


// ==== FUN_00419eb0 @ 00419eb0 size=55

void __thiscall FUN_00419eb0(void *this,int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)this + 0x204) + param_1;
  *(int *)((int)this + 0x204) = iVar1;
  if (iVar1 < 0) {
    *(undefined4 *)((int)this + 0x204) = 0;
    return;
  }
  if (1000000 < iVar1) {
    *(undefined4 *)((int)this + 0x204) = 1000000;
  }
  return;
}


// ==== FUN_00419ef0 @ 00419ef0 size=55

void __thiscall FUN_00419ef0(void *this,int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)this + 0x208) + param_1;
  *(int *)((int)this + 0x208) = iVar1;
  if (iVar1 < 0) {
    *(undefined4 *)((int)this + 0x208) = 0;
    return;
  }
  if (1000000 < iVar1) {
    *(undefined4 *)((int)this + 0x208) = 1000000;
  }
  return;
}


// ==== FUN_00419f30 @ 00419f30 size=55

void __thiscall FUN_00419f30(void *this,int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)this + 0x20c) + param_1;
  *(int *)((int)this + 0x20c) = iVar1;
  if (iVar1 < 0) {
    *(undefined4 *)((int)this + 0x20c) = 0;
    return;
  }
  if (1000000 < iVar1) {
    *(undefined4 *)((int)this + 0x20c) = 1000000;
  }
  return;
}


// ==== FUN_00419f70 @ 00419f70 size=287

int __thiscall FUN_00419f70(void *this,int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = *(int *)((int)this + param_2 * 4 + 0x128);
  iVar3 = param_1 + iVar1;
  *(int *)((int)this + param_2 * 4 + 0x128) = iVar3;
  if ((iVar3 < param_3) || (param_3 = param_4, param_4 < iVar3)) {
    *(int *)((int)this + param_2 * 4 + 0x128) = param_3;
  }
  iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + param_2 * 4);
  *(undefined4 *)(iVar3 + 0x128 + (uint)*(ushort *)((int)this + 10) * 4) =
       *(undefined4 *)((int)this + param_2 * 4 + 0x128);
  iVar2 = *(int *)((int)this + param_2 * 4 + 0x128);
  if (iVar1 < 800000) {
    if (799999 < iVar2) {
      *(undefined4 *)((int)this + 500) = 0;
      *(undefined4 *)(iVar3 + 500) = 0;
      FUN_004011c0(DAT_004495bc,*(ushort *)((int)this + 10),(ushort)param_2);
    }
  }
  else if (iVar2 < 800000) {
    *(int *)((int)this + param_2 * 4 + 0x15c) =
         *(int *)((int)this + param_2 * 4 + 0x15c) + *(int *)(*DAT_004495c0 + 0x4bc);
    *(undefined4 *)((int)this + 500) = 0;
    *(undefined4 *)(iVar3 + 500) = 0;
    FUN_0041fdd0(1,*(short *)((int)this + 10));
    FUN_0041fdd0(1,(ushort)param_2);
    return *(int *)((int)this + param_2 * 4 + 0x128) - iVar1;
  }
  if ((199999 < iVar1) && (*(int *)((int)this + param_2 * 4 + 0x128) < 200000)) {
    *(int *)((int)this + param_2 * 4 + 0x15c) =
         *(int *)((int)this + param_2 * 4 + 0x15c) + *(int *)(*DAT_004495c0 + 0x4bc);
  }
  return *(int *)((int)this + param_2 * 4 + 0x128) - iVar1;
}


// ==== FUN_0041a090 @ 0041a090 size=294

void __thiscall FUN_0041a090(void *this,int param_1)

{
  void *this_00;
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = (uint)*(ushort *)((int)this + 0x254);
  this_00 = *(void **)(*(int *)(DAT_0044958c + 0x40) + uVar1 * 4);
  if (param_1 == 0) {
    iVar3 = *(int *)((int)this + uVar1 * 4 + 0x128);
    if (iVar3 < 200000) {
      iVar2 = *(int *)((int)this + 0x234);
      iVar4 = 199999;
      iVar3 = 0;
      goto LAB_0041a108;
    }
    if (iVar3 < 800000) {
      iVar2 = *(int *)((int)this + 0x234);
      iVar4 = 799999;
      iVar3 = 200000;
      goto LAB_0041a108;
    }
    iVar3 = 800000;
  }
  else {
    iVar3 = 0;
  }
  iVar4 = 1000000;
  iVar2 = *(int *)((int)this + 0x234);
LAB_0041a108:
  iVar3 = FUN_00419f70(this,iVar2,uVar1,iVar3,iVar4);
  iVar3 = *(int *)((int)this + 0x230) + iVar3;
  *(int *)((int)this + 0x230) = iVar3;
  *(int *)((int)this_00 + 0x230) = iVar3;
  FUN_00419e30(this,*(int *)((int)this + 0x238));
  FUN_00419e70(this,*(int *)((int)this + 0x23c));
  FUN_00419eb0(this,*(int *)((int)this + 0x240));
  FUN_00419ef0(this,*(int *)((int)this + 0x244));
  FUN_00419f30(this,*(int *)((int)this + 0x248));
  FUN_00419e30(this_00,*(int *)((int)this_00 + 0x238));
  FUN_00419e70(this_00,*(int *)((int)this_00 + 0x23c));
  FUN_00419eb0(this_00,*(int *)((int)this_00 + 0x240));
  FUN_00419ef0(this_00,*(int *)((int)this_00 + 0x244));
  FUN_00419f30(this_00,*(int *)((int)this_00 + 0x248));
  return;
}


