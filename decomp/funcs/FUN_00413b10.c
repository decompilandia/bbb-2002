// ==== FUN_00413b10 @ 00413b10 size=3857


void __fastcall FUN_00413b10(void *param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  byte bVar5;
  undefined3 extraout_var;
  int iVar6;
  undefined3 extraout_var_00;
  int iVar7;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  undefined3 extraout_var_08;
  undefined3 extraout_var_09;
  undefined3 extraout_var_10;
  undefined3 extraout_var_11;
  undefined3 extraout_var_12;
  undefined3 extraout_var_13;
  undefined3 extraout_var_14;
  undefined3 extraout_var_15;
  uint uVar8;
  int iVar9;
  uint uVar10;
  undefined4 *puVar11;
  uint uVar12;
  uint uVar13;
  undefined4 *puVar14;
  uint uVar15;
  uint uVar16;
  undefined4 uVar17;
  int local_68;
  int *local_5c;
  int *local_58;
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
  
  FUN_0042d8c0(DAT_0044b9fc,DAT_004491c0);
  FUN_0042e430(DAT_0044b9fc,(byte *)s__GRAPH__0044443c);
  FUN_00416770(param_1,*(int *)(*DAT_004495c0 + 0x78));
  FUN_004167d0(param_1);
  iVar7 = *DAT_004495c0;
  bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x14c),(int)*(short *)(iVar7 + 0x14e),
                       (int)*(short *)(iVar7 + 0x150),(int)*(short *)(iVar7 + 0x152));
  if (CONCAT31(extraout_var,bVar5) != 0) {
    if (*(int *)(DAT_004495b4 + 0x10) < 0x1f) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x1e);
    }
    FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_8>_s_0044428c);
    iVar7 = *DAT_004495c0;
    sVar1 = *(short *)(iVar7 + 0x150);
    sVar2 = *(short *)(iVar7 + 0x14c);
    iVar6 = FUN_0042d140(DAT_00448fb0,5,3);
    FUN_0042bb30(DAT_00448fb0,5,&DAT_0044baa4,(int)sVar1 / 2 + (int)sVar2,
                 (*(short *)(iVar7 + 0x152) - iVar6) / 2 + (int)*(short *)(iVar7 + 0x14e),
                 (int)*(short *)(iVar7 + 0x150),0x84,0);
  }
  if (*(int *)((int)param_1 + 0x28) == 0) {
    iVar7 = *DAT_004495c0;
    bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x154),(int)*(short *)(iVar7 + 0x156),
                         (int)*(short *)(iVar7 + 0x1a0),(int)*(short *)(iVar7 + 0x1a2));
    if (CONCAT31(extraout_var_00,bVar5) != 0) {
      iVar7 = *DAT_004495c0;
      iVar9 = (int)*(short *)(iVar7 + 0x158) / 2 + (int)*(short *)(iVar7 + 0x154);
      iVar6 = FUN_0042d140(DAT_00448fb0,4,3);
      uVar12 = (*(short *)(iVar7 + 0x15a) - iVar6) / 2 + (int)*(short *)(iVar7 + 0x156);
      iVar7 = *(int *)((int)param_1 + 0x34) + 0x50;
      if (*(int *)(DAT_004495b4 + 0x10) <= iVar7) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar7);
      }
      FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_2>_s_00444364);
      sVar1 = *(short *)(*DAT_004495c0 + 0x158);
LAB_00413e0a:
      FUN_0042bb30(DAT_00448fb0,4,&DAT_0044baa4,iVar9,uVar12,(int)sVar1,0x84,0);
    }
  }
  else if (*(int *)((int)param_1 + 0x2c) == 0) {
    iVar7 = *DAT_004495c0;
    bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x15c),(int)*(short *)(iVar7 + 0x15e),
                         (int)*(short *)(iVar7 + 0x1a0),(int)*(short *)(iVar7 + 0x1a2));
    if (CONCAT31(extraout_var_01,bVar5) != 0) {
      iVar7 = *DAT_004495c0;
      iVar9 = (int)*(short *)(iVar7 + 0x160) / 2 + (int)*(short *)(iVar7 + 0x15c);
      iVar6 = FUN_0042d140(DAT_00448fb0,4,3);
      uVar12 = (*(short *)(iVar7 + 0x162) - iVar6) / 2 + (int)*(short *)(iVar7 + 0x15e);
      if (*(int *)(DAT_004495b4 + 0x10) < 0x23) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x22);
      }
      FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_2>_s_00444364);
      sVar1 = *(short *)(*DAT_004495c0 + 0x160);
      goto LAB_00413e0a;
    }
  }
  if ((*(int *)((int)param_1 + 0x28) == 0) || (*(int *)((int)param_1 + 0x2c) == 0)) {
LAB_00413f2c:
    if (*(int *)((int)param_1 + 0x1c) == 0) goto LAB_004143cf;
  }
  else if (*(int *)((int)param_1 + 0x1c) == 0) {
    iVar7 = *DAT_004495c0;
    bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x164),(int)*(short *)(iVar7 + 0x166),
                         (int)*(short *)(iVar7 + 0x1a0),(int)*(short *)(iVar7 + 0x1a2));
    if (CONCAT31(extraout_var_02,bVar5) != 0) {
      iVar7 = *DAT_004495c0;
      sVar1 = *(short *)(*DAT_004495c0 + 0x168);
      sVar2 = *(short *)(*DAT_004495c0 + 0x164);
      iVar6 = FUN_0042d140(DAT_00448fb0,4,3);
      sVar3 = *(short *)(iVar7 + 0x16a);
      sVar4 = *(short *)(iVar7 + 0x166);
      if (*(int *)(DAT_004495b4 + 0x10) < 0x21) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x20);
      }
      FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_2>_s_00444364);
      FUN_0042bb30(DAT_00448fb0,4,&DAT_0044baa4,(int)sVar1 / 2 + (int)sVar2,
                   (sVar3 - iVar6) / 2 + (int)sVar4,(int)*(short *)(*DAT_004495c0 + 0x168),0x84,0);
    }
    goto LAB_00413f2c;
  }
  iVar7 = *DAT_004495c0;
  bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x15c),(int)*(short *)(iVar7 + 0x15e),
                       (int)*(short *)(iVar7 + 0x1a0),(int)*(short *)(iVar7 + 0x1a2));
  if (CONCAT31(extraout_var_03,bVar5) != 0) {
    iVar7 = *DAT_004495c0;
    sVar1 = *(short *)(iVar7 + 0x160);
    sVar2 = *(short *)(iVar7 + 0x15c);
    iVar6 = FUN_0042d140(DAT_00448fb0,4,3);
    sVar3 = *(short *)(iVar7 + 0x162);
    sVar4 = *(short *)(iVar7 + 0x15e);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x22) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x21);
    }
    FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_2>_s_00444364);
    FUN_0042bb30(DAT_00448fb0,4,&DAT_0044baa4,(int)sVar1 / 2 + (int)sVar2,
                 (sVar3 - iVar6) / 2 + (int)sVar4,(int)*(short *)(*DAT_004495c0 + 0x160),0x84,0);
  }
  iVar7 = *DAT_004495c0;
  bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x174),(int)*(short *)(iVar7 + 0x176),
                       (int)*(short *)(iVar7 + 0x178),(int)*(short *)(iVar7 + 0x17a));
  if (CONCAT31(extraout_var_04,bVar5) != 0) {
    iVar7 = *DAT_004495c0;
    FUN_00414a50((int)*(short *)(iVar7 + 0x174),(int)*(short *)(iVar7 + 0x176),
                 (int)*(short *)(iVar7 + 0x178) + (int)*(short *)(iVar7 + 0x174),
                 (int)*(short *)(iVar7 + 0x17a) + (int)*(short *)(iVar7 + 0x176),0x9ddc,1,0x4231);
  }
  iVar7 = *DAT_004495c0;
  bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x174),(int)*(short *)(iVar7 + 0x176),
                       (int)*(short *)(iVar7 + 0x178),(int)*(short *)(iVar7 + 0x17a));
  if (CONCAT31(extraout_var_05,bVar5) == 0) goto LAB_004143cf;
  switch(*(undefined4 *)((int)param_1 + 0x34)) {
  case 0:
    iVar7 = *(int *)((int)param_1 + 0x18) + 0x5a;
    if (*(int *)(DAT_004495b4 + 0x10) <= iVar7) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar7);
    }
    if (*(int *)(DAT_004495b4 + 0x10) < 199) {
      uVar17 = 0xc6;
LAB_00414133:
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,uVar17);
    }
    goto LAB_004141fe;
  case 1:
    iVar7 = *(int *)((int)param_1 + 0x18) + 0x66;
    if (*(int *)(DAT_004495b4 + 0x10) <= iVar7) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar7);
    }
    if (*(int *)(DAT_004495b4 + 0x10) < 200) {
      uVar17 = 199;
      goto LAB_00414133;
    }
    goto LAB_004141fe;
  case 2:
    iVar7 = *(int *)((int)param_1 + 0x18) + 0x72;
    if (*(int *)(DAT_004495b4 + 0x10) <= iVar7) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar7);
    }
    if (*(int *)(DAT_004495b4 + 0x10) < 0xc9) {
      uVar17 = 200;
      goto LAB_00414133;
    }
LAB_004141fe:
    FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_6>_s__s_s_004444f4);
    goto switchD_004140e7_default;
  case 3:
    iVar7 = *(int *)((int)param_1 + 0x18) + 0xc9;
    if (*(int *)(DAT_004495b4 + 0x10) <= iVar7) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar7);
    }
    if (*(int *)(DAT_004495b4 + 0x10) < 0xca) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0xc9);
    }
    FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_6>_s__s_004444e8);
    goto switchD_004140e7_default;
  case 4:
    iVar7 = *(int *)((int)param_1 + 0x100) + 0xd6;
    if (*(int *)(DAT_004495b4 + 0x10) <= iVar7) {
LAB_00414310:
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar7);
    }
    break;
  case 5:
    if (*(int *)(DAT_004495b4 + 0x10) < 0xd9) {
      iVar7 = 0xd8;
      goto LAB_00414310;
    }
    break;
  case 6:
    if (*(int *)(DAT_004495b4 + 0x10) < 0xda) {
      iVar7 = 0xd9;
      goto LAB_00414310;
    }
    break;
  case 7:
    if (*(int *)(DAT_004495b4 + 0x10) < 0xdb) {
      iVar7 = 0xda;
      goto LAB_00414310;
    }
    break;
  case 8:
    if (*(int *)(DAT_004495b4 + 0x10) < 0xdc) {
      iVar7 = 0xdb;
      goto LAB_00414310;
    }
    break;
  default:
    goto switchD_004140e7_default;
  }
  FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_6>_s_00444234);
switchD_004140e7_default:
  iVar7 = *DAT_004495c0;
  sVar1 = *(short *)(iVar7 + 0x178);
  sVar2 = *(short *)(iVar7 + 0x174);
  iVar6 = FUN_0042d140(DAT_00448fb0,4,3);
  FUN_0042bb30(DAT_00448fb0,4,&DAT_0044baa4,(int)sVar1 / 2 + (int)sVar2,
               ((int)*(short *)(iVar7 + 0x17a) + iVar6 * -3) / 2 + (int)*(short *)(iVar7 + 0x176),
               (int)*(short *)(iVar7 + 0x178),0x84,0);
LAB_004143cf:
  iVar7 = *DAT_004495c0;
  bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x16c),(int)*(short *)(iVar7 + 0x16e),
                       (int)*(short *)(iVar7 + 0x170),(int)*(short *)(iVar7 + 0x172));
  if (CONCAT31(extraout_var_06,bVar5) != 0) {
    iVar7 = *DAT_004495c0;
    FUN_00414a50((int)*(short *)(iVar7 + 0x16c),(int)*(short *)(iVar7 + 0x16e),
                 (int)*(short *)(iVar7 + 0x170) + (int)*(short *)(iVar7 + 0x16c),
                 (int)*(short *)(iVar7 + 0x172) + (int)*(short *)(iVar7 + 0x16e),0xf81f,1,0x4231);
  }
  iVar7 = *DAT_004495c0;
  bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x17c),(int)*(short *)(iVar7 + 0x17e),
                       (int)*(short *)(iVar7 + 0x184),(int)*(short *)(iVar7 + 0x186));
  if (CONCAT31(extraout_var_07,bVar5) != 0) {
    iVar7 = *DAT_004495c0;
    FUN_00414a50((int)*(short *)(iVar7 + 0x17c),(int)*(short *)(iVar7 + 0x17e),
                 (int)*(short *)(iVar7 + 0x184) + (int)*(short *)(iVar7 + 0x17c),
                 (int)*(short *)(iVar7 + 0x186) + (int)*(short *)(iVar7 + 0x17e),0xf81f,1,0x4231);
  }
  iVar7 = *DAT_004495c0;
  bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x180),(int)*(short *)(iVar7 + 0x182),
                       (int)*(short *)(iVar7 + 0x184),(int)*(short *)(iVar7 + 0x186));
  if (CONCAT31(extraout_var_08,bVar5) != 0) {
    iVar7 = *DAT_004495c0;
    FUN_00414a50((int)*(short *)(iVar7 + 0x180),(int)*(short *)(iVar7 + 0x182),
                 (int)*(short *)(iVar7 + 0x184) + (int)*(short *)(iVar7 + 0x180),
                 (int)*(short *)(iVar7 + 0x186) + (int)*(short *)(iVar7 + 0x182),0xf81f,1,0x4231);
  }
  iVar6 = 1;
  iVar7 = *DAT_004495c0;
  uVar12 = (uint)*(short *)(iVar7 + 0x192);
  uVar8 = (uint)*(short *)(iVar7 + 0x18a);
  uVar10 = (uint)*(short *)(iVar7 + 0x188);
  uVar13 = (uint)*(short *)(iVar7 + 400);
  local_5c = (int *)((int)param_1 + 0x9c);
  do {
    iVar9 = *(int *)(*(int *)(DAT_0044958c + 0x44) + (-0x98 - (int)param_1) + (int)local_5c);
    local_68 = *(int *)(iVar7 + 0xa4);
    if ((*(int *)((int)param_1 + 0x28) != 0) && (*(int *)((int)param_1 + 0x24) != 0)) {
      if ((*(int *)((int)param_1 + 0x10) == iVar6) && (*(int *)((int)param_1 + 0x30) == 0)) {
        local_68 = local_68 + 1;
      }
      if ((*(int *)((int)param_1 + 0x1c) == iVar6) && (*(int *)((int)param_1 + 0x30) != 0)) {
        local_68 = local_68 + 1;
      }
    }
    bVar5 = FUN_00412350(param_1,uVar10,uVar8,(int)*(short *)(iVar7 + 0x198),
                         (int)*(short *)(iVar7 + 0x19a));
    if (CONCAT31(extraout_var_09,bVar5) != 0) {
      FUN_0042f020(DAT_0044b9fc,*(int *)(iVar9 + 0x538),uVar10,uVar8,0x20);
      FUN_0042f020(DAT_0044b9fc,local_68,uVar10,uVar8,0x20);
      if ((&DAT_004491cc)[iVar6] == '\0') {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0xd0),uVar10,uVar8,0x20);
      }
    }
    bVar5 = FUN_00412350(param_1,uVar13,uVar12,(int)*(short *)(*DAT_004495c0 + 0x198),
                         (int)*(short *)(*DAT_004495c0 + 0x19a));
    if (CONCAT31(extraout_var_10,bVar5) != 0) {
      bVar5 = 0x20;
      if (*local_5c == -1) {
        local_68 = *(int *)(*DAT_004495c0 + 0xa8);
      }
      else {
        uVar15 = uVar13;
        uVar16 = uVar12;
        iVar7 = FUN_00414b60(*(undefined4 *)((int)param_1 + 0x34),*local_5c);
        FUN_0042f020(DAT_0044b9fc,iVar7,uVar15,uVar16,bVar5);
      }
      FUN_0042f020(DAT_0044b9fc,local_68,uVar13,uVar12,0x20);
    }
    iVar7 = *DAT_004495c0;
    uVar10 = uVar10 + *(int *)(iVar7 + 0x19c);
    uVar13 = uVar13 + *(int *)(iVar7 + 0x19c);
    iVar6 = iVar6 + 1;
    local_5c = local_5c + 1;
  } while (iVar6 < 7);
  uVar12 = (uint)*(short *)(iVar7 + 0x18e);
  uVar8 = (uint)*(short *)(iVar7 + 0x196);
  uVar10 = (uint)*(short *)(iVar7 + 0x18c);
  uVar13 = (uint)*(short *)(iVar7 + 0x194);
  local_5c = (int *)((int)param_1 + 0xb4);
  iVar6 = 7;
  do {
    iVar9 = *(int *)((int)local_5c + (-0x98 - (int)param_1) + *(int *)(DAT_0044958c + 0x44));
    local_68 = *(int *)(iVar7 + 0xa4);
    if ((*(int *)((int)param_1 + 0x28) != 0) && (*(int *)((int)param_1 + 0x24) != 0)) {
      if ((*(int *)((int)param_1 + 0x10) == iVar6) && (*(int *)((int)param_1 + 0x30) == 0)) {
        local_68 = local_68 + 1;
      }
      if ((*(int *)((int)param_1 + 0x1c) == iVar6) && (*(int *)((int)param_1 + 0x30) != 0)) {
        local_68 = local_68 + 1;
      }
    }
    bVar5 = FUN_00412350(param_1,uVar10,uVar12,(int)*(short *)(iVar7 + 0x198),
                         (int)*(short *)(iVar7 + 0x19a));
    if (CONCAT31(extraout_var_11,bVar5) != 0) {
      FUN_0042f020(DAT_0044b9fc,*(int *)(iVar9 + 0x538),uVar10,uVar12,0x20);
      FUN_0042f020(DAT_0044b9fc,local_68,uVar10,uVar12,0x20);
      if ((&DAT_004491cc)[iVar6] == '\0') {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0xd0),uVar10,uVar12,0x20);
      }
    }
    bVar5 = FUN_00412350(param_1,uVar13,uVar8,(int)*(short *)(*DAT_004495c0 + 0x198),
                         (int)*(short *)(*DAT_004495c0 + 0x19a));
    if (CONCAT31(extraout_var_12,bVar5) != 0) {
      bVar5 = 0x20;
      if (*local_5c == -1) {
        local_68 = *(int *)(*DAT_004495c0 + 0xa8);
      }
      else {
        uVar15 = uVar13;
        uVar16 = uVar8;
        iVar7 = FUN_00414b60(*(undefined4 *)((int)param_1 + 0x34),*local_5c);
        FUN_0042f020(DAT_0044b9fc,iVar7,uVar15,uVar16,bVar5);
      }
      FUN_0042f020(DAT_0044b9fc,local_68,uVar13,uVar8,0x20);
    }
    local_5c = local_5c + 1;
    iVar7 = *DAT_004495c0;
    uVar10 = uVar10 + *(int *)(iVar7 + 0x19c);
    uVar13 = uVar13 + *(int *)(iVar7 + 0x19c);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xd);
  local_58 = (int *)((int)param_1 + 0x38);
  iVar7 = 0x5e8;
  do {
    puVar11 = (undefined4 *)(*(int *)(DAT_00449590 + 0x220c) + iVar7);
    puVar14 = (undefined4 *)local_40;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar14 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar14 = puVar14 + 1;
    }
    *(undefined2 *)puVar14 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar14 + 2) = *(undefined1 *)((int)puVar11 + 2);
    uVar8 = local_d;
    uVar12 = local_11;
    bVar5 = FUN_00412350(param_1,local_11,local_d,local_19,local_15);
    if (CONCAT31(extraout_var_13,bVar5) != 0) {
      if (*local_58 == -1) {
        iVar6 = *(int *)(*DAT_004495c0 + 0xa8);
      }
      else {
        iVar6 = FUN_00414b60(*(undefined4 *)((int)param_1 + 0x34),*local_58);
        FUN_0042f020(DAT_0044b9fc,iVar6,uVar12,uVar8,0x20);
        if ((char)(stack0xffffffc1 >> 8) != '\0') goto LAB_00414964;
        iVar6 = aiStack_29[stack0xffffffc1 & 0xff];
      }
      FUN_0042f020(DAT_0044b9fc,iVar6,uVar12,uVar8,0x20);
    }
LAB_00414964:
    iVar7 = iVar7 + 0x3f;
    local_58 = local_58 + 1;
    if (0x8db < iVar7) {
      iVar7 = FUN_00436cd0(DAT_00449588,&local_50);
      if ((iVar7 != 0) &&
         (bVar5 = FUN_00412350(param_1,local_50,local_4c,local_48 - local_50,local_44 - local_4c),
         CONCAT31(extraout_var_14,bVar5) != 0)) {
        FUN_00436b50(DAT_00449588,0,0xffff,0x80);
      }
      bVar5 = FUN_00412350(param_1,*(uint *)((int)param_1 + 0xa04),*(uint *)((int)param_1 + 0xa08),
                           *(int *)((int)param_1 + 0xa0c),*(int *)((int)param_1 + 0xa10));
      if (CONCAT31(extraout_var_15,bVar5) != 0) {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x68),*(int *)((int)param_1 + 0xa04),
                     *(int *)((int)param_1 + 0xa08),0x21);
      }
      return;
    }
  } while( true );
}


