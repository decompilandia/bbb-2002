```c
// ==== ProcessFsmUpdate @ 00423a20 size=240
void __fastcall ProcessFsmUpdate(void *param_1)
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
        iVar1 = FUN_00422970(param_1, uVar2, *(byte **)((int)param_1 + 0x28), (undefined2 *)&local_4);
        while (iVar1 != 0) {
          iVar1 = (**(code **)**(undefined4 **)(*(int *)((int)param_1 + 0x40) + uVar3 * 4))
                            (*(undefined4 *)((int)param_1 + 0x28), local_4);
          if (iVar1 == 0) {
            (**(code **)(**(int **)(*(int *)((int)param_1 + 0x40) + uVar3 * 4) + 8))
                      (*(undefined4 *)((int)param_1 + 0x28), local_4);
          }
          iVar1 = FUN_00422970(param_1, uVar2, *(byte **)((int)param_1 + 0x28), (undefined2 *)&local_4);
        }
        iVar1 = FUN_00423980(param_1, uVar2, *(byte **)((int)param_1 + 0x28), (undefined2 *)&local_4);
        if ((iVar1 != 0) &&
           (iVar1 = (**(code **)**(undefined4 **)(*(int *)((int)param_1 + 0x40) + uVar3 * 4))
                              (*(undefined4 *)((int)param_1 + 0x28), local_4), iVar1 == 0)) {
          (**(code **)(**(int **)(*(int *)((int)param_1 + 0x40) + uVar3 * 4) + 4))
                    (*(undefined4 *)((int)param_1 + 0x28), local_4);
          (**(code **)(**(int **)(*(int *)((int)param_1 + 0x40) + uVar3 * 4) + 8))
                    (*(undefined4 *)((int)param_1 + 0x28), unaff_ESI);
        }
      }
      uVar2 = uVar2 + 1;
      uVar3 = (uint)uVar2;
    } while (uVar3 < *(uint *)((int)param_1 + 0x38));
  }
  return;
}

// ==== SlotHelperA @ 00423b10 size=51
void __fastcall SlotHelperA(void *param_1)
{
  int *piVar1;
  uint uVar2;
  uint uVar3;

  uVar3 = 1;
  if (1 < *(uint *)((int)param_1 + 0x38)) {
    uVar2 = 1;
    do {
      piVar1 = *(int **)(*(int *)((int)param_1 + 0x40) + uVar2 * 4);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 0xc))();
      }
      uVar3 = uVar3 + 1;
      uVar2 = uVar3 & 0xffff;
    } while (uVar2 < *(uint *)((int)param_1 + 0x38));
  }
  return;
}

// ==== SlotHelperB @ 00423b50 size=64
void __fastcall SlotHelperB(void *param_1)
{
  int *piVar1;
  uint uVar2;
  uint uVar3;

  FUN_00427230(DAT_004495b8);
  uVar3 = 1;
  if (1 < *(uint *)((int)param_1 + 0x38)) {
    uVar2 = 1;
    do {
      piVar1 = *(int **)(*(int *)((int)param_1 + 0x40) + uVar2 * 4);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 0x10))();
      }
      uVar3 = uVar3 + 1;
      uVar2 = uVar3 & 0xffff;
    } while (uVar2 < *(uint *)((int)param_1 + 0x38));
  }
  return;
}

// ==== SlotHelperC @ 00423b90 size=39
int __thiscall SlotHelperC(void *this, int param_1, uint param_2)
{
  int *piVar1;

  piVar1 = (int *)(*(int *)((int)this + 0x44) + (param_2 & 0xffff) * 4);
  if (*piVar1 != 0) {
    return 0;
  }
  *piVar1 = param_1;
  return 1;
}

// ==== HandleFsmMessage @ 00423bc0 size=289
uint __thiscall HandleFsmMessage(void *this, int param_1, uint param_2, int param_3)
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
      uVar1 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_Game_Components_fsm__00444a2c, 0x377, 0xc351, 0);
      return uVar1;
    }
  }
  else if (*(int *)(*(int *)((int)this + 0x40) + (param_2 & 0xffff) * 4) != 0) {
    uVar1 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_Game_Components_fsm__00444a2c, 0x36f, 50000,
                         param_2 & 0xffff);
    return uVar1;
  }
  if (*(int *)(*(int *)((int)this + 0x44) + (uint)*(ushort *)(param_1 + 8) * 4) == 0) {
    uVar1 = FUN_00429e30(&DAT_004495d0, s_E__WORK_VSS_Game_Components_fsm__00444a2c, 0x37c, 0xc352,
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
    param_3 = FUN_00426e90(DAT_004495b8, param_2);
  }
  return CONCAT22((short)((uint)param_3 >> 0x10), (short)param_2);
}

// ==== FreeSlot @ 00423cf0 size=72
void __thiscall FreeSlot(void *this, ushort param_1)
{
  FUN_00422840(this, param_1);
  FUN_00429a40(&DAT_00449350, *(int *)((uint)param_1 * 4 + *(int *)((int)this + 0x40)),
               s_E__WORK_VSS_Game_Components_fsm__00444a2c, 0x394);
  *(undefined4 *)((uint)param_1 * 4 + *(int *)((int)this + 0x40)) = 0;
  *(int *)((int)this + 0x48) = *(int *)((int)this + 0x48) + -1;
  return;
}

// ==== SlotHelperD @ 00423d40 size=130
void __fastcall SlotHelperD(void *param_1)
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
        (**(code **)(*piVar1 + 4))(&local_1, 1);
        (**(code **)(**(int **)(*(int *)((int)param_1 + 0x40) + uVar4 * 4) + 8))(&stack0xfffffff7, 1);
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
        FreeSlot(param_1, uVar3);
      }
      uVar3 = uVar3 + 1;
      uVar2 = (uint)uVar3;
    } while (uVar2 < *(uint *)((int)param_1 + 0x38));
  }
  return;
}

// ==== DestroyFsmArrays @ 00423dd0 size=234
void __thiscall DestroyFsmArrays(void *this, int param_1)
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
          FUN_00429a40(&DAT_00449350, iVar1, s_E__WORK_VSS_Game_Components_fsm__00444a2c, 0x3c0);
        }
        uVar3 = uVar3 + 1;
        uVar2 = uVar3 & 0xffff;
      } while (uVar2 < *(uint *)((int)this + 0x38));
    }
    FUN_00429a40(&DAT_00449350, *(int *)((int)this + 0x40),
                 s_E__WORK_VSS_Game_Components_fsm__00444a2c, 0x3c2);
  }
  if (*(int *)((int)this + 0x44) != 0) {
    if ((param_1 != 0) && (1 < *(uint *)((int)this + 0x3c))) {
      uVar3 = 1;
      do {
        iVar1 = *(int *)(*(int *)((int)this + 0x44) + uVar3 * 4);
        if (iVar1 != 0) {
          FUN_00429a40(&DAT_00449350, iVar1, s_E__WORK_VSS_Game_Components_fsm__00444a2c, 0x3cc);
        }
        uVar4 = uVar4 + 1;
        uVar3 = uVar4 & 0xffff;
      } while (uVar3 < *(uint *)((int)this + 0x3c));
    }
    FUN_00429a40(&DAT_00449350, *(int *)((int)this + 0x44),
                 s_E__WORK_VSS_Game_Components_fsm__00444a2c, 0x3cf);
  }
  if (*(int *)((int)this + 0x28) != 0) {
    FUN_00429a40(&DAT_00449350, *(int *)((int)this + 0x28),
                 s_E__WORK_VSS_Game_Components_fsm__00444a2c, 0x3d2);
  }
  *(undefined4 *)((int)this + 0x40) = 0;
  *(undefined4 *)((int)this + 0x44) = 0;
  *(undefined4 *)((int)this + 0x28) = 0;
  *(undefined4 *)((int)this + 0x48) = 0;
  return;
}

// ==== InitFsmSlot @ 00423ec0 size=72
void __thiscall InitFsmSlot(void *this, ushort param_1)
{
  undefined4 uVar1;

  *(void ***)this = &PTR_FUN_00442464;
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

// ==== IsSlotActive @ 00423f10 size=32
bool __thiscall IsSlotActive(void *this, char *param_1)
{
  if (*param_1 != '\x01') {
    return true;
  }
  return *(short *)((int)this + 0xe) == 1;
}

// ==== Noop @ 00423f30 size=3
void Noop(void)
{
  return;
}

// ==== ActivateSlot @ 00423f40 size=74
void __thiscall ActivateSlot(void *this, char *param_1)
{
  undefined2 extraout_var;

  if (*param_1 == '\x01') {
    if ((*(byte *)((int)this + 0x12) & 4) == 0) {
      (**(code **)(*DAT_00449598 + 0x48))(*(undefined2 *)((int)this + 10));
      FUN_00426f40(DAT_004495b8, CONCAT22(extraout_var, *(undefined2 *)((int)this + 10)));
    }
    *(undefined2 *)((int)this + 0xe) = 1;
    *(byte *)((int)this + 0x12) = *(byte *)((int)this + 0x12) & 0xfc | 4;
  }
  return;
}
```