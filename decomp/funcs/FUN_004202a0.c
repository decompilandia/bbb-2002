// ==== FUN_004202a0 @ 004202a0 size=2490


int __thiscall FUN_004202a0(void *this,ushort param_1,char *param_2)

{
  ushort uVar1;
  int *piVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  char cVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  byte *pbVar10;
  ushort *puVar11;
  bool bVar12;
  int local_10;
  int local_8;
  
  local_10 = 0;
  piVar2 = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)param_1 * 4);
  switch((short)piVar2[2]) {
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
    local_8 = 0xb;
    pbVar10 = (byte *)(param_2 + 1);
    do {
      iVar5 = local_8 * 3 + 0x10b;
      if (local_8 != 0xe) {
        iVar4 = *(int *)((int)this + (uint)param_1 * 4 + 0x128);
        if ((*(short *)(*DAT_004495c0 + 0x14 + iVar5 * 8) * 1000 <= iVar4) &&
           (iVar4 < *(short *)(*DAT_004495c0 + 0x16 + iVar5 * 8) * 1000)) {
          if (param_1 != (ushort)DAT_004491dc) goto LAB_004203a0;
          if (((local_8 != 0x16) && (local_8 != 0x12)) && (local_8 != 0x13)) {
            if (local_8 == 0x11) {
              if (799999 < iVar4) {
LAB_004203a0:
                uVar1 = *(ushort *)((int)this + 10);
                if (uVar1 < 7) {
                  if (param_1 < 7) goto LAB_004203bc;
                  if (6 < uVar1) goto LAB_004203b6;
                }
                else {
LAB_004203b6:
                  if (6 < param_1) {
LAB_004203bc:
                    if (((local_8 == 0x10) || (local_8 == 0x11)) || (local_8 == 0x12))
                    goto LAB_00420628;
                  }
                }
                if (((local_8 != 0x13) ||
                    ((((DAT_004491dc._2_2_ != 0 && (DAT_004491e0 == 0)) && (DAT_004491da != param_1)
                      ) && (*(char *)(uVar1 + 0x1d1 + (int)piVar2) == '\0')))) &&
                   (((local_8 != 0x16 && (local_8 != 0x12)) ||
                    (*(int *)((int)this + local_8 * 4 + 0x7c) < 0x3e9)))) {
                  if (local_8 == 0x14) {
                    iVar4 = 0;
                    if (0 < *(int *)((int)this + 0x1f0)) {
                      puVar11 = (ushort *)((int)this + 0x6a);
                      do {
                        if (*puVar11 == param_1) break;
                        iVar4 = iVar4 + 1;
                        puVar11 = puVar11 + 4;
                      } while (iVar4 < *(int *)((int)this + 0x1f0));
                    }
                    if (iVar4 != *(int *)((int)this + 0x1f0)) goto LAB_00420490;
                  }
                  else if (local_8 == 0xd) {
                    if ((*(short *)((int)piVar2 + 0xe) == 0x20) ||
                       (*(short *)((int)piVar2 + 0xe) == 0x22)) {
LAB_00420490:
                      pbVar10[-1] = (byte)local_8;
                      if ((*(int *)((int)this + 0x20c) <
                           *(short *)(*DAT_004495c0 + iVar5 * 8) * 1000) ||
                         (*(short *)(*DAT_004495c0 + iVar5 * 8 + 2) * 1000 <=
                          *(int *)((int)this + 0x20c))) {
                        bVar7 = 0;
                      }
                      else {
                        bVar7 = 1;
                      }
                      bVar7 = (*pbVar10 ^ bVar7) & 1 ^ *pbVar10;
                      *pbVar10 = bVar7;
                      if ((*(int *)((int)this + 0x208) <
                           *(short *)(*DAT_004495c0 + 4 + iVar5 * 8) * 1000) ||
                         (*(short *)(*DAT_004495c0 + 6 + iVar5 * 8) * 1000 <=
                          *(int *)((int)this + 0x208))) {
                        cVar6 = '\0';
                      }
                      else {
                        cVar6 = '\x01';
                      }
                      bVar9 = cVar6 << 1;
                      *pbVar10 = bVar9 | bVar7 & 0xfd;
                      if ((*(int *)((int)this + 0x1fc) <
                           *(short *)(*DAT_004495c0 + 8 + iVar5 * 8) * 1000) ||
                         (*(short *)(*DAT_004495c0 + 10 + iVar5 * 8) * 1000 <=
                          *(int *)((int)this + 0x1fc))) {
                        cVar6 = '\0';
                      }
                      else {
                        cVar6 = '\x01';
                      }
                      bVar8 = cVar6 << 2;
                      *pbVar10 = bVar8 | bVar9 | bVar7 & 0xf9;
                      if ((*(int *)((int)this + 0x200) <
                           *(short *)(*DAT_004495c0 + 0xc + iVar5 * 8) * 1000) ||
                         (*(short *)(*DAT_004495c0 + 0xe + iVar5 * 8) * 1000 <=
                          *(int *)((int)this + 0x200))) {
                        cVar6 = '\0';
                      }
                      else {
                        cVar6 = '\x01';
                      }
                      *pbVar10 = cVar6 << 3 | bVar8 | bVar9 | bVar7 & 0xf1;
                      if ((*(int *)((int)this + 0x204) <
                           *(short *)(*DAT_004495c0 + 0x10 + iVar5 * 8) * 1000) ||
                         (*(short *)(*DAT_004495c0 + 0x12 + iVar5 * 8) * 1000 <=
                          *(int *)((int)this + 0x204))) {
                        cVar3 = '\0';
                      }
                      else {
                        cVar3 = '\x01';
                      }
                      local_10 = local_10 + 1;
                      *pbVar10 = cVar3 << 4 | cVar6 << 3 | bVar8 | bVar9 | bVar7 & 0xe1;
                      pbVar10 = pbVar10 + 2;
                    }
                  }
                  else if (local_8 != 0x12) goto LAB_00420490;
                }
              }
            }
            else if ((local_8 != 0xb) || (199999 < iVar4)) goto LAB_004203a0;
          }
        }
      }
LAB_00420628:
      local_8 = local_8 + 1;
      if (0x17 < local_8) {
        return local_10;
      }
    } while( true );
  default:
    goto switchD_004202e6_caseD_d;
  case 0x14:
  case 0x21:
  case 0x24:
  case 0x25:
  case 0x26:
  case 0x28:
  case 0x29:
  case 0x3d:
  case 0x3e:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    *param_2 = '\'';
    bVar7 = param_2[1] | 0x1f;
    break;
  case 0x15:
    iVar5 = (**(code **)(*piVar2 + 0x34))(1);
    if ((((iVar5 == 0) && (iVar5 = (**(code **)(*piVar2 + 0x34))(2), iVar5 == 0)) &&
        (iVar5 = (**(code **)(*piVar2 + 0x34))(3), iVar5 == 0)) &&
       (iVar5 = (**(code **)(*piVar2 + 0x34))(4), iVar5 == 0)) {
      return 0;
    }
    bVar8 = param_2[1];
    *param_2 = '\x1e';
    bVar9 = bVar8 | 0xf;
    param_2[1] = bVar9;
    if ((*(int *)((int)this + 0x204) < *(short *)(*DAT_004495c0 + 0xabc) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xabe) * 1000 <= *(int *)((int)this + 0x204))) {
LAB_00420bcf:
      bVar7 = 0;
      bVar9 = bVar9 & 0xef;
    }
    else {
      bVar7 = 0x10;
      bVar9 = bVar8 & 0xef | 0xf;
    }
    goto LAB_00420c3f;
  case 0x17:
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
  case 0x1f:
  case 0x20:
  case 0x22:
  case 0x23:
  case 0x34:
  case 0x35:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    *param_2 = '(';
    bVar7 = param_2[1] | 0x1f;
    break;
  case 0x30:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    piVar2 = *(int **)(*(int *)(DAT_0044958c + 0x40) + 0x54);
    iVar5 = (**(code **)(*piVar2 + 0x34))(1);
    if (iVar5 != 0) {
      return 0;
    }
    iVar5 = (**(code **)(*piVar2 + 0x34))(2);
    if (iVar5 != 0) {
      return 0;
    }
    iVar5 = (**(code **)(*piVar2 + 0x34))(3);
    if (iVar5 != 0) {
      return 0;
    }
    iVar5 = (**(code **)(*piVar2 + 0x34))(4);
    if (iVar5 != 0) {
      return 0;
    }
    bVar7 = param_2[1];
    *param_2 = '\x1d';
    param_2[1] = bVar7 | 1;
    if ((*(int *)((int)this + 0x208) < *(short *)(*DAT_004495c0 + 0xaa8) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xaaa) * 1000 <= *(int *)((int)this + 0x208))) {
      cVar6 = '\0';
    }
    else {
      cVar6 = '\x01';
    }
    bVar9 = cVar6 << 1;
    param_2[1] = bVar9 | bVar7 & 0xfd | 1;
    if ((*(int *)((int)this + 0x1fc) < *(short *)(*DAT_004495c0 + 0xaac) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xaae) * 1000 <= *(int *)((int)this + 0x1fc))) {
      bVar8 = 0;
    }
    else {
      bVar8 = 1;
    }
    bVar8 = (bVar8 | 2) << 2;
    param_2[1] = bVar8 | bVar9 | bVar7 & 0xf9 | 1;
    if ((*(int *)((int)this + 0x204) < *(short *)(*DAT_004495c0 + 0xab0) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xab2) * 1000 <= *(int *)((int)this + 0x204))) {
      cVar6 = '\0';
    }
    else {
      cVar6 = '\x01';
    }
    param_2[1] = cVar6 << 4 | bVar8 | bVar9 | bVar7 & 0xe9 | 1;
    return 1;
  case 0x31:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    *param_2 = '$';
    bVar7 = param_2[1] | 0x1f;
    break;
  case 0x32:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    bVar7 = param_2[1];
    *param_2 = '\x1b';
    param_2[1] = bVar7 | 1;
    if ((*(int *)((int)this + 0x208) < *(short *)(*DAT_004495c0 + 0xab4) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xab6) * 1000 <= *(int *)((int)this + 0x208))) {
      cVar6 = '\0';
    }
    else {
      cVar6 = '\x01';
    }
    bVar7 = cVar6 << 1 | bVar7 & 0xfd | 1;
    param_2[1] = bVar7;
    if ((*(short *)(*DAT_004495c0 + 0xab8) * 1000 <= *(int *)((int)this + 0x1fc)) &&
       (*(int *)((int)this + 0x1fc) < *(short *)(*DAT_004495c0 + 0xaba) * 1000)) {
      bVar9 = 1;
      goto LAB_00420a6b;
    }
    goto LAB_00420a69;
  case 0x33:
    if (piVar2[0x16] != 0) {
      return 0;
    }
    bVar12 = *(ushort *)((int)this + 10) != DAT_004491da;
    bVar8 = param_2[1];
    bVar9 = bVar8 | 0xf;
    param_2[1] = bVar9;
    *param_2 = (bVar12 - 1U & 0xfd) + 0x21;
    if ((*(int *)((int)this + 0x204) < *(short *)(*DAT_004495c0 + 0xabc) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xabe) * 1000 <= *(int *)((int)this + 0x204))) goto LAB_00420bcf;
    bVar7 = 0x10;
    bVar9 = bVar8 & 0xef | 0xf;
    goto LAB_00420c3f;
  case 0x36:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    bVar7 = param_2[1];
    *param_2 = '\"';
    param_2[1] = bVar7 | 1;
    if ((*(int *)((int)this + 0x208) < *(short *)(*DAT_004495c0 + 0xa98) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xa9a) * 1000 <= *(int *)((int)this + 0x208))) {
      cVar6 = '\0';
    }
    else {
      cVar6 = '\x01';
    }
    bVar7 = cVar6 << 1 | bVar7 & 0xfd | 1;
    param_2[1] = bVar7;
    if ((*(short *)(*DAT_004495c0 + 0xa9c) * 1000 <= *(int *)((int)this + 0x1fc)) &&
       (*(int *)((int)this + 0x1fc) < *(short *)(*DAT_004495c0 + 0xa9e) * 1000)) {
      bVar9 = 1;
      goto LAB_00420a6b;
    }
LAB_00420a69:
    bVar9 = 0;
LAB_00420a6b:
    param_2[1] = (bVar9 | 6) << 2 | bVar7 & 0xfb;
    return 1;
  case 0x37:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    bVar7 = param_2[1];
    *param_2 = '%';
    param_2[1] = bVar7 | 3;
    if ((*(int *)((int)this + 0x1fc) < *(short *)(*DAT_004495c0 + 0xaa0) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xaa2) * 1000 <= *(int *)((int)this + 0x1fc))) {
      cVar6 = '\0';
    }
    else {
      cVar6 = '\x01';
    }
    param_2[1] = cVar6 << 2 | bVar7 & 0xfb | 3;
    if ((*(int *)((int)this + 0x200) < *(short *)(*DAT_004495c0 + 0xaa4) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xaa6) * 1000 <= *(int *)((int)this + 0x200))) {
      bVar9 = 0;
    }
    else {
      bVar9 = 1;
    }
    param_2[1] = (bVar9 | 2) << 3 | cVar6 << 2 | bVar7 & 0xf3 | 3;
    goto LAB_00420c44;
  case 0x38:
  case 0x3c:
    bVar9 = param_2[1];
    *param_2 = '&';
    param_2[1] = bVar9 | 3;
    if ((*(int *)((int)this + 0x1fc) < *(short *)(*DAT_004495c0 + 0xac0) * 1000) ||
       (*(short *)(*DAT_004495c0 + 0xac2) * 1000 <= *(int *)((int)this + 0x1fc))) {
      bVar7 = 0;
    }
    else {
      bVar7 = 1;
    }
    bVar7 = (bVar7 | 6) << 2;
    bVar9 = bVar9 & 0xfb | 3;
LAB_00420c3f:
    bVar7 = bVar7 | bVar9;
    break;
  case 0x39:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    *param_2 = '\x1c';
    bVar7 = param_2[1] | 0x1f;
    break;
  case 0x3a:
    if ((short)piVar2[0x11] != 0) {
      return 0;
    }
    *param_2 = '\x19';
    bVar7 = param_2[1] | 0x1f;
  }
  param_2[1] = bVar7;
LAB_00420c44:
  local_10 = 1;
switchD_004202e6_caseD_d:
  return local_10;
}


