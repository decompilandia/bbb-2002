// ==== FUN_0040aa30 @ 0040aa30 size=2547


uint __thiscall FUN_0040aa30(void *this,int *param_1,int *param_2)

{
  uint *puVar1;
  char cVar2;
  int iVar3;
  bool bVar4;
  bool bVar5;
  int *piVar6;
  int *piVar7;
  ushort uVar8;
  BOOL BVar9;
  uint uVar10;
  char *pcVar11;
  int iVar12;
  uint uVar13;
  uint *puVar14;
  uint local_4;
  
  piVar7 = param_2;
  piVar6 = param_1;
  puVar1 = (uint *)((int)this + 0x3a0);
  puVar14 = puVar1;
  for (iVar12 = 9; iVar12 != 0; iVar12 = iVar12 + -1) {
    *puVar14 = 0;
    puVar14 = puVar14 + 1;
  }
  *puVar1 = 0;
  *(int *)((int)this + 0x3a8) = *param_1;
  *(int *)((int)this + 0x3ac) = param_1[1];
  iVar12 = param_1[7];
  local_4 = (uint)(param_1[5] == 1);
  bVar4 = false;
  if ((local_4 != 0) || (bVar5 = false, param_1[5] == 2)) {
    bVar5 = true;
  }
  if ((iVar12 == 1) || (iVar12 == 2)) {
    bVar4 = true;
  }
  if ((*(byte *)(param_2 + 1) & 2) != 0) {
    (**(code **)(*DAT_00448fb4 + 0x30))
              (*(undefined4 *)((int)param_2 + 0x3f),*(undefined4 *)((int)param_2 + 0x43),
               *(undefined4 *)((int)param_2 + 0x37),*(undefined4 *)((int)param_2 + 0x3b));
  }
  if ((piVar7[1] & 4U) == 0) {
    if ((piVar7[1] & 8U) != 0) {
      param_2 = DAT_004495c4;
      BVar9 = ClipCursor((RECT *)((int)this + 0x24));
      if (BVar9 != 0) {
        param_2[200] = *(int *)((int)this + 0x24);
        param_2[0xc9] = *(int *)((int)this + 0x28);
        param_2[0xca] = *(int *)((int)this + 0x2c);
        param_2[0xcb] = *(int *)((int)this + 0x30);
      }
    }
  }
  else {
    param_2 = DAT_004495c4;
    BVar9 = ClipCursor((RECT *)((int)piVar7 + 0x3f));
    if (BVar9 != 0) {
      param_2[200] = *(int *)((int)piVar7 + 0x3f);
      param_2[0xc9] = *(int *)((int)piVar7 + 0x43);
      param_2[0xca] = *(int *)((int)piVar7 + 0x47);
      param_2[0xcb] = *(int *)((int)piVar7 + 0x4b);
    }
  }
  if ((iVar12 == 3) && (*(int *)(*(int *)((int)this + 8) + 0x230) != 0)) {
    FUN_00409a60(*(int *)((int)this + 8));
    FUN_004035b0(DAT_004495b0,0x14,100);
    return *puVar1;
  }
  if (((piVar6[1] < (int)*(short *)(*DAT_004495c0 + 0x25a)) &&
      (iVar12 = FUN_00409cf0(*(void **)((int)this + 8),piVar6), iVar12 == 0)) &&
     (iVar12 = FUN_00407260(*(void **)((int)this + 0xc),piVar6), iVar12 == 0)) {
    uVar8 = FUN_0040cd10(0,DAT_00448fb4[0xae] + *piVar6,DAT_00448fb4[0xaf] + piVar6[1]);
    if (uVar8 == 0) {
      *(undefined4 *)((int)this + 0x3a4) = 0;
    }
    else {
      *(undefined4 *)((int)this + 0x3a4) = 4;
      *(ushort *)((int)this + 0x3b8) = uVar8;
      *(undefined2 *)((int)this + 0x3ba) =
           *(undefined2 *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)uVar8 * 4) + 8);
    }
  }
  else {
    iVar12 = FUN_0042ab60(DAT_00449590,*piVar6,piVar6[1]);
    if (iVar12 == 0xffff) {
      iVar12 = *DAT_004495c0;
      if (((int)*(short *)(iVar12 + 0x264) <= *piVar6) &&
         (*piVar6 < (int)*(short *)(iVar12 + 0x268) + (int)*(short *)(iVar12 + 0x264))) {
        if (((int)*(short *)(iVar12 + 0x266) <= piVar6[1]) &&
           (piVar6[1] < (int)*(short *)(iVar12 + 0x26a) + (int)*(short *)(iVar12 + 0x266))) {
          *(undefined4 *)((int)this + 0x3a4) = 3;
          goto LAB_0040acb6;
        }
      }
      *(undefined4 *)((int)this + 0x3a4) = 1;
    }
    else {
      *(undefined4 *)((int)this + 0x3a4) = 2;
      *(int *)((int)this + 0x3bc) = iVar12;
    }
  }
LAB_0040acb6:
  uVar10 = *(uint *)((int)this + 0x3a4);
  if (((uVar10 == 2) || ((*(byte *)(piVar7 + 1) & 1) == 0)) && (4 < uVar10))
  goto switchD_0040acd7_caseD_1;
  switch(uVar10) {
  case 0:
    if ((DAT_00449218 == 0) && (*(int *)(*(int *)((int)this + 8) + 0x230) == 0)) {
      if ((bVar5) || (bVar4)) {
        uVar10 = 2;
      }
      else {
        uVar10 = 0;
      }
      *puVar1 = uVar10;
      *(int *)((int)this + 0x3b0) = (DAT_00448fb4[0xae] + *piVar6) / 0x30;
      *(int *)((int)this + 0x3b4) = (DAT_00448fb4[0xaf] + piVar6[1]) / 0x18;
      FUN_0040ccb0((int)this);
      return *puVar1;
    }
  case 1:
    goto switchD_0040acd7_caseD_1;
  default:
    if ((*(byte *)(piVar7 + 1) & 1) == 0) goto switchD_0040acd7_caseD_1;
    break;
  case 3:
    if ((DAT_00449218 == 0) && (*(int *)(*(int *)((int)this + 8) + 0x230) == 0)) {
      if ((bVar5) || (bVar4)) {
        uVar10 = 2;
      }
      else {
        uVar10 = 0;
      }
      *puVar1 = uVar10;
      *(int *)((int)this + 0x3b0) =
           ((*piVar6 - (int)*(short *)(*DAT_004495c0 + 0x264)) *
           (*(int *)(DAT_00449598 + 0x20014) + -1)) / (*(short *)(*DAT_004495c0 + 0x268) + -1);
      *(int *)((int)this + 0x3b4) =
           ((piVar6[1] - (int)*(short *)(*DAT_004495c0 + 0x266)) *
           (*(int *)(DAT_00449598 + 0x20018) + -1)) / (*(short *)(*DAT_004495c0 + 0x26a) + -1);
      FUN_0040ccb0((int)this);
      return *puVar1;
    }
    goto switchD_0040acd7_caseD_1;
  case 4:
    if (DAT_00449218 != 0) goto switchD_0040acd7_caseD_1;
    if (*(int *)(*(int *)((int)this + 8) + 0x230) == 0) {
      *puVar1 = -(uint)bVar4 & 2;
      *(int *)((int)this + 0x3b0) = (DAT_00448fb4[0xae] + *piVar6) / 0x30;
      *(int *)((int)this + 0x3b4) = (DAT_00448fb4[0xaf] + piVar6[1]) / 0x18;
      FUN_0040ccb0((int)this);
    }
    if (local_4 == 0) goto switchD_0040acd7_caseD_1;
    uVar8 = *(ushort *)((int)this + 0x3b8);
    if ((uVar8 == 0) || (0xc < uVar8)) {
      FUN_00409060(*(void **)((int)this + 8),2,uVar8,*piVar6,piVar6[1]);
      iVar12 = 0x14;
    }
    else {
      FUN_00409060(*(void **)((int)this + 8),0,uVar8,*piVar6,piVar6[1]);
      iVar12 = 0x14;
    }
    goto LAB_0040b408;
  }
  iVar12 = *piVar7;
  switch(iVar12) {
  case 0x25:
    if (*(int *)(*(int *)((int)this + 0xc) + 0x30) != 0) goto switchD_0040acd7_caseD_1;
    FUN_00404330();
    FUN_00406e90(*(void **)((int)this + 0xc),5);
    FUN_00409a60(*(int *)((int)this + 8));
    iVar12 = 0x14;
    goto LAB_0040b408;
  case 0x26:
    if (*(int *)(*(int *)((int)this + 0xc) + 0x30) != 0) goto switchD_0040acd7_caseD_1;
    FUN_00404330();
    FUN_00406e90(*(void **)((int)this + 0xc),0);
  case 0x28:
    FUN_00409a60(*(int *)((int)this + 8));
    iVar12 = 0x14;
    goto LAB_0040b408;
  case 0x27:
    if (DAT_00449218 == 0) {
      FUN_00404330();
      FUN_00409a60(*(int *)((int)this + 8));
      iVar12 = 0x15;
    }
    else {
      FUN_00404340();
      if (DAT_004495b4[4] < 0x139) {
        pcVar11 = (char *)FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,
                                       0x4a,0xa412,0x138);
      }
      else {
        pcVar11 = *(char **)(*DAT_004495b4 + 0x9c0);
      }
      FUN_004066e0(*(void **)((int)this + 4),pcVar11,-1,1);
      iVar12 = 0x15;
    }
    goto LAB_0040b408;
  case 0x29:
  case 0x2a:
  case 0x2b:
  case 0x2c:
  case 0x2d:
  case 0x2e:
  case 0x2f:
  case 0x30:
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
    iVar3 = *(int *)((int)this + 8);
    cVar2 = *(char *)(iVar3 + -0x620 + iVar12 * 0x28);
    if (cVar2 == '\x13') {
      if (*(int *)(iVar3 + 0x234) == 0) {
        FUN_00409a60(iVar3);
        FUN_00409060(*(void **)((int)this + 8),1,0,-1,-1);
        *(undefined4 *)((int)this + 0x3a4) = 2;
        iVar12 = 0x14;
        *puVar1 = 0;
        *(int *)((int)this + 0x3bc) = *piVar7;
      }
      else {
        *(undefined4 *)((int)this + 0x3a4) = 2;
        *puVar1 = 4;
        *(int *)((int)this + 0x3bc) = *piVar7;
        *(undefined2 *)((int)this + 0x3c0) = *(undefined2 *)(iVar3 + -0x620 + *piVar7 * 0x28);
        *(undefined2 *)((int)this + 0x3b8) = *(undefined2 *)(iVar3 + 0x22c);
        *(undefined2 *)((int)this + 0x3ba) = *(undefined2 *)(iVar3 + -0x5fe + *piVar7 * 0x28);
        FUN_00409a60(iVar3);
        iVar12 = 0x14;
      }
    }
    else if (cVar2 == '\"') {
      *(undefined4 *)((int)this + 0x3a4) = 2;
      *puVar1 = 4;
      *(int *)((int)this + 0x3bc) = *piVar7;
      *(undefined2 *)((int)this + 0x3c0) = *(undefined2 *)(iVar3 + -0x620 + *piVar7 * 0x28);
      *(undefined2 *)((int)this + 0x3b8) = *(undefined2 *)(iVar3 + 0x22c);
      *(undefined2 *)((int)this + 0x3ba) =
           *(undefined2 *)
            (*(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(iVar3 + 0x22c) * 4) + 8);
      *(uint *)((int)this + 0x3b0) =
           (uint)(byte)(&DAT_00444144)[*(ushort *)(iVar3 + -0x5fe + *piVar7 * 0x28)];
      *(uint *)((int)this + 0x3b4) =
           (uint)(byte)(&DAT_00444154)[*(ushort *)(iVar3 + -0x5fe + *piVar7 * 0x28)];
      FUN_00409a60(iVar3);
      iVar12 = 0x14;
    }
    else {
      *(undefined4 *)((int)this + 0x3a4) = 2;
      *puVar1 = 4;
      *(int *)((int)this + 0x3bc) = *piVar7;
      *(undefined2 *)((int)this + 0x3c0) = *(undefined2 *)(iVar3 + -0x620 + *piVar7 * 0x28);
      *(undefined2 *)((int)this + 0x3b8) = *(undefined2 *)(iVar3 + 0x22c);
      *(undefined2 *)((int)this + 0x3ba) =
           *(undefined2 *)
            (*(int *)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(iVar3 + 0x22c) * 4) + 8);
      FUN_00409a60(iVar3);
      iVar12 = 0x14;
    }
    goto LAB_0040b408;
  case 0x35:
    FUN_004070e0(*(void **)((int)this + 0xc),1);
    break;
  case 0x36:
    FUN_004070e0(*(void **)((int)this + 0xc),2);
    break;
  case 0x37:
    FUN_004070e0(*(void **)((int)this + 0xc),3);
    break;
  case 0x38:
  case 0x3a:
  case 0x3c:
  case 0x46:
    FUN_00404340();
    goto LAB_0040b3fc;
  case 0x39:
    DAT_004491e4 = 3;
LAB_0040b3fc:
    FUN_00406ef0(*(int *)((int)this + 0xc));
    break;
  case 0x3b:
    FUN_00406ef0(*(int *)((int)this + 0xc));
    FUN_0040fe30();
    DAT_004491e4 = 0x10;
    break;
  case 0x3d:
  case 0x3e:
    FUN_004035b0(DAT_004495b0,0x13,100);
  case 0x3f:
    FUN_00406f50(piVar6,*piVar7);
    return *puVar1;
  case 0x40:
  case 0x41:
    FUN_004035b0(DAT_004495b0,0x13,100);
  case 0x42:
    FUN_00407040(piVar6,*piVar7);
    return *puVar1;
  case 0x43:
    DAT_00449224 = 1 - DAT_00449224;
    if (DAT_00449224 == 0) {
      FUN_00404370();
    }
    else {
      FUN_004043d0();
    }
    break;
  case 0x44:
    FUN_004070e0(*(void **)((int)this + 0xc),0);
    break;
  case 0x45:
    FUN_00406ef0(*(int *)((int)this + 0xc));
    FUN_004035b0(DAT_004495b0,0x13,100);
    DAT_004491e4 = *(undefined4 *)(*(int *)((int)this + 0xc) + 0x28);
    iVar12 = 1;
    DAT_004491e8 = *(undefined4 *)(*(int *)((int)this + 0xc) + 0x2c);
    do {
      if ((&DAT_004491cc)[iVar12] != '\0') {
        param_1 = (int *)((uint)param_1 & 0xffffff00);
        (**(code **)(**(int **)(*(int *)(DAT_0044958c + 0x40) + iVar12 * 4) + 4))(&param_1,1);
        (**(code **)(**(int **)(*(int *)(DAT_0044958c + 0x40) + iVar12 * 4) + 8))(&local_4,1);
        (**(code **)(**(int **)(*(int *)(DAT_0044958c + 0x40) + iVar12 * 4) + 0x24))();
      }
      iVar12 = iVar12 + 1;
    } while (iVar12 < 0xd);
    return *puVar1;
  case 0x47:
  case 0x48:
  case 0x49:
  case 0x4a:
  case 0x4b:
  case 0x4c:
  case 0x4d:
  case 0x4e:
  case 0x4f:
  case 0x50:
  case 0x51:
    if (DAT_00449218 != 0) goto switchD_0040acd7_caseD_1;
    uVar13 = (uint)((int)(DAT_004491dc & 0xffff) < iVar12 + -0x45) + iVar12 + -0x46;
    uVar10 = uVar13 & 0xffff;
    if ((&DAT_004491cc)[uVar10] != '\0') {
      *(undefined4 *)((int)this + 0x3a4) = 2;
      *puVar1 = 3;
      *(int *)((int)this + 0x3bc) = *piVar7;
      *(short *)((int)this + 0x3b8) = (short)uVar13;
      *(undefined2 *)((int)this + 0x3ba) =
           *(undefined2 *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + uVar10 * 4) + 8);
      FUN_00409a60(*(int *)((int)this + 8));
    }
    iVar12 = 0x14;
    goto LAB_0040b408;
  default:
    goto switchD_0040acd7_caseD_1;
  }
  iVar12 = 0x13;
LAB_0040b408:
  FUN_004035b0(DAT_004495b0,iVar12,100);
switchD_0040acd7_caseD_1:
  return *puVar1;
}


