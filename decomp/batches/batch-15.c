// ==== FUN_0042d6e0 @ 0042d6e0 size=379

int __thiscall
FUN_0042d6e0(void *this,undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined4 local_7c [26];
  undefined4 local_14;
  
  if (param_4 == -1) {
    param_4 = FUN_0042d950((int)this);
    if (param_4 == -1) {
      iVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0xa0,0x9864,0);
      return iVar2;
    }
  }
  puVar4 = local_7c;
  for (iVar2 = 0x1f; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  local_7c[3] = param_1;
  local_7c[2] = param_2;
  local_14 = CONCAT31((int3)((-(uint)(param_3 != 1) & 0xfffff800) + 0x800 >> 8),0x40);
                    /* WARNING: Load size is inaccurate */
  puVar4 = (undefined4 *)(param_4 * 0x1480 + 4 + (int)this);
  local_7c[0] = 0x7c;
  local_7c[1] = 7;
  iVar2 = (**(code **)(**this + 0x18))(*this,local_7c,puVar4,0);
  if (iVar2 < 0) {
    iVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0xad,0x9865,iVar2
                        );
    return iVar2;
  }
  iVar2 = FUN_0042d970(this,param_4);
  if (iVar2 == 0) {
    return 0;
  }
  uVar1 = *(ushort *)((int)this + 0x15e68);
  uVar3 = CONCAT22((short)((uint)iVar2 >> 0x10),uVar1);
  if (*(int *)((int)this + 0x15c54) != 0) {
    if (*(int *)((int)this + 0x15c64) == 6) {
      uVar3 = uVar1 >> 5 & 0x3f;
    }
    else {
      uVar3 = uVar1 >> 6 & 0x1f;
    }
    uVar3 = (uVar1 & 0x1f) << ((byte)*(undefined4 *)((int)this + 0x15c60) & 0x1f) |
            uVar3 << ((byte)*(undefined4 *)((int)this + 0x15c5c) & 0x1f) |
            (uint)(uVar1 >> 0xb) << ((byte)*(undefined4 *)((int)this + 0x15c58) & 0x1f);
  }
  iVar2 = FUN_0042ead0(this,(int *)*puVar4,uVar3);
  if (iVar2 == 0) {
    return 0;
  }
  *(int *)((int)this + 0x15c44) = *(int *)((int)this + 0x15c44) + 1;
  return param_4;
}


// ==== FUN_0042d860 @ 0042d860 size=87

void __thiscall FUN_0042d860(void *this,int param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  
  if (1 < param_1) {
    piVar1 = *(int **)(param_1 * 0x1480 + 4 + (int)this);
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 8))(piVar1);
    }
    if (param_1 == *(int *)((int)this + 0x15c4c)) {
      *(undefined4 *)((int)this + 0x15c4c) = 0;
    }
    puVar3 = (undefined4 *)(param_1 * 0x1480 + 4 + (int)this);
    for (iVar2 = 0x520; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar3 = 0;
      puVar3 = puVar3 + 1;
    }
    *(int *)((int)this + 0x15c44) = *(int *)((int)this + 0x15c44) + -1;
  }
  return;
}


// ==== FUN_0042d8c0 @ 0042d8c0 size=140

void __thiscall FUN_0042d8c0(void *this,int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 * 0x1480 + 4 + (int)this) != 0) {
    *(int *)((int)this + 0x15c4c) = param_1;
  }
  if ((*(int *)((int)this + 0x15c4c) == 0) &&
     (iVar1 = (**(code **)(**(int **)((int)this + 4) + 0x34))(*(int **)((int)this + 4),2),
     iVar1 == -0x7789fde4)) {
    do {
      if (iVar1 == -0x7789fe3e) {
        FUN_0042e6b0(this);
      }
      else if (iVar1 != -0x7789fde4) {
        if (iVar1 == -0x7789fdc1) {
          return;
        }
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0xee,0x9870,iVar1);
        return;
      }
      iVar1 = (**(code **)(**(int **)((int)this + 4) + 0x34))(*(int **)((int)this + 4),2);
    } while (iVar1 == -0x7789fde4);
    return;
  }
  return;
}


// ==== FUN_0042d950 @ 0042d950 size=26

int __fastcall FUN_0042d950(int param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = 0;
  piVar2 = (int *)(param_1 + 4);
  do {
    if (*piVar2 == 0) {
      return iVar1;
    }
    iVar1 = iVar1 + 1;
    piVar2 = piVar2 + 0x520;
  } while (iVar1 < 0x10);
  return -1;
}


// ==== FUN_0042d970 @ 0042d970 size=128

undefined4 __thiscall FUN_0042d970(void *this,int param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  int *piVar6;
  undefined4 *puVar7;
  
  puVar2 = (undefined4 *)(param_1 * 0x1480 + 4 + (int)this);
  puVar1 = puVar2 + 1;
  puVar7 = puVar1;
  for (iVar5 = 0x1f; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar7 = 0;
    puVar7 = puVar7 + 1;
  }
  *puVar1 = 0x7c;
  iVar5 = (**(code **)(*(int *)*puVar2 + 0x58))((int *)*puVar2,puVar1);
  if (iVar5 < 0) {
    uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x112,0x985b,
                         iVar5);
    return uVar3;
  }
  uVar4 = 0;
  if (puVar2[3] != 0) {
    piVar6 = puVar2 + 0x20;
    do {
      *piVar6 = puVar2[5] * uVar4;
      uVar4 = uVar4 + 1;
      piVar6 = piVar6 + 1;
    } while (uVar4 < (uint)puVar2[3]);
  }
  return 1;
}


// ==== FUN_0042d9f0 @ 0042d9f0 size=63

undefined4 __thiscall FUN_0042d9f0(void *this,int param_1,int param_2)

{
  if (*(int *)((int)this + param_1 * 0x1480 + 4) == 0) {
    return 0;
  }
  if (param_2 == 1) {
    return *(undefined4 *)((int)this + param_1 * 0x1480 + 0x14);
  }
  if (param_2 == 2) {
    return *(undefined4 *)((int)this + param_1 * 0x1480 + 0x10);
  }
  if (param_2 != 3) {
    return 0;
  }
  return *(undefined4 *)((int)this + param_1 * 0x1480 + 0x5c);
}


// ==== FUN_0042da30 @ 0042da30 size=470

void __fastcall FUN_0042da30(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  
  if ((*(byte *)(param_1 + 0x54) & 0x40) != 0) {
    uVar2 = *(uint *)(param_1 + 0x60);
    uVar1 = *(uint *)(param_1 + 100);
    uVar3 = *(uint *)(param_1 + 0x68);
    if (((uVar2 == 0xf800) && (uVar1 == 0x7e0)) && (uVar3 == 0x1f)) {
      uVar4 = 0;
    }
    else {
      uVar4 = 1;
    }
    *(undefined4 *)(param_1 + 0x15c54) = uVar4;
    *(undefined4 *)(param_1 + 0x15c58) = 0;
    for (; (uVar2 & 1) == 0; uVar2 = uVar2 >> 1) {
      *(int *)(param_1 + 0x15c58) = *(int *)(param_1 + 0x15c58) + 1;
    }
    *(undefined4 *)(param_1 + 0x15c5c) = 0;
    for (; (uVar1 & 1) == 0; uVar1 = uVar1 >> 1) {
      *(int *)(param_1 + 0x15c5c) = *(int *)(param_1 + 0x15c5c) + 1;
    }
    *(undefined4 *)(param_1 + 0x15c60) = 0;
    for (; (uVar3 & 1) == 0; uVar3 = uVar3 >> 1) {
      *(int *)(param_1 + 0x15c60) = *(int *)(param_1 + 0x15c60) + 1;
    }
    *(undefined4 *)(param_1 + 0x15c64) = 0;
    for (; (uVar1 & 1) != 0; uVar1 = uVar1 >> 1) {
      *(int *)(param_1 + 0x15c64) = *(int *)(param_1 + 0x15c64) + 1;
    }
    uVar2 = 1 << ((char)*(undefined4 *)(param_1 + 0x15c58) + 4U & 0x1f) ^ 0xffffU ^
            1 << ((char)*(undefined4 *)(param_1 + 0x15c64) + -1 +
                  (char)*(undefined4 *)(param_1 + 0x15c5c) & 0x1fU) ^
            1 << ((char)*(undefined4 *)(param_1 + 0x15c60) + 4U & 0x1f);
    DAT_0044fabc = uVar2 | uVar2 << 0x10;
    uVar2 = 3 << ((char)*(undefined4 *)(param_1 + 0x15c58) + 3U & 0x1f) ^ 0xffffU ^
            3 << ((char)*(undefined4 *)(param_1 + 0x15c64) + -2 +
                  (char)*(undefined4 *)(param_1 + 0x15c5c) & 0x1fU) ^
            3 << ((char)*(undefined4 *)(param_1 + 0x15c60) + 3U & 0x1f);
    DAT_0044fab8 = uVar2 | uVar2 << 0x10;
    uVar2 = 7 << ((char)*(undefined4 *)(param_1 + 0x15c58) + 2U & 0x1f) ^ 0xffffU ^
            7 << ((char)*(undefined4 *)(param_1 + 0x15c64) + -3 +
                  (char)*(undefined4 *)(param_1 + 0x15c5c) & 0x1fU) ^
            7 << ((char)*(undefined4 *)(param_1 + 0x15c60) + 2U & 0x1f);
    DAT_0044fac0 = uVar2 | uVar2 << 0x10;
  }
  return;
}


// ==== FUN_0042dc10 @ 0042dc10 size=1534

undefined4 __thiscall FUN_0042dc10(void *this,char *param_1,byte *param_2)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  int iVar4;
  undefined4 uVar5;
  FILE *pFVar6;
  undefined4 *puVar7;
  int *piVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  char *pcVar12;
  byte *pbVar13;
  int iVar14;
  ushort *puVar15;
  char *pcVar16;
  byte *pbVar17;
  int iVar18;
  ushort *puVar19;
  int iStack_bc;
  int local_b8;
  int local_b4;
  int local_b0;
  int *local_a8;
  int local_a4;
  int local_a0;
  int local_9c;
  int local_98;
  int local_94;
  char local_90 [4];
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  int local_7c [26];
  uint local_14;
  
  iVar4 = FUN_0042e480((int)this);
  if (iVar4 == -1) {
    uVar5 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x16c,0x985e,0);
    return uVar5;
  }
  pFVar6 = FUN_0042a170((int)param_1,param_2);
  if (pFVar6 == (FILE *)0x0) {
    uVar5 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x170,0x985f,0);
    return uVar5;
  }
  FUN_00438791(local_90,0x14,1,(int *)pFVar6);
  uVar9 = 0xffffffff;
  do {
    pcVar12 = param_1;
    if (uVar9 == 0) break;
    uVar9 = uVar9 - 1;
    pcVar12 = param_1 + 1;
    cVar1 = *param_1;
    param_1 = pcVar12;
  } while (cVar1 != '\0');
  uVar9 = ~uVar9;
  pcVar12 = pcVar12 + -uVar9;
  pcVar16 = (char *)((int)this + iVar4 * 0x144 + 0x14810);
  for (uVar10 = uVar9 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
    *(undefined4 *)pcVar16 = *(undefined4 *)pcVar12;
    pcVar12 = pcVar12 + 4;
    pcVar16 = pcVar16 + 4;
  }
  for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
    *pcVar16 = *pcVar12;
    pcVar12 = pcVar12 + 1;
    pcVar16 = pcVar16 + 1;
  }
  uVar9 = 0xffffffff;
  do {
    pbVar13 = param_2;
    if (uVar9 == 0) break;
    uVar9 = uVar9 - 1;
    pbVar13 = param_2 + 1;
    bVar2 = *param_2;
    param_2 = pbVar13;
  } while (bVar2 != 0);
  uVar9 = ~uVar9;
  pbVar13 = pbVar13 + -uVar9;
  pbVar17 = (byte *)((int)this + iVar4 * 0x144 + 0x14914);
  for (uVar10 = uVar9 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
    *(undefined4 *)pbVar17 = *(undefined4 *)pbVar13;
    pbVar13 = pbVar13 + 4;
    pbVar17 = pbVar17 + 4;
  }
  for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
    *pbVar17 = *pbVar13;
    pbVar13 = pbVar13 + 1;
    pbVar17 = pbVar17 + 1;
  }
  *(undefined4 *)((int)this + iVar4 * 0x144 + 0x14934) = local_8c;
  *(undefined4 *)((int)this + iVar4 * 0x144 + 0x14938) = local_88;
  *(undefined4 *)((int)this + iVar4 * 0x144 + 0x1493c) = local_84;
  *(undefined4 *)((int)this + iVar4 * 0x144 + 0x14940) = local_80;
  if (0 < *(int *)((int)this + iVar4 * 0x144 + 0x14938)) {
    puVar7 = FUN_00429480(&DAT_00449350,*(int *)((int)this + iVar4 * 0x144 + 0x14934) << 7,
                          s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x17f);
    *(undefined4 **)((int)this + iVar4 * 0x144 + 0x14804) = puVar7;
    if (puVar7 == (undefined4 *)0x0) {
LAB_0042e123:
      uVar5 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x181,0x9860,0)
      ;
      return uVar5;
    }
    puVar7 = FUN_00429480(&DAT_00449350,*(int *)((int)this + iVar4 * 0x144 + 0x14938) * 0x18,
                          s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x180);
    *(undefined4 **)((int)this + iVar4 * 0x144 + 0x14808) = puVar7;
    if (puVar7 == (undefined4 *)0x0) goto LAB_0042e123;
    local_b0 = 0;
    local_b4 = 0;
    if (0 < *(int *)((int)this + iVar4 * 0x144 + 0x14934)) {
      local_b8 = 0;
      do {
        FUN_00438791((char *)&local_a4,0x14,1,(int *)pFVar6);
        piVar8 = local_7c;
        for (iVar11 = 0x1f; iVar11 != 0; iVar11 = iVar11 + -1) {
          *piVar8 = 0;
          piVar8 = piVar8 + 1;
        }
                    /* WARNING: Load size is inaccurate */
        iVar18 = local_9c * local_a4;
        iVar14 = local_98 * local_a0;
        local_14 = -(uint)(local_94 != 0) & 0x800 | 0x40;
        local_7c[0] = 0x7c;
        local_7c[1] = 7;
        local_7c[2] = iVar14;
        local_7c[3] = iVar18;
        iVar11 = (**(code **)(**this + 0x18))(*this,local_7c,&local_a8,0);
        if (iVar11 < 0) {
          uVar5 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x191,
                               0x9861,iVar11);
          return uVar5;
        }
        *(int **)(*(int *)((int)this + iVar4 * 0x144 + 0x14804) + local_b8) = local_a8;
        *(int *)(*(int *)((int)this + iVar4 * 0x144 + 0x14804) + 0x10 + local_b8) = iVar18;
        *(int *)(*(int *)((int)this + iVar4 * 0x144 + 0x14804) + 0xc + local_b8) = iVar14;
        uVar5 = FUN_0042e520(this,pFVar6,
                             (undefined4 *)
                             (*(int *)((int)this + iVar4 * 0x144 + 0x14804) + local_b8));
        uVar3 = *(ushort *)((int)this + 0x15e68);
        uVar9 = CONCAT22((short)((uint)uVar5 >> 0x10),uVar3);
        if (*(int *)((int)this + 0x15c54) != 0) {
          if (*(int *)((int)this + 0x15c64) == 6) {
            uVar9 = uVar3 >> 5 & 0x3f;
          }
          else {
            uVar9 = uVar3 >> 6 & 0x1f;
          }
          uVar9 = (uVar3 & 0x1f) << ((byte)*(undefined4 *)((int)this + 0x15c60) & 0x1f) |
                  uVar9 << ((byte)*(undefined4 *)((int)this + 0x15c5c) & 0x1f) |
                  (uint)(uVar3 >> 0xb) << ((byte)*(undefined4 *)((int)this + 0x15c58) & 0x1f);
        }
        FUN_0042ead0(this,local_a8,uVar9);
        iStack_bc = 0;
        uVar9 = *(uint *)(*(int *)((int)this + iVar4 * 0x144 + 0x14804) + 0x6c + local_b8);
        if (0 < local_98) {
          do {
            iVar11 = 0;
            if (0 < local_9c) {
              iVar14 = local_b4 * 0x18;
              do {
                *(int **)(iVar14 + *(int *)((int)this + iVar4 * 0x144 + 0x14808)) = local_a8;
                *(int *)(iVar14 + 4 + *(int *)((int)this + iVar4 * 0x144 + 0x14808)) =
                     iVar11 * local_a4;
                *(int *)(iVar14 + 8 + *(int *)((int)this + iVar4 * 0x144 + 0x14808)) =
                     iStack_bc * local_a0;
                iVar11 = iVar11 + 1;
                *(int *)(iVar14 + 0xc + *(int *)((int)this + iVar4 * 0x144 + 0x14808)) =
                     iVar11 * local_a4;
                *(int *)(iVar14 + 0x10 + *(int *)((int)this + iVar4 * 0x144 + 0x14808)) =
                     (iStack_bc + 1) * local_a0;
                *(byte *)(iVar14 + 0x14 + *(int *)((int)this + iVar4 * 0x144 + 0x14808)) =
                     (byte)(~uVar9 >> 0xe) & 1;
                local_b4 = local_b4 + 1;
                iVar14 = iVar14 + 0x18;
              } while (iVar11 < local_9c);
            }
            iStack_bc = iStack_bc + 1;
          } while (iStack_bc < local_98);
        }
        local_b0 = local_b0 + 1;
        local_b8 = local_b8 + 0x80;
      } while (local_b0 < *(int *)((int)this + iVar4 * 0x144 + 0x14934));
    }
  }
  puVar15 = (ushort *)0x0;
  iVar11 = *(int *)((int)this + iVar4 * 0x144 + 0x1493c);
  if (iVar11 < 1) {
LAB_0042e1bb:
    FUN_004388a8(pFVar6);
    *(int *)((int)this + 0x15c48) = *(int *)((int)this + 0x15c48) + 1;
    return 1;
  }
  puVar7 = FUN_00429480(&DAT_00449350,iVar11 * 0x14,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,
                        0x1b0);
  *(undefined4 **)((int)this + iVar4 * 0x144 + 0x1480c) = puVar7;
  if (puVar7 != (undefined4 *)0x0) {
    puVar7 = FUN_00429480(&DAT_00449350,*(uint *)((int)this + iVar4 * 0x144 + 0x14940),
                          s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x1b1);
    *(undefined4 **)((int)this + iVar4 * 0x144 + 0x14944) = puVar7;
    if (puVar7 != (undefined4 *)0x0) {
      FUN_00438791(*(char **)((int)this + iVar4 * 0x144 + 0x1480c),0x14,
                   *(uint *)((int)this + iVar4 * 0x144 + 0x1493c),(int *)pFVar6);
      FUN_00438791(*(char **)((int)this + iVar4 * 0x144 + 0x14944),
                   *(uint *)((int)this + iVar4 * 0x144 + 0x14940),1,(int *)pFVar6);
      local_b0 = 0;
      if (0 < *(int *)((int)this + iVar4 * 0x144 + 0x1493c)) {
        local_b4 = 0;
        do {
          piVar8 = (int *)(*(int *)((int)this + iVar4 * 0x144 + 0x1480c) + local_b4);
          *piVar8 = *piVar8 + *(int *)((int)this + iVar4 * 0x144 + 0x14944);
          iVar11 = *(int *)((int)this + iVar4 * 0x144 + 0x1480c);
          *(int *)(iVar11 + 4 + local_b4) =
               *(int *)(iVar11 + 4 + local_b4) + *(int *)((int)this + iVar4 * 0x144 + 0x14944);
          iVar11 = *(int *)((int)this + iVar4 * 0x144 + 0x1480c) + local_b4;
          puVar19 = *(ushort **)(iVar11 + 4);
          if ((puVar19 != puVar15) &&
             (iStack_bc = 0, puVar15 = puVar19, 0 < *(int *)(iVar11 + 0x10) << 8)) {
            do {
              uVar3 = *puVar19;
              if (*(int *)((int)this + 0x15c54) != 0) {
                if (*(int *)((int)this + 0x15c64) == 6) {
                  uVar9 = uVar3 >> 5 & 0x3f;
                }
                else {
                  uVar9 = uVar3 >> 6 & 0x1f;
                }
                uVar3 = (ushort)((uVar3 & 0x1f) <<
                                ((byte)*(undefined4 *)((int)this + 0x15c60) & 0x1f)) |
                        (ushort)(uVar9 << ((byte)*(undefined4 *)((int)this + 0x15c5c) & 0x1f)) |
                        (uVar3 >> 0xb) << ((byte)*(undefined4 *)((int)this + 0x15c58) & 0x1f);
              }
              *puVar19 = uVar3;
              puVar19 = puVar19 + 1;
              iStack_bc = iStack_bc + 1;
            } while (iStack_bc <
                     *(int *)(*(int *)((int)this + iVar4 * 0x144 + 0x1480c) + 0x10 + local_b4) *
                     0x100);
          }
          local_b0 = local_b0 + 1;
          local_b4 = local_b4 + 0x14;
        } while (local_b0 < *(int *)((int)this + iVar4 * 0x144 + 0x1493c));
      }
      goto LAB_0042e1bb;
    }
  }
  uVar5 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x1b2,0x9860,0);
  return uVar5;
}


// ==== FUN_0042e210 @ 0042e210 size=356

void __thiscall FUN_0042e210(void *this,byte *param_1)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  byte *pbVar5;
  int iVar6;
  byte *pbVar7;
  int *piVar8;
  bool bVar9;
  
  iVar2 = FUN_0042e4e0(this,param_1);
  if (iVar2 != -1) {
    iVar6 = 0;
    if (0 < *(int *)((int)this + iVar2 * 0x144 + 0x14934)) {
      iVar4 = 0;
      do {
        piVar8 = *(int **)(*(int *)((int)this + iVar2 * 0x144 + 0x14804) + iVar4);
        (**(code **)(*piVar8 + 8))(piVar8);
        iVar6 = iVar6 + 1;
        iVar4 = iVar4 + 0x80;
      } while (iVar6 < *(int *)((int)this + iVar2 * 0x144 + 0x14934));
    }
    piVar8 = (int *)((int)this + iVar2 * 0x144 + 0x14804);
    iVar6 = *piVar8;
    if (iVar6 != 0) {
      FUN_00429a40(&DAT_00449350,iVar6,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x1e2);
    }
    iVar6 = *(int *)((int)this + iVar2 * 0x144 + 0x14808);
    if (iVar6 != 0) {
      FUN_00429a40(&DAT_00449350,iVar6,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x1e4);
    }
    iVar6 = *(int *)((int)this + iVar2 * 0x144 + 0x1480c);
    if (iVar6 != 0) {
      FUN_00429a40(&DAT_00449350,iVar6,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x1e6);
    }
    iVar6 = *(int *)((int)this + iVar2 * 0x144 + 0x14944);
    if (iVar6 != 0) {
      FUN_00429a40(&DAT_00449350,iVar6,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x1e8);
    }
    if (iVar2 == *(int *)((int)this + 0x15c50)) {
      iVar2 = 0;
      pbVar7 = (byte *)((int)this + 0x14914);
      *(undefined4 *)((int)this + 0x15c50) = 0;
      do {
        pbVar5 = &DAT_00448fa8;
        pbVar3 = pbVar7;
        do {
          bVar1 = *pbVar3;
          bVar9 = bVar1 < *pbVar5;
          if (bVar1 != *pbVar5) {
LAB_0042e330:
            iVar6 = (1 - (uint)bVar9) - (uint)(bVar9 != 0);
            goto LAB_0042e335;
          }
          if (bVar1 == 0) break;
          bVar1 = pbVar3[1];
          bVar9 = bVar1 < pbVar5[1];
          if (bVar1 != pbVar5[1]) goto LAB_0042e330;
          pbVar3 = pbVar3 + 2;
          pbVar5 = pbVar5 + 2;
        } while (bVar1 != 0);
        iVar6 = 0;
LAB_0042e335:
        if (iVar6 != 0) {
          if (iVar2 < 0x10) {
            *(int *)((int)this + 0x15c50) = iVar2;
          }
          break;
        }
        iVar2 = iVar2 + 1;
        pbVar7 = pbVar7 + 0x144;
      } while (iVar2 < 0x10);
    }
    for (iVar2 = 0x51; iVar2 != 0; iVar2 = iVar2 + -1) {
      *piVar8 = 0;
      piVar8 = piVar8 + 1;
    }
    *(int *)((int)this + 0x15c48) = *(int *)((int)this + 0x15c48) + -1;
  }
  return;
}


// ==== FUN_0042e380 @ 0042e380 size=174

void __fastcall FUN_0042e380(void *param_1)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  byte *pbVar6;
  byte *pbVar7;
  undefined4 *puVar8;
  bool bVar9;
  int local_24;
  byte local_20 [32];
  
  pbVar6 = (byte *)((int)param_1 + 0x14914);
  local_24 = 0x10;
  do {
    pbVar7 = &DAT_00448fa8;
    pbVar2 = pbVar6;
    do {
      bVar1 = *pbVar2;
      bVar9 = bVar1 < *pbVar7;
      if (bVar1 != *pbVar7) {
LAB_0042e3c2:
        iVar3 = (1 - (uint)bVar9) - (uint)(bVar9 != 0);
        goto LAB_0042e3c7;
      }
      if (bVar1 == 0) break;
      bVar1 = pbVar2[1];
      bVar9 = bVar1 < pbVar7[1];
      if (bVar1 != pbVar7[1]) goto LAB_0042e3c2;
      pbVar2 = pbVar2 + 2;
      pbVar7 = pbVar7 + 2;
    } while (bVar1 != 0);
    iVar3 = 0;
LAB_0042e3c7:
    if (iVar3 != 0) {
      uVar4 = 0xffffffff;
      pbVar2 = pbVar6;
      do {
        pbVar7 = pbVar2;
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        pbVar7 = pbVar2 + 1;
        bVar1 = *pbVar2;
        pbVar2 = pbVar7;
      } while (bVar1 != 0);
      uVar4 = ~uVar4;
      pbVar2 = pbVar7 + -uVar4;
      pbVar7 = local_20;
      for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
        *(undefined4 *)pbVar7 = *(undefined4 *)pbVar2;
        pbVar2 = pbVar2 + 4;
        pbVar7 = pbVar7 + 4;
      }
      for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
        *pbVar7 = *pbVar2;
        pbVar2 = pbVar2 + 1;
        pbVar7 = pbVar7 + 1;
      }
      FUN_0042e210(param_1,local_20);
    }
    pbVar6 = pbVar6 + 0x144;
    local_24 = local_24 + -1;
    if (local_24 == 0) {
      puVar8 = (undefined4 *)((int)param_1 + 0x14804);
      for (iVar3 = 0x510; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar8 = 0;
        puVar8 = puVar8 + 1;
      }
      *(undefined4 *)((int)param_1 + 0x15c48) = 0;
      *(undefined4 *)((int)param_1 + 0x15c50) = 0;
      return;
    }
  } while( true );
}


// ==== FUN_0042e430 @ 0042e430 size=69

void __thiscall FUN_0042e430(void *this,byte *param_1)

{
  uint uVar1;
  void *this_00;
  void *extraout_ECX;
  int iVar2;
  byte *pbVar3;
  
  iVar2 = 0;
  pbVar3 = (byte *)((int)this + 0x14914);
  this_00 = this;
  do {
    uVar1 = FUN_00440200(this_00,pbVar3,param_1);
    if (uVar1 == 0) {
      if (iVar2 < 0x10) {
        *(int *)((int)this + 0x15c50) = iVar2;
      }
      return;
    }
    iVar2 = iVar2 + 1;
    pbVar3 = pbVar3 + 0x144;
    this_00 = extraout_ECX;
  } while (iVar2 < 0x10);
  return;
}


// ==== FUN_0042e480 @ 0042e480 size=95

int __fastcall FUN_0042e480(int param_1)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  byte *pbVar6;
  bool bVar7;
  
  iVar4 = 0;
  pbVar6 = (byte *)(param_1 + 0x14914);
  do {
    pbVar5 = &DAT_00448fa8;
    pbVar2 = pbVar6;
    do {
      bVar1 = *pbVar2;
      bVar7 = bVar1 < *pbVar5;
      if (bVar1 != *pbVar5) {
LAB_0042e4bb:
        iVar3 = (1 - (uint)bVar7) - (uint)(bVar7 != 0);
        goto LAB_0042e4c0;
      }
      if (bVar1 == 0) break;
      bVar1 = pbVar2[1];
      bVar7 = bVar1 < pbVar5[1];
      if (bVar1 != pbVar5[1]) goto LAB_0042e4bb;
      pbVar2 = pbVar2 + 2;
      pbVar5 = pbVar5 + 2;
    } while (bVar1 != 0);
    iVar3 = 0;
LAB_0042e4c0:
    if (iVar3 == 0) {
      return iVar4;
    }
    iVar4 = iVar4 + 1;
    pbVar6 = pbVar6 + 0x144;
    if (0xf < iVar4) {
      return -1;
    }
  } while( true );
}


// ==== FUN_0042e4e0 @ 0042e4e0 size=58

int __thiscall FUN_0042e4e0(void *this,byte *param_1)

{
  uint uVar1;
  void *extraout_ECX;
  int iVar2;
  byte *pbVar3;
  
  iVar2 = 0;
  pbVar3 = (byte *)((int)this + 0x14914);
  do {
    uVar1 = FUN_00440200(this,pbVar3,param_1);
    if (uVar1 == 0) {
      return iVar2;
    }
    iVar2 = iVar2 + 1;
    pbVar3 = pbVar3 + 0x144;
    this = extraout_ECX;
  } while (iVar2 < 0x10);
  return -1;
}


// ==== FUN_0042e520 @ 0042e520 size=396

undefined4 __thiscall FUN_0042e520(void *this,undefined4 param_1,undefined4 *param_2)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int unaff_EBX;
  ushort *puVar5;
  ushort **ppuVar6;
  undefined4 *puVar7;
  ushort *puVar8;
  ushort *puStack_98;
  int iStack_94;
  int iStack_84;
  int iStack_80;
  undefined4 local_7c [4];
  ushort *puStack_6c;
  int *piStack_10;
  undefined4 *puStack_c;
  
  iStack_94 = 0;
  puVar7 = local_7c;
  for (iVar3 = 0x1f; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar7 = 0;
    puVar7 = puVar7 + 1;
  }
  puStack_98 = (ushort *)0x1;
  local_7c[0] = 0x7c;
  iVar3 = (**(code **)(*(int *)*param_2 + 100))((int *)*param_2,0,local_7c);
  if (iVar3 < 0) {
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x243,0x9862,
                         iVar3);
    return uVar2;
  }
  puStack_98 = puStack_6c;
  iStack_94 = 0;
  puVar5 = puStack_6c;
  if (0 < unaff_EBX) {
    do {
      puStack_98 = puVar5;
      FUN_00438791((char *)puVar5,iStack_84 * 2,1,piStack_10);
      iVar3 = 0;
      puVar8 = puVar5;
      if (0 < iStack_84) {
        do {
          uVar1 = *puVar8;
          if (*(int *)((int)this + 0x15c54) != 0) {
            if (*(int *)((int)this + 0x15c64) == 6) {
              uVar4 = uVar1 >> 5 & 0x3f;
            }
            else {
              uVar4 = uVar1 >> 6 & 0x1f;
            }
            uVar1 = (ushort)((uVar1 & 0x1f) << ((byte)*(undefined4 *)((int)this + 0x15c60) & 0x1f))
                    | (ushort)(uVar4 << ((byte)*(undefined4 *)((int)this + 0x15c5c) & 0x1f)) |
                    (uVar1 >> 0xb) << ((byte)*(undefined4 *)((int)this + 0x15c58) & 0x1f);
            puVar5 = puStack_98;
          }
          *puVar8 = uVar1;
          iVar3 = iVar3 + 1;
          puVar8 = puVar8 + 1;
        } while (iVar3 < iStack_84);
      }
      iStack_94 = iStack_94 + 1;
      puStack_98 = (ushort *)((int)puVar5 + iStack_80);
      puVar5 = puStack_98;
      param_2 = puStack_c;
    } while (iStack_94 < unaff_EBX);
  }
  iVar3 = (**(code **)(*(int *)*param_2 + 0x80))((int *)*param_2,0);
  if (-1 < iVar3) {
    ppuVar6 = &puStack_98;
    for (iVar3 = 0x1f; param_2 = param_2 + 1, iVar3 != 0; iVar3 = iVar3 + -1) {
      *param_2 = *ppuVar6;
      ppuVar6 = ppuVar6 + 1;
    }
    return 1;
  }
  uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x251,0x9863,iVar3)
  ;
  return uVar2;
}


// ==== FUN_0042e6b0 @ 0042e6b0 size=747

void __fastcall FUN_0042e6b0(void *param_1)

{
  byte bVar1;
  int *piVar2;
  int iVar3;
  byte *pbVar4;
  FILE *pFVar5;
  int iVar6;
  undefined4 *puVar7;
  int *piVar8;
  byte *pbVar9;
  int iVar10;
  bool bVar11;
  bool bVar12;
  int iStack_18;
  int iStack_14;
  int iStack_10;
  int iStack_c;
  int iStack_8;
  
  bVar12 = false;
  piVar8 = (int *)((int)param_1 + 4);
  iVar10 = 0x10;
  do {
    piVar2 = (int *)*piVar8;
    if (piVar2 != (int *)0x0) {
      iVar3 = (**(code **)(*piVar2 + 0x60))(piVar2);
      if (iVar3 < 0) {
        (**(code **)(*(int *)*piVar8 + 0x6c))((int *)*piVar8);
        bVar12 = true;
      }
    }
    piVar8 = piVar8 + 0x520;
    iVar10 = iVar10 + -1;
  } while (iVar10 != 0);
  piVar8 = (int *)((int)param_1 + 0x14804);
  iStack_18 = 0x10;
  do {
    pbVar4 = (byte *)(piVar8 + 0x44);
    pbVar9 = &DAT_00448fa8;
    do {
      bVar1 = *pbVar4;
      bVar11 = bVar1 < *pbVar9;
      if (bVar1 != *pbVar9) {
LAB_0042e737:
        iVar10 = (1 - (uint)bVar11) - (uint)(bVar11 != 0);
        goto LAB_0042e73c;
      }
      if (bVar1 == 0) break;
      bVar1 = pbVar4[1];
      bVar11 = bVar1 < pbVar9[1];
      if (bVar1 != pbVar9[1]) goto LAB_0042e737;
      pbVar4 = pbVar4 + 2;
      pbVar9 = pbVar9 + 2;
    } while (bVar1 != 0);
    iVar10 = 0;
LAB_0042e73c:
    if (iVar10 != 0) {
      pFVar5 = FUN_0042a170((int)(piVar8 + 3),(byte *)(piVar8 + 0x44));
      if (pFVar5 == (FILE *)0x0) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x278,0x985f,0);
      }
      else {
        FUN_00438925((int *)pFVar5,0x14,1);
        iVar10 = 0;
        if (0 < piVar8[0x4c]) {
          iVar3 = 0;
          do {
            FUN_00438791((char *)&iStack_14,0x14,1,(int *)pFVar5);
            iVar6 = (**(code **)(**(int **)(iVar3 + *piVar8) + 0x60))(*(int **)(iVar3 + *piVar8));
            if (iVar6 < 0) {
              (**(code **)(**(int **)(iVar3 + *piVar8) + 0x6c))(*(int **)(iVar3 + *piVar8));
              bVar12 = true;
              FUN_0042e520(param_1,pFVar5,(undefined4 *)(iVar3 + *piVar8));
            }
            else {
              FUN_00438925((int *)pFVar5,iStack_c * iStack_14 * iStack_8 * iStack_10 * 2,1);
            }
            iVar10 = iVar10 + 1;
            iVar3 = iVar3 + 0x80;
          } while (iVar10 < piVar8[0x4c]);
        }
        FUN_004388a8(pFVar5);
      }
    }
    piVar8 = piVar8 + 0x51;
    iStack_18 = iStack_18 + -1;
  } while (iStack_18 != 0);
  if (!bVar12) {
    FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x29f,0x9866,0);
    piVar8 = FUN_00429480(&DAT_00449350,0x14800,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x2a2);
    if (piVar8 != (int *)0x0) {
      puVar7 = FUN_00429480(&DAT_00449350,0x1440,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x2a3);
      if (puVar7 != (undefined4 *)0x0) {
        FUN_0042e380(param_1);
        FUN_0042d670(param_1);
        FUN_0042d370(param_1,piVar8[4],piVar8[3]);
        iVar10 = 2;
        do {
          if (*piVar8 != 0) {
            FUN_0042d6e0(param_1,piVar8[4],piVar8[3],(uint)piVar8[0x1b] >> 0xb & 1,iVar10);
          }
          iVar10 = iVar10 + 1;
        } while (iVar10 < 0x10);
        iStack_18 = 0x10;
        do {
          pbVar9 = &DAT_00448fa8;
          pbVar4 = (byte *)(puVar7 + 0x44);
          do {
            bVar1 = *pbVar4;
            bVar12 = bVar1 < *pbVar9;
            if (bVar1 != *pbVar9) {
LAB_0042e924:
              iVar10 = (1 - (uint)bVar12) - (uint)(bVar12 != 0);
              goto LAB_0042e929;
            }
            if (bVar1 == 0) break;
            bVar1 = pbVar4[1];
            bVar12 = bVar1 < pbVar9[1];
            if (bVar1 != pbVar9[1]) goto LAB_0042e924;
            pbVar4 = pbVar4 + 2;
            pbVar9 = pbVar9 + 2;
          } while (bVar1 != 0);
          iVar10 = 0;
LAB_0042e929:
          if (iVar10 != 0) {
            FUN_0042dc10(param_1,(char *)(puVar7 + 3),(byte *)(puVar7 + 0x44));
          }
          iStack_18 = iStack_18 + -1;
          if (iStack_18 == 0) {
            FUN_00429a40(&DAT_00449350,(int)piVar8,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x2bf
                        );
            FUN_00429a40(&DAT_00449350,(int)puVar7,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x2c0
                        );
            return;
          }
        } while( true );
      }
    }
    FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x2a5,0x9860,0);
  }
  return;
}


// ==== FUN_0042e9a0 @ 0042e9a0 size=302

undefined4 __thiscall FUN_0042e9a0(void *this,uint param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  byte *pbVar4;
  int *piVar5;
  undefined4 *puVar6;
  byte *pbVar7;
  int iVar8;
  int iVar9;
  bool bVar10;
  int local_4;
  
  if ((short)param_1 == *(short *)((int)this + 0x15e68)) {
    return 0;
  }
  *(short *)((int)this + 0x15e68) = (short)param_1;
  if (*(int *)((int)this + 0x15c54) != 0) {
    uVar2 = param_1 & 0xffff;
    if (*(int *)((int)this + 0x15c64) == 6) {
      uVar3 = uVar2 >> 5 & 0x3f;
    }
    else {
      uVar3 = uVar2 >> 6 & 0x1f;
    }
    param_1 = (param_1 & 0x1f) << ((byte)*(undefined4 *)((int)this + 0x15c60) & 0x1f) |
              (uVar2 >> 0xb) << ((byte)*(undefined4 *)((int)this + 0x15c58) & 0x1f) |
              uVar3 << ((byte)*(undefined4 *)((int)this + 0x15c5c) & 0x1f);
  }
  puVar6 = (undefined4 *)((int)this + 4);
  iVar8 = 0x10;
  do {
    if ((int *)*puVar6 != (int *)0x0) {
      FUN_0042ead0(this,(int *)*puVar6,param_1);
    }
    puVar6 = puVar6 + 0x520;
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
  piVar5 = (int *)((int)this + 0x14934);
  local_4 = 0x10;
  do {
    pbVar7 = &DAT_00448fa8;
    pbVar4 = (byte *)(piVar5 + -8);
    do {
      bVar1 = *pbVar4;
      bVar10 = bVar1 < *pbVar7;
      if (bVar1 != *pbVar7) {
LAB_0042ea78:
        iVar8 = (1 - (uint)bVar10) - (uint)(bVar10 != 0);
        goto LAB_0042ea7d;
      }
      if (bVar1 == 0) break;
      bVar1 = pbVar4[1];
      bVar10 = bVar1 < pbVar7[1];
      if (bVar1 != pbVar7[1]) goto LAB_0042ea78;
      pbVar4 = pbVar4 + 2;
      pbVar7 = pbVar7 + 2;
    } while (bVar1 != 0);
    iVar8 = 0;
LAB_0042ea7d:
    if ((iVar8 != 0) && (iVar8 = 0, 0 < *piVar5)) {
      iVar9 = 0;
      do {
        FUN_0042ead0(this,*(int **)(piVar5[-0x4c] + iVar9),param_1);
        iVar8 = iVar8 + 1;
        iVar9 = iVar9 + 0x80;
      } while (iVar8 < *piVar5);
    }
    piVar5 = piVar5 + 0x51;
    local_4 = local_4 + -1;
    if (local_4 == 0) {
      return 1;
    }
  } while( true );
}


// ==== FUN_0042ead0 @ 0042ead0 size=157

undefined4 __thiscall FUN_0042ead0(void *this,int *param_1,uint param_2)

{
  int iVar1;
  undefined4 uVar2;
  uint *puStack_14;
  uint local_8;
  uint local_4;
  
  local_8 = param_2 & 0xffff;
  puStack_14 = &local_8;
  local_4 = local_8;
  iVar1 = (**(code **)(*param_1 + 0x74))(param_1,8);
  if (iVar1 == -0x7789fe3e) {
    FUN_0042e6b0(this);
    iVar1 = (**(code **)(*param_1 + 0x74))(param_1,8,&puStack_14);
    if (iVar1 != 0) {
      uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x2f1,0x986d,
                           iVar1);
      return uVar2;
    }
  }
  else if (iVar1 != 0) {
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x2f8,0x986d,
                         iVar1);
    return uVar2;
  }
  return 1;
}


// ==== FUN_0042eb70 @ 0042eb70 size=255

undefined4 __thiscall FUN_0042eb70(void *this,int param_1,undefined4 *param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 local_7c [4];
  undefined4 uStack_6c;
  undefined4 uStack_58;
  
  iVar4 = param_1 * 0x1480;
  piVar3 = *(int **)(iVar4 + 4 + (int)this);
  if (piVar3 == (int *)0x0) {
    uVar8 = 0x9867;
    uVar7 = 0x308;
    iVar1 = 0;
  }
  else {
    puVar5 = local_7c;
    for (iVar1 = 0x1f; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
    local_7c[0] = 0x7c;
    iVar1 = (**(code **)(*piVar3 + 100))(piVar3,param_3,local_7c,0x21,0);
    if (iVar1 == -0x7789fe3e) {
      FUN_0042e6b0(this);
      piVar3 = *(int **)((int)this + iVar4 + 4);
      iVar1 = (**(code **)(*piVar3 + 100))(piVar3,param_3,local_7c,0x21,0);
      if (-1 < iVar1) goto LAB_0042ec24;
      uVar8 = 0x9868;
      uVar7 = 0x317;
    }
    else {
      if (iVar1 == 0) {
LAB_0042ec24:
        iVar1 = 0;
        puVar5 = local_7c;
        puVar6 = (undefined4 *)((int)this + iVar4 + 8);
        for (iVar2 = 0x1f; iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar6 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar6 = puVar6 + 1;
        }
        if (0 < *(int *)((int)this + iVar4 + 0x10)) {
          piVar3 = (int *)((int)this + iVar4 + 0x84);
          do {
            *piVar3 = iVar1 * *(int *)((int)this + iVar4 + 0x18);
            iVar1 = iVar1 + 1;
            piVar3 = piVar3 + 1;
          } while (iVar1 < *(int *)((int)this + iVar4 + 0x10));
        }
        *param_2 = uStack_6c;
        return uStack_58;
      }
      uVar8 = 0x9868;
      uVar7 = 0x328;
    }
  }
  FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,uVar7,uVar8,iVar1);
  return 0;
}


// ==== FUN_0042ec70 @ 0042ec70 size=105

undefined4 __thiscall FUN_0042ec70(void *this,int param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  
  piVar1 = *(int **)(param_1 * 0x1480 + 4 + (int)this);
  if (piVar1 == (int *)0x0) {
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x337,0x9867,0);
    return uVar2;
  }
  iVar3 = (**(code **)(*piVar1 + 0x80))(piVar1,param_2);
  if (iVar3 < 0) {
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x33b,0x9869,
                         iVar3);
    return uVar2;
  }
  return 1;
}


// ==== FUN_0042ece0 @ 0042ece0 size=359

undefined4 __thiscall FUN_0042ece0(void *this,uint param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 local_64 [20];
  uint local_14;
  
  iVar6 = *(int *)((int)this + 0x15c4c) * 0x1480;
  if (*(int *)(iVar6 + 4 + (int)this) == 0) {
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x349,0x9867,0);
    return uVar2;
  }
  puVar7 = local_64;
  for (iVar3 = 0x19; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar7 = 0;
    puVar7 = puVar7 + 1;
  }
  local_64[0] = 100;
  if (*(int *)((int)this + 0x15c54) != 0) {
    uVar4 = param_1 & 0xffff;
    if (*(int *)((int)this + 0x15c64) == 6) {
      uVar5 = uVar4 >> 5 & 0x3f;
    }
    else {
      uVar5 = uVar4 >> 6 & 0x1f;
    }
    param_1 = (param_1 & 0x1f) << ((byte)*(undefined4 *)((int)this + 0x15c60) & 0x1f) |
              uVar5 << ((byte)*(undefined4 *)((int)this + 0x15c5c) & 0x1f) |
              (uVar4 >> 0xb) << ((byte)*(undefined4 *)((int)this + 0x15c58) & 0x1f);
  }
  local_14 = param_1 & 0xffff;
  piVar1 = *(int **)(iVar6 + 4 + (int)this);
  iVar6 = (**(code **)(*piVar1 + 0x14))(piVar1,param_2,0);
  if (iVar6 == -0x7789fe3e) {
    FUN_0042e6b0(this);
    piVar1 = *(int **)(*(int *)((int)this + 0x15c4c) * 0x1480 + 4 + (int)this);
    iVar6 = (**(code **)(*piVar1 + 0x14))(piVar1,param_2,0,0,0x1000400,&stack0xffffff84);
    if (iVar6 < 0) {
      uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x356,0x986a,
                           iVar6);
      return uVar2;
    }
  }
  else if (iVar6 != 0) {
    uVar2 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x35d,0x986a,
                         iVar6);
    return uVar2;
  }
  return 1;
}


// ==== FUN_0042ee50 @ 0042ee50 size=450

undefined4 __thiscall
FUN_0042ee50(void *this,int param_1,int *param_2,int param_3,int param_4,uint param_5)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  piVar1 = (int *)(param_1 * 0x1480 + 4 + (int)this);
  iVar4 = *piVar1;
  piVar2 = (int *)(*(int *)((int)this + 0x15c4c) * 0x1480 + 4 + (int)this);
  if ((iVar4 == 0) || (piVar3 = (int *)*piVar2, piVar3 == (int *)0x0)) {
    iVar4 = 0;
    uVar8 = 0x9867;
    uVar7 = 0x371;
  }
  else if (((piVar1[0x1b] & 0x4000U) == 0) || ((piVar2[0x1b] & 0x4000U) == 0)) {
    local_c = param_4;
    local_10 = param_3;
    if (param_2 == (int *)0x0) {
      local_4 = piVar1[3];
      local_8 = piVar1[4];
    }
    else {
      local_4 = param_2[3] - param_2[1];
      local_8 = param_2[2] - *param_2;
    }
    local_4 = local_4 + param_4;
    local_8 = local_8 + param_3;
    iVar6 = (param_5 & 0x20 | 0x4000) << 10;
    iVar4 = (**(code **)(*(int *)*piVar2 + 0x14))((int *)*piVar2,&local_10,iVar4,param_2,iVar6,0);
    if (iVar4 == -0x7789fe3e) {
      FUN_0042e6b0(this);
      iVar4 = (**(code **)(*(int *)*piVar2 + 0x14))
                        ((int *)*piVar2,&local_10,*piVar1,param_2,iVar6,0);
      if (iVar4 == 0) {
        return 1;
      }
      uVar8 = 0x986c;
      uVar7 = 0x3a3;
    }
    else {
      if (iVar4 == 0) {
        return 1;
      }
      uVar8 = 0x986c;
      uVar7 = 0x3aa;
    }
  }
  else {
    uVar5 = (param_5 & 0x20 | 0x200) >> 5;
    iVar4 = (**(code **)(*piVar3 + 0x1c))(piVar3,param_3,param_4,iVar4,param_2,uVar5);
    if (iVar4 == -0x7789fe3e) {
      FUN_0042e6b0(this);
      iVar4 = (**(code **)(*(int *)*piVar2 + 0x1c))
                        ((int *)*piVar2,param_3,param_4,*piVar1,param_2,uVar5);
      if (iVar4 == 0) {
        return 1;
      }
      uVar8 = 0x986b;
      uVar7 = 0x380;
    }
    else {
      if (iVar4 == 0) {
        return 1;
      }
      uVar8 = 0x986b;
      uVar7 = 0x387;
    }
  }
  uVar7 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,uVar7,uVar8,iVar4);
  return uVar7;
}


// ==== FUN_0042f020 @ 0042f020 size=568

undefined4 __thiscall FUN_0042f020(void *this,int param_1,int param_2,int param_3,byte param_4)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  int *piVar6;
  uint uVar7;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  piVar2 = (int *)(*(int *)((int)this + 0x15c4c) * 0x1480 + 4 + (int)this);
  puVar1 = (undefined4 *)
           (*(int *)((int)this + *(int *)((int)this + 0x15c50) * 0x144 + 0x14808) + param_1 * 0x18);
  if (*piVar2 == 0) {
    uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x3c0,0x9867,0);
    return uVar3;
  }
  local_10 = puVar1[1];
  local_c = puVar1[2];
  local_8 = puVar1[3];
  local_4 = puVar1[4];
  local_1c = param_3;
  local_20 = param_2;
  local_14 = (local_4 - local_c) + param_3;
  local_18 = (local_8 - local_10) + param_2;
  if ((param_4 & 1) != 0) {
    iVar4 = FUN_0042f9c0(this,&local_10,&local_20);
    if (iVar4 == 0) {
      return 0;
    }
  }
  if ((*(char *)(puVar1 + 5) == '\0') && ((piVar2[0x1b] & 0x4000U) != 0)) {
    piVar6 = &local_10;
    uVar5 = (uint)(ushort)(CONCAT11(2,param_4 & 0x20) >> 5);
    uVar7 = uVar5;
    iVar4 = (**(code **)(*(int *)*piVar2 + 0x1c))((int *)*piVar2,local_20,local_1c,*puVar1);
    if (iVar4 == -0x7789fe3e) {
      FUN_0042e6b0(this);
      iVar4 = (**(code **)(*(int *)*piVar2 + 0x1c))
                        ((int *)*piVar2,piVar6,uVar7,*puVar1,&stack0xffffffd8,uVar5);
      if (iVar4 != 0) {
        uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x3de,0x986b,
                             iVar4);
        return uVar3;
      }
    }
    else if (iVar4 != 0) {
      uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x3e5,0x986b,
                           iVar4);
      return uVar3;
    }
  }
  else {
    iVar4 = (**(code **)(*(int *)*piVar2 + 0x14))((int *)*piVar2,&local_20,*puVar1,&local_10);
    if (iVar4 == -0x7789fe3e) {
      FUN_0042e6b0(this);
      iVar4 = (**(code **)(*(int *)*piVar2 + 0x14))
                        ((int *)*piVar2,&stack0xffffffc8,*puVar1,&stack0xffffffd8,
                         (uint)CONCAT11(0x40,param_4 & 0x20) << 10,0);
      if (iVar4 != 0) {
        uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x3f3,0x986c,
                             iVar4);
        return uVar3;
      }
    }
    else if (iVar4 != 0) {
      uVar3 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x3fa,0x986c,
                           iVar4);
      return uVar3;
    }
  }
  return 1;
}


// ==== FUN_0042f260 @ 0042f260 size=723

undefined4 __thiscall
FUN_0042f260(void *this,int param_1,int param_2,int param_3,uint param_4,int param_5,int param_6)

{
  undefined4 *puVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  iVar3 = param_3;
  iVar4 = param_2;
  local_28 = 0;
  iVar5 = *(int *)((int)this + *(int *)((int)this + 0x15c50) * 0x144 + 0x1480c);
  local_1c = param_3;
  local_20 = param_2;
  puVar1 = (undefined4 *)(iVar5 + param_1 * 0x14);
  local_14 = *(int *)(iVar5 + 0xc + param_1 * 0x14) + param_3;
  local_18 = puVar1[2] + param_2;
  iVar5 = param_6;
  if ((param_4 & 1) != 0) {
    local_28 = FUN_0042f9c0(this,&local_10,&local_20);
    if (local_28 == 0) {
      return 0;
    }
    iVar5 = param_6;
    if (local_28 == 1) {
      local_c = local_1c - iVar3;
      local_10 = local_20 - iVar4;
      local_24 = *(int *)((int)this + 0x15c4c);
      local_8 = (local_10 - local_20) + local_18;
      local_4 = (local_c - local_1c) + local_14;
      FUN_0042d8c0(this,1);
      iVar5 = param_6;
      if ((((param_4 & 0xc) == 0) || (param_6 == 0)) && (param_4 == 0)) {
        FUN_0042ece0(this,(uint)*(ushort *)((int)this + 0x15e68),&local_10);
      }
      else {
        FUN_0042ee50(this,local_24,&local_20,local_10,local_c,0);
      }
      param_3 = local_1c;
      iVar4 = local_20;
      param_2 = local_20;
      local_1c = 0;
      local_20 = 0;
      local_14 = puVar1[3];
      local_18 = puVar1[2];
    }
  }
  puVar2 = (uint *)FUN_0042eb70(this,*(int *)((int)this + 0x15c4c),&param_1,&local_20);
  if (puVar2 == (uint *)0x0) goto LAB_0042f4fb;
  iVar3 = *(int *)((int)this + 0x15c4c) * 0x1480;
  iVar4 = *(int *)(iVar3 + 0x10 + (int)this);
  if ((DAT_0044eabc != param_1) || (*(int *)(&DAT_0044eab4 + iVar4 * 4) != (iVar4 + -1) * param_1))
  {
    puVar6 = (undefined4 *)((int)this + iVar3 + 0x84);
    puVar7 = &DAT_0044eab8;
    for (; iVar5 = param_6, iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
  }
  switch(param_4 & 0x1f) {
  case 0:
  case 1:
switchD_0042f422_caseD_0:
    FUN_0042fa80((uint *)*puVar1,puVar2,param_5);
    break;
  case 2:
  case 3:
    iVar5 = param_5;
LAB_0042f483:
    FUN_0042fb30((uint *)*puVar1,(undefined4 *)((int)puVar2 + puVar1[2] * 2),iVar5);
    break;
  case 4:
  case 5:
    if (iVar5 == 0) {
      FUN_0042fa80((uint *)*puVar1,puVar2,(int)this + 0x15c68);
    }
    else {
      FUN_00430920((uint *)*puVar1,puVar2,iVar5);
    }
    break;
  case 6:
  case 7:
    if (iVar5 == 0) {
      iVar5 = (int)this + 0x15c68;
      goto LAB_0042f483;
    }
    FUN_00430ea0((uint *)*puVar1,(uint *)((int)puVar2 + puVar1[2] * 2),iVar5);
    break;
  case 8:
  case 9:
    if (iVar5 == 0) goto switchD_0042f422_caseD_0;
    FUN_0042fbe0((uint *)*puVar1,puVar2,param_5,iVar5);
    break;
  case 10:
  case 0xb:
    if (iVar5 == 0) {
      FUN_0042fb30((uint *)*puVar1,(undefined4 *)((int)puVar2 + puVar1[2] * 2),param_5);
    }
    else {
      FUN_00430280((uint *)*puVar1,(int *)((int)puVar2 + puVar1[2] * 2),param_5,iVar5);
    }
    break;
  case 0x10:
  case 0x11:
    FUN_00431420((byte *)*puVar1);
  }
  FUN_0042ec70(this,*(int *)((int)this + 0x15c4c),&local_20);
  iVar4 = param_2;
LAB_0042f4fb:
  if (local_28 == 1) {
    FUN_0042d8c0(this,local_24);
    FUN_0042ee50(this,1,&local_10,iVar4,param_3,0x20);
  }
  return 1;
}


// ==== FUN_0042f570 @ 0042f570 size=1091

undefined4 __thiscall FUN_0042f570(void *this,undefined1 *param_1,int *param_2)

{
  char cVar1;
  ushort uVar2;
  int *piVar3;
  BOOL BVar4;
  DWORD DVar5;
  uint uVar6;
  undefined4 uVar7;
  FILE *pFVar8;
  char *pcVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  char *pcVar15;
  int **ppiVar16;
  DWORD local_64;
  DWORD local_60;
  DWORD local_5c;
  FILE *local_58;
  uint local_54;
  int iStack_50;
  DWORD local_4c;
  int local_48;
  int local_44;
  uint local_40;
  int local_3c;
  char acStack_38 [2];
  uint uStack_36;
  undefined2 uStack_32;
  undefined2 uStack_30;
  undefined4 uStack_2e;
  undefined4 uStack_2a;
  uint uStack_26;
  int iStack_22;
  undefined2 uStack_1e;
  undefined2 uStack_1c;
  undefined4 uStack_1a;
  int iStack_16;
  undefined4 uStack_12;
  undefined4 uStack_e;
  undefined4 uStack_a;
  undefined4 uStack_6;
  
  piVar3 = param_2;
  if (param_2 == (int *)0x0) {
    uVar13 = *(uint *)((int)this + *(int *)((int)this + 0x15c4c) * 0x1480 + 0x14);
    iVar14 = *(int *)((int)this + *(int *)((int)this + 0x15c4c) * 0x1480 + 0x10);
    local_48 = 0;
    local_44 = 0;
    local_40 = uVar13;
    local_3c = iVar14;
  }
  else {
    FUN_0042f9c0(this,&local_48,param_2);
    local_48 = *piVar3;
    local_44 = piVar3[1];
    uVar13 = piVar3[2] - local_48;
    iVar14 = piVar3[3] - local_44;
    local_3c = piVar3[3];
    local_40 = piVar3[2];
  }
  local_58 = (FILE *)(iVar14 * uVar13 * 3 + 0x36);
  local_54 = uVar13;
  if (param_1[1] == ':') {
    uVar6 = 0xffffffff;
    pcVar9 = &DAT_00444e88;
    do {
      pcVar15 = pcVar9;
      if (uVar6 == 0) break;
      uVar6 = uVar6 - 1;
      pcVar15 = pcVar9 + 1;
      cVar1 = *pcVar9;
      pcVar9 = pcVar15;
    } while (cVar1 != '\0');
    uVar6 = ~uVar6;
    pcVar9 = pcVar15 + -uVar6;
    ppiVar16 = &param_2;
    for (uVar10 = uVar6 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
      *ppiVar16 = *(int **)pcVar9;
      pcVar9 = pcVar9 + 4;
      ppiVar16 = ppiVar16 + 1;
    }
    for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
      *(char *)ppiVar16 = *pcVar9;
      pcVar9 = pcVar9 + 1;
      ppiVar16 = (int **)((int)ppiVar16 + 1);
    }
    param_2 = (int *)CONCAT31(param_2._1_3_,*param_1);
    BVar4 = GetDiskFreeSpaceA((LPCSTR)&param_2,&local_64,&local_60,&local_5c,&local_4c);
    if (BVar4 == 0) {
      DVar5 = GetLastError();
      uVar6 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e8c,0x177,0x9871,
                           DVar5);
      iVar11 = (int)uVar6 >> 0x1f;
      goto LAB_0042f702;
    }
  }
  else {
    BVar4 = GetDiskFreeSpaceA((LPCSTR)0x0,&local_64,&local_60,&local_5c,&local_4c);
    if (BVar4 == 0) {
      DVar5 = GetLastError();
      uVar6 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e8c,0x170,0x9871,
                           DVar5);
      iVar11 = (int)uVar6 >> 0x1f;
      goto LAB_0042f702;
    }
  }
  uVar6 = local_64 * local_60 * local_5c;
  iVar11 = 0;
LAB_0042f702:
  if ((iVar11 <= (int)local_58 >> 0x1f) && ((iVar11 < (int)local_58 >> 0x1f || (uVar6 < local_58))))
  {
    return 0;
  }
  param_2 = FUN_00429480(&DAT_00449350,uVar13 * 3,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x4dc)
  ;
  if (param_2 == (int *)0x0) {
    uVar7 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x4dd,0x9860,0);
    return uVar7;
  }
  pcVar9 = acStack_38;
  for (iVar11 = 0xd; iVar11 != 0; iVar11 = iVar11 + -1) {
    pcVar9[0] = '\0';
    pcVar9[1] = '\0';
    pcVar9[2] = '\0';
    pcVar9[3] = '\0';
    pcVar9 = pcVar9 + 4;
  }
  pcVar9[0] = '\0';
  pcVar9[1] = '\0';
  iStack_16 = iVar14 * uVar13 * 3;
  uStack_36 = (uint)local_58;
  uStack_32 = 0;
  uStack_30 = 0;
  uStack_1a = 0;
  uStack_a = 0;
  uStack_6 = 0;
  acStack_38[0] = 'B';
  acStack_38[1] = 0x4d;
  uStack_2e = 0x36;
  uStack_1c = 0x18;
  uStack_2a = 0x28;
  uStack_1e = 1;
  uStack_12 = 0xec4;
  uStack_e = 0xec4;
  uStack_26 = uVar13;
  iStack_22 = iVar14;
  pFVar8 = (FILE *)FUN_00438ff5(param_1,&DAT_0044457c);
  local_58 = pFVar8;
  if (pFVar8 != (FILE *)0x0) {
    FUN_00439008(acStack_38,0x36,1,(int *)pFVar8);
    local_4c = FUN_0042eb70(this,*(int *)((int)this + 0x15c4c),&iStack_50,&local_48);
    if (local_4c != 0) {
      local_64 = 8 - *(int *)((int)this + 0x15c64);
      local_60 = (-(uint)(*(int *)((int)this + 0x15c64) != 6) & 0xffffffe0) + 0x3f;
      iVar14 = (local_3c + -1) * iStack_50;
      if (iStack_50 * local_44 <= iVar14) {
        do {
          iVar11 = local_48 * 2;
          iVar12 = (local_48 + uVar13) * 2;
          if (SBORROW4(iVar11,iVar12) != (int)(iVar11 + (local_48 + uVar13) * -2) < 0) {
            local_5c = iVar14 + local_4c;
            pcVar9 = (char *)((int)param_2 + 1);
            do {
              iVar11 = iVar11 + 2;
              uVar2 = *(ushort *)((local_5c - 2) + iVar11);
              pcVar9[-1] = (char)(uVar2 >> ((byte)*(undefined2 *)((int)this + 0x15c60) & 0x1f)) << 3
              ;
              *pcVar9 = ((byte)(uVar2 >> ((byte)*(undefined2 *)((int)this + 0x15c5c) & 0x1f)) &
                        (byte)local_60) << ((byte)local_64 & 0x1f);
              pcVar9[1] = (char)(uVar2 >> ((byte)*(undefined2 *)((int)this + 0x15c58) & 0x1f)) << 3;
              pcVar9 = pcVar9 + 3;
              uVar13 = local_54;
            } while (iVar11 < iVar12);
          }
          FUN_00439008((char *)param_2,uVar13,3,(int *)local_58);
          iVar14 = iVar14 - iStack_50;
          pFVar8 = local_58;
        } while (iStack_50 * local_44 <= iVar14);
      }
      FUN_0042ec70(this,*(int *)((int)this + 0x15c4c),&local_48);
    }
    FUN_004388a8(pFVar8);
    FUN_00429a40(&DAT_00449350,(int)param_2,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x51e);
    return 1;
  }
  FUN_00429a40(&DAT_00449350,(int)param_2,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x4f6);
  uVar7 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_API_DirectX_graph2dh_00444e60,0x4f7,0x9872,0);
  return uVar7;
}


// ==== FUN_0042f9c0 @ 0042f9c0 size=188

undefined4 __thiscall FUN_0042f9c0(void *this,int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  uVar5 = 2;
  iVar1 = *(int *)((int)this + *(int *)((int)this + 0x15c4c) * 0x1480 + 0x14);
  iVar2 = *(int *)((int)this + *(int *)((int)this + 0x15c4c) * 0x1480 + 0x10);
  if ((((param_2[3] < 1) || (iVar2 <= param_2[1])) || (iVar3 = param_2[2], iVar3 < 1)) ||
     (iVar4 = *param_2, iVar1 <= iVar4)) {
    return 0;
  }
  if (iVar4 < 0) {
    *param_1 = *param_1 - iVar4;
    *param_2 = 0;
  }
  else {
    if (iVar3 <= iVar1) goto LAB_0042fa2f;
    param_1[2] = param_1[2] + (iVar1 - iVar3);
    param_2[2] = iVar1;
  }
  uVar5 = 1;
LAB_0042fa2f:
  if (param_2[1] < 0) {
    param_1[1] = param_1[1] - param_2[1];
    param_2[1] = 0;
    return 1;
  }
  if (param_2[3] <= iVar2) {
    return uVar5;
  }
  param_1[3] = param_1[3] + (iVar2 - param_2[3]);
  param_2[3] = iVar2;
  return 1;
}


// ==== FUN_0042fa80 @ 0042fa80 size=170

void FUN_0042fa80(uint *param_1,undefined4 *param_2,int param_3)

{
  byte *pbVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  undefined4 *puVar6;
  
  uVar4 = (uint)(byte)param_1[1];
  uVar3 = *param_1;
  while (uVar3 != 0xffffffff) {
    puVar5 = (uint *)((int)param_1 + 5);
    param_2 = (undefined4 *)((int)param_2 + (&DAT_0044eab8)[uVar3 & 0xffff] + ((int)uVar3 >> 0x10));
    if (uVar4 != 0) {
      puVar6 = param_2;
      if (((uint)param_2 & 3) != 0) {
        puVar6 = (undefined4 *)((int)param_2 + 2);
        bVar2 = *(byte *)puVar5;
        puVar5 = (uint *)((int)param_1 + 6);
        uVar4 = uVar4 - 1;
        *(undefined2 *)param_2 = *(undefined2 *)(param_3 + (uint)bVar2 * 2);
      }
      while (1 < uVar4) {
        pbVar1 = (byte *)((int)puVar5 + 1);
        uVar3 = *puVar5;
        puVar5 = (uint *)((int)puVar5 + 2);
        *puVar6 = CONCAT22(*(undefined2 *)(param_3 + (uint)*pbVar1 * 2),
                           *(undefined2 *)(param_3 + (uint)(byte)uVar3 * 2));
        puVar6 = puVar6 + 1;
        uVar4 = uVar4 - 2;
      }
      param_2 = puVar6;
      if (uVar4 != 0) {
        param_2 = (undefined4 *)((int)puVar6 + 2);
        uVar3 = *puVar5;
        puVar5 = (uint *)((int)puVar5 + 1);
        uVar4 = 0;
        *(undefined2 *)puVar6 = *(undefined2 *)(param_3 + (uint)(byte)uVar3 * 2);
      }
    }
    uVar4 = CONCAT31((int3)(uVar4 >> 8),(byte)puVar5[1]);
    param_1 = puVar5;
    uVar3 = *puVar5;
  }
  return;
}


// ==== FUN_0042fb30 @ 0042fb30 size=163

void FUN_0042fb30(uint *param_1,undefined4 *param_2,int param_3)

{
  byte *pbVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  
  uVar4 = (uint)(byte)param_1[1];
  uVar3 = *param_1;
  while (uVar3 != 0xffffffff) {
    puVar5 = (uint *)((int)param_1 + 5);
    param_2 = (undefined4 *)
              ((int)param_2 + ((&DAT_0044eab8)[uVar3 & 0xffff] - ((int)uVar3 >> 0x10)));
    if (uVar4 != 0) {
      if (((uint)param_2 & 3) != 0) {
        param_2 = (undefined4 *)((int)param_2 + -2);
        bVar2 = *(byte *)puVar5;
        puVar5 = (uint *)((int)param_1 + 6);
        uVar4 = uVar4 - 1;
        *(undefined2 *)param_2 = *(undefined2 *)(param_3 + (uint)bVar2 * 2);
      }
      while (1 < uVar4) {
        uVar3 = *puVar5;
        param_2 = param_2 + -1;
        pbVar1 = (byte *)((int)puVar5 + 1);
        puVar5 = (uint *)((int)puVar5 + 2);
        *param_2 = CONCAT22(*(undefined2 *)(param_3 + (uint)(byte)uVar3 * 2),
                            *(undefined2 *)(param_3 + (uint)*pbVar1 * 2));
        uVar4 = uVar4 - 2;
      }
      if (uVar4 != 0) {
        param_2 = (undefined4 *)((int)param_2 + -2);
        uVar3 = *puVar5;
        puVar5 = (uint *)((int)puVar5 + 1);
        uVar4 = 0;
        *(undefined2 *)param_2 = *(undefined2 *)(param_3 + (uint)(byte)uVar3 * 2);
      }
    }
    uVar4 = CONCAT31((int3)(uVar4 >> 8),(byte)puVar5[1]);
    param_1 = puVar5;
    uVar3 = *puVar5;
  }
  return;
}


// ==== FUN_0042fbe0 @ 0042fbe0 size=1655

/* WARNING (jumptable): Unable to track spacebase fully for stack */

void FUN_0042fbe0(uint *param_1,uint *param_2,int param_3,undefined4 param_4)

{
  byte *pbVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint *puVar6;
  uint *puVar7;
  
  switch(param_4) {
  case 1:
    uVar3 = (uint)(byte)param_1[1];
    uVar5 = *param_1;
    while (uVar5 != 0xffffffff) {
      puVar6 = (uint *)((int)param_1 + 5);
      param_2 = (uint *)((int)param_2 + (&DAT_0044eab8)[uVar5 & 0xffff] + ((int)uVar5 >> 0x10));
      if (uVar3 != 0) {
        puVar7 = param_2;
        if (((uint)param_2 & 3) != 0) {
          bVar2 = *(byte *)puVar6;
          puVar7 = (uint *)((int)param_2 + 2);
          puVar6 = (uint *)((int)param_1 + 6);
          uVar3 = uVar3 - 1;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)bVar2 * 2) +
               (short)(((uint)(ushort)*param_2 & DAT_0044fac0 << 3) >> 3);
        }
        while (1 < uVar3) {
          pbVar1 = (byte *)((int)puVar6 + 1);
          uVar5 = *puVar6;
          puVar6 = (uint *)((int)puVar6 + 2);
          *puVar7 = CONCAT22(*(undefined2 *)(param_3 + (uint)*pbVar1 * 2),
                             *(undefined2 *)(param_3 + (uint)(byte)uVar5 * 2)) +
                    (*puVar7 >> 3 & DAT_0044fac0);
          puVar7 = puVar7 + 1;
          uVar3 = uVar3 - 2;
        }
        param_2 = puVar7;
        if (uVar3 != 0) {
          uVar5 = *puVar6;
          param_2 = (uint *)((int)puVar7 + 2);
          puVar6 = (uint *)((int)puVar6 + 1);
          uVar3 = 0;
          *(short *)puVar7 =
               (short)*(undefined4 *)(param_3 + (uint)(byte)uVar5 * 2) +
               (short)(((uint)(ushort)*puVar7 & DAT_0044fac0 << 3) >> 3);
        }
      }
      uVar3 = CONCAT31((int3)(uVar3 >> 8),(byte)puVar6[1]);
      param_1 = puVar6;
      uVar5 = *puVar6;
    }
    break;
  case 2:
    uVar3 = (uint)(byte)param_1[1];
    uVar5 = *param_1;
    while (uVar5 != 0xffffffff) {
      puVar6 = (uint *)((int)param_1 + 5);
      param_2 = (uint *)((int)param_2 + (&DAT_0044eab8)[uVar5 & 0xffff] + ((int)uVar5 >> 0x10));
      if (uVar3 != 0) {
        puVar7 = param_2;
        if (((uint)param_2 & 3) != 0) {
          bVar2 = *(byte *)puVar6;
          puVar7 = (uint *)((int)param_2 + 2);
          puVar6 = (uint *)((int)param_1 + 6);
          uVar3 = uVar3 - 1;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)bVar2 * 2) +
               (short)(((uint)(ushort)*param_2 & DAT_0044fab8 << 2) >> 2);
        }
        while (1 < uVar3) {
          pbVar1 = (byte *)((int)puVar6 + 1);
          uVar5 = *puVar6;
          puVar6 = (uint *)((int)puVar6 + 2);
          *puVar7 = CONCAT22(*(undefined2 *)(param_3 + (uint)*pbVar1 * 2),
                             *(undefined2 *)(param_3 + (uint)(byte)uVar5 * 2)) +
                    (*puVar7 >> 2 & DAT_0044fab8);
          puVar7 = puVar7 + 1;
          uVar3 = uVar3 - 2;
        }
        param_2 = puVar7;
        if (uVar3 != 0) {
          uVar5 = *puVar6;
          param_2 = (uint *)((int)puVar7 + 2);
          puVar6 = (uint *)((int)puVar6 + 1);
          uVar3 = 0;
          *(short *)puVar7 =
               (short)*(undefined4 *)(param_3 + (uint)(byte)uVar5 * 2) +
               (short)(((uint)(ushort)*puVar7 & DAT_0044fab8 << 2) >> 2);
        }
      }
      uVar3 = CONCAT31((int3)(uVar3 >> 8),(byte)puVar6[1]);
      param_1 = puVar6;
      uVar5 = *puVar6;
    }
    break;
  case 3:
    uVar3 = (uint)(byte)param_1[1];
    uVar5 = *param_1;
    while (uVar5 != 0xffffffff) {
      puVar6 = (uint *)((int)param_1 + 5);
      param_2 = (uint *)((int)param_2 + (&DAT_0044eab8)[uVar5 & 0xffff] + ((int)uVar5 >> 0x10));
      if (uVar3 != 0) {
        puVar7 = param_2;
        if (((uint)param_2 & 3) != 0) {
          bVar2 = *(byte *)puVar6;
          puVar7 = (uint *)((int)param_2 + 2);
          puVar6 = (uint *)((int)param_1 + 6);
          uVar3 = uVar3 - 1;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)bVar2 * 2) +
               (short)(((uint)(ushort)*param_2 & DAT_0044fab8 << 2) >> 2) +
               (short)(((uint)(ushort)*param_2 & DAT_0044fac0 << 3) >> 3);
        }
        while (DAT_0044fecc = uVar3 - 2, 1 < uVar3) {
          pbVar1 = (byte *)((int)puVar6 + 1);
          uVar5 = *puVar6;
          puVar6 = (uint *)((int)puVar6 + 2);
          *puVar7 = CONCAT22(*(undefined2 *)(param_3 + (uint)*pbVar1 * 2),
                             *(undefined2 *)(param_3 + (uint)(byte)uVar5 * 2)) +
                    (*puVar7 >> 2 & DAT_0044fab8) + (*puVar7 >> 3 & DAT_0044fac0);
          puVar7 = puVar7 + 1;
          uVar3 = DAT_0044fecc;
        }
        param_2 = puVar7;
        if (uVar3 != 0) {
          uVar5 = *puVar6;
          param_2 = (uint *)((int)puVar7 + 2);
          puVar6 = (uint *)((int)puVar6 + 1);
          uVar3 = 0;
          *(short *)puVar7 =
               (short)*(undefined4 *)(param_3 + (uint)(byte)uVar5 * 2) +
               (short)(((uint)(ushort)*puVar7 & DAT_0044fab8 << 2) >> 2) +
               (short)(((uint)(ushort)*puVar7 & DAT_0044fac0 << 3) >> 3);
        }
      }
      uVar3 = CONCAT31((int3)(uVar3 >> 8),(byte)puVar6[1]);
      param_1 = puVar6;
      uVar5 = *puVar6;
    }
    break;
  case 4:
    uVar3 = (uint)(byte)param_1[1];
    uVar5 = *param_1;
    while (uVar5 != 0xffffffff) {
      puVar6 = (uint *)((int)param_1 + 5);
      param_2 = (uint *)((int)param_2 + (&DAT_0044eab8)[uVar5 & 0xffff] + ((int)uVar5 >> 0x10));
      if (uVar3 != 0) {
        puVar7 = param_2;
        if (((uint)param_2 & 3) != 0) {
          bVar2 = *(byte *)puVar6;
          puVar7 = (uint *)((int)param_2 + 2);
          puVar6 = (uint *)((int)param_1 + 6);
          uVar3 = uVar3 - 1;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)bVar2 * 2) +
               (short)(((uint)(ushort)*param_2 & DAT_0044fabc << 1) >> 1);
        }
        while (1 < uVar3) {
          pbVar1 = (byte *)((int)puVar6 + 1);
          uVar5 = *puVar6;
          puVar6 = (uint *)((int)puVar6 + 2);
          *puVar7 = CONCAT22(*(undefined2 *)(param_3 + (uint)*pbVar1 * 2),
                             *(undefined2 *)(param_3 + (uint)(byte)uVar5 * 2)) +
                    (*puVar7 >> 1 & DAT_0044fabc);
          puVar7 = puVar7 + 1;
          uVar3 = uVar3 - 2;
        }
        param_2 = puVar7;
        if (uVar3 != 0) {
          uVar5 = *puVar6;
          param_2 = (uint *)((int)puVar7 + 2);
          puVar6 = (uint *)((int)puVar6 + 1);
          uVar3 = 0;
          *(short *)puVar7 =
               (short)*(undefined4 *)(param_3 + (uint)(byte)uVar5 * 2) +
               (short)(((uint)(ushort)*puVar7 & DAT_0044fabc << 1) >> 1);
        }
      }
      uVar3 = CONCAT31((int3)(uVar3 >> 8),(byte)puVar6[1]);
      param_1 = puVar6;
      uVar5 = *puVar6;
    }
    break;
  case 5:
    uVar3 = (uint)(byte)param_1[1];
    uVar5 = *param_1;
    while (uVar5 != 0xffffffff) {
      puVar6 = (uint *)((int)param_1 + 5);
      param_2 = (uint *)((int)param_2 + (&DAT_0044eab8)[uVar5 & 0xffff] + ((int)uVar5 >> 0x10));
      if (uVar3 != 0) {
        puVar7 = param_2;
        if (((uint)param_2 & 3) != 0) {
          bVar2 = *(byte *)puVar6;
          puVar7 = (uint *)((int)param_2 + 2);
          puVar6 = (uint *)((int)param_1 + 6);
          uVar3 = uVar3 - 1;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)bVar2 * 2) +
               (short)(((uint)(ushort)*param_2 & DAT_0044fabc << 1) >> 1) +
               (short)(((uint)(ushort)*param_2 & DAT_0044fac0 << 3) >> 3);
        }
        while (DAT_0044fecc = uVar3 - 2, 1 < uVar3) {
          pbVar1 = (byte *)((int)puVar6 + 1);
          uVar5 = *puVar6;
          puVar6 = (uint *)((int)puVar6 + 2);
          *puVar7 = CONCAT22(*(undefined2 *)(param_3 + (uint)*pbVar1 * 2),
                             *(undefined2 *)(param_3 + (uint)(byte)uVar5 * 2)) +
                    (*puVar7 >> 1 & DAT_0044fabc) + (*puVar7 >> 3 & DAT_0044fac0);
          puVar7 = puVar7 + 1;
          uVar3 = DAT_0044fecc;
        }
        param_2 = puVar7;
        if (uVar3 != 0) {
          uVar5 = *puVar6;
          param_2 = (uint *)((int)puVar7 + 2);
          puVar6 = (uint *)((int)puVar6 + 1);
          uVar3 = 0;
          *(short *)puVar7 =
               (short)*(undefined4 *)(param_3 + (uint)(byte)uVar5 * 2) +
               (short)(((uint)(ushort)*puVar7 & DAT_0044fabc << 1) >> 1) +
               (short)(((uint)(ushort)*puVar7 & DAT_0044fac0 << 3) >> 3);
        }
      }
      uVar3 = CONCAT31((int3)(uVar3 >> 8),(byte)puVar6[1]);
      param_1 = puVar6;
      uVar5 = *puVar6;
    }
    break;
  case 6:
    iVar4 = 0;
    uVar3 = (uint)(byte)param_1[1];
    uVar5 = *param_1;
    while (uVar5 != 0xffffffff) {
      puVar6 = (uint *)((int)param_1 + 5);
      param_2 = (uint *)((int)param_2 + (&DAT_0044eab8)[uVar5 & 0xffff] + ((int)uVar5 >> 0x10));
      if (uVar3 != 0) {
        puVar7 = param_2;
        if (((uint)param_2 & 3) != 0) {
          uVar5 = CONCAT22((short)((uint)iVar4 >> 0x10),(short)*param_2);
          bVar2 = *(byte *)puVar6;
          puVar7 = (uint *)((int)param_2 + 2);
          puVar6 = (uint *)((int)param_1 + 6);
          iVar4 = uVar5 - (uVar5 >> 2 & DAT_0044fab8);
          uVar3 = uVar3 - 1;
          *(short *)param_2 = (short)*(undefined4 *)(param_3 + (uint)bVar2 * 2) + (short)iVar4;
        }
        while (DAT_0044fecc = uVar3 - 2, 1 < uVar3) {
          pbVar1 = (byte *)((int)puVar6 + 1);
          uVar5 = *puVar6;
          iVar4 = 0;
          puVar6 = (uint *)((int)puVar6 + 2);
          *puVar7 = CONCAT22(*(undefined2 *)(param_3 + (uint)*pbVar1 * 2),
                             *(undefined2 *)(param_3 + (uint)(byte)uVar5 * 2)) +
                    (*puVar7 - (*puVar7 >> 2 & DAT_0044fab8));
          puVar7 = puVar7 + 1;
          uVar3 = DAT_0044fecc;
        }
        param_2 = puVar7;
        if (uVar3 != 0) {
          uVar3 = CONCAT22((short)((uint)iVar4 >> 0x10),(short)*puVar7);
          uVar5 = *puVar6;
          param_2 = (uint *)((int)puVar7 + 2);
          puVar6 = (uint *)((int)puVar6 + 1);
          iVar4 = uVar3 - (uVar3 >> 2 & DAT_0044fab8);
          uVar3 = 0;
          *(short *)puVar7 = (short)*(undefined4 *)(param_3 + (uint)(byte)uVar5 * 2) + (short)iVar4;
        }
      }
      uVar3 = CONCAT31((int3)(uVar3 >> 8),(byte)puVar6[1]);
      param_1 = puVar6;
      uVar5 = *puVar6;
    }
    break;
  case 7:
    iVar4 = 0;
    uVar3 = (uint)(byte)param_1[1];
    uVar5 = *param_1;
    while (uVar5 != 0xffffffff) {
      puVar6 = (uint *)((int)param_1 + 5);
      param_2 = (uint *)((int)param_2 + (&DAT_0044eab8)[uVar5 & 0xffff] + ((int)uVar5 >> 0x10));
      if (uVar3 != 0) {
        puVar7 = param_2;
        if (((uint)param_2 & 3) != 0) {
          uVar5 = CONCAT22((short)((uint)iVar4 >> 0x10),(short)*param_2);
          bVar2 = *(byte *)puVar6;
          puVar7 = (uint *)((int)param_2 + 2);
          puVar6 = (uint *)((int)param_1 + 6);
          iVar4 = uVar5 - (uVar5 >> 3 & DAT_0044fac0);
          uVar3 = uVar3 - 1;
          *(short *)param_2 = (short)*(undefined4 *)(param_3 + (uint)bVar2 * 2) + (short)iVar4;
        }
        while (DAT_0044fecc = uVar3 - 2, 1 < uVar3) {
          pbVar1 = (byte *)((int)puVar6 + 1);
          uVar5 = *puVar6;
          iVar4 = 0;
          puVar6 = (uint *)((int)puVar6 + 2);
          *puVar7 = CONCAT22(*(undefined2 *)(param_3 + (uint)*pbVar1 * 2),
                             *(undefined2 *)(param_3 + (uint)(byte)uVar5 * 2)) +
                    (*puVar7 - (*puVar7 >> 3 & DAT_0044fac0));
          puVar7 = puVar7 + 1;
          uVar3 = DAT_0044fecc;
        }
        param_2 = puVar7;
        if (uVar3 != 0) {
          uVar3 = CONCAT22((short)((uint)iVar4 >> 0x10),(short)*puVar7);
          uVar5 = *puVar6;
          param_2 = (uint *)((int)puVar7 + 2);
          puVar6 = (uint *)((int)puVar6 + 1);
          iVar4 = uVar3 - (uVar3 >> 3 & DAT_0044fac0);
          uVar3 = 0;
          *(short *)puVar7 = (short)*(undefined4 *)(param_3 + (uint)(byte)uVar5 * 2) + (short)iVar4;
        }
      }
      uVar3 = CONCAT31((int3)(uVar3 >> 8),(byte)puVar6[1]);
      param_1 = puVar6;
      uVar5 = *puVar6;
    }
  }
  return;
}


// ==== FUN_00430280 @ 00430280 size=1655

/* WARNING (jumptable): Unable to track spacebase fully for stack */

void FUN_00430280(uint *param_1,int *param_2,int param_3,undefined4 param_4)

{
  uint *puVar1;
  byte *pbVar2;
  ushort *puVar3;
  byte bVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint *puVar8;
  
  switch(param_4) {
  case 1:
    uVar5 = (uint)(byte)param_1[1];
    uVar7 = *param_1;
    while (uVar7 != 0xffffffff) {
      puVar8 = (uint *)((int)param_1 + 5);
      param_2 = (int *)((int)param_2 + ((&DAT_0044eab8)[uVar7 & 0xffff] - ((int)uVar7 >> 0x10)));
      if (uVar5 != 0) {
        if (((uint)param_2 & 3) != 0) {
          puVar3 = (ushort *)((int)param_2 + -2);
          bVar4 = *(byte *)puVar8;
          param_2 = (int *)((int)param_2 + -2);
          puVar8 = (uint *)((int)param_1 + 6);
          uVar5 = uVar5 - 1;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)bVar4 * 2) +
               (short)(((uint)*puVar3 & DAT_0044fac0 << 3) >> 3);
        }
        while (1 < uVar5) {
          puVar1 = (uint *)(param_2 + -1);
          uVar7 = *puVar8;
          pbVar2 = (byte *)((int)puVar8 + 1);
          param_2 = param_2 + -1;
          puVar8 = (uint *)((int)puVar8 + 2);
          *param_2 = CONCAT22(*(undefined2 *)(param_3 + (uint)(byte)uVar7 * 2),
                              *(undefined2 *)(param_3 + (uint)*pbVar2 * 2)) +
                     (*puVar1 >> 3 & DAT_0044fac0);
          uVar5 = uVar5 - 2;
        }
        if (uVar5 != 0) {
          puVar3 = (ushort *)((int)param_2 + -2);
          uVar7 = *puVar8;
          param_2 = (int *)((int)param_2 + -2);
          puVar8 = (uint *)((int)puVar8 + 1);
          uVar5 = 0;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)(byte)uVar7 * 2) +
               (short)(((uint)*puVar3 & DAT_0044fac0 << 3) >> 3);
        }
      }
      uVar5 = CONCAT31((int3)(uVar5 >> 8),(byte)puVar8[1]);
      param_1 = puVar8;
      uVar7 = *puVar8;
    }
    break;
  case 2:
    uVar5 = (uint)(byte)param_1[1];
    uVar7 = *param_1;
    while (uVar7 != 0xffffffff) {
      puVar8 = (uint *)((int)param_1 + 5);
      param_2 = (int *)((int)param_2 + ((&DAT_0044eab8)[uVar7 & 0xffff] - ((int)uVar7 >> 0x10)));
      if (uVar5 != 0) {
        if (((uint)param_2 & 3) != 0) {
          puVar3 = (ushort *)((int)param_2 + -2);
          bVar4 = *(byte *)puVar8;
          param_2 = (int *)((int)param_2 + -2);
          puVar8 = (uint *)((int)param_1 + 6);
          uVar5 = uVar5 - 1;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)bVar4 * 2) +
               (short)(((uint)*puVar3 & DAT_0044fab8 << 2) >> 2);
        }
        while (1 < uVar5) {
          puVar1 = (uint *)(param_2 + -1);
          uVar7 = *puVar8;
          pbVar2 = (byte *)((int)puVar8 + 1);
          param_2 = param_2 + -1;
          puVar8 = (uint *)((int)puVar8 + 2);
          *param_2 = CONCAT22(*(undefined2 *)(param_3 + (uint)(byte)uVar7 * 2),
                              *(undefined2 *)(param_3 + (uint)*pbVar2 * 2)) +
                     (*puVar1 >> 2 & DAT_0044fab8);
          uVar5 = uVar5 - 2;
        }
        if (uVar5 != 0) {
          puVar3 = (ushort *)((int)param_2 + -2);
          uVar7 = *puVar8;
          param_2 = (int *)((int)param_2 + -2);
          puVar8 = (uint *)((int)puVar8 + 1);
          uVar5 = 0;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)(byte)uVar7 * 2) +
               (short)(((uint)*puVar3 & DAT_0044fab8 << 2) >> 2);
        }
      }
      uVar5 = CONCAT31((int3)(uVar5 >> 8),(byte)puVar8[1]);
      param_1 = puVar8;
      uVar7 = *puVar8;
    }
    break;
  case 3:
    uVar5 = (uint)(byte)param_1[1];
    uVar7 = *param_1;
    while (uVar7 != 0xffffffff) {
      puVar8 = (uint *)((int)param_1 + 5);
      param_2 = (int *)((int)param_2 + ((&DAT_0044eab8)[uVar7 & 0xffff] - ((int)uVar7 >> 0x10)));
      if (uVar5 != 0) {
        if (((uint)param_2 & 3) != 0) {
          puVar3 = (ushort *)((int)param_2 + -2);
          bVar4 = *(byte *)puVar8;
          param_2 = (int *)((int)param_2 + -2);
          puVar8 = (uint *)((int)param_1 + 6);
          uVar5 = uVar5 - 1;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)bVar4 * 2) +
               (short)(((uint)*puVar3 & DAT_0044fab8 << 2) >> 2) +
               (short)(((uint)*puVar3 & DAT_0044fac0 << 3) >> 3);
        }
        while (DAT_0044fecc = uVar5 - 2, 1 < uVar5) {
          puVar1 = (uint *)(param_2 + -1);
          uVar7 = *puVar8;
          pbVar2 = (byte *)((int)puVar8 + 1);
          param_2 = param_2 + -1;
          puVar8 = (uint *)((int)puVar8 + 2);
          *param_2 = CONCAT22(*(undefined2 *)(param_3 + (uint)(byte)uVar7 * 2),
                              *(undefined2 *)(param_3 + (uint)*pbVar2 * 2)) +
                     (*puVar1 >> 2 & DAT_0044fab8) + (*puVar1 >> 3 & DAT_0044fac0);
          uVar5 = DAT_0044fecc;
        }
        if (uVar5 != 0) {
          puVar3 = (ushort *)((int)param_2 + -2);
          uVar7 = *puVar8;
          param_2 = (int *)((int)param_2 + -2);
          puVar8 = (uint *)((int)puVar8 + 1);
          uVar5 = 0;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)(byte)uVar7 * 2) +
               (short)(((uint)*puVar3 & DAT_0044fab8 << 2) >> 2) +
               (short)(((uint)*puVar3 & DAT_0044fac0 << 3) >> 3);
        }
      }
      uVar5 = CONCAT31((int3)(uVar5 >> 8),(byte)puVar8[1]);
      param_1 = puVar8;
      uVar7 = *puVar8;
    }
    break;
  case 4:
    uVar5 = (uint)(byte)param_1[1];
    uVar7 = *param_1;
    while (uVar7 != 0xffffffff) {
      puVar8 = (uint *)((int)param_1 + 5);
      param_2 = (int *)((int)param_2 + ((&DAT_0044eab8)[uVar7 & 0xffff] - ((int)uVar7 >> 0x10)));
      if (uVar5 != 0) {
        if (((uint)param_2 & 3) != 0) {
          puVar3 = (ushort *)((int)param_2 + -2);
          bVar4 = *(byte *)puVar8;
          param_2 = (int *)((int)param_2 + -2);
          puVar8 = (uint *)((int)param_1 + 6);
          uVar5 = uVar5 - 1;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)bVar4 * 2) +
               (short)(((uint)*puVar3 & DAT_0044fabc << 1) >> 1);
        }
        while (1 < uVar5) {
          puVar1 = (uint *)(param_2 + -1);
          uVar7 = *puVar8;
          pbVar2 = (byte *)((int)puVar8 + 1);
          param_2 = param_2 + -1;
          puVar8 = (uint *)((int)puVar8 + 2);
          *param_2 = CONCAT22(*(undefined2 *)(param_3 + (uint)(byte)uVar7 * 2),
                              *(undefined2 *)(param_3 + (uint)*pbVar2 * 2)) +
                     (*puVar1 >> 1 & DAT_0044fabc);
          uVar5 = uVar5 - 2;
        }
        if (uVar5 != 0) {
          puVar3 = (ushort *)((int)param_2 + -2);
          uVar7 = *puVar8;
          param_2 = (int *)((int)param_2 + -2);
          puVar8 = (uint *)((int)puVar8 + 1);
          uVar5 = 0;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)(byte)uVar7 * 2) +
               (short)(((uint)*puVar3 & DAT_0044fabc << 1) >> 1);
        }
      }
      uVar5 = CONCAT31((int3)(uVar5 >> 8),(byte)puVar8[1]);
      param_1 = puVar8;
      uVar7 = *puVar8;
    }
    break;
  case 5:
    uVar5 = (uint)(byte)param_1[1];
    uVar7 = *param_1;
    while (uVar7 != 0xffffffff) {
      puVar8 = (uint *)((int)param_1 + 5);
      param_2 = (int *)((int)param_2 + ((&DAT_0044eab8)[uVar7 & 0xffff] - ((int)uVar7 >> 0x10)));
      if (uVar5 != 0) {
        if (((uint)param_2 & 3) != 0) {
          puVar3 = (ushort *)((int)param_2 + -2);
          bVar4 = *(byte *)puVar8;
          param_2 = (int *)((int)param_2 + -2);
          puVar8 = (uint *)((int)param_1 + 6);
          uVar5 = uVar5 - 1;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)bVar4 * 2) +
               (short)(((uint)*puVar3 & DAT_0044fabc << 1) >> 1) +
               (short)(((uint)*puVar3 & DAT_0044fac0 << 3) >> 3);
        }
        while (DAT_0044fecc = uVar5 - 2, 1 < uVar5) {
          puVar1 = (uint *)(param_2 + -1);
          uVar7 = *puVar8;
          pbVar2 = (byte *)((int)puVar8 + 1);
          param_2 = param_2 + -1;
          puVar8 = (uint *)((int)puVar8 + 2);
          *param_2 = CONCAT22(*(undefined2 *)(param_3 + (uint)(byte)uVar7 * 2),
                              *(undefined2 *)(param_3 + (uint)*pbVar2 * 2)) +
                     (*puVar1 >> 1 & DAT_0044fabc) + (*puVar1 >> 3 & DAT_0044fac0);
          uVar5 = DAT_0044fecc;
        }
        if (uVar5 != 0) {
          puVar3 = (ushort *)((int)param_2 + -2);
          uVar7 = *puVar8;
          param_2 = (int *)((int)param_2 + -2);
          puVar8 = (uint *)((int)puVar8 + 1);
          uVar5 = 0;
          *(short *)param_2 =
               (short)*(undefined4 *)(param_3 + (uint)(byte)uVar7 * 2) +
               (short)(((uint)*puVar3 & DAT_0044fabc << 1) >> 1) +
               (short)(((uint)*puVar3 & DAT_0044fac0 << 3) >> 3);
        }
      }
      uVar5 = CONCAT31((int3)(uVar5 >> 8),(byte)puVar8[1]);
      param_1 = puVar8;
      uVar7 = *puVar8;
    }
    break;
  case 6:
    iVar6 = 0;
    uVar5 = (uint)(byte)param_1[1];
    uVar7 = *param_1;
    while (uVar7 != 0xffffffff) {
      puVar8 = (uint *)((int)param_1 + 5);
      param_2 = (int *)((int)param_2 + ((&DAT_0044eab8)[uVar7 & 0xffff] - ((int)uVar7 >> 0x10)));
      if (uVar5 != 0) {
        if (((uint)param_2 & 3) != 0) {
          uVar7 = CONCAT22((short)((uint)iVar6 >> 0x10),*(short *)((int)param_2 + -2));
          bVar4 = *(byte *)puVar8;
          param_2 = (int *)((int)param_2 + -2);
          puVar8 = (uint *)((int)param_1 + 6);
          iVar6 = uVar7 - (uVar7 >> 2 & DAT_0044fab8);
          uVar5 = uVar5 - 1;
          *(short *)param_2 = (short)*(undefined4 *)(param_3 + (uint)bVar4 * 2) + (short)iVar6;
        }
        while (DAT_0044fecc = uVar5 - 2, 1 < uVar5) {
          puVar1 = (uint *)(param_2 + -1);
          uVar7 = *puVar8;
          pbVar2 = (byte *)((int)puVar8 + 1);
          iVar6 = 0;
          param_2 = param_2 + -1;
          puVar8 = (uint *)((int)puVar8 + 2);
          *param_2 = CONCAT22(*(undefined2 *)(param_3 + (uint)(byte)uVar7 * 2),
                              *(undefined2 *)(param_3 + (uint)*pbVar2 * 2)) +
                     (*puVar1 - (*puVar1 >> 2 & DAT_0044fab8));
          uVar5 = DAT_0044fecc;
        }
        if (uVar5 != 0) {
          uVar5 = CONCAT22((short)((uint)iVar6 >> 0x10),*(short *)((int)param_2 + -2));
          uVar7 = *puVar8;
          param_2 = (int *)((int)param_2 + -2);
          puVar8 = (uint *)((int)puVar8 + 1);
          iVar6 = uVar5 - (uVar5 >> 2 & DAT_0044fab8);
          uVar5 = 0;
          *(short *)param_2 = (short)*(undefined4 *)(param_3 + (uint)(byte)uVar7 * 2) + (short)iVar6
          ;
        }
      }
      uVar5 = CONCAT31((int3)(uVar5 >> 8),(byte)puVar8[1]);
      param_1 = puVar8;
      uVar7 = *puVar8;
    }
    break;
  case 7:
    iVar6 = 0;
    uVar5 = (uint)(byte)param_1[1];
    uVar7 = *param_1;
    while (uVar7 != 0xffffffff) {
      puVar8 = (uint *)((int)param_1 + 5);
      param_2 = (int *)((int)param_2 + ((&DAT_0044eab8)[uVar7 & 0xffff] - ((int)uVar7 >> 0x10)));
      if (uVar5 != 0) {
        if (((uint)param_2 & 3) != 0) {
          uVar7 = CONCAT22((short)((uint)iVar6 >> 0x10),*(short *)((int)param_2 + -2));
          bVar4 = *(byte *)puVar8;
          param_2 = (int *)((int)param_2 + -2);
          puVar8 = (uint *)((int)param_1 + 6);
          iVar6 = uVar7 - (uVar7 >> 3 & DAT_0044fac0);
          uVar5 = uVar5 - 1;
          *(short *)param_2 = (short)*(undefined4 *)(param_3 + (uint)bVar4 * 2) + (short)iVar6;
        }
        while (DAT_0044fecc = uVar5 - 2, 1 < uVar5) {
          puVar1 = (uint *)(param_2 + -1);
          uVar7 = *puVar8;
          pbVar2 = (byte *)((int)puVar8 + 1);
          iVar6 = 0;
          param_2 = param_2 + -1;
          puVar8 = (uint *)((int)puVar8 + 2);
          *param_2 = CONCAT22(*(undefined2 *)(param_3 + (uint)(byte)uVar7 * 2),
                              *(undefined2 *)(param_3 + (uint)*pbVar2 * 2)) +
                     (*puVar1 - (*puVar1 >> 3 & DAT_0044fac0));
          uVar5 = DAT_0044fecc;
        }
        if (uVar5 != 0) {
          uVar5 = CONCAT22((short)((uint)iVar6 >> 0x10),*(short *)((int)param_2 + -2));
          uVar7 = *puVar8;
          param_2 = (int *)((int)param_2 + -2);
          puVar8 = (uint *)((int)puVar8 + 1);
          iVar6 = uVar5 - (uVar5 >> 3 & DAT_0044fac0);
          uVar5 = 0;
          *(short *)param_2 = (short)*(undefined4 *)(param_3 + (uint)(byte)uVar7 * 2) + (short)iVar6
          ;
        }
      }
      uVar5 = CONCAT31((int3)(uVar5 >> 8),(byte)puVar8[1]);
      param_1 = puVar8;
      uVar7 = *puVar8;
    }
  }
  return;
}


// ==== FUN_00430920 @ 00430920 size=1367

/* WARNING (jumptable): Unable to track spacebase fully for stack */

void FUN_00430920(uint *param_1,uint *param_2,undefined4 param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint *puVar5;
  
  switch(param_3) {
  case 1:
    uVar2 = (uint)(byte)param_1[1];
    uVar3 = *param_1;
    while (uVar3 != 0xffffffff) {
      uVar1 = (&DAT_0044eab8)[uVar3 & 0xffff];
      param_2 = (uint *)((int)param_2 + uVar1 + ((int)uVar3 >> 0x10));
      param_1 = (uint *)((int)param_1 + uVar2 + 5);
      if (uVar2 != 0) {
        puVar5 = param_2;
        if (((uint)param_2 & 3) != 0) {
          puVar5 = (uint *)((int)param_2 + 2);
          uVar1 = CONCAT22((short)(uVar1 >> 0x10),(short)*param_2) >> 3 & DAT_0044fac0;
          uVar2 = uVar2 - 1;
          *(short *)param_2 = (short)uVar1;
        }
        while (param_2 = puVar5, 3 < uVar2) {
          uVar1 = *puVar5 >> 3 & DAT_0044fac0;
          uVar3 = puVar5[1] >> 3 & DAT_0044fac0;
          *puVar5 = uVar1;
          puVar5[1] = uVar3;
          puVar5 = puVar5 + 2;
          uVar2 = uVar2 - 4;
        }
        for (; uVar2 != 0; uVar2 = uVar2 - 1) {
          uVar1 = CONCAT22((short)(uVar1 >> 0x10),(short)*param_2) >> 3 & DAT_0044fac0;
          *(short *)param_2 = (short)uVar1;
          param_2 = (uint *)((int)param_2 + 2);
        }
      }
      uVar2 = CONCAT31((int3)(uVar2 >> 8),(char)param_1[1]);
      uVar3 = *param_1;
    }
    break;
  case 2:
    uVar2 = (uint)(byte)param_1[1];
    uVar3 = *param_1;
    while (uVar3 != 0xffffffff) {
      uVar1 = (&DAT_0044eab8)[uVar3 & 0xffff];
      param_2 = (uint *)((int)param_2 + uVar1 + ((int)uVar3 >> 0x10));
      param_1 = (uint *)((int)param_1 + uVar2 + 5);
      if (uVar2 != 0) {
        puVar5 = param_2;
        if (((uint)param_2 & 3) != 0) {
          puVar5 = (uint *)((int)param_2 + 2);
          uVar1 = CONCAT22((short)(uVar1 >> 0x10),(short)*param_2) >> 2 & DAT_0044fab8;
          uVar2 = uVar2 - 1;
          *(short *)param_2 = (short)uVar1;
        }
        while (param_2 = puVar5, 3 < uVar2) {
          uVar1 = *puVar5 >> 2 & DAT_0044fab8;
          uVar3 = puVar5[1] >> 2 & DAT_0044fab8;
          *puVar5 = uVar1;
          puVar5[1] = uVar3;
          puVar5 = puVar5 + 2;
          uVar2 = uVar2 - 4;
        }
        for (; uVar2 != 0; uVar2 = uVar2 - 1) {
          uVar1 = CONCAT22((short)(uVar1 >> 0x10),(short)*param_2) >> 2 & DAT_0044fab8;
          *(short *)param_2 = (short)uVar1;
          param_2 = (uint *)((int)param_2 + 2);
        }
      }
      uVar2 = CONCAT31((int3)(uVar2 >> 8),(char)param_1[1]);
      uVar3 = *param_1;
    }
    break;
  case 3:
    uVar2 = (uint)(byte)param_1[1];
    uVar3 = *param_1;
    while (uVar3 != 0xffffffff) {
      uVar1 = (&DAT_0044eab8)[uVar3 & 0xffff];
      param_2 = (uint *)((int)param_2 + uVar1 + ((int)uVar3 >> 0x10));
      param_1 = (uint *)((int)param_1 + uVar2 + 5);
      if (uVar2 != 0) {
        puVar5 = param_2;
        if (((uint)param_2 & 3) != 0) {
          uVar3 = CONCAT22((short)(uVar1 >> 0x10),(short)*param_2);
          puVar5 = (uint *)((int)param_2 + 2);
          uVar1 = (uVar3 >> 2 & DAT_0044fab8) + (uVar3 >> 3 & DAT_0044fac0);
          uVar2 = uVar2 - 1;
          *(short *)param_2 = (short)uVar1;
        }
        while (param_2 = puVar5, 3 < uVar2) {
          uVar4 = puVar5[1] >> 3 & DAT_0044fac0;
          uVar3 = puVar5[1] >> 2 & DAT_0044fab8;
          uVar1 = (*puVar5 >> 2 & DAT_0044fab8) + (*puVar5 >> 3 & DAT_0044fac0);
          *puVar5 = uVar1;
          puVar5[1] = uVar3 + uVar4;
          puVar5 = puVar5 + 2;
          uVar2 = uVar2 - 4;
        }
        for (; uVar2 != 0; uVar2 = uVar2 - 1) {
          uVar3 = CONCAT22((short)(uVar1 >> 0x10),(short)*param_2);
          uVar1 = (uVar3 >> 2 & DAT_0044fab8) + (uVar3 >> 3 & DAT_0044fac0);
          *(short *)param_2 = (short)uVar1;
          param_2 = (uint *)((int)param_2 + 2);
        }
      }
      uVar2 = CONCAT31((int3)(uVar2 >> 8),(char)param_1[1]);
      uVar3 = *param_1;
    }
    break;
  case 4:
    uVar2 = (uint)(byte)param_1[1];
    uVar3 = *param_1;
    while (uVar3 != 0xffffffff) {
      uVar1 = (&DAT_0044eab8)[uVar3 & 0xffff];
      param_2 = (uint *)((int)param_2 + uVar1 + ((int)uVar3 >> 0x10));
      param_1 = (uint *)((int)param_1 + uVar2 + 5);
      if (uVar2 != 0) {
        puVar5 = param_2;
        if (((uint)param_2 & 3) != 0) {
          puVar5 = (uint *)((int)param_2 + 2);
          uVar1 = CONCAT22((short)(uVar1 >> 0x10),(short)*param_2) >> 1 & DAT_0044fabc;
          uVar2 = uVar2 - 1;
          *(short *)param_2 = (short)uVar1;
        }
        while (param_2 = puVar5, 3 < uVar2) {
          uVar1 = *puVar5 >> 1 & DAT_0044fabc;
          uVar3 = puVar5[1] >> 1 & DAT_0044fabc;
          *puVar5 = uVar1;
          puVar5[1] = uVar3;
          puVar5 = puVar5 + 2;
          uVar2 = uVar2 - 4;
        }
        for (; uVar2 != 0; uVar2 = uVar2 - 1) {
          uVar1 = CONCAT22((short)(uVar1 >> 0x10),(short)*param_2) >> 1 & DAT_0044fabc;
          *(short *)param_2 = (short)uVar1;
          param_2 = (uint *)((int)param_2 + 2);
        }
      }
      uVar2 = CONCAT31((int3)(uVar2 >> 8),(char)param_1[1]);
      uVar3 = *param_1;
    }
    break;
  case 5:
    uVar2 = (uint)(byte)param_1[1];
    uVar3 = *param_1;
    while (uVar3 != 0xffffffff) {
      uVar1 = (&DAT_0044eab8)[uVar3 & 0xffff];
      param_2 = (uint *)((int)param_2 + uVar1 + ((int)uVar3 >> 0x10));
      param_1 = (uint *)((int)param_1 + uVar2 + 5);
      if (uVar2 != 0) {
        puVar5 = param_2;
        if (((uint)param_2 & 3) != 0) {
          uVar3 = CONCAT22((short)(uVar1 >> 0x10),(short)*param_2);
          puVar5 = (uint *)((int)param_2 + 2);
          uVar1 = (uVar3 >> 1 & DAT_0044fabc) + (uVar3 >> 3 & DAT_0044fac0);
          uVar2 = uVar2 - 1;
          *(short *)param_2 = (short)uVar1;
        }
        while (param_2 = puVar5, 3 < uVar2) {
          uVar4 = puVar5[1] >> 3 & DAT_0044fac0;
          uVar3 = puVar5[1] >> 1 & DAT_0044fabc;
          uVar1 = (*puVar5 >> 1 & DAT_0044fabc) + (*puVar5 >> 3 & DAT_0044fac0);
          *puVar5 = uVar1;
          puVar5[1] = uVar3 + uVar4;
          puVar5 = puVar5 + 2;
          uVar2 = uVar2 - 4;
        }
        for (; uVar2 != 0; uVar2 = uVar2 - 1) {
          uVar3 = CONCAT22((short)(uVar1 >> 0x10),(short)*param_2);
          uVar1 = (uVar3 >> 1 & DAT_0044fabc) + (uVar3 >> 3 & DAT_0044fac0);
          *(short *)param_2 = (short)uVar1;
          param_2 = (uint *)((int)param_2 + 2);
        }
      }
      uVar2 = CONCAT31((int3)(uVar2 >> 8),(char)param_1[1]);
      uVar3 = *param_1;
    }
    break;
  case 6:
    uVar2 = (uint)(byte)param_1[1];
    uVar3 = *param_1;
    while (uVar3 != 0xffffffff) {
      uVar1 = (&DAT_0044eab8)[uVar3 & 0xffff];
      param_2 = (uint *)((int)param_2 + uVar1 + ((int)uVar3 >> 0x10));
      param_1 = (uint *)((int)param_1 + uVar2 + 5);
      if (uVar2 != 0) {
        puVar5 = param_2;
        if (((uint)param_2 & 3) != 0) {
          uVar1 = CONCAT22((short)(uVar1 >> 0x10),(short)*param_2);
          puVar5 = (uint *)((int)param_2 + 2);
          uVar1 = uVar1 - (uVar1 >> 2 & DAT_0044fab8);
          uVar2 = uVar2 - 1;
          *(short *)param_2 = (short)uVar1;
        }
        while (param_2 = puVar5, 3 < uVar2) {
          uVar3 = puVar5[1] >> 2 & DAT_0044fab8;
          uVar1 = *puVar5 - (*puVar5 >> 2 & DAT_0044fab8);
          *puVar5 = uVar1;
          puVar5[1] = puVar5[1] - uVar3;
          puVar5 = puVar5 + 2;
          uVar2 = uVar2 - 4;
        }
        for (; uVar2 != 0; uVar2 = uVar2 - 1) {
          uVar1 = CONCAT22((short)(uVar1 >> 0x10),(short)*param_2);
          uVar1 = uVar1 - (uVar1 >> 2 & DAT_0044fab8);
          *(short *)param_2 = (short)uVar1;
          param_2 = (uint *)((int)param_2 + 2);
        }
      }
      uVar2 = CONCAT31((int3)(uVar2 >> 8),(char)param_1[1]);
      uVar3 = *param_1;
    }
    break;
  case 7:
    uVar2 = (uint)(byte)param_1[1];
    uVar3 = *param_1;
    while (uVar3 != 0xffffffff) {
      uVar1 = (&DAT_0044eab8)[uVar3 & 0xffff];
      param_2 = (uint *)((int)param_2 + uVar1 + ((int)uVar3 >> 0x10));
      param_1 = (uint *)((int)param_1 + uVar2 + 5);
      if (uVar2 != 0) {
        puVar5 = param_2;
        if (((uint)param_2 & 3) != 0) {
          uVar1 = CONCAT22((short)(uVar1 >> 0x10),(short)*param_2);
          puVar5 = (uint *)((int)param_2 + 2);
          uVar1 = uVar1 - (uVar1 >> 3 & DAT_0044fac0);
          uVar2 = uVar2 - 1;
          *(short *)param_2 = (short)uVar1;
        }
        while (param_2 = puVar5, 3 < uVar2) {
          uVar3 = puVar5[1] >> 3 & DAT_0044fac0;
          uVar1 = *puVar5 - (*puVar5 >> 3 & DAT_0044fac0);
          *puVar5 = uVar1;
          puVar5[1] = puVar5[1] - uVar3;
          puVar5 = puVar5 + 2;
          uVar2 = uVar2 - 4;
        }
        for (; uVar2 != 0; uVar2 = uVar2 - 1) {
          uVar1 = CONCAT22((short)(uVar1 >> 0x10),(short)*param_2);
          uVar1 = uVar1 - (uVar1 >> 3 & DAT_0044fac0);
          *(short *)param_2 = (short)uVar1;
          param_2 = (uint *)((int)param_2 + 2);
        }
      }
      uVar2 = CONCAT31((int3)(uVar2 >> 8),(char)param_1[1]);
      uVar3 = *param_1;
    }
  }
  return;
}


