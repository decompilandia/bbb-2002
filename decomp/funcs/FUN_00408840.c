// ==== FUN_00408840 @ 00408840 size=1953


undefined4 __fastcall FUN_00408840(int *param_1)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  undefined4 *puVar10;
  int iVar11;
  int iVar12;
  undefined4 *puVar13;
  int local_7c;
  int local_74;
  undefined4 local_58 [4];
  int local_48;
  undefined4 local_40;
  int local_19;
  int local_15;
  int local_11;
  int local_d;
  
  if (*param_1 != 0) {
    return 1;
  }
  iVar3 = FUN_0042d6e0(DAT_0044b9fc,(int)*(short *)(*DAT_004495c0 + 0x39c),
                       (int)*(short *)(*DAT_004495c0 + 0x39e),1,-1);
  *param_1 = iVar3;
  if (iVar3 != 0) {
    FUN_0042d8c0(DAT_0044b9fc,iVar3);
    iVar6 = -(int)*(short *)(*DAT_004495c0 + 0x398);
    iVar3 = -(int)*(short *)(*DAT_004495c0 + 0x39a);
    iVar4 = FUN_0042d140(DAT_00448fb0,param_1[9],3);
    iVar5 = FUN_0042d140(DAT_00448fb0,param_1[6],3);
    iVar8 = 0;
    do {
      FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x3a0) + iVar8,
                   ((int)*(short *)(*DAT_004495c0 + 0x39c) / 3) * iVar8,0,0);
      iVar8 = iVar8 + 1;
    } while (iVar8 < 3);
    iVar8 = *DAT_004495c0;
    iVar11 = *(short *)(iVar8 + 0x3a4) + iVar6;
    uVar9 = *(short *)(iVar8 + 0x3a6) + iVar3;
    sVar1 = *(short *)(iVar8 + 0x3ac);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x160) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x15f);
    }
    FUN_004381e5(&DAT_004485bc,(byte *)s_<C_12>_s_004442c0);
    FUN_0042bb30(DAT_00448fb0,param_1[6],&DAT_004485bc,iVar11,uVar9,(int)sVar1,0x24,0);
    local_74 = 0;
    local_7c = 0xb18;
    sVar2 = *(short *)(*DAT_004495c0 + 0x3dc);
    iVar8 = iVar4 / 2;
    uVar9 = uVar9 + ((iVar5 - iVar8) - iVar4);
    iVar7 = (int)sVar1 + (-2 - sVar2);
    iVar12 = 0x163;
    do {
      FUN_0042ca40(DAT_00448fb0,param_1[9],(int *)&DAT_004485bc,iVar7);
      FUN_0042cf40(DAT_00448fb0,local_58);
      uVar9 = uVar9 + local_48 * iVar4 + iVar8;
      FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x3e0) + local_74,iVar11,uVar9 + 2,0x20);
      if (*(int *)(DAT_004495b4 + 0x10) <= iVar12 + 1) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                     iVar12 + 1);
      }
      if (*(int *)(DAT_004495b4 + 0x10) <= iVar12) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar12);
      }
      FUN_004381e5(&DAT_004485bc,(byte *)s_<C_12>_s_<C_13>_s_004442ac);
      FUN_0042bb30(DAT_00448fb0,param_1[9],&DAT_004485bc,iVar11 + 2 + (int)sVar2,uVar9,iVar7,0x124,0
                  );
      local_7c = local_7c + 0x10;
      local_74 = local_74 + 1;
      iVar12 = iVar12 + 2;
    } while (local_7c < 0xb68);
    iVar11 = *DAT_004495c0;
    iVar12 = (int)*(short *)(iVar11 + 0x3b0);
    iVar7 = *(short *)(iVar11 + 0x3a8) + iVar6;
    uVar9 = *(short *)(iVar11 + 0x3aa) + iVar3;
    if (*(int *)(DAT_004495b4 + 0x10) < 0x161) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x160);
    }
    FUN_004381e5(&DAT_004485bc,(byte *)s_<C_12>_s_004442c0);
    FUN_0042bb30(DAT_00448fb0,param_1[6],&DAT_004485bc,iVar7,uVar9,iVar12,0x24,0);
    uVar9 = uVar9 + iVar5;
    if (*(int *)(DAT_004495b4 + 0x10) < 0x16f) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x16e);
    }
    if (*(int *)(DAT_004495b4 + 0x10) < 0x16e) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x16d);
    }
    FUN_004381e5(&DAT_004485bc,(byte *)s_<C_13>_s__s_004442a0);
    FUN_0042bb30(DAT_00448fb0,param_1[9],&DAT_004485bc,iVar7,uVar9,iVar12,0x124,0);
    FUN_0042ca40(DAT_00448fb0,param_1[9],(int *)&DAT_004485bc,iVar12);
    FUN_0042cf40(DAT_00448fb0,local_58);
    uVar9 = uVar9 + local_48 * iVar4 + iVar8;
    if (*(int *)(DAT_004495b4 + 0x10) < 0x162) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x161);
    }
    FUN_004381e5(&DAT_004485bc,(byte *)s_<C_12>_s_004442c0);
    FUN_0042bb30(DAT_00448fb0,param_1[6],&DAT_004485bc,iVar7,uVar9,iVar12,0x24,0);
    uVar9 = uVar9 + iVar5;
    if (*(int *)(DAT_004495b4 + 0x10) < 0x171) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x170);
    }
    if (*(int *)(DAT_004495b4 + 0x10) < 0x170) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x16f);
    }
    FUN_004381e5(&DAT_004485bc,(byte *)s_<C_13>_s__s_004442a0);
    FUN_0042bb30(DAT_00448fb0,param_1[9],&DAT_004485bc,iVar7,uVar9,iVar12,0x124,0);
    FUN_0042ca40(DAT_00448fb0,param_1[9],(int *)&DAT_004485bc,iVar12);
    FUN_0042cf40(DAT_00448fb0,local_58);
    uVar9 = uVar9 + local_48 * iVar4 + iVar8;
    if (*(int *)(DAT_004495b4 + 0x10) < 0x163) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x162);
    }
    FUN_004381e5(&DAT_004485bc,(byte *)s_<C_12>_s_004442c0);
    FUN_0042bb30(DAT_00448fb0,param_1[6],&DAT_004485bc,iVar7,uVar9,iVar12,0x24,0);
    uVar9 = uVar9 + (iVar5 - iVar4);
    iVar5 = 0x171;
    do {
      FUN_0042ca40(DAT_00448fb0,param_1[9],(int *)&DAT_004485bc,iVar12);
      FUN_0042cf40(DAT_00448fb0,local_58);
      uVar9 = uVar9 + local_48 * iVar4;
      if (*(int *)(DAT_004495b4 + 0x10) <= iVar5) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar5);
      }
      FUN_004381e5(&DAT_004485bc,(byte *)s_<C_13>_s_00444294);
      FUN_0042bb30(DAT_00448fb0,param_1[9],&DAT_004485bc,iVar7,uVar9,iVar12,0x124,0);
      iVar8 = iVar5 + -0x170;
      iVar5 = iVar5 + 1;
    } while (iVar8 < 4);
    puVar10 = (undefined4 *)(*(int *)(DAT_00449590 + 0x220c) + 0x113a);
    puVar13 = &local_40;
    for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar13 = *puVar10;
      puVar10 = puVar10 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar10;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar10 + 2);
    if (local_40._2_1_ == '\0') {
      if (*(int *)(DAT_004495b4 + 0x10) < 0x177) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x176);
      }
      FUN_004381e5(&DAT_004485bc,(byte *)s_<C_6>_s_00444234);
      iVar4 = FUN_0042d140(DAT_00448fb0,param_1[7],3);
      FUN_0042bb30(DAT_00448fb0,param_1[7],&DAT_004485bc,local_19 / 2 + local_11 + iVar6,
                   (local_15 - iVar4) / 2 + local_d + iVar3,local_19,0x84,0);
    }
    return 1;
  }
  return 0;
}


