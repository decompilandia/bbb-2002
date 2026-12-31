// ==== FUN_00415480 @ 00415480 size=2332


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_00415480(void *param_1)

{
  short sVar1;
  short sVar2;
  uint uVar3;
  byte bVar4;
  undefined3 extraout_var;
  int iVar5;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  int iVar6;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  uint uVar7;
  char cVar8;
  int iVar9;
  undefined4 *puVar10;
  uint uVar11;
  undefined4 *puVar12;
  uint uVar13;
  uint local_60;
  int local_58;
  int local_54;
  uint local_50;
  uint local_4c;
  int local_48;
  int local_44;
  undefined1 local_40 [2];
  undefined1 auStack_3e [21];
  int aiStack_29 [4];
  int local_19;
  int local_15;
  uint local_11;
  uint local_d;
  int local_9;
  int local_5;
  
  FUN_0042d8c0(DAT_0044b9fc,DAT_004491c0);
  FUN_0042e430(DAT_0044b9fc,(byte *)s__GRAPH__0044443c);
  FUN_00416770(param_1,*(int *)(*DAT_004495c0 + 0x80));
  FUN_004167d0(param_1);
  iVar6 = *DAT_004495c0;
  bVar4 = FUN_00412350(param_1,(int)*(short *)(iVar6 + 0xf0),(int)*(short *)(iVar6 + 0xf2),
                       (int)*(short *)(iVar6 + 0xf4),(int)*(short *)(iVar6 + 0xf6));
  if (CONCAT31(extraout_var,bVar4) != 0) {
    if (*(int *)(DAT_004495b4 + 0x10) < 0x33) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x32);
    }
    FUN_004381e5(&DAT_0044bcc4,(byte *)s_<C_8>_s_0044428c);
    iVar6 = *DAT_004495c0;
    sVar1 = *(short *)(iVar6 + 0xf4);
    sVar2 = *(short *)(iVar6 + 0xf0);
    iVar5 = FUN_0042d140(DAT_00448fb0,5,3);
    FUN_0042bb30(DAT_00448fb0,5,&DAT_0044bcc4,(int)sVar1 / 2 + (int)sVar2,
                 (*(short *)(iVar6 + 0xf6) - iVar5) / 2 + (int)*(short *)(iVar6 + 0xf2),
                 (int)*(short *)(iVar6 + 0xf4),0x84,0);
  }
  if (*(int *)((int)param_1 + 0x170) == 0) {
    iVar6 = *DAT_004495c0;
    bVar4 = FUN_00412350(param_1,(int)*(short *)(iVar6 + 0xf8),(int)*(short *)(iVar6 + 0xfa),
                         (int)*(short *)(iVar6 + 0x1a0),(int)*(short *)(iVar6 + 0x1a2));
    if (CONCAT31(extraout_var_00,bVar4) != 0) {
      iVar6 = *DAT_004495c0;
      iVar9 = (int)*(short *)(iVar6 + 0xfc) / 2 + (int)*(short *)(iVar6 + 0xf8);
      iVar5 = FUN_0042d140(DAT_00448fb0,4,3);
      uVar11 = (*(short *)(iVar6 + 0xfe) - iVar5) / 2 + (int)*(short *)(iVar6 + 0xfa);
      if (*(int *)(DAT_004495b4 + 0x10) < 0x34) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x33);
      }
      FUN_004381e5(&DAT_0044bcc4,(byte *)s_<C_2>_s_00444364);
      sVar1 = *(short *)(*DAT_004495c0 + 0xfc);
LAB_00415783:
      FUN_0042bb30(DAT_00448fb0,4,&DAT_0044bcc4,iVar9,uVar11,(int)sVar1,0x84,0);
    }
LAB_00415797:
    if (DAT_004491e0 != 0) goto LAB_00415885;
    iVar6 = *DAT_004495c0;
    bVar4 = FUN_00412350(param_1,(int)*(short *)(iVar6 + 0x100),(int)*(short *)(iVar6 + 0x102),
                         (int)*(short *)(iVar6 + 0x1a0),(int)*(short *)(iVar6 + 0x1a2));
    if (CONCAT31(extraout_var_02,bVar4) == 0) goto LAB_00415972;
    iVar6 = *DAT_004495c0;
    iVar9 = (int)*(short *)(iVar6 + 0x104) / 2 + (int)*(short *)(iVar6 + 0x100);
    iVar5 = FUN_0042d140(DAT_00448fb0,4,3);
    uVar11 = (*(short *)(iVar6 + 0x106) - iVar5) / 2 + (int)*(short *)(iVar6 + 0x102);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x36) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x35);
    }
    FUN_004381e5(&DAT_0044bcc4,(byte *)s_<C_2>_s_00444364);
    sVar1 = *(short *)(*DAT_004495c0 + 0x104);
  }
  else {
    if (DAT_004491e0 == 0) {
      iVar6 = *DAT_004495c0;
      bVar4 = FUN_00412350(param_1,(int)*(short *)(iVar6 + 0xf8),(int)*(short *)(iVar6 + 0xfa),
                           (int)*(short *)(iVar6 + 0x1a0),(int)*(short *)(iVar6 + 0x1a2));
      if (CONCAT31(extraout_var_01,bVar4) != 0) {
        iVar6 = *DAT_004495c0;
        iVar9 = (int)*(short *)(*DAT_004495c0 + 0xfc) / 2 + (int)*(short *)(*DAT_004495c0 + 0xf8);
        iVar5 = FUN_0042d140(DAT_00448fb0,4,3);
        uVar11 = (*(short *)(iVar6 + 0xfe) - iVar5) / 2 + (int)*(short *)(iVar6 + 0xfa);
        if (*(int *)(DAT_004495b4 + 0x10) < 0x35) {
          FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x34);
        }
        FUN_004381e5(&DAT_0044bcc4,(byte *)s_<C_2>_s_00444364);
        sVar1 = *(short *)(*DAT_004495c0 + 0xfc);
        goto LAB_00415783;
      }
      goto LAB_00415797;
    }
LAB_00415885:
    iVar6 = *DAT_004495c0;
    bVar4 = FUN_00412350(param_1,(int)*(short *)(iVar6 + 0x100),(int)*(short *)(iVar6 + 0x102),
                         (int)*(short *)(iVar6 + 0x1a0),(int)*(short *)(iVar6 + 0x1a2));
    if (CONCAT31(extraout_var_03,bVar4) == 0) goto LAB_00415972;
    iVar6 = *DAT_004495c0;
    iVar9 = (int)*(short *)(*DAT_004495c0 + 0x104) / 2 + (int)*(short *)(*DAT_004495c0 + 0x100);
    iVar5 = FUN_0042d140(DAT_00448fb0,4,3);
    uVar11 = (*(short *)(iVar6 + 0x106) - iVar5) / 2 + (int)*(short *)(iVar6 + 0x102);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x37) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x36);
    }
    FUN_004381e5(&DAT_0044bcc4,(byte *)s_<C_2>_s_00444364);
    sVar1 = *(short *)(*DAT_004495c0 + 0x104);
  }
  FUN_0042bb30(DAT_00448fb0,4,&DAT_0044bcc4,iVar9,uVar11,(int)sVar1,0x84,0);
LAB_00415972:
  uVar7 = (uint)*(short *)(*DAT_004495c0 + 0x11a);
  uVar11 = (uint)*(short *)(*DAT_004495c0 + 0x118);
  bVar4 = FUN_00412350(param_1,uVar11,uVar7,uVar11,uVar7);
  if (CONCAT31(extraout_var_04,bVar4) != 0) {
    uVar11 = 1;
    iVar6 = *DAT_004495c0;
    sVar1 = *(short *)(iVar6 + 0x118);
    iVar5 = (int)*(short *)(iVar6 + 0x11a);
    uVar7 = (uint)*(short *)(iVar6 + 0x122);
    do {
      if ((((&DAT_004491cc)[uVar11] != '\0') && (DAT_004491da != uVar11)) &&
         (DAT_004491dc._2_2_ != uVar11)) {
        iVar6 = *(int *)(iVar6 + 0x98);
        if ((_DAT_004491e0 & 0xffff) == uVar11) {
          iVar6 = iVar6 + 2;
        }
        else if ((*(uint *)((int)param_1 + 0x16c) == uVar11) &&
                (*(int *)((int)param_1 + 0x174) != 0)) {
          iVar6 = iVar6 + 1;
        }
        FUN_0042f020(DAT_0044b9fc,iVar6,(int)sVar1,iVar5,0x20);
        iVar5 = iVar5 + *(int *)(*DAT_004495c0 + 0x128);
        FUN_004381e5(&DAT_0044bcc4,&DAT_0044450c);
        FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bcc4,(int)*(short *)(*DAT_004495c0 + 0x120),uVar7,
                     (int)*(short *)(*DAT_004495c0 + 0x11c),0x84,0);
        FUN_004381e5(&DAT_0044bcc4,&DAT_00444508);
        FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bcc4,(int)*(short *)(*DAT_004495c0 + 0x124),uVar7,
                     (int)*(short *)(*DAT_004495c0 + 0x11c),0x24,0);
        iVar6 = *DAT_004495c0;
        uVar7 = uVar7 + *(int *)(iVar6 + 0x128);
      }
      uVar11 = uVar11 + 1;
    } while ((int)uVar11 < 0xd);
  }
  local_60 = 1;
  local_58 = 4;
  local_54 = 0x17a;
  do {
    puVar10 = (undefined4 *)(*(int *)(DAT_00449590 + 0x220c) + local_54);
    puVar12 = (undefined4 *)local_40;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar12 = *puVar10;
      puVar10 = puVar10 + 1;
      puVar12 = puVar12 + 1;
    }
    *(undefined2 *)puVar12 = *(undefined2 *)puVar10;
    uVar11 = stack0xffffffc1;
    *(undefined1 *)((int)puVar12 + 2) = *(undefined1 *)((int)puVar10 + 2);
    uVar3 = local_d;
    uVar7 = local_11;
    if (((char)(stack0xffffffc1 >> 8) == '\0') &&
       (bVar4 = FUN_00412350(param_1,local_11,local_d,local_19,local_15),
       CONCAT31(extraout_var_05,bVar4) != 0)) {
      FUN_0042f020(DAT_0044b9fc,*(int *)(*(int *)(*(int *)(DAT_0044958c + 0x44) + local_58) + 0x53c)
                   ,uVar7,uVar3,0x20);
      cVar8 = (char)uVar11;
      if ((cVar8 == '\x01') || (cVar8 == '\x02')) {
        FUN_0042f020(DAT_0044b9fc,aiStack_29[uVar11 & 0xff],uVar7,uVar3,0x20);
      }
      iVar5 = local_5;
      iVar6 = local_9;
      if ((short)_DAT_004491e0 == 0) {
        if ((*(uint *)((int)param_1 + 0x16c) == local_60) &&
           (iVar9 = aiStack_29[1], uVar11 = uVar7, uVar13 = uVar3,
           *(int *)((int)param_1 + 0x174) != 0)) goto LAB_00415c2d;
      }
      else if ((_DAT_004491e0 & 0xffff) == local_60) {
        FUN_0042f020(DAT_0044b9fc,aiStack_29[2],uVar7,uVar3,0x20);
        iVar9 = *(int *)(*DAT_004495c0 + 0x90);
        uVar11 = iVar6 - 0x12;
        uVar13 = iVar5 - 0x12;
LAB_00415c2d:
        FUN_0042f020(DAT_0044b9fc,iVar9,uVar11,uVar13,0x20);
      }
      if (DAT_004491da == local_60) {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x8c),iVar6 + -0x12,iVar5 + -0x12,0x20);
      }
      if (DAT_004491dc._2_2_ == local_60) {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x90),iVar6 + -0x12,iVar5 + -0x12,0x20);
      }
      if ((&DAT_004491cc)[local_60] == '\0') {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x94),uVar7,uVar3,0x20);
      }
    }
    local_54 = local_54 + 0x3f;
    local_58 = local_58 + 4;
    local_60 = local_60 + 1;
    if (0x46d < local_54) {
      iVar6 = FUN_00436cd0(DAT_00449588,&local_50);
      if ((iVar6 != 0) &&
         (bVar4 = FUN_00412350(param_1,local_50,local_4c,local_48 - local_50,local_44 - local_4c),
         CONCAT31(extraout_var_06,bVar4) != 0)) {
        FUN_00436b50(DAT_00449588,0,0xffff,0x80);
      }
      bVar4 = FUN_00412350(param_1,*(uint *)((int)param_1 + 0xa04),*(uint *)((int)param_1 + 0xa08),
                           *(int *)((int)param_1 + 0xa0c),*(int *)((int)param_1 + 0xa10));
      if (CONCAT31(extraout_var_07,bVar4) != 0) {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x68),*(int *)((int)param_1 + 0xa04),
                     *(int *)((int)param_1 + 0xa08),0x21);
      }
      return;
    }
  } while( true );
}


