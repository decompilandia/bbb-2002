// ==== FUN_004112b0 @ 004112b0 size=1012


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_004112b0(void *param_1)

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
       ((*(int *)((int)param_1 + 300) < iVar4 || (*(uint *)((int)param_1 + 0x128) < (uint)lVar7))))
    {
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
          FUN_00412290(param_1,local_11,local_d,local_19,local_15);
        }
        iVar4 = *DAT_004495c0;
        FUN_00412290(param_1,(int)*(short *)(iVar4 + 0x118),(int)*(short *)(iVar4 + 0x11a),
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
        FUN_00412290(param_1,local_11,local_d,local_19,local_15);
        iVar4 = *DAT_004495c0;
        FUN_00412290(param_1,(int)*(short *)(iVar4 + 0xf8),(int)*(short *)(iVar4 + 0xfa),
                     (int)*(short *)(iVar4 + 0x1a0),(int)*(short *)(iVar4 + 0x1a2));
        iVar4 = *DAT_004495c0;
        FUN_00412290(param_1,(int)*(short *)(iVar4 + 0x100),(int)*(short *)(iVar4 + 0x102),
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
        FUN_00412290(param_1,local_11,local_d,local_19,local_15);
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
        FUN_00412290(param_1,local_11,local_d,local_19,local_15);
        iVar4 = *DAT_004495c0;
        FUN_00412290(param_1,(int)*(short *)(iVar4 + 0x118),(int)*(short *)(iVar4 + 0x11a),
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
      uVar2 = FUN_004116b0((int)param_1);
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
      FUN_00412290(param_1,local_11,local_d,local_19,local_15);
      iVar4 = *DAT_004495c0;
      FUN_00412290(param_1,(int)*(short *)(iVar4 + 0x118),(int)*(short *)(iVar4 + 0x11a),
                   (int)*(short *)(iVar4 + 0x11c),(int)*(short *)(iVar4 + 0x11e));
      FUN_004035b0(DAT_004495b0,0x17,100);
    }
  }
  return;
}


