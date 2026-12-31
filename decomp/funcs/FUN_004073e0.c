// ==== FUN_004073e0 @ 004073e0 size=5114


void __fastcall FUN_004073e0(int *param_1)

{
  short sVar1;
  short sVar2;
  undefined3 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  undefined4 *puVar11;
  int *piVar12;
  undefined4 *puVar13;
  bool bVar14;
  int *piVar15;
  byte in_stack_ffffff81;
  char in_stack_ffffff82;
  undefined4 uVar16;
  int in_stack_ffffffa4;
  int iVar17;
  char *pcVar18;
  undefined1 in_stack_ffffffa8;
  undefined1 uVar19;
  undefined2 in_stack_ffffffa9;
  int in_stack_ffffffab;
  int iStack_51;
  int iStack_4d;
  undefined1 uStack_49;
  undefined4 local_40;
  int iStack_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int aiStack_29 [4];
  int local_19;
  int local_15;
  int local_11;
  int local_d;
  
  if (param_1[0xc] == 0) {
switchD_004073ef_default:
    return;
  }
  switch(param_1[1]) {
  case 0:
    iVar9 = *(int *)(DAT_00448fb4 + 0x2b8) + *(int *)(DAT_00448fb4 + 0x2c0) * -0x30;
    iVar6 = *DAT_004495c0;
    iVar8 = *(int *)(DAT_00448fb4 + 700) + *(int *)(DAT_00448fb4 + 0x2c4) * -0x18;
    FUN_0042f020(DAT_0044b9fc,*(int *)(iVar6 + 0x34c),*(short *)(iVar6 + 0x344) + iVar9,
                 *(short *)(iVar6 + 0x346) + iVar8,0x20);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x149) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x148);
    }
    FUN_004381e5(&DAT_00448b7c,(byte *)s_<C_5>_s_0044423c);
    iVar6 = *DAT_004495c0;
    sVar1 = *(short *)(iVar6 + 0x354);
    sVar2 = *(short *)(iVar6 + 0x350);
    iVar4 = FUN_0042d140(DAT_00448fb0,param_1[2],3);
    FUN_0042bb30(DAT_00448fb0,param_1[2],&DAT_00448b7c,(int)sVar2 + iVar9 + (int)sVar1 / 2,
                 *(short *)(iVar6 + 0x352) + 1 + iVar8 + (*(short *)(iVar6 + 0x356) - iVar4) / 2,
                 (int)*(short *)(iVar6 + 0x348),0x84,0);
    iStack_4d._1_3_ = 0xd0b;
    uStack_49 = 0;
    iVar6 = 0x149;
    do {
      puVar11 = (undefined4 *)
                (*(int *)((int)DAT_00449590 + 0x220c) + CONCAT13(uStack_49,iStack_4d._1_3_));
      puVar13 = &local_40;
      for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar13 = *puVar11;
        puVar11 = puVar11 + 1;
        puVar13 = puVar13 + 1;
      }
      *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
      *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
      if ((char)(local_40 >> 0x10) == '\0') {
        cVar7 = (char)(local_40 >> 8);
        if ((cVar7 == '\x01') || (cVar7 == '\x02')) {
          FUN_0042f020(DAT_0044b9fc,((int *)((int)register0x00000010 + -0x29))[local_40 >> 8 & 0xff]
                       ,local_11 + iVar9,local_d + iVar8,0);
        }
        if (cVar7 == '\0') {
          if (iVar6 < *(int *)(DAT_004495b4 + 0x10)) {
            pcVar18 = s_<C_6>_s_00444234;
          }
          else {
            FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar6
                        );
            pcVar18 = s_<C_6>_s_00444234;
          }
        }
        else {
          if (*(int *)(DAT_004495b4 + 0x10) <= iVar6) {
            FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar6
                        );
          }
          pcVar18 = s_<C_7>_s_0044422c;
        }
        FUN_004381e5(&DAT_00448b7c,(byte *)pcVar18);
        iVar4 = FUN_0042d140(DAT_00448fb0,param_1[7],3);
        FUN_0042bb30(DAT_00448fb0,param_1[7],&DAT_00448b7c,
                     local_19 / 2 + local_11 + (uint)(cVar7 == '\x02') + iVar9,
                     (local_15 - iVar4) / 2 + local_d + (uint)(cVar7 == '\x02') + iVar8,local_19,
                     0x84,0);
      }
      iVar4 = CONCAT13(uStack_49,iStack_4d._1_3_) + 0x3f;
      iStack_4d._1_3_ = (undefined3)iVar4;
      uStack_49 = (undefined1)((uint)iVar4 >> 0x18);
      iVar4 = iVar6 + -0x113;
      iVar6 = iVar6 + 1;
    } while (iVar4 < 0x39);
    return;
  case 1:
    iVar9 = *(int *)(DAT_00448fb4 + 0x2b8) + *(int *)(DAT_00448fb4 + 0x2c0) * -0x30;
    iVar6 = *DAT_004495c0;
    iVar8 = *(int *)(DAT_00448fb4 + 700) + *(int *)(DAT_00448fb4 + 0x2c4) * -0x18;
    FUN_0042f020(DAT_0044b9fc,*(int *)(iVar6 + 0x374),*(short *)(iVar6 + 0x36c) + iVar9,
                 *(short *)(iVar6 + 0x36e) + iVar8,0x20);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x152) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x151);
    }
    FUN_004381e5(&DAT_00448e1c,(byte *)s_<C_5>_s_0044423c);
    iVar6 = *DAT_004495c0;
    sVar1 = *(short *)(iVar6 + 0x37c);
    sVar2 = *(short *)(iVar6 + 0x378);
    iVar4 = FUN_0042d140(DAT_00448fb0,param_1[3],3);
    FUN_0042bb30(DAT_00448fb0,param_1[3],&DAT_00448e1c,(int)sVar2 + iVar9 + (int)sVar1 / 2,
                 *(short *)(iVar6 + 0x37a) + 1 + iVar8 + (*(short *)(iVar6 + 0x37e) - iVar4) / 2,
                 (int)*(short *)(iVar6 + 0x370),0x84,0);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x153) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x152);
    }
    FUN_004381e5(&DAT_00448e1c,(byte *)s_<C_8>_s_0044428c);
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0xf81);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    piVar10 = param_1;
    iVar6 = FUN_0042d140(DAT_00448fb0,param_1[8],3);
    FUN_0042bb30(DAT_00448fb0,param_1[8],&DAT_00448e1c,
                 CONCAT22(in_stack_ffffffa9,
                          CONCAT11(in_stack_ffffffa8,(char)((uint)in_stack_ffffffa4 >> 0x18))) / 2 +
                 iStack_51 + iVar9,((iStack_4d + iVar8) - iVar6) - 1,
                 (int)*(short *)(*DAT_004495c0 + 0x370),0x84,0);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x154) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x153);
    }
    FUN_004381e5(&DAT_00448e1c,(byte *)s_<C_8>_d_s_00444280);
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0xf81);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    iVar6 = *DAT_004495c0;
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    sVar1 = *(short *)(iVar6 + 0x370);
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    FUN_0042bb30(DAT_00448fb0,piVar10[8],&DAT_00448e1c,
                 CONCAT22(in_stack_ffffffa9,
                          CONCAT11(in_stack_ffffffa8,(char)((uint)in_stack_ffffffa4 >> 0x18))) / 2 +
                 iStack_51 + iVar9,in_stack_ffffffab + iStack_4d + 1 + iVar8,(int)sVar1,0x84,0);
    iVar6 = 0xf03;
    do {
      puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + iVar6);
      puVar13 = (undefined4 *)&stack0xffffff80;
      for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar13 = *puVar11;
        puVar11 = puVar11 + 1;
        puVar13 = puVar13 + 1;
      }
      *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
      *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
      if ((in_stack_ffffff82 == '\0') && ((in_stack_ffffff81 == 1 || (in_stack_ffffff81 == 2)))) {
        FUN_0042f020(DAT_0044b9fc,
                     *(int *)(&stack0xffffff97 +
                             (CONCAT11(in_stack_ffffff82,in_stack_ffffff81) & 0xff) * 4),
                     iStack_51 + iVar9,iStack_4d + iVar8,0);
      }
      iVar6 = iVar6 + 0x3f;
    } while (iVar6 < 0xf43);
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0xf81);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    local_40 = iStack_51 + 1 + iVar9;
    iStack_3c = iStack_4d + 1 + iVar8;
    local_34 = iStack_3c + -2 + in_stack_ffffffab;
    local_38 = ((DAT_00449214 + -900) *
               (CONCAT22(in_stack_ffffffa9,
                         CONCAT11(in_stack_ffffffa8,(char)((uint)in_stack_ffffffa4 >> 0x18))) + -2))
               / 0x834 + local_40;
    if (local_38 != local_40 && -1 < (int)(local_38 - local_40)) {
      FUN_0042ece0(DAT_0044b9fc,0x651d,&local_40);
    }
    if (*(int *)(DAT_004495b4 + 0x10) < 0x155) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x154);
    }
    FUN_004381e5(&DAT_00448e1c,(byte *)s_<C_8>_s_0044428c);
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x103e);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    piVar15 = piVar10;
    iVar6 = FUN_0042d140(DAT_00448fb0,piVar10[8],3);
    FUN_0042bb30(DAT_00448fb0,piVar10[8],&DAT_00448e1c,
                 CONCAT22(in_stack_ffffffa9,
                          CONCAT11(in_stack_ffffffa8,(char)((uint)in_stack_ffffffa4 >> 0x18))) / 2 +
                 iStack_51 + iVar9,((iStack_4d + iVar8) - iVar6) - 1,
                 (int)*(short *)(*DAT_004495c0 + 0x370),0x84,0);
    FUN_004381e5(&DAT_00448e1c,(byte *)s_<C_8>_d___00444274);
    iVar6 = *DAT_004495c0;
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x103e);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    sVar1 = *(short *)(iVar6 + 0x370);
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    FUN_0042bb30(DAT_00448fb0,piVar15[8],&DAT_00448e1c,
                 CONCAT22(in_stack_ffffffa9,
                          CONCAT11(in_stack_ffffffa8,(char)((uint)in_stack_ffffffa4 >> 0x18))) / 2 +
                 iStack_51 + iVar9,in_stack_ffffffab + iStack_4d + 1 + iVar8,(int)sVar1,0x84,0);
    iVar6 = 0xfc0;
    do {
      puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + iVar6);
      puVar13 = (undefined4 *)&stack0xffffff80;
      for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar13 = *puVar11;
        puVar11 = puVar11 + 1;
        puVar13 = puVar13 + 1;
      }
      *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
      *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
      if ((in_stack_ffffff82 == '\0') && ((in_stack_ffffff81 == 1 || (in_stack_ffffff81 == 2)))) {
        FUN_0042f020(DAT_0044b9fc,
                     *(int *)(&stack0xffffff97 +
                             (CONCAT11(in_stack_ffffff82,in_stack_ffffff81) & 0xff) * 4),
                     iStack_51 + iVar9,iStack_4d + iVar8,0);
      }
      iVar6 = iVar6 + 0x3f;
    } while (iVar6 < 0x1000);
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x103e);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    local_40 = iStack_51 + 1 + iVar9;
    iStack_3c = iStack_4d + 1 + iVar8;
    local_34 = iStack_3c + -2 + in_stack_ffffffab;
    local_38 = ((CONCAT22(in_stack_ffffffa9,
                          CONCAT11(in_stack_ffffffa8,(char)((uint)in_stack_ffffffa4 >> 0x18))) + -2)
               * DAT_0044924c) / 100 + local_40;
    if (local_38 != local_40 && -1 < (int)(local_38 - local_40)) {
      FUN_0042ece0(DAT_0044b9fc,0x651d,&local_40);
    }
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x107d);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    if (in_stack_ffffff82 == '\0') {
      piVar10 = (int *)(DAT_004495c4 + 0x300);
      piVar12 = &local_30;
      for (iVar6 = 0xc; iVar6 != 0; iVar6 = iVar6 + -1) {
        *piVar12 = *piVar10;
        piVar10 = piVar10 + 1;
        piVar12 = piVar12 + 1;
      }
      iVar6 = FUN_0042ab60(DAT_00449590,local_30,local_2c);
      if (in_stack_ffffff81 == 2) {
        if (iVar6 != 0x43) {
          iVar6 = *(int *)(*DAT_004495c0 + 0x380) + 1;
        }
        else {
          iVar6 = *(int *)(*DAT_004495c0 + 0x380) + 2;
        }
      }
      else {
        if (iVar6 != 0x43) goto LAB_00407db5;
        iVar6 = *(int *)(*DAT_004495c0 + 0x380);
      }
      if (iVar6 != -1) {
        FUN_0042f020(DAT_0044b9fc,iVar6,iStack_51 + iVar9,iStack_4d + iVar8,0);
      }
    }
LAB_00407db5:
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x107d);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    iVar6 = CONCAT22(in_stack_ffffffa9,
                     CONCAT11(in_stack_ffffffa8,(char)((uint)in_stack_ffffffa4 >> 0x18)));
    if (*(int *)(DAT_004495b4 + 0x10) < 0x156) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x155);
    }
    FUN_004381e5(&DAT_00448e1c,(byte *)s_<C_8>_s_0044428c);
    FUN_0042bb30(DAT_00448fb0,piVar15[8],&DAT_00448e1c,iVar6 + iStack_51 + 2 + iVar9,
                 iStack_4d + 2 + iVar8,(int)*(short *)(*DAT_004495c0 + 0x370),0x24,0);
    puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x10bc);
    puVar13 = (undefined4 *)&stack0xffffff80;
    for (iVar6 = 0xf; uVar19 = (undefined1)((uint)in_stack_ffffffa4 >> 0x18), iVar6 != 0;
        iVar6 = iVar6 + -1) {
      *puVar13 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar13 = puVar13 + 1;
    }
    *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
    if (in_stack_ffffff82 == '\0') {
      bVar14 = in_stack_ffffff81 == 2;
      if ((in_stack_ffffff81 == 1) || (in_stack_ffffff81 == 2)) {
        FUN_0042f020(DAT_0044b9fc,*(int *)(&stack0xffffff97 + (uint)in_stack_ffffff81 * 4),
                     iStack_51 + iVar9,iStack_4d + iVar8,0);
      }
      if (in_stack_ffffff81 == 0) {
        if (*(int *)(DAT_004495b4 + 0x10) < 0x157) {
          FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x156);
          pcVar18 = s_<C_6>_s_00444234;
        }
        else {
          pcVar18 = s_<C_6>_s_00444234;
        }
      }
      else {
        if (*(int *)(DAT_004495b4 + 0x10) < 0x157) {
          FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x156);
        }
        pcVar18 = s_<C_7>_s_0044422c;
      }
      FUN_004381e5(&DAT_00448e1c,(byte *)pcVar18);
      iVar4 = FUN_0042d140(DAT_00448fb0,piVar15[7],3);
      iVar6 = CONCAT22(in_stack_ffffffa9,CONCAT11(in_stack_ffffffa8,uVar19));
      FUN_0042bb30(DAT_00448fb0,piVar15[7],&DAT_00448e1c,
                   iVar6 / 2 + (uint)bVar14 + iStack_51 + iVar9,
                   (in_stack_ffffffab - iVar4) / 2 + (uint)bVar14 + iStack_4d + iVar8,iVar6,0x84,0);
    }
    return;
  case 2:
  case 3:
    iVar9 = *(int *)(DAT_00448fb4 + 0x2b8) + *(int *)(DAT_00448fb4 + 0x2c0) * -0x30;
    iVar6 = *DAT_004495c0;
    iVar8 = *(int *)(DAT_00448fb4 + 700) + *(int *)(DAT_00448fb4 + 0x2c4) * -0x18;
    FUN_0042f020(DAT_0044b9fc,*(int *)(iVar6 + 0x360),*(short *)(iVar6 + 0x358) + iVar9,
                 *(short *)(iVar6 + 0x35a) + iVar8,0x20);
    if (param_1[1] == 2) {
      if (*(int *)(DAT_004495b4 + 0x10) < 0x14e) {
        uVar16 = 0x14d;
LAB_0040806a:
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,uVar16);
      }
    }
    else {
      if (param_1[1] != 3) goto LAB_0040809d;
      if (*(int *)(DAT_004495b4 + 0x10) < 0x14f) {
        uVar16 = 0x14e;
        goto LAB_0040806a;
      }
    }
    FUN_004381e5(&DAT_00448b3c,(byte *)s_<C_5>_s_0044423c);
LAB_0040809d:
    sVar1 = *(short *)(*DAT_004495c0 + 0x368);
    sVar2 = *(short *)(*DAT_004495c0 + 0x364);
    iVar6 = *DAT_004495c0;
    iVar4 = FUN_0042d140(DAT_00448fb0,param_1[4],3);
    FUN_0042bb30(DAT_00448fb0,param_1[4],&DAT_00448b3c,(int)sVar2 + iVar9 + (int)sVar1 / 2,
                 *(short *)(iVar6 + 0x366) + 1 +
                 iVar8 + ((int)*(short *)(iVar6 + 0x36a) + iVar4 * -2) / 2,
                 *(short *)(iVar6 + 0x368) + -0xc,0x84,0);
    if (param_1[1] == 2) {
      in_stack_ffffffa4 = 0x39;
      iStack_4d = 0x3a00;
      uStack_49 = 0;
    }
    else if (param_1[1] == 3) {
      iStack_4d = 0x3c00;
      uStack_49 = 0;
      in_stack_ffffffa4 = 0x3b;
    }
    uVar3 = (undefined3)in_stack_ffffffa4;
    uVar19 = (undefined1)((uint)in_stack_ffffffa4 >> 0x18);
    if (in_stack_ffffffa4 <= CONCAT13(uStack_49,iStack_4d._1_3_)) {
      iVar6 = in_stack_ffffffa4 * 0x3f;
      iStack_51._1_3_ = (undefined3)iVar6;
      iStack_4d._0_1_ = (undefined1)((uint)iVar6 >> 0x18);
      iVar4 = in_stack_ffffffa4;
      iVar17 = in_stack_ffffffa4;
      do {
        puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + iVar6);
        puVar13 = &local_40;
        for (iVar5 = 0xf; iVar5 != 0; iVar5 = iVar5 + -1) {
          *puVar13 = *puVar11;
          puVar11 = puVar11 + 1;
          puVar13 = puVar13 + 1;
        }
        *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
        *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
        if ((char)(local_40 >> 0x10) == '\0') {
          cVar7 = (char)(local_40 >> 8);
          if ((cVar7 == '\x01') || (cVar7 == '\x02')) {
            iVar4 = iVar17;
            FUN_0042f020(DAT_0044b9fc,
                         ((int *)((int)register0x00000010 + -0x29))[local_40 >> 8 & 0xff],
                         local_11 + iVar9,local_d + iVar8,0x20);
            in_stack_ffffffa4 = CONCAT13(uVar19,uVar3);
            iVar17 = iVar4;
          }
          if (cVar7 == '\0') {
            iVar6 = (in_stack_ffffffa4 - iVar4) + 0x14f;
            if (iVar6 < *(int *)(DAT_004495b4 + 0x10)) {
              pcVar18 = s_<C_6>_s_00444234;
              iVar4 = iVar17;
            }
            else {
              FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                           iVar6);
              pcVar18 = s_<C_6>_s_00444234;
              iVar4 = iVar17;
            }
          }
          else {
            iVar6 = (in_stack_ffffffa4 - iVar4) + 0x14f;
            iVar4 = iVar17;
            if (*(int *)(DAT_004495b4 + 0x10) <= iVar6) {
              FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                           iVar6);
              iVar4 = iVar17;
            }
            pcVar18 = s_<C_7>_s_0044422c;
          }
          FUN_004381e5(&DAT_00448b3c,(byte *)pcVar18);
          iVar6 = FUN_0042d140(DAT_00448fb0,param_1[7],3);
          FUN_0042bb30(DAT_00448fb0,param_1[7],&DAT_00448b3c,
                       local_19 / 2 + local_11 + (uint)(cVar7 == '\x02') + iVar9,
                       (local_15 - iVar6) / 2 + local_d + (uint)(cVar7 == '\x02') + iVar8,local_19,
                       0x84,0);
          in_stack_ffffffa4 = CONCAT13(uVar19,uVar3);
          iVar17 = iVar4;
        }
        in_stack_ffffffa4 = in_stack_ffffffa4 + 1;
        iVar6 = CONCAT13((undefined1)iStack_4d,iStack_51._1_3_) + 0x3f;
        uVar3 = (undefined3)in_stack_ffffffa4;
        uVar19 = (undefined1)((uint)in_stack_ffffffa4 >> 0x18);
        iStack_51._1_3_ = (undefined3)iVar6;
        iStack_4d._0_1_ = (undefined1)((uint)iVar6 >> 0x18);
      } while (in_stack_ffffffa4 <= CONCAT13(uStack_49,iStack_4d._1_3_));
    }
    return;
  case 4:
    break;
  case 5:
    if (*param_1 != 0) {
      iVar9 = *(int *)(DAT_00448fb4 + 0x2b8) + *(int *)(DAT_00448fb4 + 0x2c0) * -0x30;
      iVar8 = *(int *)(DAT_00448fb4 + 700) + *(int *)(DAT_00448fb4 + 0x2c4) * -0x18;
      FUN_0042ee50(DAT_0044b9fc,*param_1,(int *)0x0,*(short *)(*DAT_004495c0 + 0x398) + iVar9,
                   *(short *)(*DAT_004495c0 + 0x39a) + iVar8,0x20);
      puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x113a);
      puVar13 = &local_40;
      for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
        *puVar13 = *puVar11;
        puVar11 = puVar11 + 1;
        puVar13 = puVar13 + 1;
      }
      *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
      *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
      cVar7 = (char)(local_40 >> 8);
      if ((char)(local_40 >> 0x10) == '\0') {
        bVar14 = cVar7 == '\x02';
        if ((cVar7 == '\x01') || (cVar7 == '\x02')) {
          FUN_0042f020(DAT_0044b9fc,((int *)((int)register0x00000010 + -0x29))[local_40 >> 8 & 0xff]
                       ,local_11 + iVar9,local_d + iVar8,0x20);
          cVar7 = (char)(local_40 >> 8);
        }
        if (cVar7 == '\0') {
          if (*(int *)(DAT_004495b4 + 0x10) < 0x177) {
            FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x176
                        );
            pcVar18 = s_<C_6>_s_00444234;
          }
          else {
            pcVar18 = s_<C_6>_s_00444234;
          }
        }
        else {
          if (*(int *)(DAT_004495b4 + 0x10) < 0x177) {
            FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x176
                        );
          }
          pcVar18 = s_<C_7>_s_0044422c;
        }
        FUN_004381e5(&DAT_004489fc,(byte *)pcVar18);
        iVar6 = FUN_0042d140(DAT_00448fb0,param_1[7],3);
        FUN_0042bb30(DAT_00448fb0,param_1[7],&DAT_004489fc,
                     local_19 / 2 + local_11 + (uint)bVar14 + iVar9,
                     (local_15 - iVar6) / 2 + local_d + (uint)bVar14 + iVar8,local_19,0x84,0);
      }
    }
    return;
  default:
    goto switchD_004073ef_default;
  }
  iVar9 = *(int *)(DAT_00448fb4 + 0x2b8) + *(int *)(DAT_00448fb4 + 0x2c0) * -0x30;
  iVar6 = *DAT_004495c0;
  iVar8 = *(int *)(DAT_00448fb4 + 700) + *(int *)(DAT_00448fb4 + 0x2c4) * -0x18;
  FUN_0042f020(DAT_0044b9fc,*(int *)(iVar6 + 0x38c),*(short *)(iVar6 + 900) + iVar9,
               *(short *)(iVar6 + 0x386) + iVar8,0x20);
  switch(param_1[10]) {
  case 8:
    if (*(int *)(DAT_004495b4 + 0x10) < 0x158) {
      uVar19 = 0x57;
LAB_0040842e:
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                   (uint)CONCAT21(1,uVar19));
    }
    break;
  default:
    goto switchD_004083a8_caseD_9;
  case 10:
    if (*(int *)(DAT_004495b4 + 0x10) < 0x159) {
      uVar19 = 0x58;
      goto LAB_0040842e;
    }
    break;
  case 0xc:
    if (*(int *)(DAT_004495b4 + 0x10) < 0x15a) {
      uVar19 = 0x59;
      goto LAB_0040842e;
    }
    break;
  case 0xe:
    if (DAT_0044920c == 0x41) {
      if (*(int *)(DAT_004495b4 + 0x10) < 0x15c) {
        uVar19 = 0x5b;
        goto LAB_0040842e;
      }
    }
    else if (*(int *)(DAT_004495b4 + 0x10) < 0x15b) {
      uVar19 = 0x5a;
      goto LAB_0040842e;
    }
  }
  FUN_004381e5(&DAT_004489bc,(byte *)s_<C_5>_s_0044423c);
switchD_004083a8_caseD_9:
  iVar6 = *DAT_004495c0;
  sVar1 = *(short *)(*DAT_004495c0 + 0x394);
  sVar2 = *(short *)(*DAT_004495c0 + 0x390);
  iVar4 = FUN_0042d140(DAT_00448fb0,param_1[4],3);
  FUN_0042bb30(DAT_00448fb0,param_1[4],&DAT_004489bc,(int)sVar2 + iVar9 + (int)sVar1 / 2,
               *(short *)(iVar6 + 0x392) + 1 +
               iVar8 + ((int)*(short *)(iVar6 + 0x396) + iVar4 * -2) / 2,
               *(short *)(iVar6 + 0x394) + -0xc,0x84,0);
  puVar11 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x10fb);
  puVar13 = &local_40;
  for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
    *puVar13 = *puVar11;
    puVar11 = puVar11 + 1;
    puVar13 = puVar13 + 1;
  }
  *(undefined2 *)puVar13 = *(undefined2 *)puVar11;
  *(undefined1 *)((int)puVar13 + 2) = *(undefined1 *)((int)puVar11 + 2);
  cVar7 = (char)(local_40 >> 8);
  if ((char)(local_40 >> 0x10) == '\0') {
    bVar14 = cVar7 == '\x02';
    if ((cVar7 == '\x01') || (cVar7 == '\x02')) {
      FUN_0042f020(DAT_0044b9fc,((int *)((int)register0x00000010 + -0x29))[local_40 >> 8 & 0xff],
                   local_11 + iVar9,local_d + iVar8,0x20);
      cVar7 = (char)(local_40 >> 8);
    }
    if (cVar7 == '\0') {
      if (*(int *)(DAT_004495b4 + 0x10) < 0x15d) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x15c);
        pcVar18 = s_<C_6>_s_00444234;
      }
      else {
        pcVar18 = s_<C_6>_s_00444234;
      }
    }
    else {
      if (*(int *)(DAT_004495b4 + 0x10) < 0x15d) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x15c);
      }
      pcVar18 = s_<C_7>_s_0044422c;
    }
    FUN_004381e5(&DAT_004489bc,(byte *)pcVar18);
    iVar6 = FUN_0042d140(DAT_00448fb0,param_1[7],3);
    FUN_0042bb30(DAT_00448fb0,param_1[7],&DAT_004489bc,
                 local_19 / 2 + local_11 + (uint)bVar14 + iVar9,
                 (local_15 - iVar6) / 2 + local_d + (uint)bVar14 + iVar8,local_19,0x84,0);
  }
  return;
}


