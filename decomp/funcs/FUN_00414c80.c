// ==== FUN_00414c80 @ 00414c80 size=2045


void __fastcall FUN_00414c80(void *param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  uint uVar5;
  uint uVar6;
  byte bVar7;
  undefined3 extraout_var;
  int iVar8;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  undefined3 extraout_var_08;
  int iVar9;
  char cVar10;
  int iVar11;
  undefined4 *puVar12;
  uint uVar13;
  undefined4 *puVar14;
  uint uVar15;
  uint local_5c;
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
  FUN_00416770(param_1,*(int *)(*DAT_004495c0 + 0x7c));
  FUN_004167d0(param_1);
  iVar9 = *DAT_004495c0;
  bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar9 + 0xf0),(int)*(short *)(iVar9 + 0xf2),
                       (int)*(short *)(iVar9 + 0xf4),(int)*(short *)(iVar9 + 0xf6));
  if (CONCAT31(extraout_var,bVar7) != 0) {
    if (*(int *)(DAT_004495b4 + 0x10) < 0x29) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x28);
    }
    FUN_004381e5(&DAT_0044bc44,(byte *)s_<C_8>_s_0044428c);
    iVar9 = *DAT_004495c0;
    sVar1 = *(short *)(iVar9 + 0xf4);
    sVar2 = *(short *)(iVar9 + 0xf0);
    iVar8 = FUN_0042d140(DAT_00448fb0,5,3);
    FUN_0042bb30(DAT_00448fb0,5,&DAT_0044bc44,(int)sVar1 / 2 + (int)sVar2,
                 (*(short *)(iVar9 + 0xf6) - iVar8) / 2 + (int)*(short *)(iVar9 + 0xf2),
                 (int)*(short *)(iVar9 + 0xf4),0x84,0);
  }
  if (DAT_004491da == (ushort)DAT_004491dc) {
    iVar9 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar9 + 0xf8),(int)*(short *)(iVar9 + 0xfa),
                         (int)*(short *)(iVar9 + 0x1a0),(int)*(short *)(iVar9 + 0x1a2));
    if (CONCAT31(extraout_var_00,bVar7) == 0) goto LAB_00414f99;
    iVar9 = *DAT_004495c0;
    iVar11 = (int)*(short *)(iVar9 + 0xfc) / 2 + (int)*(short *)(iVar9 + 0xf8);
    iVar8 = FUN_0042d140(DAT_00448fb0,4,3);
    uVar13 = (*(short *)(iVar9 + 0xfe) - iVar8) / 2 + (int)*(short *)(iVar9 + 0xfa);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x2b) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x2a);
    }
    FUN_004381e5(&DAT_0044bc44,(byte *)s_<C_2>_s_00444364);
    sVar1 = *(short *)(*DAT_004495c0 + 0xfc);
  }
  else {
    if (DAT_004491dc._2_2_ != 0) goto LAB_00414f99;
    iVar9 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar9 + 0xf8),(int)*(short *)(iVar9 + 0xfa),
                         (int)*(short *)(iVar9 + 0x1a0),(int)*(short *)(iVar9 + 0x1a2));
    if (CONCAT31(extraout_var_01,bVar7) == 0) goto LAB_00414f99;
    iVar9 = *DAT_004495c0;
    iVar11 = (int)*(short *)(*DAT_004495c0 + 0xfc) / 2 + (int)*(short *)(*DAT_004495c0 + 0xf8);
    iVar8 = FUN_0042d140(DAT_00448fb0,4,3);
    uVar13 = (*(short *)(iVar9 + 0xfe) - iVar8) / 2 + (int)*(short *)(iVar9 + 0xfa);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x2a) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x29);
    }
    FUN_004381e5(&DAT_0044bc44,(byte *)s_<C_2>_s_00444364);
    sVar1 = *(short *)(*DAT_004495c0 + 0xfc);
  }
  FUN_0042bb30(DAT_00448fb0,4,&DAT_0044bc44,iVar11,uVar13,(int)sVar1,0x84,0);
LAB_00414f99:
  iVar9 = *DAT_004495c0;
  bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar9 + 0x100),(int)*(short *)(iVar9 + 0x102),
                       (int)*(short *)(iVar9 + 0x1a0),(int)*(short *)(iVar9 + 0x1a2));
  if (CONCAT31(extraout_var_02,bVar7) != 0) {
    iVar9 = *DAT_004495c0;
    sVar1 = *(short *)(iVar9 + 0x104);
    sVar2 = *(short *)(iVar9 + 0x100);
    iVar8 = FUN_0042d140(DAT_00448fb0,4,3);
    sVar3 = *(short *)(iVar9 + 0x106);
    sVar4 = *(short *)(iVar9 + 0x102);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x2c) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x2b);
    }
    FUN_004381e5(&DAT_0044bc44,(byte *)s_<C_2>_s_00444364);
    FUN_0042bb30(DAT_00448fb0,4,&DAT_0044bc44,(int)sVar1 / 2 + (int)sVar2,
                 (sVar3 - iVar8) / 2 + (int)sVar4,(int)*(short *)(*DAT_004495c0 + 0x104),0x84,0);
  }
  if (DAT_004491dc._2_2_ == 0) {
    iVar9 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar9 + 0x108),(int)*(short *)(iVar9 + 0x10a),
                         (int)*(short *)(iVar9 + 0x10c),(int)*(short *)(iVar9 + 0x10e));
    if (CONCAT31(extraout_var_06,bVar7) != 0) {
      iVar9 = *DAT_004495c0;
      FUN_0042f020(DAT_0044b9fc,*(int *)(iVar9 + 0x88),(int)*(short *)(iVar9 + 0x108),
                   (int)*(short *)(iVar9 + 0x10a),0);
    }
  }
  else {
    iVar9 = *(int *)(*(int *)(DAT_0044958c + 0x44) + (uint)DAT_004491dc._2_2_ * 4);
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x108),(int)*(short *)(iVar8 + 0x10a),
                         (int)*(short *)(iVar8 + 0x10c),(int)*(short *)(iVar8 + 0x10e));
    if (CONCAT31(extraout_var_03,bVar7) != 0) {
      FUN_0042f020(DAT_0044b9fc,*(int *)(iVar9 + 0x544),(int)*(short *)(*DAT_004495c0 + 0x108),
                   (int)*(short *)(*DAT_004495c0 + 0x10a),0);
    }
    iVar9 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar9 + 0x110),(int)*(short *)(iVar9 + 0x112),
                         (int)*(short *)(iVar9 + 0x114),(int)*(short *)(iVar9 + 0x116));
    if (CONCAT31(extraout_var_04,bVar7) != 0) {
      iVar9 = *DAT_004495c0;
      sVar1 = *(short *)(iVar9 + 0x114);
      sVar2 = *(short *)(iVar9 + 0x110);
      iVar8 = FUN_0042d140(DAT_00448fb0,5,3);
      sVar3 = *(short *)(iVar9 + 0x116);
      sVar4 = *(short *)(iVar9 + 0x112);
      FUN_004381e5(&DAT_0044bc44,(byte *)s_<C_2>_s_00444364);
      FUN_0042bb30(DAT_00448fb0,5,&DAT_0044bc44,(int)sVar1 / 2 + (int)sVar2,
                   (sVar3 - iVar8) / 2 + (int)sVar4,(int)*(short *)(*DAT_004495c0 + 0x114),0x84,0);
    }
  }
  local_5c = 1;
  local_58 = 4;
  local_54 = 0x17a;
  do {
    puVar12 = (undefined4 *)(*(int *)(DAT_00449590 + 0x220c) + local_54);
    puVar14 = (undefined4 *)local_40;
    for (iVar9 = 0xf; iVar9 != 0; iVar9 = iVar9 + -1) {
      *puVar14 = *puVar12;
      puVar12 = puVar12 + 1;
      puVar14 = puVar14 + 1;
    }
    *(undefined2 *)puVar14 = *(undefined2 *)puVar12;
    uVar13 = stack0xffffffc1;
    *(undefined1 *)((int)puVar14 + 2) = *(undefined1 *)((int)puVar12 + 2);
    uVar6 = local_d;
    uVar5 = local_11;
    if (((char)(stack0xffffffc1 >> 8) == '\0') &&
       (bVar7 = FUN_00412350(param_1,local_11,local_d,local_19,local_15),
       CONCAT31(extraout_var_05,bVar7) != 0)) {
      FUN_0042f020(DAT_0044b9fc,*(int *)(*(int *)(*(int *)(DAT_0044958c + 0x44) + local_58) + 0x53c)
                   ,uVar5,uVar6,0x20);
      cVar10 = (char)uVar13;
      if ((cVar10 == '\x01') || (cVar10 == '\x02')) {
        FUN_0042f020(DAT_0044b9fc,aiStack_29[uVar13 & 0xff],uVar5,uVar6,0x20);
      }
      iVar8 = local_5;
      iVar9 = local_9;
      if (*(uint *)((int)param_1 + 0x11c) == local_5c) {
        iVar11 = aiStack_29[1];
        uVar13 = uVar5;
        uVar15 = uVar6;
        if (DAT_004491dc._2_2_ != 0) {
          FUN_0042f020(DAT_0044b9fc,aiStack_29[2],uVar5,uVar6,0x20);
          iVar11 = *(int *)(*DAT_004495c0 + 0x90);
          uVar13 = iVar9 - 0x12;
          uVar15 = iVar8 - 0x12;
        }
        FUN_0042f020(DAT_0044b9fc,iVar11,uVar13,uVar15,0x20);
      }
      if (DAT_004491da == local_5c) {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x8c),iVar9 + -0x12,iVar8 + -0x12,0x20);
      }
      if ((&DAT_004491cc)[local_5c] == '\0') {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x94),uVar5,uVar6,0x20);
      }
    }
    local_54 = local_54 + 0x3f;
    local_58 = local_58 + 4;
    local_5c = local_5c + 1;
  } while (local_54 < 0x46e);
  iVar9 = FUN_00436cd0(DAT_00449588,&local_50);
  if ((iVar9 != 0) &&
     (bVar7 = FUN_00412350(param_1,local_50,local_4c,local_48 - local_50,local_44 - local_4c),
     CONCAT31(extraout_var_07,bVar7) != 0)) {
    FUN_00436b50(DAT_00449588,0,0xffff,0x80);
  }
  bVar7 = FUN_00412350(param_1,*(uint *)((int)param_1 + 0xa04),*(uint *)((int)param_1 + 0xa08),
                       *(int *)((int)param_1 + 0xa0c),*(int *)((int)param_1 + 0xa10));
  if (CONCAT31(extraout_var_08,bVar7) != 0) {
    FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x68),*(int *)((int)param_1 + 0xa04),
                 *(int *)((int)param_1 + 0xa08),0x21);
  }
  return;
}


