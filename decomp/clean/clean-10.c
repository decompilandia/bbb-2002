# Cleaned decompilation

## ResetAndInitModeB @ 0x00411270

```c
// ==== ResetAndInitModeB @ 00411270 size=57
// Resets state blocks, spawns/advances the entity, and initializes mode B data when enabled.
void __fastcall ResetAndInitModeB(void *param_1)
{
  int iVar1;
  undefined4 *puVar2;

  ClearStateBlocks(param_1);
  SpawnOrAdvanceEntity(param_1);
  if (DAT_004491c4 != 0) {
    FUN_00415480(param_1);
    FUN_004169d0((int)param_1);
    puVar2 = (undefined4 *)((int)param_1 + 0x8d0);
    for (iVar1 = 0x4b; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = 0;
      puVar2 = puVar2 + 1;
    }
  }
  return;
}
```

## SpawnOrAdvanceEntity @ 0x004112b0

```c
// ==== SpawnOrAdvanceEntity @ 004112b0 size=1012
// Spawns or advances an entity, updating timing, targets, and drawing sprite rects.
void __fastcall SpawnOrAdvanceEntity(void *param_1)
{
  int iVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  longlong lVar7;
  undefined4 local_40;
  int local_19;
  int local_15;
  uint local_11;
  uint local_d;

  if ((*(int *)((int)param_1 + 0x170) != 0) && (DAT_004491e0 == 0)) {
    lVar7 = FUN_0042b660(DAT_0044ba00);
    lVar7 = lVar7 - *(longlong *)((int)param_1 + 0x120);
    iVar4 = (int)((ulonglong)lVar7 >> 0x20);
    if ((*(int *)((int)param_1 + 300) <= iVar4) &&
       ((*(int *)((int)param_1 + 300) < iVar4 || (*(uint *)((int)param_1 + 0x128) < (uint)lVar7)))) {
      if (*(int *)((int)param_1 + 0x174) != 0) {
        if (*(int *)((int)param_1 + 0x16c) != 0) {
          puVar5 = (undefined4 *)
                   ((*(int *)((int)param_1 + 0x16c) + 5) * 0x3f +
                   *(int *)((int)DAT_00449590 + 0x220c));
          puVar6 = &local_40;
          for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
            *puVar6 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar6 = puVar6 + 1;
          }
          *(undefined2 *)puVar6 = *(undefined2 *)puVar5;
          *(undefined1 *)((int)puVar6 + 2) = *(undefined1 *)((int)puVar5 + 2);
          DrawSpriteRect(param_1,local_11,local_d,local_19,local_15);
        }
        iVar4 = *DAT_004495c0;
        DrawSpriteRect(param_1,(int)*(short *)(iVar4 + 0x118),(int)*(short *)(iVar4 + 0x11a),
                     (int)*(short *)(iVar4 + 0x11c),(int)*(short *)(iVar4 + 0x11e));
        *(undefined4 *)((int)param_1 + 0x174) = 0;
        lVar7 = FUN_0042b660(DAT_0044ba00);
        *(int *)((int)param_1 + 0x120) = (int)lVar7;
        *(undefined4 *)((int)param_1 + 0x128) = 1000000;
        *(int *)((int)param_1 + 0x124) = (int)((ulonglong)lVar7 >> 0x20);
        *(undefined4 *)((int)param_1 + 300) = 0;
        return;
      }
      if (*(int *)((int)param_1 + 0x164) == 0) {
        iVar4 = 0;
        iVar1 = 1;
        piVar3 = (int *)((int)param_1 + 0x134);
        do {
          if (iVar4 < *piVar3) {
            _DAT_004491e0 = CONCAT22(DAT_004491e2,(short)iVar1);
            iVar4 = *piVar3;
          }
          iVar1 = iVar1 + 1;
          piVar3 = piVar3 + 1;
        } while (iVar1 < 0xd);
        FUN_0042adf0(DAT_00449590,0x16,3,0);
        puVar5 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x56a);
        puVar6 = &local_40;
        for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar6 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar6 = puVar6 + 1;
        }
        *(undefined2 *)puVar6 = *(undefined2 *)puVar5;
        *(undefined1 *)((int)puVar6 + 2) = *(undefined1 *)((int)puVar5 + 2);
        DrawSpriteRect(param_1,local_11,local_d,local_19,local_15);
        iVar4 = *DAT_004495c0;
        DrawSpriteRect(param_1,(int)*(short *)(iVar4 + 0xf8),(int)*(short *)(iVar4 + 0xfa),
                     (int)*(short *)(iVar4 + 0x1a0),(int)*(short *)(iVar4 + 0x1a2));
        iVar4 = *DAT_004495c0;
        DrawSpriteRect(param_1,(int)*(short *)(iVar4 + 0x100),(int)*(short *)(iVar4 + 0x102),
                     (int)*(short *)(iVar4 + 0x1a0),(int)*(short *)(iVar4 + 0x1a2));
        puVar5 = (undefined4 *)
                 ((*(int *)((int)param_1 + 0x168) + 5) * 0x3f + *(int *)((int)DAT_00449590 + 0x220c)
                 );
        puVar6 = &local_40;
        for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar6 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar6 = puVar6 + 1;
        }
        *(undefined2 *)puVar6 = *(undefined2 *)puVar5;
        *(undefined1 *)((int)puVar6 + 2) = *(undefined1 *)((int)puVar5 + 2);
        DrawSpriteRect(param_1,local_11,local_d,local_19,local_15);
        puVar5 = (undefined4 *)
                 (((_DAT_004491e0 & 0xffff) + 5) * 0x3f + *(int *)((int)DAT_00449590 + 0x220c));
        puVar6 = &local_40;
        for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar6 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar6 = puVar6 + 1;
        }
        *(undefined2 *)puVar6 = *(undefined2 *)puVar5;
        *(undefined1 *)((int)puVar6 + 2) = *(undefined1 *)((int)puVar5 + 2);
        DrawSpriteRect(param_1,local_11,local_d,local_19,local_15);
        iVar4 = *DAT_004495c0;
        DrawSpriteRect(param_1,(int)*(short *)(iVar4 + 0x118),(int)*(short *)(iVar4 + 0x11a),
                     (int)*(short *)(iVar4 + 0x11c),(int)*(short *)(iVar4 + 0x11e));
        FUN_004035b0(DAT_004495b0,0x23,100);
        return;
      }
      do {
        do {
          iVar4 = *(int *)((int)param_1 + 0x168) % 0xc;
          uVar2 = iVar4 + 1;
          *(uint *)((int)param_1 + 0x168) = uVar2;
        } while ((&DAT_004491cd)[iVar4] == '\0');
      } while ((DAT_004491da == uVar2) || ((DAT_004491dc & 0xffff) == uVar2));
      lVar7 = FUN_0042b660(DAT_0044ba00);
      *(int *)((int)param_1 + 0x120) = (int)lVar7;
      *(undefined4 *)((int)param_1 + 0x128) = 10000000;
      *(int *)((int)param_1 + 0x124) = (int)((ulonglong)lVar7 >> 0x20);
      *(undefined4 *)((int)param_1 + 300) = 0;
      *(undefined4 *)((int)param_1 + 0x174) = 1;
      uVar2 = PickLeastUsedTarget((int)param_1);
      *(uint *)((int)param_1 + 0x16c) = uVar2;
      *(int *)((int)param_1 + uVar2 * 4 + 0x130) = *(int *)((int)param_1 + uVar2 * 4 + 0x130) + 1;
      *(int *)((int)param_1 + 0x164) = *(int *)((int)param_1 + 0x164) + -1;
      puVar5 = (undefined4 *)
               ((*(int *)((int)param_1 + 0x16c) + 5) * 0x3f + *(int *)((int)DAT_00449590 + 0x220c));
      puVar6 = &local_40;
      for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar6 = *puVar5;
        puVar5 = puVar5 + 1;
        puVar6 = puVar6 + 1;
      }
      *(undefined2 *)puVar6 = *(undefined2 *)puVar5;
      *(undefined1 *)((int)puVar6 + 2) = *(undefined1 *)((int)puVar5 + 2);
      DrawSpriteRect(param_1,local_11,local_d,local_19,local_15);
      iVar4 = *DAT_004495c0;
      DrawSpriteRect(param_1,(int)*(short *)(iVar4 + 0x118),(int)*(short *)(iVar4 + 0x11a),
                   (int)*(short *)(iVar4 + 0x11c),(int)*(short *)(iVar4 + 0x11e));
      FUN_004035b0(DAT_004495b0,0x17,100);
    }
  }
  return;
}
```

## PickLeastUsedTarget @ 0x004116b0

```c
// ==== PickLeastUsedTarget @ 004116b0 size=229
// Picks the least-used target, with a special-case when only one remains.
uint __fastcall PickLeastUsedTarget(int param_1)
{
  int iVar1;
  ushort *puVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int local_8;

  iVar1 = FUN_00420100(*(void **)(*(int *)(DAT_0044958c + 0x40) + *(int *)(param_1 + 0x168) * 4),
                       0x44bdc4);
  if ((*(int *)(param_1 + 0x164) == 1) && (local_8 = 0, 0 < iVar1)) {
    puVar2 = (ushort *)&DAT_0044bdc4;
    do {
      piVar6 = (int *)(param_1 + 0x134);
      iVar5 = 0xc;
      iVar7 = 0;
      *(int *)(param_1 + 0x130 + (uint)*puVar2 * 4) =
           *(int *)(param_1 + 0x130 + (uint)*puVar2 * 4) + 1;
      piVar3 = piVar6;
      do {
        if (iVar7 < *piVar3) {
          iVar7 = *piVar3;
        }
        piVar3 = piVar3 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
      iVar4 = 0;
      iVar5 = 0xc;
      do {
        if (*piVar6 == iVar7) {
          iVar4 = iVar4 + 1;
        }
        piVar6 = piVar6 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
      *(int *)(param_1 + 0x130 + (uint)*puVar2 * 4) =
           *(int *)(param_1 + 0x130 + (uint)*puVar2 * 4) + -1;
      if (iVar4 == 1) {
        return (uint)*(ushort *)((int)&DAT_0044bdc4 + local_8 * 2);
      }
      local_8 = local_8 + 1;
      puVar2 = puVar2 + 1;
    } while (local_8 < iVar1);
  }
  return DAT_0044bdc4 & 0xffff;
}
```

## Unknown_004117a0 @ 0x004117a0

```c
// ==== Unknown_004117a0 @ 004117a0 size=57
// Clears state blocks, runs Unknown_004117e0, and initializes additional mode data when enabled.
void __fastcall Unknown_004117a0(void *param_1)
{
  int iVar1;
  undefined4 *puVar2;

  ClearStateBlocks(param_1);
  Unknown_004117e0(param_1);
  if (DAT_004491c4 != 0) {
    FUN_00415da0(param_1);
    FUN_004169d0((int)param_1);
    puVar2 = (undefined4 *)((int)param_1 + 0x8d0);
    for (iVar1 = 0x4b; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = 0;
      puVar2 = puVar2 + 1;
    }
  }
  return;
}
```

## Unknown_004117e0 @ 0x004117e0

```c
// ==== Unknown_004117e0 @ 004117e0 size=607
// Advances an animated/visual state, drawing sprite rects and transitioning on completion.
void __fastcall Unknown_004117e0(void *param_1)
{
  short sVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  undefined4 *puVar5;
  int iVar6;
  undefined4 *puVar7;
  longlong lVar8;
  undefined4 local_40;
  int local_19;
  int local_15;
  uint local_11;
  uint local_d;

  if (DAT_004491e2 == 0) {
    lVar8 = FUN_0042b660(DAT_0044ba00);
    lVar8 = lVar8 - *(longlong *)((int)param_1 + 0x178);
    iVar3 = (int)((ulonglong)lVar8 >> 0x20);
    if ((*(int *)((int)param_1 + 0x184) <= iVar3) &&
       ((*(int *)((int)param_1 + 0x184) < iVar3 || (*(uint *)((int)param_1 + 0x180) < (uint)lVar8)))) {
      lVar8 = FUN_0042b660(DAT_0044ba00);
      *(longlong *)((int)param_1 + 0x178) = lVar8;
      *(int *)((int)param_1 + 0x8c8) = *(int *)((int)param_1 + 0x8c8) + 1;
      iVar6 = 0;
      iVar3 = *DAT_004495c0;
      sVar1 = *(short *)(iVar3 + 0x134);
      uVar4 = (uint)*(short *)(iVar3 + 0x136);
      if (0 < *(int *)((int)param_1 + 0x188)) {
        do {
          DrawSpriteRect(param_1,(int)sVar1,uVar4,(int)*(short *)(iVar3 + 0x138),
                       (int)*(short *)(iVar3 + 0x13a));
          iVar3 = *DAT_004495c0;
          uVar4 = uVar4 + (int)*(short *)(iVar3 + 0x148);
          iVar6 = iVar6 + 1;
        } while (iVar6 < *(int *)((int)param_1 + 0x188));
      }
      iVar3 = *DAT_004495c0;
      iVar6 = 0;
      sVar1 = *(short *)(iVar3 + 0x13c);
      uVar4 = (uint)*(short *)(iVar3 + 0x142);
      if (0 < *(int *)((int)param_1 + 0x188)) {
        do {
          DrawSpriteRect(param_1,(int)sVar1,uVar4,(int)*(short *)(iVar3 + 0x144),
                       (int)*(short *)(iVar3 + 0x146));
          iVar3 = *DAT_004495c0;
          uVar4 = uVar4 + (int)*(short *)(iVar3 + 0x148);
          iVar6 = iVar6 + 1;
        } while (iVar6 < *(int *)((int)param_1 + 0x188));
      }
      piVar2 = DAT_004495c0;
      if (0x30 < *(int *)((int)param_1 + 0x8c8)) {
        DAT_004491e2 = *(ushort *)((int)param_1 + *(int *)((int)param_1 + 0x18c) * 4 + 0x19c);
        (&DAT_004491cc)[DAT_004491e2] = 0;
        iVar3 = *piVar2;
        DrawSpriteRect(param_1,(int)*(short *)(iVar3 + 0xf8),(int)*(short *)(iVar3 + 0xfa),
                     (int)*(short *)(iVar3 + 0x1a0),(int)*(short *)(iVar3 + 0x1a2));
        iVar3 = *DAT_004495c0;
        DrawSpriteRect(param_1,(int)*(short *)(iVar3 + 0x100),(int)*(short *)(iVar3 + 0x102),
                     (int)*(short *)(iVar3 + 0x1a0),(int)*(short *)(iVar3 + 0x1a2));
        iVar3 = *DAT_004495c0;
        DrawSpriteRect(param_1,(int)*(short *)(iVar3 + 0x108),(int)*(short *)(iVar3 + 0x10a),
                     (int)*(short *)(iVar3 + 0x10c),(int)*(short *)(iVar3 + 0x10e));
        iVar3 = *DAT_004495c0;
        DrawSpriteRect(param_1,(int)*(short *)(iVar3 + 0x110),(int)*(short *)(iVar3 + 0x112),
                     (int)*(short *)(iVar3 + 0x114),(int)*(short *)(iVar3 + 0x116));
        FUN_0042adf0(DAT_00449590,0x17,3,0);
        puVar5 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x5a9);
        puVar7 = &local_40;
        for (iVar3 = 0xf; iVar3 != 0; iVar3 = iVar3 + -1) {
          *puVar7 = *puVar5;
          puVar5 = puVar5 + 1;
          puVar7 = puVar7 + 1;
        }
        *(undefined2 *)puVar7 = *(undefined2 *)puVar5;
        *(undefined1 *)((int)puVar7 + 2) = *(undefined1 *)((int)puVar5 + 2);
        DrawSpriteRect(param_1,local_11,local_d,local_19,local_15);
        FUN_004035b0(DAT_004495b0,0x23,100);
      }
    }
  }
  return;
}
```

## Unknown_00411a40 @ 0x00411a40

```c
// ==== Unknown_00411a40 @ 00411a40 size=366
// Computes weighted timing/intervals for 2 or 3 targets, adjusting the largest interval.
void __fastcall Unknown_00411a40(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;

  if (*(int *)(param_1 + 0x188) == 2) {
    iVar1 = FUN_00437960(DAT_004495ac,2000000,4000000);
    *(int *)(param_1 + 0x198) = iVar1;
    iVar2 = FUN_00417190(CONCAT22(extraout_var_00,*(undefined2 *)(param_1 + 0x19c)));
    iVar1 = FUN_00417190(CONCAT22((short)((uint)iVar2 >> 0x10),*(undefined2 *)(param_1 + 0x1a0)));
    iVar3 = *(int *)(param_1 + 0x198) / (iVar1 + iVar2);
    iVar2 = iVar3 * iVar2;
    iVar3 = iVar3 * iVar1;
    *(int *)(param_1 + 0x1a8) = iVar3;
    *(int *)(param_1 + 0x1ac) = iVar2;
    if (iVar3 - iVar2 != 0) {
      return;
    }
  }
  else {
    iVar1 = FUN_00437960(DAT_004495ac,5000000,10000000);
    *(int *)(param_1 + 0x198) = iVar1;
    iVar1 = FUN_00417190(CONCAT22(extraout_var_01,*(undefined2 *)(param_1 + 0x19c)));
    iVar3 = FUN_00417190(CONCAT22((short)((uint)iVar1 >> 0x10),*(undefined2 *)(param_1 + 0x1a0)));
    iVar2 = FUN_00417190(CONCAT22(extraout_var,*(undefined2 *)(param_1 + 0x1a4)));
    iVar4 = *(int *)(param_1 + 0x198) / (iVar2 + iVar3 + iVar1);
    iVar1 = iVar4 * iVar1;
    iVar3 = iVar4 * iVar3;
    iVar4 = iVar4 * iVar2;
    *(int *)(param_1 + 0x1a8) = iVar1;
    *(int *)(param_1 + 0x1ac) = iVar3;
    *(int *)(param_1 + 0x1b0) = iVar4;
    if ((iVar1 - iVar3 == 0 || iVar1 < iVar3) || (iVar1 - iVar4 == 0 || iVar1 < iVar4)) {
      if (iVar3 - iVar4 == 0 || iVar3 < iVar4) {
        iVar1 = FUN_00437960(DAT_004495ac,1000,2000);
        *(int *)(param_1 + 0x1b0) = *(int *)(param_1 + 0x1b0) + iVar1;
        return;
      }
      iVar1 = FUN_00437960(DAT_004495ac,1000,2000);
      *(int *)(param_1 + 0x1ac) = *(int *)(param_1 + 0x1ac) + iVar1;
      return;
    }
  }
  iVar1 = FUN_00437960(DAT_004495ac,1000,2000);
  *(int *)(param_1 + 0x1a8) = *(int *)(param_1 + 0x1a8) + iVar1;
  return;
}
```

Note: the supplied snippet ended before the remaining mapped functions (`Unknown_00411bb0`, `Unknown_00411bc0`, `ClearStateBlocks`, `Unknown_00412100`, `DrawSpriteRect`, `DrawSpriteMaybe`), so their cleaned code is not included above. Their names should still be applied wherever those `FUN_` addresses occur.