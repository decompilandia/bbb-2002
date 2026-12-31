// ==== FUN_00401b90 @ 00401b90 size=2671


undefined4 __thiscall FUN_00401b90(void *this,uint param_1)

{
  byte bVar1;
  short sVar2;
  void *this_00;
  ushort uVar3;
  uint uVar4;
  undefined2 *puVar5;
  ushort *puVar6;
  int *extraout_ECX;
  int *piVar7;
  int *piVar8;
  void *this_01;
  ushort *puVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  byte *pbVar13;
  byte local_34;
  undefined2 local_33;
  int local_30;
  int *local_2c;
  uint local_28;
  ushort *local_24;
  uint local_20;
  void *local_1c;
  void *local_18;
  int *local_14;
  int local_10;
  int local_c;
  byte local_8;
  undefined2 local_7;
  undefined2 local_5;
  
  iVar11 = *(int *)(*DAT_004495c0 + 0xe14);
  local_1c = this;
  uVar4 = FUN_004378e0(DAT_004495ac,1000);
  if ((int)uVar4 < iVar11) {
    iVar11 = 0;
    local_28 = param_1 & 0xffff;
    local_30 = 0;
    this_01 = *(void **)(*(int *)((int)DAT_0044958c + 0x40) + local_28 * 4);
    local_20 = 0;
    switch(*(undefined4 *)((int)this + local_28 * 4 + 0x34)) {
    case 1:
      local_14 = (int *)((int)this_01 + 300);
      uVar4 = 1;
      puVar5 = &DAT_00448200;
      do {
        if (((&DAT_004491cc)[uVar4] != '\0') && (uVar4 != local_28)) {
          if (*local_14 < 750000) {
            local_30 = iVar11 + 1;
            puVar5 = puVar5 + 1;
            if (0 < iVar11) {
              puVar6 = &DAT_004481fe + iVar11;
              do {
                if (*(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128) <= *local_14) break;
                puVar6[1] = *puVar6;
                iVar11 = iVar11 + -1;
                puVar6 = puVar6 + -1;
              } while (0 < iVar11);
            }
            (&DAT_00448200)[iVar11] = (short)uVar4;
            iVar11 = local_30;
          }
          if ((799999 < *local_14) && (*local_14 < 900000)) {
            iVar11 = iVar11 + 1;
            *puVar5 = (short)uVar4;
            puVar5 = puVar5 + 1;
            local_30 = iVar11;
            local_20 = uVar4;
          }
        }
        uVar4 = uVar4 + 1;
        local_14 = local_14 + 1;
      } while ((int)uVar4 < 0xd);
      break;
    case 2:
      piVar7 = (int *)((int)this_01 + 300);
      local_2c = (int *)0x1;
      do {
        if (((&DAT_004491cc)[(int)local_2c] != '\0') && (local_2c != (int *)local_28)) {
          if ((ushort)param_1 < 7) {
            if (6 < (int)local_2c) {
LAB_00401d01:
              iVar10 = iVar11;
              if (*piVar7 < 750000) {
                iVar10 = iVar11 + 1;
                if (0 < iVar11) {
                  puVar6 = &DAT_004481fe + iVar11;
                  do {
                    if (*piVar7 <= *(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128)) break;
                    puVar6[1] = *puVar6;
                    iVar11 = iVar11 + -1;
                    puVar6 = puVar6 + -1;
                  } while (0 < iVar11);
                }
                (&DAT_00448200)[iVar11] = (short)local_2c;
                local_30 = iVar10;
              }
              iVar11 = iVar10;
              if ((799999 < *piVar7) && (*piVar7 < 900000)) {
                iVar11 = iVar10 + 1;
                if (0 < iVar10) {
                  puVar6 = &DAT_004481fe + iVar10;
                  do {
                    if (*piVar7 <= *(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128)) break;
                    puVar6[1] = *puVar6;
                    iVar10 = iVar10 + -1;
                    puVar6 = puVar6 + -1;
                  } while (0 < iVar10);
                }
                (&DAT_00448200)[iVar10] = (short)local_2c;
                local_30 = iVar11;
                local_20 = (uint)local_2c;
              }
            }
          }
          else if ((int)local_2c < 7) goto LAB_00401d01;
        }
        local_2c = (int *)((int)local_2c + 1);
        piVar7 = piVar7 + 1;
      } while ((int)local_2c < 0xd);
      local_14 = (int *)((int)this_01 + 300);
      uVar4 = 1;
      iVar10 = iVar11;
      do {
        if (((&DAT_004491cc)[uVar4] != '\0') && (uVar4 != local_28)) {
          if ((ushort)param_1 < 7) {
            if ((int)uVar4 < 7) {
LAB_00401df3:
              if (*local_14 < 400000) {
                local_30 = iVar10 + 1;
                if (iVar11 < iVar10) {
                  puVar6 = &DAT_004481fe + iVar10;
                  do {
                    if (*local_14 <= *(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128)) break;
                    puVar6[1] = *puVar6;
                    iVar10 = iVar10 + -1;
                    puVar6 = puVar6 + -1;
                  } while (iVar11 < iVar10);
                }
                (&DAT_00448200)[iVar10] = (short)uVar4;
                iVar10 = local_30;
              }
            }
          }
          else if (6 < (int)uVar4) goto LAB_00401df3;
        }
        uVar4 = uVar4 + 1;
        local_14 = local_14 + 1;
      } while ((int)uVar4 < 0xd);
      break;
    case 3:
      local_2c = (int *)0x1;
      piVar7 = (int *)((int)this_01 + 300);
      iVar11 = 0;
      do {
        iVar10 = iVar11;
        if (((&DAT_004491cc)[(int)local_2c] != '\0') && (local_2c != (int *)local_28)) {
          iVar10 = iVar11 + 1;
          if (0 < iVar11) {
            puVar6 = &DAT_004482a6 + iVar11;
            do {
              if (*piVar7 <= *(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128)) break;
              puVar6[1] = *puVar6;
              iVar11 = iVar11 + -1;
              puVar6 = puVar6 + -1;
            } while (0 < iVar11);
          }
          (&DAT_004482a8)[iVar11] = (short)local_2c;
          if (799999 < *piVar7) {
            local_20 = (uint)local_2c;
          }
        }
        local_2c = (int *)((int)local_2c + 1);
        piVar7 = piVar7 + 1;
        iVar11 = iVar10;
      } while ((int)local_2c < 0xd);
      iVar11 = iVar10 / 3;
      iVar12 = 0;
      if (0 < iVar11) {
        puVar9 = &DAT_00448200;
        puVar6 = &DAT_004482a8;
        local_10 = iVar11;
        do {
          if (*(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128) < 750000) {
            *puVar9 = *puVar6;
            local_30 = local_30 + 1;
            puVar9 = puVar9 + 1;
          }
          puVar6 = puVar6 + 1;
          local_10 = local_10 + -1;
          iVar12 = iVar11;
        } while (local_10 != 0);
      }
      if (iVar12 < iVar10) {
        puVar6 = &DAT_004482a8 + iVar12;
        iVar10 = iVar10 - iVar12;
        puVar9 = &DAT_00448200 + local_30;
        do {
          if (*(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128) < 400000) {
            *puVar9 = *puVar6;
            local_30 = local_30 + 1;
            puVar9 = puVar9 + 1;
          }
          puVar6 = puVar6 + 1;
          iVar10 = iVar10 + -1;
        } while (iVar10 != 0);
      }
      if (((ushort)local_20 != 0) &&
         (*(int *)((int)this_01 + (local_20 & 0xffff) * 4 + 0x128) < 900000)) {
        (&DAT_00448200)[local_30] = (ushort)local_20;
        local_30 = local_30 + 1;
      }
      break;
    case 4:
      piVar7 = (int *)((int)this_01 + 300);
      uVar4 = 1;
      do {
        if (((&DAT_004491cc)[uVar4] != '\0') && (uVar4 != local_28)) {
          if ((ushort)param_1 < 7) {
            if ((int)uVar4 < 7) {
LAB_00401ff9:
              if (*piVar7 < 750000) {
                local_30 = iVar11 + 1;
                if (0 < iVar11) {
                  puVar6 = &DAT_004481fe + iVar11;
                  do {
                    if (*piVar7 <= *(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128)) break;
                    puVar6[1] = *puVar6;
                    iVar11 = iVar11 + -1;
                    puVar6 = puVar6 + -1;
                  } while (0 < iVar11);
                }
                (&DAT_00448200)[iVar11] = (short)uVar4;
                iVar11 = local_30;
              }
            }
          }
          else if (6 < (int)uVar4) goto LAB_00401ff9;
        }
        uVar4 = uVar4 + 1;
        piVar7 = piVar7 + 1;
      } while ((int)uVar4 < 0xd);
      local_14 = (int *)((int)this_01 + 300);
      uVar4 = 1;
      iVar10 = iVar11;
      do {
        if (((&DAT_004491cc)[uVar4] != '\0') && (uVar4 != local_28)) {
          if ((ushort)param_1 < 7) {
            if (6 < (int)uVar4) {
LAB_00402095:
              if (*local_14 < 400000) {
                local_30 = iVar10 + 1;
                if (iVar11 < iVar10) {
                  puVar6 = &DAT_004481fe + iVar10;
                  do {
                    if (*local_14 <= *(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128)) break;
                    puVar6[1] = *puVar6;
                    iVar10 = iVar10 + -1;
                    puVar6 = puVar6 + -1;
                  } while (iVar11 < iVar10);
                }
                (&DAT_00448200)[iVar10] = (short)uVar4;
                iVar10 = local_30;
              }
            }
          }
          else if ((int)uVar4 < 7) goto LAB_00402095;
        }
        uVar4 = uVar4 + 1;
        local_14 = local_14 + 1;
      } while ((int)uVar4 < 0xd);
      break;
    case 5:
      if (((DAT_004491da != 0) && (DAT_004491da != (ushort)param_1)) &&
         ((DAT_004491dc._2_2_ == 0 &&
          ((DAT_004491e2 == 0 && (*(int *)((int)this_01 + (uint)DAT_004491da * 4 + 0x128) < 750000))
          )))) {
        iVar11 = 1;
        DAT_00448200 = DAT_004491da;
        local_30 = 1;
      }
      local_2c = (int *)((int)this_01 + 300);
      uVar4 = 1;
      iVar10 = iVar11;
      uVar3 = DAT_004491da;
      do {
        iVar12 = iVar10;
        if (((((&DAT_004491cc)[uVar4] != '\0') && (uVar4 != local_28)) && (uVar4 != uVar3)) &&
           ((uVar4 != *(ushort *)((int)this + local_28 * 2 + 0x68) && (*local_2c < 750000)))) {
          iVar12 = iVar10 + 1;
          if (iVar11 < iVar10) {
            puVar6 = &DAT_004481fe + iVar10;
            do {
              uVar3 = DAT_004491da;
              if (*(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128) <= *local_2c) break;
              puVar6[1] = *puVar6;
              iVar10 = iVar10 + -1;
              puVar6 = puVar6 + -1;
              uVar3 = DAT_004491da;
            } while (iVar11 < iVar10);
          }
          (&DAT_00448200)[iVar10] = (short)uVar4;
          this = local_1c;
          local_30 = iVar12;
        }
        uVar4 = uVar4 + 1;
        local_2c = local_2c + 1;
        iVar10 = iVar12;
      } while ((int)uVar4 < 0xd);
      break;
    case 6:
      uVar3 = *(ushort *)((int)this + local_28 * 2 + 0x68);
      if (((uVar3 != 0) && (100000 < *(int *)((int)this_01 + (uint)uVar3 * 4 + 0x128))) &&
         (*(int *)((int)this_01 + 0xd8) == 1000)) {
        iVar11 = 1;
        local_30 = 1;
        DAT_00448200 = uVar3;
      }
      local_2c = (int *)0x1;
      piVar7 = (int *)((int)this_01 + 300);
      iVar10 = iVar11;
      do {
        iVar12 = iVar10;
        if ((((&DAT_004491cc)[(int)local_2c] != '\0') && (local_2c != (int *)local_28)) &&
           ((local_2c != (int *)(uint)*(ushort *)((int)this + local_28 * 2 + 0x68) &&
            (*piVar7 < 500000)))) {
          iVar12 = iVar10 + 1;
          if (iVar11 < iVar10) {
            puVar6 = &DAT_004481fe + iVar10;
            do {
              if (*piVar7 <= *(int *)((int)this_01 + (uint)*puVar6 * 4 + 0x128)) break;
              puVar6[1] = *puVar6;
              iVar10 = iVar10 + -1;
              puVar6 = puVar6 + -1;
            } while (iVar11 < iVar10);
          }
          (&DAT_00448200)[iVar10] = (short)local_2c;
          this = local_1c;
          local_30 = iVar12;
        }
        local_2c = (int *)((int)local_2c + 1);
        piVar7 = piVar7 + 1;
        iVar10 = iVar12;
      } while ((int)local_2c < 0xd);
    }
    local_2c = (int *)0x0;
    if (0 < local_30) {
      local_24 = &DAT_00448200;
      local_18 = this_01;
      do {
        uVar3 = *local_24;
        local_10 = *(int *)(*(int *)((int)DAT_0044958c + 0x40) + (uint)uVar3 * 4);
        sVar2 = *(short *)(local_10 + 0xe);
        if (((((sVar2 == 0) || (sVar2 == 10)) || (sVar2 == 0x23)) &&
            (*(int *)(local_10 + 0xd8) < 0x3e9)) &&
           (((*(int *)((int)local_1c + 0x84) < 1 || (uVar3 != (ushort)DAT_004491dc)) ||
            ((sVar2 == 0x22 || (sVar2 == 0x20)))))) {
          local_c = FUN_004202a0(this_01,uVar3,&DAT_004482c0);
          this_00 = local_1c;
          local_14 = (int *)0x0;
          piVar7 = extraout_ECX;
          do {
            iVar11 = 0;
            if (0 < local_c) {
              piVar7 = (int *)&DAT_004482c0;
              do {
                if ((char)*piVar7 == (char)local_14[0x111014]) break;
                iVar11 = iVar11 + 1;
                piVar7 = (int *)((int)piVar7 + 2);
              } while (iVar11 < local_c);
            }
            if (iVar11 != local_c) {
              bVar1 = (&DAT_004482c0)[iVar11 * 2];
              piVar8 = (int *)CONCAT31((int3)((uint)piVar7 >> 8),bVar1);
              iVar10 = bVar1 - 0xb;
              if ((((((bVar1 == 0xc) || (bVar1 == 0xf)) || ((bVar1 == 0x10 || (bVar1 == 0x16)))) &&
                   ((*(int *)((int)this_01 + iVar10 * 4 + 0xa8) == 1000 &&
                    (*(int *)(local_10 + 0xa8 + iVar10 * 4) == 1000)))) ||
                  (((bVar1 == 0x11 || (bVar1 == 0x12)) && (*local_24 == (ushort)local_20)))) ||
                 (((((bVar1 == 0xb || (bVar1 == 0xd)) ||
                    ((iVar12 = *(int *)((int)local_1c + local_28 * 4 + 0x34), iVar12 == 6 &&
                     ((bVar1 == 0x17 &&
                      (this_01 = local_18,
                      *local_24 == *(ushort *)((int)local_1c + local_28 * 2 + 0x68))))))) ||
                   ((iVar12 == 5 &&
                    (((bVar1 == 0x13 &&
                      (uVar3 = *(ushort *)((int)local_1c + local_28 * 2 + 0x68), this_01 = local_18,
                      DAT_004491dc._2_2_ != uVar3)) &&
                     (*(int *)(local_10 + 0x128 + (uint)uVar3 * 4) < 500000)))))) ||
                  ((((bVar1 == 0x11 && ((ushort)local_20 == 0)) &&
                    (*(int *)((int)this_01 + iVar10 * 4 + 0xa8) == 1000)) ||
                   (((iVar12 == 2 && (bVar1 == 0x15)) &&
                    ((piVar8 = (int *)CONCAT22((short)((uint)piVar7 >> 0x10),(ushort)local_20),
                     *local_24 == (ushort)local_20 &&
                     ((ushort)local_20 != *(ushort *)((int)local_1c + local_28 * 2 + 0x68)))))))))))
              break;
            }
            piVar8 = (int *)((int)local_14 + 1);
            piVar7 = piVar8;
            local_14 = piVar8;
          } while (piVar8 < (int *)0xa);
          if ((local_14 != (int *)0xa) &&
             (iVar10 = FUN_00402620(CONCAT22((short)((uint)piVar8 >> 0x10),*local_24)), iVar10 < 5))
          {
            iVar10 = FUN_004027b0(this_00,param_1,(int)(&DAT_004482c0 + iVar11 * 2));
            piVar7 = local_2c;
            if (iVar10 != 0) {
              bVar1 = (&DAT_004482c0)[iVar11 * 2];
              if (bVar1 == 0x13) {
                uVar4 = 5;
                local_8 = 0x13;
                local_7 = (&DAT_00448200)[(int)local_2c];
                local_5 = *(undefined2 *)((int)this_00 + local_28 * 2 + 0x68);
                pbVar13 = &local_8;
              }
              else {
                pbVar13 = &local_34;
                uVar4 = 3;
                local_33 = (&DAT_00448200)[(int)local_2c];
                local_34 = bVar1;
              }
              FUN_004238a0(DAT_0044958c,(ushort)param_1,pbVar13,uVar4);
              uVar4 = FUN_004378e0(DAT_004495ac,5);
              *(uint *)((int)this_00 + local_28 * 4) = uVar4 + 5;
              if ((&DAT_00448200)[(int)piVar7] == (ushort)DAT_004491dc) {
                *(int *)((int)this_00 + 0x84) =
                     *(int *)((int)this_00 + 0x84) + *(int *)(*DAT_004495c0 + 0xe28);
              }
              return 1;
            }
            return 1;
          }
        }
        local_2c = (int *)((int)local_2c + 1);
        local_24 = local_24 + 1;
      } while ((int)local_2c < local_30);
    }
  }
  return 0;
}


