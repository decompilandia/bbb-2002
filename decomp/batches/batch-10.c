// ==== FUN_00422680 @ 00422680 size=41

void __fastcall FUN_00422680(int param_1)

{
  (**(code **)(*DAT_0044b9f8 + 0x24))
            (*(undefined4 *)(param_1 + 0x2b8),*(undefined4 *)(param_1 + 700));
  (**(code **)(*DAT_0044b9f8 + 0x2c))();
  return;
}


// ==== FUN_004226d0 @ 004226d0 size=28

void __fastcall FUN_004226d0(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  return;
}


// ==== FUN_004226f0 @ 004226f0 size=182

undefined4 __thiscall FUN_004226f0(void *this,int param_1,int param_2)

{
  uint uVar1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
  
  FUN_00422a60((int *)this);
  *(int *)((int)this + 8) = param_1;
  *(int *)((int)this + 0xc) = param_2;
  puVar2 = FUN_00429480(&DAT_00449350,param_2 << 3,s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x2a)
  ;
  *(undefined4 **)this = puVar2;
  if (puVar2 != (undefined4 *)0x0) {
    puVar2 = FUN_00429480(&DAT_00449350,*(int *)((int)this + 0xc) * *(int *)((int)this + 8),
                          s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x2b);
    *(undefined4 **)((int)this + 4) = puVar2;
    if (puVar2 != (undefined4 *)0x0) {
                    /* WARNING: Load size is inaccurate */
      puVar2 = *this;
      for (uVar3 = (uint)(*(int *)((int)this + 0xc) << 3) >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
        *puVar2 = 0;
        puVar2 = puVar2 + 1;
      }
      for (iVar4 = 0; iVar4 != 0; iVar4 = iVar4 + -1) {
        *(undefined1 *)puVar2 = 0;
        puVar2 = (undefined4 *)((int)puVar2 + 1);
      }
      uVar3 = 1;
      if (1 < *(int *)((int)this + 0xc) - 1U) {
        do {
                    /* WARNING: Load size is inaccurate */
          uVar1 = uVar3 + 1;
          *(uint *)(*this + 4 + uVar3 * 8) = uVar1;
          uVar3 = uVar1;
        } while (uVar1 < *(int *)((int)this + 0xc) - 1U);
      }
      *(undefined4 *)((int)this + 0x10) = 0;
      *(undefined4 *)((int)this + 0x14) = 0;
      *(undefined4 *)((int)this + 0x20) = 1;
      *(undefined4 *)((int)this + 0x24) = 0;
      return 1;
    }
  }
  return 0;
}


// ==== FUN_004227b0 @ 004227b0 size=144

undefined4 __thiscall FUN_004227b0(void *this,undefined2 param_1,undefined4 *param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  
  iVar1 = *(int *)((int)this + 0x20);
  if (iVar1 == 0) {
    return 0;
  }
  if (*(int *)((int)this + 0x14) == 0) {
    *(int *)((int)this + 0x14) = iVar1;
    *(int *)((int)this + 0x10) = iVar1;
  }
  else {
                    /* WARNING: Load size is inaccurate */
    *(int *)(*this + 4 + *(int *)((int)this + 0x14) * 8) = iVar1;
    iVar1 = *(int *)((int)this + 0x20);
    *(int *)((int)this + 0x14) = iVar1;
  }
                    /* WARNING: Load size is inaccurate */
  *(undefined4 *)((int)this + 0x20) = *(undefined4 *)(*this + 4 + iVar1 * 8);
  *(undefined4 *)(*this + 4 + *(int *)((int)this + 0x14) * 8) = 0;
                    /* WARNING: Load size is inaccurate */
  *(undefined2 *)(*this + *(int *)((int)this + 0x14) * 8) = param_1;
                    /* WARNING: Load size is inaccurate */
  *(short *)(*this + 2 + *(int *)((int)this + 0x14) * 8) = (short)param_3;
  puVar3 = (undefined4 *)
           (*(int *)((int)this + 8) * *(int *)((int)this + 0x14) + *(int *)((int)this + 4));
  for (uVar2 = (param_3 & 0xffff) >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
    *puVar3 = *param_2;
    param_2 = param_2 + 1;
    puVar3 = puVar3 + 1;
  }
  for (uVar2 = param_3 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
    *(undefined1 *)puVar3 = *(undefined1 *)param_2;
    param_2 = (undefined4 *)((int)param_2 + 1);
    puVar3 = (undefined4 *)((int)puVar3 + 1);
  }
  *(int *)((int)this + 0x24) = *(int *)((int)this + 0x24) + 1;
  return 1;
}


// ==== FUN_00422840 @ 00422840 size=99

undefined4 __thiscall FUN_00422840(void *this,short param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = *(int *)((int)this + 0x10);
  iVar4 = 0;
  if (iVar3 == 0) {
    return 1;
  }
  do {
                    /* WARNING: Load size is inaccurate */
    iVar1 = *this;
    iVar2 = *(int *)(iVar1 + 4 + iVar3 * 8);
    iVar5 = iVar3;
    if (*(short *)(iVar1 + iVar3 * 8) == param_1) {
      if (iVar4 == 0) {
        *(int *)((int)this + 0x10) = iVar2;
      }
      else {
        *(int *)(iVar1 + 4 + iVar4 * 8) = iVar2;
      }
                    /* WARNING: Load size is inaccurate */
      *(undefined4 *)(*this + 4 + iVar3 * 8) = *(undefined4 *)((int)this + 0x20);
      *(int *)((int)this + 0x20) = iVar3;
      if (iVar3 == *(int *)((int)this + 0x14)) {
        *(int *)((int)this + 0x14) = iVar4;
      }
      *(int *)((int)this + 0x24) = *(int *)((int)this + 0x24) + -1;
      iVar5 = iVar4;
    }
    iVar3 = iVar2;
    iVar4 = iVar5;
  } while (iVar2 != 0);
  return 1;
}


// ==== FUN_004228b0 @ 004228b0 size=187

undefined4 __thiscall
FUN_004228b0(void *this,short param_1,byte *param_2,undefined2 *param_3,int param_4)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  byte *pbVar7;
  
  if (*(int *)((int)this + 0x10) != 0) {
                    /* WARNING: Load size is inaccurate */
    iVar2 = *this;
    iVar3 = *(int *)((int)this + 0x10);
    iVar6 = 0;
    do {
      iVar4 = iVar3;
      if (*(short *)(iVar2 + iVar4 * 8) == param_1) {
        pbVar7 = (byte *)(*(int *)((int)this + 8) * iVar4 + *(int *)((int)this + 4));
        if (((*pbVar7 & 0x80) != 0) && (param_4 == 0)) {
          return 0;
        }
        iVar3 = iVar4 * 8;
        if (iVar6 == 0) {
          *(undefined4 *)((int)this + 0x10) = *(undefined4 *)(iVar2 + 4 + iVar3);
        }
        else {
          *(undefined4 *)(iVar2 + 4 + iVar6 * 8) = *(undefined4 *)(iVar2 + 4 + iVar3);
        }
                    /* WARNING: Load size is inaccurate */
        *(undefined4 *)(iVar3 + 4 + *this) = *(undefined4 *)((int)this + 0x20);
        *(int *)((int)this + 0x20) = iVar4;
        if (iVar4 == *(int *)((int)this + 0x14)) {
          *(int *)((int)this + 0x14) = iVar6;
        }
        *pbVar7 = *pbVar7 & 0x7f;
                    /* WARNING: Load size is inaccurate */
        *param_3 = *(undefined2 *)(iVar3 + 2 + *this);
                    /* WARNING: Load size is inaccurate */
        uVar1 = *(ushort *)(iVar3 + 2 + *this);
        for (uVar5 = (uint)(uVar1 >> 2); uVar5 != 0; uVar5 = uVar5 - 1) {
          *(undefined4 *)param_2 = *(undefined4 *)pbVar7;
          pbVar7 = pbVar7 + 4;
          param_2 = param_2 + 4;
        }
        for (uVar5 = uVar1 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
          *param_2 = *pbVar7;
          pbVar7 = pbVar7 + 1;
          param_2 = param_2 + 1;
        }
        *(int *)((int)this + 0x24) = *(int *)((int)this + 0x24) + -1;
        return 1;
      }
      iVar3 = *(int *)(iVar2 + 4 + iVar4 * 8);
      iVar6 = iVar4;
    } while (iVar3 != 0);
  }
  return 0;
}


// ==== FUN_00422970 @ 00422970 size=171

undefined4 __thiscall FUN_00422970(void *this,short param_1,byte *param_2,undefined2 *param_3)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  byte *pbVar7;
  
  if (*(int *)((int)this + 0x18) != 0) {
                    /* WARNING: Load size is inaccurate */
    iVar2 = *this;
    iVar3 = *(int *)((int)this + 0x18);
    iVar5 = 0;
    do {
      iVar6 = iVar3;
      if (*(short *)(iVar2 + iVar6 * 8) == param_1) {
        iVar3 = iVar6 * 8;
        if (iVar5 == 0) {
          *(undefined4 *)((int)this + 0x18) = *(undefined4 *)(iVar2 + 4 + iVar3);
        }
        else {
          *(undefined4 *)(iVar2 + 4 + iVar5 * 8) = *(undefined4 *)(iVar2 + 4 + iVar3);
        }
                    /* WARNING: Load size is inaccurate */
        *(undefined4 *)(iVar3 + 4 + *this) = *(undefined4 *)((int)this + 0x20);
        *(int *)((int)this + 0x20) = iVar6;
        if (iVar6 == *(int *)((int)this + 0x1c)) {
          *(int *)((int)this + 0x1c) = iVar5;
        }
        iVar6 = *(int *)((int)this + 8) * iVar6;
        pbVar7 = (byte *)(iVar6 + *(int *)((int)this + 4));
        *pbVar7 = *(byte *)(iVar6 + *(int *)((int)this + 4)) & 0x7f;
                    /* WARNING: Load size is inaccurate */
        *param_3 = *(undefined2 *)(iVar3 + 2 + *this);
                    /* WARNING: Load size is inaccurate */
        uVar1 = *(ushort *)(iVar3 + 2 + *this);
        for (uVar4 = (uint)(uVar1 >> 2); uVar4 != 0; uVar4 = uVar4 - 1) {
          *(undefined4 *)param_2 = *(undefined4 *)pbVar7;
          pbVar7 = pbVar7 + 4;
          param_2 = param_2 + 4;
        }
        for (uVar4 = uVar1 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
          *param_2 = *pbVar7;
          pbVar7 = pbVar7 + 1;
          param_2 = param_2 + 1;
        }
        *(int *)((int)this + 0x24) = *(int *)((int)this + 0x24) + -1;
        return 1;
      }
      iVar3 = *(int *)(iVar2 + 4 + iVar6 * 8);
      iVar5 = iVar6;
    } while (iVar3 != 0);
  }
  return 0;
}


// ==== FUN_00422a20 @ 00422a20 size=61

byte __thiscall FUN_00422a20(void *this,short param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)this + 0x10);
  if (iVar1 != 0) {
                    /* WARNING: Load size is inaccurate */
    do {
      if (*(short *)(*this + iVar1 * 8) == param_1) {
        return (byte)~*(byte *)(*(int *)((int)this + 8) * iVar1 + *(int *)((int)this + 4)) >> 7;
      }
      iVar1 = *(int *)(*this + 4 + iVar1 * 8);
    } while (iVar1 != 0);
  }
  return 0;
}


// ==== FUN_00422a60 @ 00422a60 size=87

void __fastcall FUN_00422a60(int *param_1)

{
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350,*param_1,s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x10c);
  }
  if (param_1[1] != 0) {
    FUN_00429a40(&DAT_00449350,param_1[1],s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x10e);
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  return;
}


// ==== FUN_00422ac0 @ 00422ac0 size=41

void __fastcall FUN_00422ac0(undefined4 *param_1)

{
  *param_1 = &PTR_LAB_00442404;
  param_1[0x8001] = 0;
  param_1[0x8002] = 0;
  param_1[0x8003] = 0;
  param_1[0x8005] = 0;
  param_1[0x8006] = 0;
  return;
}


// ==== FUN_00423730 @ 00423730 size=101

void __fastcall FUN_00423730(int param_1)

{
  if (*(int *)(param_1 + 0x20004) != 0) {
    FUN_00429a40(&DAT_00449350,*(int *)(param_1 + 0x20004),
                 s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x26c);
  }
  if (*(int *)(param_1 + 0x20008) != 0) {
    FUN_00429a40(&DAT_00449350,*(int *)(param_1 + 0x20008),
                 s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x26e);
  }
  *(undefined4 *)(param_1 + 0x20004) = 0;
  *(undefined4 *)(param_1 + 0x20008) = 0;
  *(undefined4 *)(param_1 + 0x2000c) = 0;
  *(undefined4 *)(param_1 + 0x20014) = 0;
  *(undefined4 *)(param_1 + 0x20018) = 0;
  return;
}


// ==== FUN_004237a0 @ 004237a0 size=26

undefined4 * __fastcall FUN_004237a0(undefined4 *param_1)

{
  FUN_004226d0(param_1);
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  param_1[10] = 0;
  param_1[0x12] = 0;
  return param_1;
}


// ==== FUN_004237c0 @ 004237c0 size=215

undefined4 __thiscall FUN_004237c0(void *this,uint *param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  
  FUN_00423dd0(this,1);
  puVar1 = FUN_00429480(&DAT_00449350,param_1[3] << 2,s_E__WORK_VSS_Game_Components_fsm__00444a2c,
                        0x292);
  *(undefined4 **)((int)this + 0x40) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    puVar1 = FUN_00429480(&DAT_00449350,param_1[4] << 2,s_E__WORK_VSS_Game_Components_fsm__00444a2c,
                          0x293);
    *(undefined4 **)((int)this + 0x44) = puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      puVar1 = FUN_00429480(&DAT_00449350,*param_1,s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x294
                           );
      *(undefined4 **)((int)this + 0x28) = puVar1;
      if (puVar1 != (undefined4 *)0x0) {
        puVar1 = *(undefined4 **)((int)this + 0x40);
        for (uVar2 = param_1[3] & 0x3fffffff; uVar2 != 0; uVar2 = uVar2 - 1) {
          *puVar1 = 0;
          puVar1 = puVar1 + 1;
        }
        for (iVar3 = 0; iVar3 != 0; iVar3 = iVar3 + -1) {
          *(undefined1 *)puVar1 = 0;
          puVar1 = (undefined4 *)((int)puVar1 + 1);
        }
        puVar1 = *(undefined4 **)((int)this + 0x44);
        for (uVar2 = param_1[4] & 0x3fffffff; uVar2 != 0; uVar2 = uVar2 - 1) {
          *puVar1 = 0;
          puVar1 = puVar1 + 1;
        }
        for (iVar3 = 0; iVar3 != 0; iVar3 = iVar3 + -1) {
          *(undefined1 *)puVar1 = 0;
          puVar1 = (undefined4 *)((int)puVar1 + 1);
        }
        iVar3 = FUN_004226f0(this,*param_1,param_1[1]);
        if (iVar3 != 0) {
          puVar4 = (uint *)((int)this + 0x2c);
          for (iVar3 = 5; iVar3 != 0; iVar3 = iVar3 + -1) {
            *puVar4 = *param_1;
            param_1 = param_1 + 1;
            puVar4 = puVar4 + 1;
          }
          return 1;
        }
      }
    }
  }
  return 0;
}


// ==== FUN_004238a0 @ 004238a0 size=151

undefined4 __thiscall FUN_004238a0(void *this,ushort param_1,byte *param_2,uint param_3)

{
  short *psVar1;
  int iVar2;
  
  if ((*param_2 & 0x80) == 0) {
    iVar2 = (**(code **)**(undefined4 **)(*(int *)((int)this + 0x40) + (uint)param_1 * 4))
                      (param_2,param_3);
    if (iVar2 != 0) {
      return 0;
    }
    if (*(short *)(*(int *)(*(int *)((int)this + 0x40) + (uint)param_1 * 4) + 0xc) != 0) {
      FUN_00423940(this,param_1);
    }
  }
  if (((uint)*(ushort *)(*(int *)(*(int *)((int)this + 0x40) + (uint)param_1 * 4) + 0xc) <
       *(uint *)((int)this + 0x34)) &&
     (iVar2 = FUN_004227b0(this,param_1,(undefined4 *)param_2,param_3), iVar2 != 0)) {
    psVar1 = (short *)(*(int *)(*(int *)((int)this + 0x40) + (uint)param_1 * 4) + 0xc);
    *psVar1 = *psVar1 + 1;
    return 1;
  }
  return 0;
}


// ==== FUN_00423940 @ 00423940 size=53

undefined4 __thiscall FUN_00423940(void *this,ushort param_1)

{
  int iVar1;
  
  iVar1 = FUN_00422840(this,param_1);
  if (iVar1 != 0) {
    *(undefined2 *)(*(int *)(*(int *)((int)this + 0x40) + (uint)param_1 * 4) + 0xc) = 0;
    return 1;
  }
  return 0;
}


// ==== FUN_00423980 @ 00423980 size=90

undefined4 __thiscall FUN_00423980(void *this,ushort param_1,byte *param_2,undefined2 *param_3)

{
  short *psVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)((int)this + 0x40) + (uint)param_1 * 4);
  if (*(short *)(iVar2 + 0xc) != 0) {
    iVar2 = FUN_004228b0(this,param_1,param_2,param_3,*(byte *)(iVar2 + 0x12) >> 1 & 1);
    if (iVar2 != 0) {
      psVar1 = (short *)(*(int *)(*(int *)((int)this + 0x40) + (uint)param_1 * 4) + 0xc);
      *psVar1 = *psVar1 + -1;
      return 1;
    }
  }
  return 0;
}


// ==== FUN_004239e0 @ 004239e0 size=50

byte __thiscall FUN_004239e0(void *this,ushort param_1)

{
  int iVar1;
  byte bVar2;
  
  iVar1 = *(int *)(*(int *)((int)this + 0x40) + (uint)param_1 * 4);
  if ((*(short *)(iVar1 + 0xc) != 0) && ((*(byte *)(iVar1 + 0x12) & 1) != 0)) {
    bVar2 = FUN_00422a20(this,param_1);
    return bVar2;
  }
  return 0;
}


// ==== FUN_00423a20 @ 00423a20 size=240

void __fastcall FUN_00423a20(void *param_1)

{
  int iVar1;
  ushort uVar2;
  undefined4 unaff_ESI;
  uint uVar3;
  void *local_4;
  
  uVar2 = 1;
  if (1 < *(uint *)((int)param_1 + 0x38)) {
    uVar3 = 1;
    local_4 = param_1;
    do {
      iVar1 = *(int *)(*(int *)((int)param_1 + 0x40) + uVar3 * 4);
      if ((iVar1 != 0) && ((*(byte *)(iVar1 + 0x12) & 1) != 0)) {
        iVar1 = FUN_00422970(param_1,uVar2,*(byte **)((int)param_1 + 0x28),(undefined2 *)&local_4);
        while (iVar1 != 0) {
          iVar1 = (**(code **)**(undefined4 **)(*(int *)((int)param_1 + 0x40) + uVar3 * 4))
                            (*(undefined4 *)((int)param_1 + 0x28),local_4);
          if (iVar1 == 0) {
            (**(code **)(**(int **)(*(int *)((int)param_1 + 0x40) + uVar3 * 4) + 8))
                      (*(undefined4 *)((int)param_1 + 0x28),local_4);
          }
          iVar1 = FUN_00422970(param_1,uVar2,*(byte **)((int)param_1 + 0x28),(undefined2 *)&local_4)
          ;
        }
        iVar1 = FUN_00423980(param_1,uVar2,*(byte **)((int)param_1 + 0x28),(undefined2 *)&local_4);
        if ((iVar1 != 0) &&
           (iVar1 = (**(code **)**(undefined4 **)(*(int *)((int)param_1 + 0x40) + uVar3 * 4))
                              (*(undefined4 *)((int)param_1 + 0x28),local_4), iVar1 == 0)) {
          (**(code **)(**(int **)(*(int *)((int)param_1 + 0x40) + uVar3 * 4) + 4))
                    (*(undefined4 *)((int)param_1 + 0x28),local_4);
          (**(code **)(**(int **)(*(int *)((int)param_1 + 0x40) + uVar3 * 4) + 8))
                    (*(undefined4 *)((int)param_1 + 0x28),unaff_ESI);
        }
      }
      uVar2 = uVar2 + 1;
      uVar3 = (uint)uVar2;
    } while (uVar3 < *(uint *)((int)param_1 + 0x38));
  }
  return;
}


// ==== FUN_00423b10 @ 00423b10 size=51

void __fastcall FUN_00423b10(int param_1)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = 1;
  if (1 < *(uint *)(param_1 + 0x38)) {
    uVar2 = 1;
    do {
      piVar1 = *(int **)(*(int *)(param_1 + 0x40) + uVar2 * 4);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 0xc))();
      }
      uVar3 = uVar3 + 1;
      uVar2 = uVar3 & 0xffff;
    } while (uVar2 < *(uint *)(param_1 + 0x38));
  }
  return;
}


// ==== FUN_00423b50 @ 00423b50 size=64

void __fastcall FUN_00423b50(int param_1)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  
  FUN_00427230(DAT_004495b8);
  uVar3 = 1;
  if (1 < *(uint *)(param_1 + 0x38)) {
    uVar2 = 1;
    do {
      piVar1 = *(int **)(*(int *)(param_1 + 0x40) + uVar2 * 4);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 0x10))();
      }
      uVar3 = uVar3 + 1;
      uVar2 = uVar3 & 0xffff;
    } while (uVar2 < *(uint *)(param_1 + 0x38));
  }
  return;
}


// ==== FUN_00423b90 @ 00423b90 size=39

undefined4 __thiscall FUN_00423b90(void *this,int param_1,uint param_2)

{
  int *piVar1;
  
  piVar1 = (int *)(*(int *)((int)this + 0x44) + (param_2 & 0xffff) * 4);
  if (*piVar1 != 0) {
    return 0;
  }
  *piVar1 = param_1;
  return 1;
}


// ==== FUN_00423bc0 @ 00423bc0 size=289

uint __thiscall FUN_00423bc0(void *this,int param_1,uint param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  if ((short)param_2 == 0) {
    uVar1 = *(uint *)((int)this + 0x38);
    param_2 = 1;
    if (1 < uVar1) {
      uVar2 = 1;
      do {
        if (*(int *)(*(int *)((int)this + 0x40) + uVar2 * 4) == 0) break;
        param_2 = param_2 + 1;
        uVar2 = param_2 & 0xffff;
      } while (uVar2 < uVar1);
    }
    if ((param_2 & 0xffff) == uVar1) {
      uVar1 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x377,0xc351,0)
      ;
      return uVar1;
    }
  }
  else if (*(int *)(*(int *)((int)this + 0x40) + (param_2 & 0xffff) * 4) != 0) {
    uVar1 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x36f,50000,
                         param_2 & 0xffff);
    return uVar1;
  }
  if (*(int *)(*(int *)((int)this + 0x44) + (uint)*(ushort *)(param_1 + 8) * 4) == 0) {
    uVar1 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x37c,0xc352,
                         (uint)*(ushort *)(param_1 + 8));
    return uVar1;
  }
  iVar3 = (param_2 & 0xffff) * 4;
  *(int *)(*(int *)((int)this + 0x40) + iVar3) = param_1;
  *(short *)(*(int *)(*(int *)((int)this + 0x40) + iVar3) + 10) = (short)param_2;
  iVar3 = *(int *)(*(int *)((int)this + 0x40) + iVar3);
  *(byte *)(iVar3 + 0x12) = ((byte)param_3 & 1) << 2 | *(byte *)(iVar3 + 0x12) & 0xfb;
  *(int *)((int)this + 0x48) = *(int *)((int)this + 0x48) + 1;
  if (param_3 == 0) {
    (**(code **)(*DAT_00449598 + 0x44))(param_2);
    param_3 = FUN_00426e90(DAT_004495b8,param_2);
  }
  return CONCAT22((short)((uint)param_3 >> 0x10),(short)param_2);
}


// ==== FUN_00423cf0 @ 00423cf0 size=72

void __thiscall FUN_00423cf0(void *this,ushort param_1)

{
  FUN_00422840(this,param_1);
  FUN_00429a40(&DAT_00449350,*(int *)((uint)param_1 * 4 + *(int *)((int)this + 0x40)),
               s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x394);
  *(undefined4 *)((uint)param_1 * 4 + *(int *)((int)this + 0x40)) = 0;
  *(int *)((int)this + 0x48) = *(int *)((int)this + 0x48) + -1;
  return;
}


// ==== FUN_00423d40 @ 00423d40 size=130

void __fastcall FUN_00423d40(void *param_1)

{
  int *piVar1;
  uint uVar2;
  ushort uVar3;
  uint uVar4;
  undefined1 local_1;
  
  uVar2 = 1;
  if (1 < *(uint *)((int)param_1 + 0x38)) {
    uVar4 = 1;
    do {
      piVar1 = *(int **)(*(int *)((int)param_1 + 0x40) + uVar4 * 4);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 4))(&local_1,1);
        (**(code **)(**(int **)(*(int *)((int)param_1 + 0x40) + uVar4 * 4) + 8))(&stack0xfffffff7,1)
        ;
      }
      uVar2 = uVar2 + 1;
      uVar4 = uVar2 & 0xffff;
    } while (uVar4 < *(uint *)((int)param_1 + 0x38));
  }
  uVar3 = 1;
  if (1 < *(uint *)((int)param_1 + 0x38)) {
    uVar2 = 1;
    do {
      if (*(int *)(*(int *)((int)param_1 + 0x40) + uVar2 * 4) != 0) {
        FUN_00423cf0(param_1,uVar3);
      }
      uVar3 = uVar3 + 1;
      uVar2 = (uint)uVar3;
    } while (uVar2 < *(uint *)((int)param_1 + 0x38));
  }
  return;
}


// ==== FUN_00423dd0 @ 00423dd0 size=234

void __thiscall FUN_00423dd0(void *this,int param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = 1;
  if (*(int *)((int)this + 0x40) != 0) {
    uVar3 = 1;
    if (1 < *(uint *)((int)this + 0x38)) {
      uVar2 = 1;
      do {
        iVar1 = *(int *)(*(int *)((int)this + 0x40) + uVar2 * 4);
        if (iVar1 != 0) {
          FUN_00429a40(&DAT_00449350,iVar1,s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x3c0);
        }
        uVar3 = uVar3 + 1;
        uVar2 = uVar3 & 0xffff;
      } while (uVar2 < *(uint *)((int)this + 0x38));
    }
    FUN_00429a40(&DAT_00449350,*(int *)((int)this + 0x40),
                 s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x3c2);
  }
  if (*(int *)((int)this + 0x44) != 0) {
    if ((param_1 != 0) && (1 < *(uint *)((int)this + 0x3c))) {
      uVar3 = 1;
      do {
        iVar1 = *(int *)(*(int *)((int)this + 0x44) + uVar3 * 4);
        if (iVar1 != 0) {
          FUN_00429a40(&DAT_00449350,iVar1,s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x3cc);
        }
        uVar4 = uVar4 + 1;
        uVar3 = uVar4 & 0xffff;
      } while (uVar3 < *(uint *)((int)this + 0x3c));
    }
    FUN_00429a40(&DAT_00449350,*(int *)((int)this + 0x44),
                 s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x3cf);
  }
  if (*(int *)((int)this + 0x28) != 0) {
    FUN_00429a40(&DAT_00449350,*(int *)((int)this + 0x28),
                 s_E__WORK_VSS_Game_Components_fsm__00444a2c,0x3d2);
  }
  *(undefined4 *)((int)this + 0x40) = 0;
  *(undefined4 *)((int)this + 0x44) = 0;
  *(undefined4 *)((int)this + 0x28) = 0;
  *(undefined4 *)((int)this + 0x48) = 0;
  return;
}


// ==== FUN_00423ec0 @ 00423ec0 size=72

void __thiscall FUN_00423ec0(void *this,ushort param_1)

{
  undefined4 uVar1;
  
  *(undefined ***)this = &PTR_FUN_00442464;
  *(undefined2 *)((int)this + 0xe) = 0;
  *(ushort *)((int)this + 8) = param_1;
  uVar1 = *(undefined4 *)(*(int *)(DAT_0044958c + 0x44) + (uint)param_1 * 4);
  *(undefined2 *)((int)this + 10) = 0;
  *(undefined2 *)((int)this + 0xc) = 0;
  *(undefined2 *)((int)this + 0x10) = 0;
  *(undefined4 *)((int)this + 4) = uVar1;
  *(byte *)((int)this + 0x12) = *(byte *)((int)this + 0x12) & 0xf7 | 7;
  return;
}


// ==== FUN_00423f10 @ 00423f10 size=32

bool __thiscall FUN_00423f10(void *this,char *param_1)

{
  if (*param_1 != '\x01') {
    return true;
  }
  return *(short *)((int)this + 0xe) == 1;
}


// ==== FUN_00423f30 @ 00423f30 size=3

void FUN_00423f30(void)

{
  return;
}


// ==== FUN_00423f40 @ 00423f40 size=74

void __thiscall FUN_00423f40(void *this,char *param_1)

{
  undefined2 extraout_var;
  
  if (*param_1 == '\x01') {
    if ((*(byte *)((int)this + 0x12) & 4) == 0) {
      (**(code **)(*DAT_00449598 + 0x48))(*(undefined2 *)((int)this + 10));
      FUN_00426f40(DAT_004495b8,CONCAT22(extraout_var,*(undefined2 *)((int)this + 10)));
    }
    *(undefined2 *)((int)this + 0xe) = 1;
    *(byte *)((int)this + 0x12) = *(byte *)((int)this + 0x12) & 0xfc | 4;
  }
  return;
}


// ==== FUN_00423f90 @ 00423f90 size=33

void __fastcall FUN_00423f90(int param_1)

{
  if ((*(short *)(param_1 + 0xe) == 1) && (*(short *)(param_1 + 0x10) == 0)) {
    FUN_00423cf0(DAT_0044958c,*(ushort *)(param_1 + 10));
  }
  return;
}


