// ==== FUN_00412d80 @ 00412d80 size=3074


void __fastcall FUN_00412d80(void *param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  uint uVar6;
  byte bVar7;
  undefined3 extraout_var;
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
  int iVar10;
  char cVar11;
  undefined4 *puVar12;
  int iVar13;
  undefined4 *puVar14;
  uint uVar15;
  undefined4 uVar16;
  int local_58;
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
  FUN_00416770(param_1,*(int *)(*DAT_004495c0 + *(int *)((int)param_1 + 0x9fc) * 4));
  FUN_004167d0(param_1);
  switch(*(undefined4 *)((int)param_1 + 0x9fc)) {
  case 0:
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x18),(int)*(short *)(iVar8 + 0x1a),
                         (int)*(short *)(iVar8 + 0x1c),(int)*(short *)(iVar8 + 0x1e));
    if (CONCAT31(extraout_var,bVar7) != 0) {
      if (*(int *)(DAT_004495b4 + 0x10) < 1) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_8>_s_0044428c);
      iVar8 = *DAT_004495c0;
      sVar1 = *(short *)(*DAT_004495c0 + 0x1c);
      sVar2 = *(short *)(*DAT_004495c0 + 0x18);
      iVar10 = FUN_0042d140(DAT_00448fb0,5,3);
      FUN_0042bb30(DAT_00448fb0,5,&DAT_0044bd44,(int)sVar1 / 2 + (int)sVar2,
                   (*(short *)(iVar8 + 0x1e) - iVar10) / 2 + (int)*(short *)(iVar8 + 0x1a),
                   (int)*(short *)(iVar8 + 0x1c),0x84,0);
    }
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x70),(int)*(short *)(iVar8 + 0x72),
                         (int)*(short *)(iVar8 + 0x74),(int)*(short *)(iVar8 + 0x76));
    if (CONCAT31(extraout_var_00,bVar7) != 0) {
      if (*(int *)(DAT_004495b4 + 0x10) < 0x11) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x10);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_4>_s_00444354);
      iVar8 = *DAT_004495c0;
      FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,
                   (int)*(short *)(iVar8 + 0x70) + (int)*(short *)(iVar8 + 0x74) / 2,
                   (int)*(short *)(iVar8 + 0x72),(int)*(short *)(iVar8 + 0x74),0x84,0);
    }
    break;
  case 1:
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x28),(int)*(short *)(iVar8 + 0x2a),
                         (int)*(short *)(iVar8 + 0x2c),(int)*(short *)(iVar8 + 0x2e));
    if (CONCAT31(extraout_var_01,bVar7) != 0) {
      if (*(int *)(DAT_004495b4 + 0x10) < 3) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,2);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_8>_s_0044428c);
      iVar8 = *DAT_004495c0;
      sVar1 = *(short *)(*DAT_004495c0 + 0x2c);
      sVar2 = *(short *)(*DAT_004495c0 + 0x28);
      iVar10 = FUN_0042d140(DAT_00448fb0,5,3);
      FUN_0042bb30(DAT_00448fb0,5,&DAT_0044bd44,(int)sVar1 / 2 + (int)sVar2,
                   (*(short *)(iVar8 + 0x2e) - iVar10) / 2 + (int)*(short *)(iVar8 + 0x2a),
                   (int)*(short *)(iVar8 + 0x2c),0x84,0);
    }
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x30),(int)*(short *)(iVar8 + 0x32),
                         (int)*(short *)(iVar8 + 0x1a0),(int)*(short *)(iVar8 + 0x1a2));
    if (CONCAT31(extraout_var_02,bVar7) != 0) {
      iVar8 = *DAT_004495c0;
      sVar1 = *(short *)(iVar8 + 0x34);
      sVar2 = *(short *)(iVar8 + 0x30);
      iVar10 = FUN_0042d140(DAT_00448fb0,4,3);
      sVar3 = *(short *)(iVar8 + 0x36);
      sVar4 = *(short *)(iVar8 + 0x32);
      if (*(int *)(DAT_004495b4 + 0x10) < 4) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,3);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_2>_s_00444364);
      FUN_0042bb30(DAT_00448fb0,4,&DAT_0044bd44,(int)sVar1 / 2 + (int)sVar2,
                   (sVar3 - iVar10) / 2 + (int)sVar4,(int)*(short *)(*DAT_004495c0 + 0x34),0x84,0);
    }
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x40),(int)*(short *)(iVar8 + 0x42),
                         (int)*(short *)(iVar8 + 0x44),(int)*(short *)(iVar8 + 0x46));
    if (CONCAT31(extraout_var_03,bVar7) != 0) {
      iVar8 = *(int *)(*(int *)(DAT_0044958c + 0x44) + (DAT_004491dc & 0xffff) * 4);
      iVar10 = (int)*(short *)(*DAT_004495c0 + 0x48);
      uVar9 = (uint)*(short *)(*DAT_004495c0 + 0x4a);
      if (*(int *)(DAT_004495b4 + 0x10) < 5) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,4);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_3>_s_0044435c);
      FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,iVar10,uVar9,(int)*(short *)(*DAT_004495c0 + 0x44),
                   0x24,0);
      uVar9 = uVar9 + *(int *)(*DAT_004495c0 + 0x4c);
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_2>_s_00444364);
      FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,iVar10,uVar9,(int)*(short *)(*DAT_004495c0 + 0x44),
                   0x24,0);
      uVar9 = uVar9 + 2 + *(int *)(*DAT_004495c0 + 0x4c);
      if (*(int *)(DAT_004495b4 + 0x10) < 6) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,5);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_3>_s_0044435c);
      FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,iVar10,uVar9,(int)*(short *)(*DAT_004495c0 + 0x44),
                   0x24,0);
      uVar9 = uVar9 + *(int *)(*DAT_004495c0 + 0x4c);
      if (*(int *)(DAT_004495b4 + 0x10) < 7) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,6);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_2>_d__s_004444dc);
      FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,iVar10,uVar9,(int)*(short *)(*DAT_004495c0 + 0x44),
                   0x24,0);
      uVar9 = uVar9 + 2 + *(int *)(*DAT_004495c0 + 0x4c);
      if (*(int *)(DAT_004495b4 + 0x10) < 8) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,7);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_3>_s_0044435c);
      FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,iVar10,uVar9,(int)*(short *)(*DAT_004495c0 + 0x44),
                   0x24,0);
      iVar13 = *(int *)(*DAT_004495c0 + 0x4c);
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_2>_s_00444364);
      FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,iVar10,iVar13 + uVar9,
                   (int)*(short *)(*DAT_004495c0 + 0x44),0x24,0);
      sVar1 = *(short *)(*DAT_004495c0 + 0x50);
      uVar9 = (uint)*(short *)(*DAT_004495c0 + 0x52);
      iVar10 = 8;
      do {
        if (*(int *)(DAT_004495b4 + 0x10) <= iVar10) {
          FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar10)
          ;
        }
        FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_2>_s_00444364);
        FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,(int)sVar1,uVar9,
                     (int)*(short *)(*DAT_004495c0 + 0x44),0x44,0);
        iVar5 = *DAT_004495c0;
        uVar9 = uVar9 + *(int *)(iVar5 + 0x54);
        iVar13 = iVar10 + -7;
        iVar10 = iVar10 + 1;
      } while (iVar13 < 8);
      sVar1 = *(short *)(iVar5 + 0x5a);
      iVar13 = (int)*(short *)(iVar5 + 0x58);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x549) - 1) + *(int *)(iVar5 + 0x14),iVar13,
                   (int)sVar1,0x20);
      iVar10 = (int)sVar1 + *(int *)(*DAT_004495c0 + 0x5c);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x54a) - 1) + *(int *)(*DAT_004495c0 + 0x14),
                   iVar13,iVar10,0x20);
      iVar10 = iVar10 + *(int *)(*DAT_004495c0 + 0x5c);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x54b) - 1) + *(int *)(*DAT_004495c0 + 0x14),
                   iVar13,iVar10,0x20);
      iVar10 = iVar10 + *(int *)(*DAT_004495c0 + 0x5c);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x54c) - 1) + *(int *)(*DAT_004495c0 + 0x14),
                   iVar13,iVar10,0x20);
      iVar10 = iVar10 + *(int *)(*DAT_004495c0 + 0x5c);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x54d) - 1) + *(int *)(*DAT_004495c0 + 0x14),
                   iVar13,iVar10,0x20);
      iVar10 = iVar10 + *(int *)(*DAT_004495c0 + 0x5c);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x54e) - 1) + *(int *)(*DAT_004495c0 + 0x14),
                   iVar13,iVar10,0x20);
      iVar10 = iVar10 + *(int *)(*DAT_004495c0 + 0x5c);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x54f) - 1) + *(int *)(*DAT_004495c0 + 0x14),
                   iVar13,iVar10,0x20);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x550) - 1) + *(int *)(*DAT_004495c0 + 0x14),
                   iVar13,*(int *)(*DAT_004495c0 + 0x5c) + iVar10,0x20);
    }
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x38),(int)*(short *)(iVar8 + 0x3a),
                         (int)*(short *)(iVar8 + 0x3c),(int)*(short *)(iVar8 + 0x3e));
    if (CONCAT31(extraout_var_04,bVar7) != 0) {
      FUN_0042f020(DAT_0044b9fc,
                   *(int *)(*(int *)(*(int *)(DAT_0044958c + 0x44) + (DAT_004491dc & 0xffff) * 4) +
                           0x544),(int)*(short *)(*DAT_004495c0 + 0x38),
                   (int)*(short *)(*DAT_004495c0 + 0x3a),0);
    }
    local_58 = 4;
    iVar8 = 0x17a;
    do {
      puVar12 = (undefined4 *)(*(int *)(DAT_00449590 + 0x220c) + iVar8);
      puVar14 = (undefined4 *)local_40;
      for (iVar10 = 0xf; iVar10 != 0; iVar10 = iVar10 + -1) {
        *puVar14 = *puVar12;
        puVar12 = puVar12 + 1;
        puVar14 = puVar14 + 1;
      }
      *(undefined2 *)puVar14 = *(undefined2 *)puVar12;
      uVar9 = stack0xffffffc1;
      *(undefined1 *)((int)puVar14 + 2) = *(undefined1 *)((int)puVar12 + 2);
      uVar6 = local_d;
      uVar15 = local_11;
      if (((char)(stack0xffffffc1 >> 8) == '\0') &&
         (bVar7 = FUN_00412350(param_1,local_11,local_d,local_19,local_15),
         CONCAT31(extraout_var_05,bVar7) != 0)) {
        FUN_0042f020(DAT_0044b9fc,
                     *(int *)(*(int *)(*(int *)(DAT_0044958c + 0x44) + local_58) + 0x53c),uVar15,
                     uVar6,0x20);
        cVar11 = (char)uVar9;
        if ((cVar11 == '\x01') || (cVar11 == '\x02')) {
          FUN_0042f020(DAT_0044b9fc,aiStack_29[uVar9 & 0xff],uVar15,uVar6,0x20);
        }
      }
      iVar8 = iVar8 + 0x3f;
      local_58 = local_58 + 4;
    } while (iVar8 < 0x46e);
    break;
  case 2:
    FUN_004139a0(param_1);
    break;
  case 3:
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x1b8),(int)*(short *)(iVar8 + 0x1ba),
                         (int)*(short *)(iVar8 + 0x1bc),(int)*(short *)(iVar8 + 0x1be));
    if (CONCAT31(extraout_var_06,bVar7) != 0) {
      if (*(int *)((int)param_1 + 0x188) == 2) {
        if (*(int *)(DAT_004495b4 + 0x10) < 0xe0) {
          uVar16 = 0xdf;
          goto LAB_00413790;
        }
      }
      else if (*(uint *)((int)param_1 + *(int *)((int)param_1 + 0x18c) * 4 + 0x19c) ==
               (DAT_004491dc & 0xffff)) {
        if (*(int *)(DAT_004495b4 + 0x10) < 0xdd) {
          uVar16 = 0xdc;
          goto LAB_00413790;
        }
      }
      else if (*(uint *)((int)param_1 + *(int *)((int)param_1 + 400) * 4 + 0x19c) ==
               (DAT_004491dc & 0xffff)) {
        if (*(int *)(DAT_004495b4 + 0x10) < 0xde) {
          uVar16 = 0xdd;
LAB_00413790:
          FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,uVar16)
          ;
        }
      }
      else if (*(int *)(DAT_004495b4 + 0x10) < 0xdf) {
        uVar16 = 0xde;
        goto LAB_00413790;
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_9>_s_004442f8);
      iVar8 = *DAT_004495c0;
      FUN_0042bb30(DAT_00448fb0,5,&DAT_0044bd44,
                   (int)*(short *)(iVar8 + 0x1b8) + (int)*(short *)(iVar8 + 0x1bc) / 2,
                   (int)*(short *)(iVar8 + 0x1ba),(int)*(short *)(iVar8 + 0x1bc),0x84,0);
    }
    uVar9 = DAT_004491dc & 0xffff;
    if ((*(uint *)((int)param_1 + *(int *)((int)param_1 + 0x18c) * 4 + 0x19c) == uVar9) &&
       (*(int *)((int)param_1 + 0x188) == 3)) {
      iVar10 = *DAT_004495c0;
      iVar8 = *(int *)(iVar10 + 0x10) + -4 + uVar9 * 4;
    }
    else {
      iVar10 = *DAT_004495c0;
      iVar8 = *(int *)(iVar10 + 0x10) + -2 + uVar9 * 4;
    }
    uVar9 = (uint)*(short *)(iVar10 + 0x62);
    uVar15 = (uint)*(short *)(iVar10 + 0x60);
    bVar7 = FUN_00412350(param_1,uVar15,uVar9,(int)*(short *)(iVar10 + 100),
                         (int)*(short *)(iVar10 + 0x66));
    if (CONCAT31(extraout_var_07,bVar7) != 0) {
      FUN_0042f260(DAT_0044b9fc,iVar8,uVar15,uVar9,0,
                   *(int *)(*(int *)((int)DAT_0044b9fc +
                                    *(int *)((int)DAT_0044b9fc + 0x15c50) * 0x144 + 0x1480c) + 4 +
                           iVar8 * 0x14),0);
    }
    iVar10 = (int)*(short *)(*DAT_004495c0 + 100);
    uVar15 = uVar15 + iVar10;
    bVar7 = FUN_00412350(param_1,uVar15,uVar9,iVar10,(int)*(short *)(*DAT_004495c0 + 0x66));
    if (CONCAT31(extraout_var_08,bVar7) != 0) {
      FUN_0042f260(DAT_0044b9fc,iVar8 + 1,uVar15,uVar9,0,
                   *(int *)(*(int *)((int)DAT_0044b9fc +
                                    *(int *)((int)DAT_0044b9fc + 0x15c50) * 0x144 + 0x1480c) + 0x18
                           + iVar8 * 0x14),0);
    }
  }
  iVar8 = FUN_00436cd0(DAT_00449588,&local_50);
  if ((iVar8 != 0) &&
     (bVar7 = FUN_00412350(param_1,local_50,local_4c,local_48 - local_50,local_44 - local_4c),
     CONCAT31(extraout_var_09,bVar7) != 0)) {
    FUN_00436b50(DAT_00449588,0,0xffff,0x80);
  }
  bVar7 = FUN_00412350(param_1,*(uint *)((int)param_1 + 0xa04),*(uint *)((int)param_1 + 0xa08),
                       *(int *)((int)param_1 + 0xa0c),*(int *)((int)param_1 + 0xa10));
  if (CONCAT31(extraout_var_10,bVar7) != 0) {
    FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x68),*(int *)((int)param_1 + 0xa04),
                 *(int *)((int)param_1 + 0xa08),0x21);
  }
  return;
}


