```c
// ==== PoolGetBlock @ 004228b0 size=187
// Gets a pooled block by id, copies its payload, and moves it to the used list.
int __thiscall PoolGetBlock(void *this, short param_1, byte *param_2, unsigned short *param_3, int param_4)
{
  unsigned short uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  byte *pbVar7;

  if (*(int *)((int)this + 0x10) != 0) {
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
        *(undefined4 *)(iVar3 + 4 + *this) = *(undefined4 *)((int)this + 0x20);
        *(int *)((int)this + 0x20) = iVar4;
        if (iVar4 == *(int *)((int)this + 0x14)) {
          *(int *)((int)this + 0x14) = iVar6;
        }
        *pbVar7 = *pbVar7 & 0x7f;
        *param_3 = *(unsigned short *)(iVar3 + 2 + *this);
        uVar1 = *(unsigned short *)(iVar3 + 2 + *this);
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

// ==== FreeFsmArrays @ 00422970 size=171
// Removes a pooled block from its list and returns its payload, like PoolGetBlock.
int __thiscall FreeFsmArrays(void *this, short param_1, byte *param_2, unsigned short *param_3)
{
  unsigned short uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  byte *pbVar7;

  if (*(int *)((int)this + 0x18) != 0) {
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
        *(undefined4 *)(iVar3 + 4 + *this) = *(undefined4 *)((int)this + 0x20);
        *(int *)((int)this + 0x20) = iVar6;
        if (iVar6 == *(int *)((int)this + 0x1c)) {
          *(int *)((int)this + 0x1c) = iVar5;
        }
        iVar6 = *(int *)((int)this + 8) * iVar6;
        pbVar7 = (byte *)(iVar6 + *(int *)((int)this + 4));
        *pbVar7 = *(byte *)(iVar6 + *(int *)((int)this + 4)) & 0x7f;
        *param_3 = *(unsigned short *)(iVar3 + 2 + *this);
        uVar1 = *(unsigned short *)(iVar3 + 2 + *this);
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

// ==== IsBlockLocked @ 00422a20 size=61
// Returns whether the pooled block with the given id is locked.
byte __thiscall IsBlockLocked(void *this, short param_1)
{
  int iVar1;

  iVar1 = *(int *)((int)this + 0x10);
  if (iVar1 != 0) {
    do {
      if (*(short *)(*this + iVar1 * 8) == param_1) {
        return (byte)~*(byte *)(*(int *)((int)this + 8) * iVar1 + *(int *)((int)this + 4)) >> 7;
      }
      iVar1 = *(int *)(*this + 4 + iVar1 * 8);
    } while (iVar1 != 0);
  }
  return 0;
}

// ==== FreeTwoAllocs @ 00422a60 size=87
// Frees two allocations tracked by the structure and clears its fields.
void __fastcall FreeTwoAllocs(int *param_1)
{
  if (*param_1 != 0) {
    FUN_00429a40(&DAT_00449350, *param_1, s_E__WORK_VSS_Game_Components_fsm__00444a2c, 0x10c);
  }
  if (param_1[1] != 0) {
    FUN_00429a40(&DAT_00449350, param_1[1], s_E__WORK_VSS_Game_Components_fsm__00444a2c, 0x10e);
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

// ==== InitVtableObject @ 00422ac0 size=41
// Initializes an object's vtable and clears its trailing state fields.
void __fastcall InitVtableObject(undefined4 *param_1)
{
  *param_1 = &PTR_LAB_00442404;
  param_1[0x8001] = 0;
  param_1[0x8002] = 0;
  param_1[0x8003] = 0;
  param_1[0x8005] = 0;
  param_1[0x8006] = 0;
  return;
}

// ==== DestroyFsmComponent @ 00423730 size=101
// Frees the component's two allocations and clears its FSM fields.
void __fastcall DestroyFsmComponent(int param_1)
{
  if (*(int *)(param_1 + 0x20004) != 0) {
    FUN_00429a40(&DAT_00449350, *(int *)(param_1 + 0x20004),
                 s_E__WORK_VSS_Game_Components_fsm__00444a2c, 0x26c);
  }
  if (*(int *)(param_1 + 0x20008) != 0) {
    FUN_00429a40(&DAT_00449350, *(int *)(param_1 + 0x20008),
                 s_E__WORK_VSS_Game_Components_fsm__00444a2c, 0x26e);
  }
  *(undefined4 *)(param_1 + 0x20004) = 0;
  *(undefined4 *)(param_1 + 0x20008) = 0;
  *(undefined4 *)(param_1 + 0x2000c) = 0;
  *(undefined4 *)(param_1 + 0x20014) = 0;
  *(undefined4 *)(param_1 + 0x20018) = 0;
  return;
}

// ==== InitFsmComponent @ 004237a0 size=26
// Initializes a component's base structure and clears FSM bookkeeping fields.
undefined4 * __fastcall InitFsmComponent(undefined4 *param_1)
{
  FUN_004226d0(param_1);
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  param_1[10] = 0;
  param_1[0x12] = 0;
  return param_1;
}

// ==== LoadFsmData @ 004237c0 size=215
// Loads FSM data arrays and initializes the component's slot tables.
int __thiscall LoadFsmData(void *this, uint *param_1)
{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;

  FUN_00423dd0(this, 1);
  puVar1 = FUN_00429480(&DAT_00449350, param_1[3] << 2, s_E__WORK_VSS_Game_Components_fsm__00444a2c,
                        0x292);
  *(undefined4 **)((int)this + 0x40) = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    puVar1 = FUN_00429480(&DAT_00449350, param_1[4] << 2, s_E__WORK_VSS_Game_Components_fsm__00444a2c,
                          0x293);
    *(undefined4 **)((int)this + 0x44) = puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      puVar1 = FUN_00429480(&DAT_00449350, *param_1, s_E__WORK_VSS_Game_Components_fsm__00444a2c, 0x294);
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
        iVar3 = FUN_004226f0(this, *param_1, param_1[1]);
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

// ==== ProcessFsmEvent @ 004238a0 size=151
// Processes an FSM event for a slot, invoking its handler and advancing state.
int __thiscall ProcessFsmEvent(void *this, unsigned short param_1, byte *param_2, uint param_3)
{
  short *psVar1;
  int iVar2;

  if ((*param_2 & 0x80) == 0) {
    iVar2 = (**(code **)**(undefined4 **)(*(int *)((int)this + 0x40) + (uint)param_1 * 4))
                      (param_2, param_3);
    if (iVar2 != 0) {
      return 0;
    }
    if (*(short *)(*(int *)(*(int *)((int)this + 0x40) + (uint)param_1 * 4) + 0xc) != 0) {
      ResetStateSlot(this, param_1);
    }
  }
  if (((uint)*(unsigned short *)(*(int *)(*(int *)((int)this + 0x40) + (uint)param_1 * 4) + 0xc) <
       *(uint *)((int)this + 0x34)) &&
      (iVar2 = FUN_004227b0(this, param_1, (undefined4 *)param_2, param_3), iVar2 != 0)) {
    psVar1 = (short *)(*(int *)(*(int *)((int)this + 0x40) + (uint)param_1 * 4) + 0xc);
    *psVar1 = *psVar1 + 1;
    return 1;
  }
  return 0;
}

// ==== ResetStateSlot @ 00423940 size=53
// Resets the state counter for a slot and frees its pooled block.
int __thiscall ResetStateSlot(void *this, unsigned short param_1)
{
  int iVar1;

  iVar1 = FUN_00422840(this, param_1);
  if (iVar1 != 0) {
    *(unsigned short *)(*(int *)(*(int *)((int)this + 0x40) + (uint)param_1 * 4) + 0xc) = 0;
    return 1;
  }
  return 0;
}

// ==== UpdateSlotState @ 00423980 size=90
// Updates a slot's state, retrieving its pooled block when needed.
int __thiscall UpdateSlotState(void *this, unsigned short param_1, byte *param_2, unsigned short *param_3)
{
  short *psVar1;
  int iVar2;

  iVar2 = *(int *)(*(int *)((int)this + 0x40) + (uint)param_1 * 4);
  if (*(short *)(iVar2 + 0xc) != 0) {
    iVar2 = PoolGetBlock(this, param_1, param_2, param_3, *(byte *)(iVar2 + 0x12) >> 1 & 1);
    if (iVar2 != 0) {
      psVar1 = (short *)(*(int *)(*(int *)((int)this + 0x40) + (uint)param_1 * 4) + 0xc);
      *psVar1 = *psVar1 + -1;
      return 1;
    }
  }
  return 0;
}

// ==== SlotHelperSmall @ 004239e0 size=50
// Returns the lock state for a slot when it has pending state.
byte __thiscall SlotHelperSmall(void *this, unsigned short param_1)
{
  int iVar1;
  byte bVar2;

  iVar1 = *(int *)(*(int *)((int)this + 0x40) + (uint)param_1 * 4);
  if ((*(short *)(iVar1 + 0xc) != 0) && ((*(byte *)(iVar1 + 0x12) & 1) != 0)) {
    bVar2 = IsBlockLocked(this, param_1);
    return bVar2;
  }
  return 0;
}
```

Renamed all mapped functions and mapped calls (`FUN_004228b0`→`PoolGetBlock`, `FUN_00422a20`→`IsBlockLocked`, `FUN_00423940`→`ResetStateSlot`); left unmapped helper calls unchanged. Fixed obvious Ghidra types for returns/parameters (`undefined4`→`int` where boolean, `undefined2`→`unsigned short`) and added address comments.