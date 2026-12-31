// ==== FUN_00415da0 @ 00415da0 size=2509


void __fastcall FUN_00415da0(void *param_1)

{
  char cVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  byte bVar6;
  undefined3 extraout_var;
  int iVar7;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  undefined3 extraout_var_08;
  int iVar8;
  undefined3 extraout_var_09;
  undefined3 extraout_var_10;
  uint uVar9;
  int *piVar10;
  int iVar11;
  uint uVar12;
  char *pcVar13;
  int local_30;
  int local_2c;
  uint local_28;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  uint local_10;
  uint local_c;
  int local_8;
  int local_4;
  
  FUN_0042d8c0(DAT_0044b9fc,DAT_004491c0);
  FUN_0042e430(DAT_0044b9fc,(byte *)s__GRAPH__0044443c);
  FUN_00416770(param_1,*(int *)(*DAT_004495c0 + 0x84));
  FUN_004167d0(param_1);
  iVar8 = *DAT_004495c0;
  bVar6 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0xf0),(int)*(short *)(iVar8 + 0xf2),
                       (int)*(short *)(iVar8 + 0xf4),(int)*(short *)(iVar8 + 0xf6));
  if (CONCAT31(extraout_var,bVar6) != 0) {
    if (*(int *)(DAT_004495b4 + 0x10) < 0x3d) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x3c);
    }
    FUN_004381e5(&DAT_0044ba04,(byte *)s_<C_8>_s_0044428c);
    iVar8 = *DAT_004495c0;
    sVar2 = *(short *)(iVar8 + 0xf4);
    sVar3 = *(short *)(iVar8 + 0xf0);
    iVar7 = FUN_0042d140(DAT_00448fb0,5,3);
    FUN_0042bb30(DAT_00448fb0,5,&DAT_0044ba04,(int)sVar2 / 2 + (int)sVar3,
                 (*(short *)(iVar8 + 0xf6) - iVar7) / 2 + (int)*(short *)(iVar8 + 0xf2),
                 (int)*(short *)(iVar8 + 0xf4),0x84,0);
  }
  if (*(int *)((int)param_1 + 0x8c8) < 0x31) {
    iVar8 = *DAT_004495c0;
    bVar6 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0xf8),(int)*(short *)(iVar8 + 0xfa),
                         (int)*(short *)(iVar8 + 0x1a0),(int)*(short *)(iVar8 + 0x1a2));
    if (CONCAT31(extraout_var_00,bVar6) != 0) {
      iVar8 = *DAT_004495c0;
      sVar2 = *(short *)(iVar8 + 0xfc);
      sVar3 = *(short *)(iVar8 + 0xf8);
      iVar7 = FUN_0042d140(DAT_00448fb0,4,3);
      sVar4 = *(short *)(iVar8 + 0xfe);
      sVar5 = *(short *)(iVar8 + 0xfa);
      if (*(int *)(DAT_004495b4 + 0x10) < 0x3e) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x3d);
      }
      FUN_004381e5(&DAT_0044ba04,(byte *)s_<C_2>_s_00444364);
      FUN_0042bb30(DAT_00448fb0,4,&DAT_0044ba04,(int)sVar2 / 2 + (int)sVar3,
                   (sVar4 - iVar7) / 2 + (int)sVar5,(int)*(short *)(*DAT_004495c0 + 0xfc),0x84,0);
    }
  }
  if (*(int *)((int)param_1 + 0x188) == 2) {
    iVar8 = *DAT_004495c0;
    bVar6 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x100),(int)*(short *)(iVar8 + 0x102),
                         (int)*(short *)(iVar8 + 0x1a0),(int)*(short *)(iVar8 + 0x1a2));
    if (CONCAT31(extraout_var_01,bVar6) == 0) goto LAB_004161a0;
    iVar8 = *DAT_004495c0;
    iVar11 = (int)*(short *)(*DAT_004495c0 + 0x104) / 2 + (int)*(short *)(*DAT_004495c0 + 0x100);
    iVar7 = FUN_0042d140(DAT_00448fb0,4,3);
    uVar9 = (*(short *)(iVar8 + 0x106) - iVar7) / 2 + (int)*(short *)(iVar8 + 0x102);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x40) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x3f);
    }
    FUN_004381e5(&DAT_0044ba04,(byte *)s_<C_2>_s_00444364);
    sVar2 = *(short *)(*DAT_004495c0 + 0x104);
  }
  else {
    iVar8 = *DAT_004495c0;
    bVar6 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x100),(int)*(short *)(iVar8 + 0x102),
                         (int)*(short *)(iVar8 + 0x1a0),(int)*(short *)(iVar8 + 0x1a2));
    if (CONCAT31(extraout_var_02,bVar6) == 0) goto LAB_004161a0;
    iVar8 = *DAT_004495c0;
    iVar11 = (int)*(short *)(iVar8 + 0x104) / 2 + (int)*(short *)(iVar8 + 0x100);
    iVar7 = FUN_0042d140(DAT_00448fb0,4,3);
    uVar9 = (*(short *)(iVar8 + 0x106) - iVar7) / 2 + (int)*(short *)(iVar8 + 0x102);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x41) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x40);
    }
    FUN_004381e5(&DAT_0044ba04,(byte *)s_<C_2>_s_00444364);
    sVar2 = *(short *)(*DAT_004495c0 + 0x104);
  }
  FUN_0042bb30(DAT_00448fb0,4,&DAT_0044ba04,iVar11,uVar9,(int)sVar2,0x84,0);
LAB_004161a0:
  if (DAT_004491e2 == 0) {
    iVar8 = *DAT_004495c0;
    bVar6 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x108),(int)*(short *)(iVar8 + 0x10a),
                         (int)*(short *)(iVar8 + 0x10c),(int)*(short *)(iVar8 + 0x10e));
    if (CONCAT31(extraout_var_05,bVar6) != 0) {
      iVar8 = *DAT_004495c0;
      FUN_0042f020(DAT_0044b9fc,*(int *)(iVar8 + 0x88),(int)*(short *)(iVar8 + 0x108),
                   (int)*(short *)(iVar8 + 0x10a),0);
    }
  }
  else {
    iVar8 = *(int *)(*(int *)(DAT_0044958c + 0x44) + (uint)DAT_004491e2 * 4);
    iVar7 = *DAT_004495c0;
    bVar6 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x108),(int)*(short *)(iVar7 + 0x10a),
                         (int)*(short *)(iVar7 + 0x10c),(int)*(short *)(iVar7 + 0x10e));
    if (CONCAT31(extraout_var_03,bVar6) != 0) {
      FUN_0042f020(DAT_0044b9fc,*(int *)(iVar8 + 0x544),(int)*(short *)(*DAT_004495c0 + 0x108),
                   (int)*(short *)(*DAT_004495c0 + 0x10a),0);
    }
    iVar8 = *DAT_004495c0;
    bVar6 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x110),(int)*(short *)(iVar8 + 0x112),
                         (int)*(short *)(iVar8 + 0x114),(int)*(short *)(iVar8 + 0x116));
    if (CONCAT31(extraout_var_04,bVar6) != 0) {
      iVar8 = *DAT_004495c0;
      sVar2 = *(short *)(iVar8 + 0x114);
      sVar3 = *(short *)(iVar8 + 0x110);
      iVar7 = FUN_0042d140(DAT_00448fb0,5,3);
      sVar4 = *(short *)(iVar8 + 0x116);
      sVar5 = *(short *)(iVar8 + 0x112);
      FUN_004381e5(&DAT_0044ba04,(byte *)s_<C_2>_s_00444364);
      FUN_0042bb30(DAT_00448fb0,5,&DAT_0044ba04,(int)sVar2 / 2 + (int)sVar3,
                   (sVar4 - iVar7) / 2 + (int)sVar5,(int)*(short *)(*DAT_004495c0 + 0x114),0x84,0);
    }
  }
  iVar7 = 0;
  iVar8 = *DAT_004495c0;
  sVar2 = *(short *)(iVar8 + 300);
  uVar9 = (uint)*(short *)(iVar8 + 0x12e);
  if (0 < *(int *)((int)param_1 + 0x188)) {
    piVar10 = (int *)((int)param_1 + 0x19c);
    do {
      iVar11 = *(int *)(*(int *)(DAT_0044958c + 0x44) + *piVar10 * 4);
      bVar6 = FUN_00412350(param_1,(int)sVar2,uVar9,(int)*(short *)(iVar8 + 0x130),
                           (int)*(short *)(iVar8 + 0x132));
      if (CONCAT31(extraout_var_06,bVar6) != 0) {
        FUN_0042f020(DAT_0044b9fc,*(int *)(iVar11 + 0x53c),(int)sVar2,uVar9,0x20);
      }
      piVar10 = piVar10 + 1;
      iVar8 = *DAT_004495c0;
      uVar9 = uVar9 + *(int *)(iVar8 + 0x148);
      iVar7 = iVar7 + 1;
    } while (iVar7 < *(int *)((int)param_1 + 0x188));
  }
  iVar8 = *DAT_004495c0;
  uVar9 = (uint)*(short *)(iVar8 + 0x134);
  uVar12 = (uint)*(short *)(iVar8 + 0x136);
  if (*(int *)((int)param_1 + 0x188) == 2) {
    iVar7 = *(int *)(iVar8 + 0xa0);
  }
  else {
    iVar7 = *(int *)(iVar8 + 0x9c);
  }
  local_2c = 0;
  if (0 < *(int *)((int)param_1 + 0x188)) {
    local_30 = 0;
    do {
      bVar6 = FUN_00412350(param_1,uVar9,uVar12,(int)*(short *)(iVar8 + 0x138),
                           (int)*(short *)(iVar8 + 0x13a));
      if (CONCAT31(extraout_var_07,bVar6) != 0) {
        FUN_0042f020(DAT_0044b9fc,iVar7,uVar9,uVar12,0);
        local_1c = uVar12 + 1;
        local_20 = *(int *)((int)param_1 + (local_30 + *(int *)((int)param_1 + 0x8c8)) * 4 + 0x670)
                   + 1 + uVar9;
        local_18 = *(short *)(*DAT_004495c0 + 0x138) + -1 + uVar9;
        local_14 = *(short *)(*DAT_004495c0 + 0x13a) + -1 + uVar12;
        if (local_20 != local_18) {
          FUN_0042ece0(DAT_0044b9fc,0x16b,&local_20);
        }
      }
      iVar8 = *DAT_004495c0;
      local_30 = local_30 + 0x32;
      uVar12 = uVar12 + *(int *)(iVar8 + 0x148);
      local_2c = local_2c + 1;
    } while (local_2c < *(int *)((int)param_1 + 0x188));
  }
  iVar8 = *DAT_004495c0;
  local_2c = 0;
  sVar2 = *(short *)(iVar8 + 0x13c);
  local_28 = (uint)*(short *)(iVar8 + 0x13e);
  sVar3 = *(short *)(iVar8 + 0x140);
  uVar9 = (uint)*(short *)(iVar8 + 0x142);
  if (0 < *(int *)((int)param_1 + 0x188)) {
    do {
      bVar6 = FUN_00412350(param_1,(int)sVar2,uVar9,(int)*(short *)(iVar8 + 0x144),
                           (int)*(short *)(iVar8 + 0x146));
      if (CONCAT31(extraout_var_08,bVar6) != 0) {
        FUN_004381e5(&DAT_0044ba84,&DAT_0044450c);
        uVar12 = 0xffffffff;
        pcVar13 = &DAT_0044ba84;
        do {
          if (uVar12 == 0) break;
          uVar12 = uVar12 - 1;
          cVar1 = *pcVar13;
          pcVar13 = pcVar13 + 1;
        } while (cVar1 != '\0');
        iVar11 = 0;
        iVar7 = (int)(~uVar12 - 2) / 3;
        iVar8 = iVar7 + (~uVar12 - 1);
        (&DAT_0044ba84)[iVar8] = 0;
        while ((0 < iVar8 && (0 < iVar7))) {
          if (iVar11 < 3) {
            iVar11 = iVar11 + 1;
            (&DAT_0044ba83)[iVar8] = (&DAT_0044ba83)[iVar8 - iVar7];
          }
          else {
            iVar11 = 0;
            (&DAT_0044ba83)[iVar8] = 0x2e;
            iVar7 = iVar7 + -1;
          }
          iVar8 = iVar8 + -1;
        }
        if (*(int *)(DAT_004495b4 + 0x10) < 0x3f) {
          FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x3e);
        }
        FUN_004381e5(&DAT_0044ba04,(byte *)s_<C_2>_s__s_0044451c);
        FUN_0042bb30(DAT_00448fb0,0,&DAT_0044ba04,(int)sVar2,local_28,
                     (int)*(short *)(*DAT_004495c0 + 0x144),0x24,0);
        FUN_004381e5(&DAT_0044ba04,(byte *)s_<C_2>_d___00444510);
        FUN_0042bb30(DAT_00448fb0,5,&DAT_0044ba04,(int)sVar3,uVar9,
                     (int)*(short *)(*DAT_004495c0 + 0x144),0x44,0);
      }
      iVar8 = *DAT_004495c0;
      local_28 = local_28 + *(int *)(iVar8 + 0x148);
      uVar9 = uVar9 + *(int *)(iVar8 + 0x148);
      local_2c = local_2c + 1;
    } while (local_2c < *(int *)((int)param_1 + 0x188));
  }
  iVar8 = FUN_00436cd0(DAT_00449588,&local_10);
  if ((iVar8 != 0) &&
     (bVar6 = FUN_00412350(param_1,local_10,local_c,local_8 - local_10,local_4 - local_c),
     CONCAT31(extraout_var_09,bVar6) != 0)) {
    FUN_00436b50(DAT_00449588,0,0xffff,0x80);
  }
  bVar6 = FUN_00412350(param_1,*(uint *)((int)param_1 + 0xa04),*(uint *)((int)param_1 + 0xa08),
                       *(int *)((int)param_1 + 0xa0c),*(int *)((int)param_1 + 0xa10));
  if (CONCAT31(extraout_var_10,bVar6) != 0) {
    FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x68),*(int *)((int)param_1 + 0xa04),
                 *(int *)((int)param_1 + 0xa08),0x21);
  }
  return;
}


