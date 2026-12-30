// ==== FUN_00410d30 @ 00410d30 size=211

void __thiscall FUN_00410d30(void *this,int param_1)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = *DAT_004495c0;
  if (param_1 < 7) {
    uVar2 = *(int *)(iVar3 + 0x19c) * (param_1 + -1) + (int)*(short *)(iVar3 + 0x188);
    sVar1 = *(short *)(iVar3 + 0x18a);
  }
  else {
    uVar2 = *(int *)(iVar3 + 0x19c) * (param_1 + -7) + (int)*(short *)(iVar3 + 0x18c);
    sVar1 = *(short *)(iVar3 + 0x18e);
  }
  FUN_00412290(this,uVar2,(int)sVar1,(int)*(short *)(iVar3 + 0x198),(int)*(short *)(iVar3 + 0x19a));
  if (param_1 < 7) {
    iVar3 = *DAT_004495c0;
    uVar2 = *(int *)(iVar3 + 0x19c) * (param_1 + -1) + (int)*(short *)(iVar3 + 400);
    sVar1 = *(short *)(iVar3 + 0x192);
  }
  else {
    iVar3 = *DAT_004495c0;
    uVar2 = *(int *)(iVar3 + 0x19c) * (param_1 + -7) + (int)*(short *)(iVar3 + 0x194);
    sVar1 = *(short *)(iVar3 + 0x196);
  }
  FUN_00412290(this,uVar2,(int)sVar1,(int)*(short *)(iVar3 + 0x198),(int)*(short *)(iVar3 + 0x19a));
  return;
}


// ==== FUN_00410e10 @ 00410e10 size=144

void __fastcall FUN_00410e10(uint *param_1)

{
  int iVar1;
  longlong lVar2;
  
  lVar2 = FUN_0042b660(DAT_0044ba00);
  iVar1 = ((int)((ulonglong)lVar2 >> 0x20) - param_1[1]) - (uint)((uint)lVar2 < *param_1);
  if (((int)param_1[3] <= iVar1) &&
     (((int)param_1[3] < iVar1 || (param_1[2] < (uint)lVar2 - *param_1)))) {
    if (param_1[9] != 0) {
      FUN_00410d30(param_1,param_1[7]);
      param_1[9] = 0;
      lVar2 = FUN_0042b660(DAT_0044ba00);
      *param_1 = (uint)lVar2;
      param_1[2] = 2000000;
      param_1[1] = (uint)((ulonglong)lVar2 >> 0x20);
      param_1[3] = 0;
      return;
    }
    FUN_00410d30(param_1,param_1[7]);
    lVar2 = FUN_0042b660(DAT_0044ba00);
    *param_1 = (uint)lVar2;
    param_1[2] = 10000000;
    param_1[1] = (uint)((ulonglong)lVar2 >> 0x20);
    param_1[3] = 0;
    param_1[9] = 1;
  }
  return;
}


// ==== FUN_00410ea0 @ 00410ea0 size=57

void __fastcall FUN_00410ea0(void *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  FUN_00411d30(param_1);
  FUN_00410ee0(param_1);
  if (DAT_004491c4 != 0) {
    FUN_00414c80(param_1);
    FUN_004169d0((int)param_1);
    puVar2 = (undefined4 *)((int)param_1 + 0x8d0);
    for (iVar1 = 0x4b; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = 0;
      puVar2 = puVar2 + 1;
    }
  }
  return;
}


// ==== FUN_00410ee0 @ 00410ee0 size=912

void __fastcall FUN_00410ee0(void *param_1)

{
  uint *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  longlong lVar5;
  undefined4 local_40;
  int local_19;
  int local_15;
  uint local_11;
  uint local_d;
  
  if ((DAT_004491da != (ushort)DAT_004491dc) && (DAT_004491dc._2_2_ == 0)) {
    if (*(int *)((int)param_1 + 0x11c) == 0) {
      FUN_00420100(*(void **)(*(int *)(DAT_0044958c + 0x40) + (uint)DAT_004491da * 4),0x44bb24);
      *(uint *)((int)param_1 + 0x118) = DAT_0044bb24 & 0xffff;
      lVar5 = FUN_0042b660(DAT_0044ba00);
      DAT_0044bb3c = 0;
      *(int *)((int)param_1 + 0x108) = (int)lVar5;
      *(undefined4 *)((int)param_1 + 0x110) = 7500000;
      *(int *)((int)param_1 + 0x10c) = (int)((ulonglong)lVar5 >> 0x20);
      *(undefined4 *)((int)param_1 + 0x114) = 0;
      puVar1 = &DAT_00444464;
      do {
        if ((*puVar1 != (uint)DAT_004491da) && ((&DAT_004491cc)[*puVar1] != '\0')) {
          *(undefined4 *)((int)param_1 + 0x11c) = (&DAT_00444464)[DAT_0044bb3c];
          break;
        }
        puVar1 = puVar1 + 1;
        DAT_0044bb3c = DAT_0044bb3c + 1;
      } while ((int)puVar1 < 0x4444c1);
    }
    lVar5 = FUN_0042b660(DAT_0044ba00);
    lVar5 = lVar5 - *(longlong *)((int)param_1 + 0x108);
    iVar2 = (int)((ulonglong)lVar5 >> 0x20);
    if ((*(int *)((int)param_1 + 0x114) <= iVar2) &&
       ((*(int *)((int)param_1 + 0x114) < iVar2 || (*(uint *)((int)param_1 + 0x110) < (uint)lVar5)))
       ) {
      if ((10 < DAT_0044bb3c) && (*(int *)((int)param_1 + 0x11c) == *(int *)((int)param_1 + 0x118)))
      {
        DAT_004491dc._2_2_ = (short)*(int *)((int)param_1 + 0x11c);
        puVar3 = (undefined4 *)
                 ((*(int *)((int)param_1 + 0x11c) + 5) * 0x3f + *(int *)((int)DAT_00449590 + 0x220c)
                 );
        puVar4 = &local_40;
        for (iVar2 = 0xf; iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar4 = *puVar3;
          puVar3 = puVar3 + 1;
          puVar4 = puVar4 + 1;
        }
        *(undefined2 *)puVar4 = *(undefined2 *)puVar3;
        *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
        FUN_00412290(param_1,local_11,local_d,local_19,local_15);
        FUN_0042adf0(DAT_00449590,0x15,3,0);
        puVar3 = (undefined4 *)(*(int *)((int)DAT_00449590 + 0x220c) + 0x52b);
        puVar4 = &local_40;
        for (iVar2 = 0xf; iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar4 = *puVar3;
          puVar3 = puVar3 + 1;
          puVar4 = puVar4 + 1;
        }
        *(undefined2 *)puVar4 = *(undefined2 *)puVar3;
        *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
        FUN_00412290(param_1,local_11,local_d,local_19,local_15);
        iVar2 = *DAT_004495c0;
        FUN_00412290(param_1,(int)*(short *)(iVar2 + 0xf8),(int)*(short *)(iVar2 + 0xfa),
                     (int)*(short *)(iVar2 + 0x1a0),(int)*(short *)(iVar2 + 0x1a2));
        iVar2 = *DAT_004495c0;
        FUN_00412290(param_1,(int)*(short *)(iVar2 + 0x108),(int)*(short *)(iVar2 + 0x10a),
                     (int)*(short *)(iVar2 + 0x10c),(int)*(short *)(iVar2 + 0x10e));
        iVar2 = *DAT_004495c0;
        FUN_00412290(param_1,(int)*(short *)(iVar2 + 0x110),(int)*(short *)(iVar2 + 0x112),
                     (int)*(short *)(iVar2 + 0x114),(int)*(short *)(iVar2 + 0x116));
        FUN_004035b0(DAT_004495b0,0x23,100);
        return;
      }
      lVar5 = FUN_0042b660(DAT_0044ba00);
      *(int *)((int)param_1 + 0x108) = (int)lVar5;
      *(undefined4 *)((int)param_1 + 0x110) = 7500000;
      *(int *)((int)param_1 + 0x10c) = (int)((ulonglong)lVar5 >> 0x20);
      *(undefined4 *)((int)param_1 + 0x114) = 0;
      puVar3 = (undefined4 *)
               ((*(int *)((int)param_1 + 0x11c) + 5) * 0x3f + *(int *)((int)DAT_00449590 + 0x220c));
      puVar4 = &local_40;
      for (iVar2 = 0xf; iVar2 != 0; iVar2 = iVar2 + -1) {
        *puVar4 = *puVar3;
        puVar3 = puVar3 + 1;
        puVar4 = puVar4 + 1;
      }
      *(undefined2 *)puVar4 = *(undefined2 *)puVar3;
      *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
      FUN_00412290(param_1,local_11,local_d,local_19,local_15);
      DAT_0044bb3c = DAT_0044bb3c + 1;
      if (DAT_0044bb3c < 0x18) {
        puVar1 = &DAT_00444464 + DAT_0044bb3c;
        do {
          if ((*puVar1 != (uint)DAT_004491da) && ((&DAT_004491cc)[*puVar1] != '\0')) {
            *(undefined4 *)((int)param_1 + 0x11c) = (&DAT_00444464)[DAT_0044bb3c];
            break;
          }
          puVar1 = puVar1 + 1;
          DAT_0044bb3c = DAT_0044bb3c + 1;
        } while ((int)puVar1 < 0x4444c1);
      }
      puVar3 = (undefined4 *)
               ((*(int *)((int)param_1 + 0x11c) + 5) * 0x3f + *(int *)((int)DAT_00449590 + 0x220c));
      puVar4 = &local_40;
      for (iVar2 = 0xf; iVar2 != 0; iVar2 = iVar2 + -1) {
        *puVar4 = *puVar3;
        puVar3 = puVar3 + 1;
        puVar4 = puVar4 + 1;
      }
      *(undefined2 *)puVar4 = *(undefined2 *)puVar3;
      *(undefined1 *)((int)puVar4 + 2) = *(undefined1 *)((int)puVar3 + 2);
      FUN_00412290(param_1,local_11,local_d,local_19,local_15);
      FUN_004035b0(DAT_004495b0,0x18,100);
    }
  }
  return;
}


// ==== FUN_00411270 @ 00411270 size=57

void __fastcall FUN_00411270(void *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  FUN_00411d30(param_1);
  FUN_004112b0(param_1);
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


// ==== FUN_004116b0 @ 004116b0 size=229

uint __fastcall FUN_004116b0(int param_1)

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


// ==== FUN_004117a0 @ 004117a0 size=57

void __fastcall FUN_004117a0(void *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  FUN_00411d30(param_1);
  FUN_004117e0(param_1);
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


// ==== FUN_004117e0 @ 004117e0 size=607

void __fastcall FUN_004117e0(void *param_1)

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
       ((*(int *)((int)param_1 + 0x184) < iVar3 || (*(uint *)((int)param_1 + 0x180) < (uint)lVar8)))
       ) {
      lVar8 = FUN_0042b660(DAT_0044ba00);
      *(longlong *)((int)param_1 + 0x178) = lVar8;
      *(int *)((int)param_1 + 0x8c8) = *(int *)((int)param_1 + 0x8c8) + 1;
      iVar6 = 0;
      iVar3 = *DAT_004495c0;
      sVar1 = *(short *)(iVar3 + 0x134);
      uVar4 = (uint)*(short *)(iVar3 + 0x136);
      if (0 < *(int *)((int)param_1 + 0x188)) {
        do {
          FUN_00412290(param_1,(int)sVar1,uVar4,(int)*(short *)(iVar3 + 0x138),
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
          FUN_00412290(param_1,(int)sVar1,uVar4,(int)*(short *)(iVar3 + 0x144),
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
        FUN_00412290(param_1,(int)*(short *)(iVar3 + 0xf8),(int)*(short *)(iVar3 + 0xfa),
                     (int)*(short *)(iVar3 + 0x1a0),(int)*(short *)(iVar3 + 0x1a2));
        iVar3 = *DAT_004495c0;
        FUN_00412290(param_1,(int)*(short *)(iVar3 + 0x100),(int)*(short *)(iVar3 + 0x102),
                     (int)*(short *)(iVar3 + 0x1a0),(int)*(short *)(iVar3 + 0x1a2));
        iVar3 = *DAT_004495c0;
        FUN_00412290(param_1,(int)*(short *)(iVar3 + 0x108),(int)*(short *)(iVar3 + 0x10a),
                     (int)*(short *)(iVar3 + 0x10c),(int)*(short *)(iVar3 + 0x10e));
        iVar3 = *DAT_004495c0;
        FUN_00412290(param_1,(int)*(short *)(iVar3 + 0x110),(int)*(short *)(iVar3 + 0x112),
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
        FUN_00412290(param_1,local_11,local_d,local_19,local_15);
        FUN_004035b0(DAT_004495b0,0x23,100);
      }
    }
  }
  return;
}


// ==== FUN_00411a40 @ 00411a40 size=366

void __fastcall FUN_00411a40(int param_1)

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


// ==== FUN_00411bb0 @ 00411bb0 size=1

void FUN_00411bb0(void)

{
  return;
}


// ==== FUN_00411bc0 @ 00411bc0 size=356

void FUN_00411bc0(void)

{
  FUN_0042b8c0(DAT_00448fb0,0,(ushort *)0xff,0xff,(ushort *)0xff,0x55,0x5a,0x91);
  FUN_0042b8c0(DAT_00448fb0,1,(ushort *)0x0,0xc0,(ushort *)0xff,0x55,0x5a,0x91);
  FUN_0042b8c0(DAT_00448fb0,2,(ushort *)0xff,0xff,(ushort *)0xff,0x69,0x6e,0xaa);
  FUN_0042b8c0(DAT_00448fb0,3,(ushort *)0x0,0xc0,(ushort *)0xff,0x69,0x6e,0xaa);
  FUN_0042b8c0(DAT_00448fb0,4,(ushort *)0xff,0xff,(ushort *)0xff,0,0,0);
  FUN_0042b8c0(DAT_00448fb0,5,(ushort *)0xc8,200,(ushort *)0xc8,0x8c,0x8c,0x8c);
  FUN_0042b8c0(DAT_00448fb0,6,(ushort *)0x41,0x45,(ushort *)0x8e,0x9f,0xb8,0xe7);
  FUN_0042b8c0(DAT_00448fb0,7,(ushort *)0x0,0xc0,(ushort *)0xff,0,0,0);
  FUN_0042b8c0(DAT_00448fb0,8,(ushort *)0x0,0xc0,(ushort *)0xff,0x55,0x5a,0x91);
  FUN_0042b8c0(DAT_00448fb0,9,(ushort *)0xff,0xff,(ushort *)0xff,0x40,0x40,0x40);
  return;
}


// ==== FUN_00411d30 @ 00411d30 size=930

void __fastcall FUN_00411d30(void *param_1)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int in_stack_fffffec0;
  char local_c8;
  undefined4 local_c7;
  char local_c0 [2];
  undefined1 local_be;
  byte local_bd;
  uint local_bc;
  uint local_b8;
  int local_b4;
  int local_b0;
  int local_ac;
  uint local_a8;
  int local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  int local_98;
  uint local_94;
  int local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_68;
  byte local_64;
  int local_31;
  int local_2d;
  uint local_29;
  uint local_25;
  
  do {
    iVar2 = FUN_00437ea0(DAT_004495c4,&local_98);
    local_a4 = local_84;
    local_9c = local_7c;
    local_a0 = local_80;
    local_ac = local_98;
    local_a8 = local_94;
    FUN_0042a510(DAT_00449590,&local_ac);
    if (local_84 == 3) {
      if (*(int *)((int)param_1 + 0x9fc) == 3) {
        if ((*(int *)((int)param_1 + 0x188) == 3) &&
           (*(uint *)((int)param_1 + *(int *)((int)param_1 + 0x18c) * 4 + 0x19c) ==
            (DAT_004491dc & 0xffff))) {
          *(undefined4 *)((int)param_1 + 0xa00) = 2;
        }
        else {
          *(undefined4 *)((int)param_1 + 0xa00) = 0;
        }
        FUN_00416b60(DAT_004495a8);
        if (local_84 != 3) goto LAB_00411df8;
      }
      if (*(int *)((int)param_1 + 0x9fc) == 2) {
        *(undefined4 *)((int)param_1 + 0xa00) = 0;
      }
    }
LAB_00411df8:
    if (iVar2 == 0) {
      iVar2 = FUN_00437cb0(DAT_00449594,0,(undefined4 *)&local_c8);
      while (iVar2 != 0) {
        if (local_c8 == '\x1b') {
          if (((char)local_c7 == '\x02') && (*(int *)((int)param_1 + 0x9fc) == 3)) {
            if ((*(int *)((int)param_1 + 0x188) == 3) &&
               (*(uint *)((int)param_1 + *(int *)((int)param_1 + 0x18c) * 4 + 0x19c) ==
                (DAT_004491dc & 0xffff))) {
              *(undefined4 *)((int)param_1 + 0xa00) = 2;
            }
            else {
              *(undefined4 *)((int)param_1 + 0xa00) = 0;
            }
          }
        }
        else if ((local_c8 == ',') && ((char)local_c7 == '\x02')) {
          FUN_00422590();
        }
        local_bd = ((char)((uint)local_c7 >> 0x18) << 1 | (byte)((uint)local_c7 >> 0x10)) << 1 |
                   (byte)((uint)local_c7 >> 8);
        local_c0[0] = '\x01';
        local_be = (undefined1)local_c7;
        FUN_0042a7b0(DAT_00449590,local_c0);
        iVar2 = FUN_00437cb0(DAT_00449594,0,(undefined4 *)&local_c8);
      }
      iVar2 = FUN_0042a9f0(DAT_00449590,&local_68);
      while (iVar2 != 0) {
        if ((local_64 & 2) != 0) {
          FUN_00412290(param_1,local_29,local_25,local_31,local_2d);
        }
        if ((local_64 & 1) != 0) {
          switch(DAT_004491e4) {
          case 3:
          case 4:
            puVar4 = &local_68;
            puVar5 = (undefined4 *)&stack0xfffffec0;
            for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
              *puVar5 = *puVar4;
              puVar4 = puVar4 + 1;
              puVar5 = puVar5 + 1;
            }
            FUN_00412420(param_1,in_stack_fffffec0);
            break;
          case 8:
          case 9:
            puVar4 = &local_68;
            puVar5 = (undefined4 *)&stack0xfffffec0;
            for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
              *puVar5 = *puVar4;
              puVar4 = puVar4 + 1;
              puVar5 = puVar5 + 1;
            }
            FUN_004125b0();
            break;
          case 10:
          case 0xb:
            puVar4 = &local_68;
            puVar5 = (undefined4 *)&stack0xfffffec0;
            for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
              *puVar5 = *puVar4;
              puVar4 = puVar4 + 1;
              puVar5 = puVar5 + 1;
            }
            FUN_00412950(param_1,in_stack_fffffec0);
            break;
          case 0xc:
          case 0xd:
            puVar4 = &local_68;
            puVar5 = (undefined4 *)&stack0xfffffec0;
            for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
              *puVar5 = *puVar4;
              puVar4 = puVar4 + 1;
              puVar5 = puVar5 + 1;
            }
            FUN_00412a50(param_1,in_stack_fffffec0);
            break;
          case 0xe:
          case 0xf:
            puVar4 = &local_68;
            puVar5 = (undefined4 *)&stack0xfffffec0;
            for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
              *puVar5 = *puVar4;
              puVar4 = puVar4 + 1;
              puVar5 = puVar5 + 1;
            }
            FUN_00412bb0(param_1,in_stack_fffffec0);
          }
        }
        iVar2 = FUN_0042a9f0(DAT_00449590,&local_68);
      }
      iVar2 = FUN_0042ab60(DAT_00449590,local_98,local_94);
      uVar3 = FUN_0042abc0(DAT_00449590,iVar2,3);
      FUN_00412100(param_1,iVar2,uVar3);
      bVar1 = FUN_00436770(DAT_00449588,local_98,local_94,0,(int *)&local_bc);
      if (CONCAT31(extraout_var,bVar1) != 0) {
        FUN_00412290(param_1,local_bc,local_b8,local_b4 - local_bc,local_b0 - local_b8);
      }
      FUN_00412290(param_1,*(uint *)((int)param_1 + 0xa04),*(uint *)((int)param_1 + 0xa08),
                   *(int *)((int)param_1 + 0xa0c),*(int *)((int)param_1 + 0xa10));
      *(uint *)((int)param_1 + 0xa08) = local_94;
      *(uint *)((int)param_1 + 0xa04) = local_98 - 5U;
      FUN_00412290(param_1,local_98 - 5U,local_94,*(int *)((int)param_1 + 0xa0c),
                   *(int *)((int)param_1 + 0xa10));
      if ((*(int *)((int)param_1 + 0x9fc) == 2) &&
         (bVar1 = FUN_00416c00(DAT_004495a8), CONCAT31(extraout_var_00,bVar1) == 0)) {
        *(undefined4 *)((int)param_1 + 0xa00) = 0;
      }
      return;
    }
  } while( true );
}


// ==== FUN_00412100 @ 00412100 size=315

void __thiscall FUN_00412100(void *this,int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  switch(param_1) {
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x11:
    if (param_2 != 3) {
      FUN_00436950(*(int *)(*(int *)(DAT_0044958c + 0x44) + -0x14 + param_1 * 4) + 0x508);
      return;
    }
  default:
    FUN_00436950(&DAT_00448fa8);
switchD_0041215c_default:
    return;
  case 0x18:
  case 0x19:
  case 0x1a:
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
  case 0x1f:
  case 0x20:
  case 0x21:
  case 0x22:
  case 0x23:
    break;
  }
  switch(*(undefined4 *)((int)this + 0x34)) {
  case 0:
    iVar2 = param_1 + 0x42;
    break;
  case 1:
    iVar2 = param_1 + 0x4e;
    goto LAB_004121c1;
  case 2:
    iVar2 = param_1 + 0x5a;
    break;
  case 3:
    iVar2 = param_1 + 0x66;
    goto LAB_004121c1;
  case 4:
    iVar2 = param_1 + 0x72;
    break;
  case 5:
    iVar2 = param_1 + 0x7e;
    goto LAB_004121c1;
  case 6:
    iVar2 = param_1 + 0x8a;
    break;
  case 7:
    iVar2 = param_1 + 0x96;
LAB_004121c1:
    if (DAT_004495b4[4] <= iVar2) {
      uVar1 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,
                           iVar2);
      FUN_00436950(uVar1);
      return;
    }
    FUN_00436950(*(undefined4 *)(*DAT_004495b4 + iVar2 * 8));
    return;
  case 8:
    iVar2 = param_1 + 0xa2;
    break;
  default:
    goto switchD_0041215c_default;
  }
  if (DAT_004495b4[4] <= iVar2) {
    uVar1 = FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar2
                        );
    FUN_00436950(uVar1);
    return;
  }
  FUN_00436950(*(undefined4 *)(*DAT_004495b4 + iVar2 * 8));
  return;
}


// ==== FUN_00412290 @ 00412290 size=190

void __thiscall FUN_00412290(void *this,uint param_1,uint param_2,int param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 *puVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  
  uVar2 = ((int)param_1 < 0) - 1 & param_1;
  iVar1 = param_1 + param_3;
  if (0x280 < iVar1) {
    iVar1 = 0x280;
  }
  uVar5 = ((int)param_2 < 0) - 1 & param_2;
  iVar3 = param_2 + param_4;
  if (0x1e0 < iVar3) {
    iVar3 = 0x1e0;
  }
  if (((((int)uVar2 < 0x280) && (-1 < iVar1 + -1)) && ((int)uVar5 < 0x1e0)) && (-1 < iVar3 + -1)) {
    iVar1 = iVar1 + -1 >> 5;
    iVar7 = (int)uVar2 >> 5;
    iVar6 = (int)uVar5 >> 5;
    iVar3 = iVar3 + -1 >> 5;
    if (iVar7 <= iVar1) {
      param_1 = (iVar1 - iVar7) + 1;
      puVar4 = (undefined4 *)(iVar6 + iVar7 * 0xf + 0x8d0 + (int)this);
      do {
        if (iVar6 <= iVar3) {
          uVar5 = (iVar3 - iVar6) + 1;
          puVar8 = puVar4;
          for (uVar2 = uVar5 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
            *puVar8 = 0x1010101;
            puVar8 = puVar8 + 1;
          }
          for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
            *(undefined1 *)puVar8 = 1;
            puVar8 = (undefined4 *)((int)puVar8 + 1);
          }
        }
        puVar4 = (undefined4 *)((int)puVar4 + 0xf);
        param_1 = param_1 - 1;
      } while (param_1 != 0);
    }
  }
  return;
}


// ==== FUN_00412350 @ 00412350 size=197

byte __thiscall FUN_00412350(void *this,uint param_1,uint param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  byte bVar7;
  int iVar8;
  
  uVar3 = ((int)param_1 < 0) - 1 & param_1;
  iVar1 = param_1 + param_3;
  if (0x280 < iVar1) {
    iVar1 = 0x280;
  }
  uVar4 = ((int)param_2 < 0) - 1 & param_2;
  iVar2 = param_2 + param_4;
  if (0x1e0 < iVar2) {
    iVar2 = 0x1e0;
  }
  if (((((int)uVar3 < 0x280) && (-1 < iVar1 + -1)) && ((int)uVar4 < 0x1e0)) && (-1 < iVar2 + -1)) {
    bVar7 = 0;
    iVar5 = iVar1 + -1 >> 5;
    iVar8 = (int)uVar3 >> 5;
    iVar1 = (int)uVar4 >> 5;
    if (iVar8 <= iVar5) {
      iVar6 = (iVar5 - iVar8) + 1;
      iVar5 = iVar8 * 0xf + 0x8d0 + (int)this;
      iVar8 = iVar1;
      do {
        for (; iVar8 <= iVar2 + -1 >> 5; iVar8 = iVar8 + 1) {
          bVar7 = bVar7 | *(byte *)(iVar5 + iVar8);
        }
        iVar5 = iVar5 + 0xf;
        iVar6 = iVar6 + -1;
        iVar8 = iVar1;
      } while (iVar6 != 0);
    }
    return bVar7;
  }
  return 0;
}


// ==== FUN_00412420 @ 00412420 size=348

void __thiscall FUN_00412420(void *this,undefined4 param_1)

{
  int iVar1;
  
  switch(param_1) {
  case 0:
    *(undefined4 *)((int)this + 0xa00) = 1;
    FUN_004035b0(DAT_004495b0,0x13,100);
    return;
  case 1:
    DAT_004491dc._0_2_ = 1;
    DAT_0044921c = 1;
  case 0x12:
    *(undefined4 *)((int)this + 0xa00) = 0xff;
    DAT_004491e4 = 5;
    FUN_004035b0(DAT_004495b0,0x13,100);
  default:
    return;
  case 2:
    FUN_004381e5(&DAT_0044bb40,(byte *)s__s_MANUAL_004444d0);
    ShowWindow(DAT_004491bc,6);
    ShellExecuteA(DAT_004491bc,&DAT_004444c0,s_BBB_HTM_004444c8,(LPCSTR)0x0,&DAT_0044bb40,3);
    FUN_004035b0(DAT_004495b0,0x13,100);
    return;
  case 3:
    *(undefined4 *)((int)this + 0xa00) = 2;
    FUN_00416b60(DAT_004495a8);
    FUN_004035b0(DAT_004495b0,0x13,100);
    return;
  case 4:
    *(undefined4 *)((int)this + 0xa00) = 4;
    FUN_004035b0(DAT_004495b0,0x13,100);
    return;
  case 5:
  case 0x13:
    *(undefined4 *)((int)this + 0xa00) = 0;
    FUN_004035b0(DAT_004495b0,0x13,100);
    return;
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x11:
    DAT_004491dc._0_2_ = (short)param_1 + -5;
    iVar1 = *DAT_004495c0;
    FUN_00412290(this,(int)*(short *)(iVar1 + 0x40),(int)*(short *)(iVar1 + 0x42),
                 (int)*(short *)(iVar1 + 0x44),(int)*(short *)(iVar1 + 0x46));
    FUN_004035b0(DAT_004495b0,0x17,100);
    return;
  }
}


// ==== FUN_004125b0 @ 004125b0 size=40
// decompile failed
// ==== FUN_00412950 @ 00412950 size=253

void __thiscall FUN_00412950(void *this,int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  if (5 < param_1) {
    if (param_1 < 0x12) {
      DAT_004491dc._2_2_ = (short)param_1 + -5;
      iVar5 = *DAT_004495c0;
      FUN_00412290(this,(int)*(short *)(iVar5 + 0x40),(int)*(short *)(iVar5 + 0x42),
                   (int)*(short *)(iVar5 + 0x44),(int)*(short *)(iVar5 + 0x46));
      FUN_0042adf0(DAT_00449590,0x15,3,0);
      uVar1 = FUN_0042abc0(DAT_00449590,0x15,0x12);
      uVar2 = FUN_0042abc0(DAT_00449590,0x15,0x11);
      uVar3 = FUN_0042abc0(DAT_00449590,0x15,0x10);
      uVar4 = FUN_0042abc0(DAT_00449590,0x15,0xf);
      FUN_00412290(this,uVar4,uVar3,uVar2,uVar1);
      FUN_004035b0(DAT_004495b0,0x17,100);
    }
    else if (param_1 == 0x15) {
      iVar5 = 6;
      do {
        FUN_0042adf0(DAT_00449590,iVar5,4,1);
        iVar5 = iVar5 + 1;
      } while (iVar5 < 0x12);
      FUN_0042adf0(DAT_00449590,0x15,4,1);
      DAT_004491e4 = 6;
      FUN_004035b0(DAT_004495b0,0x13,100);
      return;
    }
  }
  return;
}


// ==== FUN_00412a50 @ 00412a50 size=344

void __thiscall FUN_00412a50(void *this,int param_1)

{
  int iVar1;
  longlong lVar2;
  
  if (5 < param_1) {
    if (param_1 < 0x12) {
      *(int *)((int)this + param_1 * 4 + 0x11c) = *(int *)((int)this + param_1 * 4 + 0x11c) + 1;
      *(undefined4 *)((int)this + 0x170) = 1;
      *(int *)((int)this + 0x164) = *(int *)((int)this + 0x164) + -1;
      lVar2 = FUN_0042b660(DAT_0044ba00);
      *(int *)((int)this + 0x120) = (int)lVar2;
      *(undefined4 *)((int)this + 0x128) = 10000000;
      *(int *)((int)this + 0x16c) = param_1 + -5;
      *(int *)((int)this + 0x124) = (int)((ulonglong)lVar2 >> 0x20);
      *(undefined4 *)((int)this + 300) = 0;
      *(undefined4 *)((int)this + 0x174) = 1;
      iVar1 = 6;
      do {
        FUN_0042adf0(DAT_00449590,iVar1,3,3);
        iVar1 = iVar1 + 1;
      } while (iVar1 < 0x12);
      iVar1 = *DAT_004495c0;
      FUN_00412290(this,(int)*(short *)(iVar1 + 0x118),(int)*(short *)(iVar1 + 0x11a),
                   (int)*(short *)(iVar1 + 0x11c),(int)*(short *)(iVar1 + 0x11e));
      iVar1 = *DAT_004495c0;
      FUN_00412290(this,(int)*(short *)(iVar1 + 0xf8),(int)*(short *)(iVar1 + 0xfa),
                   (int)*(short *)(iVar1 + 0x1a0),(int)*(short *)(iVar1 + 0x1a2));
      FUN_004035b0(DAT_004495b0,0x17,100);
    }
    else if (param_1 == 0x16) {
      iVar1 = 6;
      do {
        FUN_0042adf0(DAT_00449590,iVar1,4,1);
        iVar1 = iVar1 + 1;
      } while (iVar1 < 0x12);
      FUN_0042adf0(DAT_00449590,0x16,4,1);
      DAT_004491e4 = 6;
      FUN_004035b0(DAT_004495b0,0x13,100);
      return;
    }
  }
  return;
}


// ==== FUN_00412bb0 @ 00412bb0 size=220

void __thiscall FUN_00412bb0(void *this,int param_1)

{
  int iVar1;
  
  if (param_1 != 0x17) {
    return;
  }
  FUN_0042adf0(DAT_00449590,0x17,4,1);
  if (*(int *)((int)this + 0x188) == 2) {
    if ((&DAT_004491cc)[DAT_004491dc & 0xffff] != '\0') {
      DAT_004491e4 = 6;
      FUN_004035b0(DAT_004495b0,0x13,100);
      return;
    }
    *(undefined4 *)((int)this + 0x9fc) = 0xff;
    *(undefined4 *)((int)this + 0xa00) = 3;
    DAT_004491e4 = 4;
  }
  else {
    DAT_004491e4 = 4;
    *(undefined4 *)((int)this + 0x9fc) = 0xff;
    *(undefined4 *)((int)this + 0xa00) = 3;
    if (*(uint *)((int)this + *(int *)((int)this + 0x18c) * 4 + 0x19c) == (DAT_004491dc & 0xffff)) {
      iVar1 = 0x25;
      goto LAB_00412c2d;
    }
  }
  iVar1 = 0x26;
LAB_00412c2d:
  FUN_004035b0(DAT_004495b0,iVar1,100);
  FUN_004035b0(DAT_004495b0,0x13,100);
  return;
}


// ==== FUN_00412c90 @ 00412c90 size=239

void __fastcall FUN_00412c90(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x9fc) == 0) {
    iVar1 = 0;
    do {
      FUN_0042adf0(DAT_00449590,iVar1,4,1);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 5);
  }
  else if (*(int *)(param_1 + 0x9fc) == 1) {
    iVar1 = 6;
    do {
      FUN_0042adf0(DAT_00449590,iVar1,4,1);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x14);
  }
  if (*(int *)(param_1 + 0xa00) == 0) {
    iVar1 = 0;
    do {
      FUN_0042adf0(DAT_00449590,iVar1,4,0);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 5);
    iVar1 = FUN_00421720(DAT_004495c8);
    if (iVar1 != 0) {
      FUN_0042adf0(DAT_00449590,1,3,0);
      return;
    }
    FUN_0042adf0(DAT_00449590,1,3,3);
  }
  else if (*(int *)(param_1 + 0xa00) == 1) {
    iVar1 = 6;
    do {
      FUN_0042adf0(DAT_00449590,iVar1,4,0);
      FUN_0042adf0(DAT_00449590,iVar1,3,0);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x14);
    FUN_0042af80(DAT_00449590,(DAT_004491dc & 0xffff) + 5);
    return;
  }
  return;
}


// ==== FUN_00412d80 @ 00412d80 size=3074

void __fastcall FUN_00412d80(void *param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  uint uVar6;
  byte bVar7;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  undefined3 extraout_var_08;
  int iVar8;
  undefined3 extraout_var_09;
  undefined3 extraout_var_10;
  uint uVar9;
  int iVar10;
  char cVar11;
  undefined4 *puVar12;
  int iVar13;
  undefined4 *puVar14;
  uint uVar15;
  undefined4 uVar16;
  int local_58;
  uint local_50;
  uint local_4c;
  int local_48;
  int local_44;
  undefined1 local_40 [2];
  undefined1 auStack_3e [21];
  int aiStack_29 [4];
  int local_19;
  int local_15;
  uint local_11;
  uint local_d;
  
  FUN_0042d8c0(DAT_0044b9fc,DAT_004491c0);
  FUN_0042e430(DAT_0044b9fc,(byte *)s__GRAPH__0044443c);
  FUN_00416770(param_1,*(int *)(*DAT_004495c0 + *(int *)((int)param_1 + 0x9fc) * 4));
  FUN_004167d0(param_1);
  switch(*(undefined4 *)((int)param_1 + 0x9fc)) {
  case 0:
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x18),(int)*(short *)(iVar8 + 0x1a),
                         (int)*(short *)(iVar8 + 0x1c),(int)*(short *)(iVar8 + 0x1e));
    if (CONCAT31(extraout_var,bVar7) != 0) {
      if (*(int *)(DAT_004495b4 + 0x10) < 1) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_8>_s_0044428c);
      iVar8 = *DAT_004495c0;
      sVar1 = *(short *)(*DAT_004495c0 + 0x1c);
      sVar2 = *(short *)(*DAT_004495c0 + 0x18);
      iVar10 = FUN_0042d140(DAT_00448fb0,5,3);
      FUN_0042bb30(DAT_00448fb0,5,&DAT_0044bd44,(int)sVar1 / 2 + (int)sVar2,
                   (*(short *)(iVar8 + 0x1e) - iVar10) / 2 + (int)*(short *)(iVar8 + 0x1a),
                   (int)*(short *)(iVar8 + 0x1c),0x84,0);
    }
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x70),(int)*(short *)(iVar8 + 0x72),
                         (int)*(short *)(iVar8 + 0x74),(int)*(short *)(iVar8 + 0x76));
    if (CONCAT31(extraout_var_00,bVar7) != 0) {
      if (*(int *)(DAT_004495b4 + 0x10) < 0x11) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x10);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_4>_s_00444354);
      iVar8 = *DAT_004495c0;
      FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,
                   (int)*(short *)(iVar8 + 0x70) + (int)*(short *)(iVar8 + 0x74) / 2,
                   (int)*(short *)(iVar8 + 0x72),(int)*(short *)(iVar8 + 0x74),0x84,0);
    }
    break;
  case 1:
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x28),(int)*(short *)(iVar8 + 0x2a),
                         (int)*(short *)(iVar8 + 0x2c),(int)*(short *)(iVar8 + 0x2e));
    if (CONCAT31(extraout_var_01,bVar7) != 0) {
      if (*(int *)(DAT_004495b4 + 0x10) < 3) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,2);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_8>_s_0044428c);
      iVar8 = *DAT_004495c0;
      sVar1 = *(short *)(*DAT_004495c0 + 0x2c);
      sVar2 = *(short *)(*DAT_004495c0 + 0x28);
      iVar10 = FUN_0042d140(DAT_00448fb0,5,3);
      FUN_0042bb30(DAT_00448fb0,5,&DAT_0044bd44,(int)sVar1 / 2 + (int)sVar2,
                   (*(short *)(iVar8 + 0x2e) - iVar10) / 2 + (int)*(short *)(iVar8 + 0x2a),
                   (int)*(short *)(iVar8 + 0x2c),0x84,0);
    }
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x30),(int)*(short *)(iVar8 + 0x32),
                         (int)*(short *)(iVar8 + 0x1a0),(int)*(short *)(iVar8 + 0x1a2));
    if (CONCAT31(extraout_var_02,bVar7) != 0) {
      iVar8 = *DAT_004495c0;
      sVar1 = *(short *)(iVar8 + 0x34);
      sVar2 = *(short *)(iVar8 + 0x30);
      iVar10 = FUN_0042d140(DAT_00448fb0,4,3);
      sVar3 = *(short *)(iVar8 + 0x36);
      sVar4 = *(short *)(iVar8 + 0x32);
      if (*(int *)(DAT_004495b4 + 0x10) < 4) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,3);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_2>_s_00444364);
      FUN_0042bb30(DAT_00448fb0,4,&DAT_0044bd44,(int)sVar1 / 2 + (int)sVar2,
                   (sVar3 - iVar10) / 2 + (int)sVar4,(int)*(short *)(*DAT_004495c0 + 0x34),0x84,0);
    }
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x40),(int)*(short *)(iVar8 + 0x42),
                         (int)*(short *)(iVar8 + 0x44),(int)*(short *)(iVar8 + 0x46));
    if (CONCAT31(extraout_var_03,bVar7) != 0) {
      iVar8 = *(int *)(*(int *)(DAT_0044958c + 0x44) + (DAT_004491dc & 0xffff) * 4);
      iVar10 = (int)*(short *)(*DAT_004495c0 + 0x48);
      uVar9 = (uint)*(short *)(*DAT_004495c0 + 0x4a);
      if (*(int *)(DAT_004495b4 + 0x10) < 5) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,4);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_3>_s_0044435c);
      FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,iVar10,uVar9,(int)*(short *)(*DAT_004495c0 + 0x44),
                   0x24,0);
      uVar9 = uVar9 + *(int *)(*DAT_004495c0 + 0x4c);
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_2>_s_00444364);
      FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,iVar10,uVar9,(int)*(short *)(*DAT_004495c0 + 0x44),
                   0x24,0);
      uVar9 = uVar9 + 2 + *(int *)(*DAT_004495c0 + 0x4c);
      if (*(int *)(DAT_004495b4 + 0x10) < 6) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,5);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_3>_s_0044435c);
      FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,iVar10,uVar9,(int)*(short *)(*DAT_004495c0 + 0x44),
                   0x24,0);
      uVar9 = uVar9 + *(int *)(*DAT_004495c0 + 0x4c);
      if (*(int *)(DAT_004495b4 + 0x10) < 7) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,6);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_2>_d__s_004444dc);
      FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,iVar10,uVar9,(int)*(short *)(*DAT_004495c0 + 0x44),
                   0x24,0);
      uVar9 = uVar9 + 2 + *(int *)(*DAT_004495c0 + 0x4c);
      if (*(int *)(DAT_004495b4 + 0x10) < 8) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,7);
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_3>_s_0044435c);
      FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,iVar10,uVar9,(int)*(short *)(*DAT_004495c0 + 0x44),
                   0x24,0);
      iVar13 = *(int *)(*DAT_004495c0 + 0x4c);
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_2>_s_00444364);
      FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,iVar10,iVar13 + uVar9,
                   (int)*(short *)(*DAT_004495c0 + 0x44),0x24,0);
      sVar1 = *(short *)(*DAT_004495c0 + 0x50);
      uVar9 = (uint)*(short *)(*DAT_004495c0 + 0x52);
      iVar10 = 8;
      do {
        if (*(int *)(DAT_004495b4 + 0x10) <= iVar10) {
          FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar10)
          ;
        }
        FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_2>_s_00444364);
        FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bd44,(int)sVar1,uVar9,
                     (int)*(short *)(*DAT_004495c0 + 0x44),0x44,0);
        iVar5 = *DAT_004495c0;
        uVar9 = uVar9 + *(int *)(iVar5 + 0x54);
        iVar13 = iVar10 + -7;
        iVar10 = iVar10 + 1;
      } while (iVar13 < 8);
      sVar1 = *(short *)(iVar5 + 0x5a);
      iVar13 = (int)*(short *)(iVar5 + 0x58);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x549) - 1) + *(int *)(iVar5 + 0x14),iVar13,
                   (int)sVar1,0x20);
      iVar10 = (int)sVar1 + *(int *)(*DAT_004495c0 + 0x5c);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x54a) - 1) + *(int *)(*DAT_004495c0 + 0x14),
                   iVar13,iVar10,0x20);
      iVar10 = iVar10 + *(int *)(*DAT_004495c0 + 0x5c);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x54b) - 1) + *(int *)(*DAT_004495c0 + 0x14),
                   iVar13,iVar10,0x20);
      iVar10 = iVar10 + *(int *)(*DAT_004495c0 + 0x5c);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x54c) - 1) + *(int *)(*DAT_004495c0 + 0x14),
                   iVar13,iVar10,0x20);
      iVar10 = iVar10 + *(int *)(*DAT_004495c0 + 0x5c);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x54d) - 1) + *(int *)(*DAT_004495c0 + 0x14),
                   iVar13,iVar10,0x20);
      iVar10 = iVar10 + *(int *)(*DAT_004495c0 + 0x5c);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x54e) - 1) + *(int *)(*DAT_004495c0 + 0x14),
                   iVar13,iVar10,0x20);
      iVar10 = iVar10 + *(int *)(*DAT_004495c0 + 0x5c);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x54f) - 1) + *(int *)(*DAT_004495c0 + 0x14),
                   iVar13,iVar10,0x20);
      FUN_0042f020(DAT_0044b9fc,(*(byte *)(iVar8 + 0x550) - 1) + *(int *)(*DAT_004495c0 + 0x14),
                   iVar13,*(int *)(*DAT_004495c0 + 0x5c) + iVar10,0x20);
    }
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x38),(int)*(short *)(iVar8 + 0x3a),
                         (int)*(short *)(iVar8 + 0x3c),(int)*(short *)(iVar8 + 0x3e));
    if (CONCAT31(extraout_var_04,bVar7) != 0) {
      FUN_0042f020(DAT_0044b9fc,
                   *(int *)(*(int *)(*(int *)(DAT_0044958c + 0x44) + (DAT_004491dc & 0xffff) * 4) +
                           0x544),(int)*(short *)(*DAT_004495c0 + 0x38),
                   (int)*(short *)(*DAT_004495c0 + 0x3a),0);
    }
    local_58 = 4;
    iVar8 = 0x17a;
    do {
      puVar12 = (undefined4 *)(*(int *)(DAT_00449590 + 0x220c) + iVar8);
      puVar14 = (undefined4 *)local_40;
      for (iVar10 = 0xf; iVar10 != 0; iVar10 = iVar10 + -1) {
        *puVar14 = *puVar12;
        puVar12 = puVar12 + 1;
        puVar14 = puVar14 + 1;
      }
      *(undefined2 *)puVar14 = *(undefined2 *)puVar12;
      uVar9 = stack0xffffffc1;
      *(undefined1 *)((int)puVar14 + 2) = *(undefined1 *)((int)puVar12 + 2);
      uVar6 = local_d;
      uVar15 = local_11;
      if (((char)(stack0xffffffc1 >> 8) == '\0') &&
         (bVar7 = FUN_00412350(param_1,local_11,local_d,local_19,local_15),
         CONCAT31(extraout_var_05,bVar7) != 0)) {
        FUN_0042f020(DAT_0044b9fc,
                     *(int *)(*(int *)(*(int *)(DAT_0044958c + 0x44) + local_58) + 0x53c),uVar15,
                     uVar6,0x20);
        cVar11 = (char)uVar9;
        if ((cVar11 == '\x01') || (cVar11 == '\x02')) {
          FUN_0042f020(DAT_0044b9fc,aiStack_29[uVar9 & 0xff],uVar15,uVar6,0x20);
        }
      }
      iVar8 = iVar8 + 0x3f;
      local_58 = local_58 + 4;
    } while (iVar8 < 0x46e);
    break;
  case 2:
    FUN_004139a0(param_1);
    break;
  case 3:
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x1b8),(int)*(short *)(iVar8 + 0x1ba),
                         (int)*(short *)(iVar8 + 0x1bc),(int)*(short *)(iVar8 + 0x1be));
    if (CONCAT31(extraout_var_06,bVar7) != 0) {
      if (*(int *)((int)param_1 + 0x188) == 2) {
        if (*(int *)(DAT_004495b4 + 0x10) < 0xe0) {
          uVar16 = 0xdf;
          goto LAB_00413790;
        }
      }
      else if (*(uint *)((int)param_1 + *(int *)((int)param_1 + 0x18c) * 4 + 0x19c) ==
               (DAT_004491dc & 0xffff)) {
        if (*(int *)(DAT_004495b4 + 0x10) < 0xdd) {
          uVar16 = 0xdc;
          goto LAB_00413790;
        }
      }
      else if (*(uint *)((int)param_1 + *(int *)((int)param_1 + 400) * 4 + 0x19c) ==
               (DAT_004491dc & 0xffff)) {
        if (*(int *)(DAT_004495b4 + 0x10) < 0xde) {
          uVar16 = 0xdd;
LAB_00413790:
          FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,uVar16)
          ;
        }
      }
      else if (*(int *)(DAT_004495b4 + 0x10) < 0xdf) {
        uVar16 = 0xde;
        goto LAB_00413790;
      }
      FUN_004381e5(&DAT_0044bd44,(byte *)s_<C_9>_s_004442f8);
      iVar8 = *DAT_004495c0;
      FUN_0042bb30(DAT_00448fb0,5,&DAT_0044bd44,
                   (int)*(short *)(iVar8 + 0x1b8) + (int)*(short *)(iVar8 + 0x1bc) / 2,
                   (int)*(short *)(iVar8 + 0x1ba),(int)*(short *)(iVar8 + 0x1bc),0x84,0);
    }
    uVar9 = DAT_004491dc & 0xffff;
    if ((*(uint *)((int)param_1 + *(int *)((int)param_1 + 0x18c) * 4 + 0x19c) == uVar9) &&
       (*(int *)((int)param_1 + 0x188) == 3)) {
      iVar10 = *DAT_004495c0;
      iVar8 = *(int *)(iVar10 + 0x10) + -4 + uVar9 * 4;
    }
    else {
      iVar10 = *DAT_004495c0;
      iVar8 = *(int *)(iVar10 + 0x10) + -2 + uVar9 * 4;
    }
    uVar9 = (uint)*(short *)(iVar10 + 0x62);
    uVar15 = (uint)*(short *)(iVar10 + 0x60);
    bVar7 = FUN_00412350(param_1,uVar15,uVar9,(int)*(short *)(iVar10 + 100),
                         (int)*(short *)(iVar10 + 0x66));
    if (CONCAT31(extraout_var_07,bVar7) != 0) {
      FUN_0042f260(DAT_0044b9fc,iVar8,uVar15,uVar9,0,
                   *(int *)(*(int *)((int)DAT_0044b9fc +
                                    *(int *)((int)DAT_0044b9fc + 0x15c50) * 0x144 + 0x1480c) + 4 +
                           iVar8 * 0x14),0);
    }
    iVar10 = (int)*(short *)(*DAT_004495c0 + 100);
    uVar15 = uVar15 + iVar10;
    bVar7 = FUN_00412350(param_1,uVar15,uVar9,iVar10,(int)*(short *)(*DAT_004495c0 + 0x66));
    if (CONCAT31(extraout_var_08,bVar7) != 0) {
      FUN_0042f260(DAT_0044b9fc,iVar8 + 1,uVar15,uVar9,0,
                   *(int *)(*(int *)((int)DAT_0044b9fc +
                                    *(int *)((int)DAT_0044b9fc + 0x15c50) * 0x144 + 0x1480c) + 0x18
                           + iVar8 * 0x14),0);
    }
  }
  iVar8 = FUN_00436cd0(DAT_00449588,&local_50);
  if ((iVar8 != 0) &&
     (bVar7 = FUN_00412350(param_1,local_50,local_4c,local_48 - local_50,local_44 - local_4c),
     CONCAT31(extraout_var_09,bVar7) != 0)) {
    FUN_00436b50(DAT_00449588,0,0xffff,0x80);
  }
  bVar7 = FUN_00412350(param_1,*(uint *)((int)param_1 + 0xa04),*(uint *)((int)param_1 + 0xa08),
                       *(int *)((int)param_1 + 0xa0c),*(int *)((int)param_1 + 0xa10));
  if (CONCAT31(extraout_var_10,bVar7) != 0) {
    FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x68),*(int *)((int)param_1 + 0xa04),
                 *(int *)((int)param_1 + 0xa08),0x21);
  }
  return;
}


// ==== FUN_004139a0 @ 004139a0 size=362

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_004139a0(void *param_1)

{
  int *piVar1;
  void *pvVar2;
  byte bVar3;
  uint uVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  int iVar5;
  
  FUN_00416dd0(DAT_004495a8);
  pvVar2 = DAT_0044b9fc;
  uVar4 = 0;
  if (*(short *)((int)DAT_0044b9fc + 0x15e6a) != 0) {
    piVar1 = (int *)((int)DAT_0044b9fc + 0x15c54);
    *(undefined2 *)((int)DAT_0044b9fc + 0x15e6a) = 0;
    if (*piVar1 != 0) {
      uVar4 = 0 << ((byte)*(undefined4 *)((int)pvVar2 + 0x15c60) & 0x1f) |
              0 << ((byte)*(undefined4 *)((int)pvVar2 + 0x15c5c) & 0x1f) |
              0 << ((byte)*(undefined4 *)((int)pvVar2 + 0x15c58) & 0x1f);
    }
    _DAT_0044eab4 = uVar4 & 0xffff;
    _DAT_0044ea70 = _DAT_0044eab4 >> 3 & DAT_0044fac0;
    _DAT_0044ea74 = _DAT_0044eab4 >> 2 & DAT_0044fab8;
    _DAT_0044ea78 = _DAT_0044ea74 + _DAT_0044ea70;
    _DAT_0044ea80 = _DAT_0044eab4 >> 1 & DAT_0044fabc;
    _DAT_0044ea84 = _DAT_0044ea80 + _DAT_0044ea70;
    _DAT_0044ea8c = _DAT_0044eab4 - _DAT_0044ea74;
    _DAT_0044eab0 = _DAT_0044eab4 - _DAT_0044ea70;
  }
  iVar5 = 0;
  do {
    uVar4 = iVar5 << 5;
    bVar3 = FUN_00412350(param_1,uVar4,0,(int)*(short *)(*DAT_004495c0 + 0x1e4),
                         (int)*(short *)(*DAT_004495c0 + 0x1e6));
    if (CONCAT31(extraout_var,bVar3) != 0) {
      FUN_0042f260(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x1e0) + 1,uVar4,0,0x10,0,0);
    }
    bVar3 = FUN_00412350(param_1,uVar4,0x1c0,(int)*(short *)(*DAT_004495c0 + 0x1e4),
                         (int)*(short *)(*DAT_004495c0 + 0x1e6));
    if (CONCAT31(extraout_var_00,bVar3) != 0) {
      FUN_0042f260(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x1e0),uVar4,0x1c0,0x10,0,0);
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0x14);
  return;
}


// ==== FUN_00413b10 @ 00413b10 size=3857

void __fastcall FUN_00413b10(void *param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  byte bVar5;
  undefined3 extraout_var;
  int iVar6;
  undefined3 extraout_var_00;
  int iVar7;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  undefined3 extraout_var_08;
  undefined3 extraout_var_09;
  undefined3 extraout_var_10;
  undefined3 extraout_var_11;
  undefined3 extraout_var_12;
  undefined3 extraout_var_13;
  undefined3 extraout_var_14;
  undefined3 extraout_var_15;
  uint uVar8;
  int iVar9;
  uint uVar10;
  undefined4 *puVar11;
  uint uVar12;
  uint uVar13;
  undefined4 *puVar14;
  uint uVar15;
  uint uVar16;
  undefined4 uVar17;
  int local_68;
  int *local_5c;
  int *local_58;
  uint local_50;
  uint local_4c;
  int local_48;
  int local_44;
  undefined1 local_40 [2];
  undefined1 auStack_3e [21];
  int aiStack_29 [4];
  int local_19;
  int local_15;
  uint local_11;
  uint local_d;
  
  FUN_0042d8c0(DAT_0044b9fc,DAT_004491c0);
  FUN_0042e430(DAT_0044b9fc,(byte *)s__GRAPH__0044443c);
  FUN_00416770(param_1,*(int *)(*DAT_004495c0 + 0x78));
  FUN_004167d0(param_1);
  iVar7 = *DAT_004495c0;
  bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x14c),(int)*(short *)(iVar7 + 0x14e),
                       (int)*(short *)(iVar7 + 0x150),(int)*(short *)(iVar7 + 0x152));
  if (CONCAT31(extraout_var,bVar5) != 0) {
    if (*(int *)(DAT_004495b4 + 0x10) < 0x1f) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x1e);
    }
    FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_8>_s_0044428c);
    iVar7 = *DAT_004495c0;
    sVar1 = *(short *)(iVar7 + 0x150);
    sVar2 = *(short *)(iVar7 + 0x14c);
    iVar6 = FUN_0042d140(DAT_00448fb0,5,3);
    FUN_0042bb30(DAT_00448fb0,5,&DAT_0044baa4,(int)sVar1 / 2 + (int)sVar2,
                 (*(short *)(iVar7 + 0x152) - iVar6) / 2 + (int)*(short *)(iVar7 + 0x14e),
                 (int)*(short *)(iVar7 + 0x150),0x84,0);
  }
  if (*(int *)((int)param_1 + 0x28) == 0) {
    iVar7 = *DAT_004495c0;
    bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x154),(int)*(short *)(iVar7 + 0x156),
                         (int)*(short *)(iVar7 + 0x1a0),(int)*(short *)(iVar7 + 0x1a2));
    if (CONCAT31(extraout_var_00,bVar5) != 0) {
      iVar7 = *DAT_004495c0;
      iVar9 = (int)*(short *)(iVar7 + 0x158) / 2 + (int)*(short *)(iVar7 + 0x154);
      iVar6 = FUN_0042d140(DAT_00448fb0,4,3);
      uVar12 = (*(short *)(iVar7 + 0x15a) - iVar6) / 2 + (int)*(short *)(iVar7 + 0x156);
      iVar7 = *(int *)((int)param_1 + 0x34) + 0x50;
      if (*(int *)(DAT_004495b4 + 0x10) <= iVar7) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar7);
      }
      FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_2>_s_00444364);
      sVar1 = *(short *)(*DAT_004495c0 + 0x158);
LAB_00413e0a:
      FUN_0042bb30(DAT_00448fb0,4,&DAT_0044baa4,iVar9,uVar12,(int)sVar1,0x84,0);
    }
  }
  else if (*(int *)((int)param_1 + 0x2c) == 0) {
    iVar7 = *DAT_004495c0;
    bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x15c),(int)*(short *)(iVar7 + 0x15e),
                         (int)*(short *)(iVar7 + 0x1a0),(int)*(short *)(iVar7 + 0x1a2));
    if (CONCAT31(extraout_var_01,bVar5) != 0) {
      iVar7 = *DAT_004495c0;
      iVar9 = (int)*(short *)(iVar7 + 0x160) / 2 + (int)*(short *)(iVar7 + 0x15c);
      iVar6 = FUN_0042d140(DAT_00448fb0,4,3);
      uVar12 = (*(short *)(iVar7 + 0x162) - iVar6) / 2 + (int)*(short *)(iVar7 + 0x15e);
      if (*(int *)(DAT_004495b4 + 0x10) < 0x23) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x22);
      }
      FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_2>_s_00444364);
      sVar1 = *(short *)(*DAT_004495c0 + 0x160);
      goto LAB_00413e0a;
    }
  }
  if ((*(int *)((int)param_1 + 0x28) == 0) || (*(int *)((int)param_1 + 0x2c) == 0)) {
LAB_00413f2c:
    if (*(int *)((int)param_1 + 0x1c) == 0) goto LAB_004143cf;
  }
  else if (*(int *)((int)param_1 + 0x1c) == 0) {
    iVar7 = *DAT_004495c0;
    bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x164),(int)*(short *)(iVar7 + 0x166),
                         (int)*(short *)(iVar7 + 0x1a0),(int)*(short *)(iVar7 + 0x1a2));
    if (CONCAT31(extraout_var_02,bVar5) != 0) {
      iVar7 = *DAT_004495c0;
      sVar1 = *(short *)(*DAT_004495c0 + 0x168);
      sVar2 = *(short *)(*DAT_004495c0 + 0x164);
      iVar6 = FUN_0042d140(DAT_00448fb0,4,3);
      sVar3 = *(short *)(iVar7 + 0x16a);
      sVar4 = *(short *)(iVar7 + 0x166);
      if (*(int *)(DAT_004495b4 + 0x10) < 0x21) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x20);
      }
      FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_2>_s_00444364);
      FUN_0042bb30(DAT_00448fb0,4,&DAT_0044baa4,(int)sVar1 / 2 + (int)sVar2,
                   (sVar3 - iVar6) / 2 + (int)sVar4,(int)*(short *)(*DAT_004495c0 + 0x168),0x84,0);
    }
    goto LAB_00413f2c;
  }
  iVar7 = *DAT_004495c0;
  bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x15c),(int)*(short *)(iVar7 + 0x15e),
                       (int)*(short *)(iVar7 + 0x1a0),(int)*(short *)(iVar7 + 0x1a2));
  if (CONCAT31(extraout_var_03,bVar5) != 0) {
    iVar7 = *DAT_004495c0;
    sVar1 = *(short *)(iVar7 + 0x160);
    sVar2 = *(short *)(iVar7 + 0x15c);
    iVar6 = FUN_0042d140(DAT_00448fb0,4,3);
    sVar3 = *(short *)(iVar7 + 0x162);
    sVar4 = *(short *)(iVar7 + 0x15e);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x22) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x21);
    }
    FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_2>_s_00444364);
    FUN_0042bb30(DAT_00448fb0,4,&DAT_0044baa4,(int)sVar1 / 2 + (int)sVar2,
                 (sVar3 - iVar6) / 2 + (int)sVar4,(int)*(short *)(*DAT_004495c0 + 0x160),0x84,0);
  }
  iVar7 = *DAT_004495c0;
  bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x174),(int)*(short *)(iVar7 + 0x176),
                       (int)*(short *)(iVar7 + 0x178),(int)*(short *)(iVar7 + 0x17a));
  if (CONCAT31(extraout_var_04,bVar5) != 0) {
    iVar7 = *DAT_004495c0;
    FUN_00414a50((int)*(short *)(iVar7 + 0x174),(int)*(short *)(iVar7 + 0x176),
                 (int)*(short *)(iVar7 + 0x178) + (int)*(short *)(iVar7 + 0x174),
                 (int)*(short *)(iVar7 + 0x17a) + (int)*(short *)(iVar7 + 0x176),0x9ddc,1,0x4231);
  }
  iVar7 = *DAT_004495c0;
  bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x174),(int)*(short *)(iVar7 + 0x176),
                       (int)*(short *)(iVar7 + 0x178),(int)*(short *)(iVar7 + 0x17a));
  if (CONCAT31(extraout_var_05,bVar5) == 0) goto LAB_004143cf;
  switch(*(undefined4 *)((int)param_1 + 0x34)) {
  case 0:
    iVar7 = *(int *)((int)param_1 + 0x18) + 0x5a;
    if (*(int *)(DAT_004495b4 + 0x10) <= iVar7) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar7);
    }
    if (*(int *)(DAT_004495b4 + 0x10) < 199) {
      uVar17 = 0xc6;
LAB_00414133:
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,uVar17);
    }
    goto LAB_004141fe;
  case 1:
    iVar7 = *(int *)((int)param_1 + 0x18) + 0x66;
    if (*(int *)(DAT_004495b4 + 0x10) <= iVar7) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar7);
    }
    if (*(int *)(DAT_004495b4 + 0x10) < 200) {
      uVar17 = 199;
      goto LAB_00414133;
    }
    goto LAB_004141fe;
  case 2:
    iVar7 = *(int *)((int)param_1 + 0x18) + 0x72;
    if (*(int *)(DAT_004495b4 + 0x10) <= iVar7) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar7);
    }
    if (*(int *)(DAT_004495b4 + 0x10) < 0xc9) {
      uVar17 = 200;
      goto LAB_00414133;
    }
LAB_004141fe:
    FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_6>_s__s_s_004444f4);
    goto switchD_004140e7_default;
  case 3:
    iVar7 = *(int *)((int)param_1 + 0x18) + 0xc9;
    if (*(int *)(DAT_004495b4 + 0x10) <= iVar7) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar7);
    }
    if (*(int *)(DAT_004495b4 + 0x10) < 0xca) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0xc9);
    }
    FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_6>_s__s_004444e8);
    goto switchD_004140e7_default;
  case 4:
    iVar7 = *(int *)((int)param_1 + 0x100) + 0xd6;
    if (*(int *)(DAT_004495b4 + 0x10) <= iVar7) {
LAB_00414310:
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,iVar7);
    }
    break;
  case 5:
    if (*(int *)(DAT_004495b4 + 0x10) < 0xd9) {
      iVar7 = 0xd8;
      goto LAB_00414310;
    }
    break;
  case 6:
    if (*(int *)(DAT_004495b4 + 0x10) < 0xda) {
      iVar7 = 0xd9;
      goto LAB_00414310;
    }
    break;
  case 7:
    if (*(int *)(DAT_004495b4 + 0x10) < 0xdb) {
      iVar7 = 0xda;
      goto LAB_00414310;
    }
    break;
  case 8:
    if (*(int *)(DAT_004495b4 + 0x10) < 0xdc) {
      iVar7 = 0xdb;
      goto LAB_00414310;
    }
    break;
  default:
    goto switchD_004140e7_default;
  }
  FUN_004381e5(&DAT_0044baa4,(byte *)s_<C_6>_s_00444234);
switchD_004140e7_default:
  iVar7 = *DAT_004495c0;
  sVar1 = *(short *)(iVar7 + 0x178);
  sVar2 = *(short *)(iVar7 + 0x174);
  iVar6 = FUN_0042d140(DAT_00448fb0,4,3);
  FUN_0042bb30(DAT_00448fb0,4,&DAT_0044baa4,(int)sVar1 / 2 + (int)sVar2,
               ((int)*(short *)(iVar7 + 0x17a) + iVar6 * -3) / 2 + (int)*(short *)(iVar7 + 0x176),
               (int)*(short *)(iVar7 + 0x178),0x84,0);
LAB_004143cf:
  iVar7 = *DAT_004495c0;
  bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x16c),(int)*(short *)(iVar7 + 0x16e),
                       (int)*(short *)(iVar7 + 0x170),(int)*(short *)(iVar7 + 0x172));
  if (CONCAT31(extraout_var_06,bVar5) != 0) {
    iVar7 = *DAT_004495c0;
    FUN_00414a50((int)*(short *)(iVar7 + 0x16c),(int)*(short *)(iVar7 + 0x16e),
                 (int)*(short *)(iVar7 + 0x170) + (int)*(short *)(iVar7 + 0x16c),
                 (int)*(short *)(iVar7 + 0x172) + (int)*(short *)(iVar7 + 0x16e),0xf81f,1,0x4231);
  }
  iVar7 = *DAT_004495c0;
  bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x17c),(int)*(short *)(iVar7 + 0x17e),
                       (int)*(short *)(iVar7 + 0x184),(int)*(short *)(iVar7 + 0x186));
  if (CONCAT31(extraout_var_07,bVar5) != 0) {
    iVar7 = *DAT_004495c0;
    FUN_00414a50((int)*(short *)(iVar7 + 0x17c),(int)*(short *)(iVar7 + 0x17e),
                 (int)*(short *)(iVar7 + 0x184) + (int)*(short *)(iVar7 + 0x17c),
                 (int)*(short *)(iVar7 + 0x186) + (int)*(short *)(iVar7 + 0x17e),0xf81f,1,0x4231);
  }
  iVar7 = *DAT_004495c0;
  bVar5 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x180),(int)*(short *)(iVar7 + 0x182),
                       (int)*(short *)(iVar7 + 0x184),(int)*(short *)(iVar7 + 0x186));
  if (CONCAT31(extraout_var_08,bVar5) != 0) {
    iVar7 = *DAT_004495c0;
    FUN_00414a50((int)*(short *)(iVar7 + 0x180),(int)*(short *)(iVar7 + 0x182),
                 (int)*(short *)(iVar7 + 0x184) + (int)*(short *)(iVar7 + 0x180),
                 (int)*(short *)(iVar7 + 0x186) + (int)*(short *)(iVar7 + 0x182),0xf81f,1,0x4231);
  }
  iVar6 = 1;
  iVar7 = *DAT_004495c0;
  uVar12 = (uint)*(short *)(iVar7 + 0x192);
  uVar8 = (uint)*(short *)(iVar7 + 0x18a);
  uVar10 = (uint)*(short *)(iVar7 + 0x188);
  uVar13 = (uint)*(short *)(iVar7 + 400);
  local_5c = (int *)((int)param_1 + 0x9c);
  do {
    iVar9 = *(int *)(*(int *)(DAT_0044958c + 0x44) + (-0x98 - (int)param_1) + (int)local_5c);
    local_68 = *(int *)(iVar7 + 0xa4);
    if ((*(int *)((int)param_1 + 0x28) != 0) && (*(int *)((int)param_1 + 0x24) != 0)) {
      if ((*(int *)((int)param_1 + 0x10) == iVar6) && (*(int *)((int)param_1 + 0x30) == 0)) {
        local_68 = local_68 + 1;
      }
      if ((*(int *)((int)param_1 + 0x1c) == iVar6) && (*(int *)((int)param_1 + 0x30) != 0)) {
        local_68 = local_68 + 1;
      }
    }
    bVar5 = FUN_00412350(param_1,uVar10,uVar8,(int)*(short *)(iVar7 + 0x198),
                         (int)*(short *)(iVar7 + 0x19a));
    if (CONCAT31(extraout_var_09,bVar5) != 0) {
      FUN_0042f020(DAT_0044b9fc,*(int *)(iVar9 + 0x538),uVar10,uVar8,0x20);
      FUN_0042f020(DAT_0044b9fc,local_68,uVar10,uVar8,0x20);
      if ((&DAT_004491cc)[iVar6] == '\0') {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0xd0),uVar10,uVar8,0x20);
      }
    }
    bVar5 = FUN_00412350(param_1,uVar13,uVar12,(int)*(short *)(*DAT_004495c0 + 0x198),
                         (int)*(short *)(*DAT_004495c0 + 0x19a));
    if (CONCAT31(extraout_var_10,bVar5) != 0) {
      bVar5 = 0x20;
      if (*local_5c == -1) {
        local_68 = *(int *)(*DAT_004495c0 + 0xa8);
      }
      else {
        uVar15 = uVar13;
        uVar16 = uVar12;
        iVar7 = FUN_00414b60(*(undefined4 *)((int)param_1 + 0x34),*local_5c);
        FUN_0042f020(DAT_0044b9fc,iVar7,uVar15,uVar16,bVar5);
      }
      FUN_0042f020(DAT_0044b9fc,local_68,uVar13,uVar12,0x20);
    }
    iVar7 = *DAT_004495c0;
    uVar10 = uVar10 + *(int *)(iVar7 + 0x19c);
    uVar13 = uVar13 + *(int *)(iVar7 + 0x19c);
    iVar6 = iVar6 + 1;
    local_5c = local_5c + 1;
  } while (iVar6 < 7);
  uVar12 = (uint)*(short *)(iVar7 + 0x18e);
  uVar8 = (uint)*(short *)(iVar7 + 0x196);
  uVar10 = (uint)*(short *)(iVar7 + 0x18c);
  uVar13 = (uint)*(short *)(iVar7 + 0x194);
  local_5c = (int *)((int)param_1 + 0xb4);
  iVar6 = 7;
  do {
    iVar9 = *(int *)((int)local_5c + (-0x98 - (int)param_1) + *(int *)(DAT_0044958c + 0x44));
    local_68 = *(int *)(iVar7 + 0xa4);
    if ((*(int *)((int)param_1 + 0x28) != 0) && (*(int *)((int)param_1 + 0x24) != 0)) {
      if ((*(int *)((int)param_1 + 0x10) == iVar6) && (*(int *)((int)param_1 + 0x30) == 0)) {
        local_68 = local_68 + 1;
      }
      if ((*(int *)((int)param_1 + 0x1c) == iVar6) && (*(int *)((int)param_1 + 0x30) != 0)) {
        local_68 = local_68 + 1;
      }
    }
    bVar5 = FUN_00412350(param_1,uVar10,uVar12,(int)*(short *)(iVar7 + 0x198),
                         (int)*(short *)(iVar7 + 0x19a));
    if (CONCAT31(extraout_var_11,bVar5) != 0) {
      FUN_0042f020(DAT_0044b9fc,*(int *)(iVar9 + 0x538),uVar10,uVar12,0x20);
      FUN_0042f020(DAT_0044b9fc,local_68,uVar10,uVar12,0x20);
      if ((&DAT_004491cc)[iVar6] == '\0') {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0xd0),uVar10,uVar12,0x20);
      }
    }
    bVar5 = FUN_00412350(param_1,uVar13,uVar8,(int)*(short *)(*DAT_004495c0 + 0x198),
                         (int)*(short *)(*DAT_004495c0 + 0x19a));
    if (CONCAT31(extraout_var_12,bVar5) != 0) {
      bVar5 = 0x20;
      if (*local_5c == -1) {
        local_68 = *(int *)(*DAT_004495c0 + 0xa8);
      }
      else {
        uVar15 = uVar13;
        uVar16 = uVar8;
        iVar7 = FUN_00414b60(*(undefined4 *)((int)param_1 + 0x34),*local_5c);
        FUN_0042f020(DAT_0044b9fc,iVar7,uVar15,uVar16,bVar5);
      }
      FUN_0042f020(DAT_0044b9fc,local_68,uVar13,uVar8,0x20);
    }
    local_5c = local_5c + 1;
    iVar7 = *DAT_004495c0;
    uVar10 = uVar10 + *(int *)(iVar7 + 0x19c);
    uVar13 = uVar13 + *(int *)(iVar7 + 0x19c);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xd);
  local_58 = (int *)((int)param_1 + 0x38);
  iVar7 = 0x5e8;
  do {
    puVar11 = (undefined4 *)(*(int *)(DAT_00449590 + 0x220c) + iVar7);
    puVar14 = (undefined4 *)local_40;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar14 = *puVar11;
      puVar11 = puVar11 + 1;
      puVar14 = puVar14 + 1;
    }
    *(undefined2 *)puVar14 = *(undefined2 *)puVar11;
    *(undefined1 *)((int)puVar14 + 2) = *(undefined1 *)((int)puVar11 + 2);
    uVar8 = local_d;
    uVar12 = local_11;
    bVar5 = FUN_00412350(param_1,local_11,local_d,local_19,local_15);
    if (CONCAT31(extraout_var_13,bVar5) != 0) {
      if (*local_58 == -1) {
        iVar6 = *(int *)(*DAT_004495c0 + 0xa8);
      }
      else {
        iVar6 = FUN_00414b60(*(undefined4 *)((int)param_1 + 0x34),*local_58);
        FUN_0042f020(DAT_0044b9fc,iVar6,uVar12,uVar8,0x20);
        if ((char)(stack0xffffffc1 >> 8) != '\0') goto LAB_00414964;
        iVar6 = aiStack_29[stack0xffffffc1 & 0xff];
      }
      FUN_0042f020(DAT_0044b9fc,iVar6,uVar12,uVar8,0x20);
    }
LAB_00414964:
    iVar7 = iVar7 + 0x3f;
    local_58 = local_58 + 1;
    if (0x8db < iVar7) {
      iVar7 = FUN_00436cd0(DAT_00449588,&local_50);
      if ((iVar7 != 0) &&
         (bVar5 = FUN_00412350(param_1,local_50,local_4c,local_48 - local_50,local_44 - local_4c),
         CONCAT31(extraout_var_14,bVar5) != 0)) {
        FUN_00436b50(DAT_00449588,0,0xffff,0x80);
      }
      bVar5 = FUN_00412350(param_1,*(uint *)((int)param_1 + 0xa04),*(uint *)((int)param_1 + 0xa08),
                           *(int *)((int)param_1 + 0xa0c),*(int *)((int)param_1 + 0xa10));
      if (CONCAT31(extraout_var_15,bVar5) != 0) {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x68),*(int *)((int)param_1 + 0xa04),
                     *(int *)((int)param_1 + 0xa08),0x21);
      }
      return;
    }
  } while( true );
}


// ==== FUN_00414a50 @ 00414a50 size=263

void FUN_00414a50(int param_1,int param_2,int param_3,int param_4,uint param_5,int param_6,
                 uint param_7)

{
  int local_10;
  int local_c;
  int local_8;
  int local_4;
  
  local_c = param_2;
  local_10 = param_1;
  local_8 = param_3;
  local_4 = param_4;
  if ((short)param_5 != -0x7e1) {
    FUN_0042ece0(DAT_0044b9fc,param_5,&local_10);
  }
  if (param_6 != 0) {
    local_4 = local_c + param_6;
    FUN_0042ece0(DAT_0044b9fc,param_7,&local_10);
    local_c = param_2;
    local_8 = param_1 + param_6;
    local_10 = param_1;
    local_4 = param_4;
    FUN_0042ece0(DAT_0044b9fc,param_7,&local_10);
    local_c = param_4 - param_6;
    local_10 = param_1;
    local_8 = param_3;
    local_4 = param_4;
    FUN_0042ece0(DAT_0044b9fc,param_7,&local_10);
    local_8 = param_3;
    local_c = param_2;
    local_10 = param_3 - param_6;
    local_4 = param_4;
    FUN_0042ece0(DAT_0044b9fc,param_7,&local_10);
  }
  return;
}


// ==== FUN_00414b60 @ 00414b60 size=240

int FUN_00414b60(undefined4 param_1,int param_2)

{
  switch(param_1) {
  case 0:
    return *(int *)(*DAT_004495c0 + 0xac) + param_2;
  case 1:
    return *(int *)(*DAT_004495c0 + 0xb0) + param_2;
  case 2:
    return *(int *)(*DAT_004495c0 + 0xb4) + param_2;
  case 3:
    return *(int *)(*DAT_004495c0 + 0xb8) + param_2;
  case 4:
    return *(int *)(*DAT_004495c0 + 0xbc) + param_2;
  case 5:
    return *(int *)(*DAT_004495c0 + 0xc0) + param_2;
  case 6:
    return *(int *)(*DAT_004495c0 + 0xc4) + param_2;
  case 7:
    return *(int *)(*DAT_004495c0 + 200) + param_2;
  case 8:
    return *(int *)(*DAT_004495c0 + 0xcc) + param_2;
  default:
    return *(int *)(*DAT_004495c0 + 0xac);
  }
}


// ==== FUN_00414c80 @ 00414c80 size=2045

void __fastcall FUN_00414c80(void *param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  uint uVar5;
  uint uVar6;
  byte bVar7;
  undefined3 extraout_var;
  int iVar8;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  undefined3 extraout_var_08;
  int iVar9;
  char cVar10;
  int iVar11;
  undefined4 *puVar12;
  uint uVar13;
  undefined4 *puVar14;
  uint uVar15;
  uint local_5c;
  int local_58;
  int local_54;
  uint local_50;
  uint local_4c;
  int local_48;
  int local_44;
  undefined1 local_40 [2];
  undefined1 auStack_3e [21];
  int aiStack_29 [4];
  int local_19;
  int local_15;
  uint local_11;
  uint local_d;
  int local_9;
  int local_5;
  
  FUN_0042d8c0(DAT_0044b9fc,DAT_004491c0);
  FUN_0042e430(DAT_0044b9fc,(byte *)s__GRAPH__0044443c);
  FUN_00416770(param_1,*(int *)(*DAT_004495c0 + 0x7c));
  FUN_004167d0(param_1);
  iVar9 = *DAT_004495c0;
  bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar9 + 0xf0),(int)*(short *)(iVar9 + 0xf2),
                       (int)*(short *)(iVar9 + 0xf4),(int)*(short *)(iVar9 + 0xf6));
  if (CONCAT31(extraout_var,bVar7) != 0) {
    if (*(int *)(DAT_004495b4 + 0x10) < 0x29) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x28);
    }
    FUN_004381e5(&DAT_0044bc44,(byte *)s_<C_8>_s_0044428c);
    iVar9 = *DAT_004495c0;
    sVar1 = *(short *)(iVar9 + 0xf4);
    sVar2 = *(short *)(iVar9 + 0xf0);
    iVar8 = FUN_0042d140(DAT_00448fb0,5,3);
    FUN_0042bb30(DAT_00448fb0,5,&DAT_0044bc44,(int)sVar1 / 2 + (int)sVar2,
                 (*(short *)(iVar9 + 0xf6) - iVar8) / 2 + (int)*(short *)(iVar9 + 0xf2),
                 (int)*(short *)(iVar9 + 0xf4),0x84,0);
  }
  if (DAT_004491da == (ushort)DAT_004491dc) {
    iVar9 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar9 + 0xf8),(int)*(short *)(iVar9 + 0xfa),
                         (int)*(short *)(iVar9 + 0x1a0),(int)*(short *)(iVar9 + 0x1a2));
    if (CONCAT31(extraout_var_00,bVar7) == 0) goto LAB_00414f99;
    iVar9 = *DAT_004495c0;
    iVar11 = (int)*(short *)(iVar9 + 0xfc) / 2 + (int)*(short *)(iVar9 + 0xf8);
    iVar8 = FUN_0042d140(DAT_00448fb0,4,3);
    uVar13 = (*(short *)(iVar9 + 0xfe) - iVar8) / 2 + (int)*(short *)(iVar9 + 0xfa);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x2b) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x2a);
    }
    FUN_004381e5(&DAT_0044bc44,(byte *)s_<C_2>_s_00444364);
    sVar1 = *(short *)(*DAT_004495c0 + 0xfc);
  }
  else {
    if (DAT_004491dc._2_2_ != 0) goto LAB_00414f99;
    iVar9 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar9 + 0xf8),(int)*(short *)(iVar9 + 0xfa),
                         (int)*(short *)(iVar9 + 0x1a0),(int)*(short *)(iVar9 + 0x1a2));
    if (CONCAT31(extraout_var_01,bVar7) == 0) goto LAB_00414f99;
    iVar9 = *DAT_004495c0;
    iVar11 = (int)*(short *)(*DAT_004495c0 + 0xfc) / 2 + (int)*(short *)(*DAT_004495c0 + 0xf8);
    iVar8 = FUN_0042d140(DAT_00448fb0,4,3);
    uVar13 = (*(short *)(iVar9 + 0xfe) - iVar8) / 2 + (int)*(short *)(iVar9 + 0xfa);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x2a) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x29);
    }
    FUN_004381e5(&DAT_0044bc44,(byte *)s_<C_2>_s_00444364);
    sVar1 = *(short *)(*DAT_004495c0 + 0xfc);
  }
  FUN_0042bb30(DAT_00448fb0,4,&DAT_0044bc44,iVar11,uVar13,(int)sVar1,0x84,0);
LAB_00414f99:
  iVar9 = *DAT_004495c0;
  bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar9 + 0x100),(int)*(short *)(iVar9 + 0x102),
                       (int)*(short *)(iVar9 + 0x1a0),(int)*(short *)(iVar9 + 0x1a2));
  if (CONCAT31(extraout_var_02,bVar7) != 0) {
    iVar9 = *DAT_004495c0;
    sVar1 = *(short *)(iVar9 + 0x104);
    sVar2 = *(short *)(iVar9 + 0x100);
    iVar8 = FUN_0042d140(DAT_00448fb0,4,3);
    sVar3 = *(short *)(iVar9 + 0x106);
    sVar4 = *(short *)(iVar9 + 0x102);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x2c) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x2b);
    }
    FUN_004381e5(&DAT_0044bc44,(byte *)s_<C_2>_s_00444364);
    FUN_0042bb30(DAT_00448fb0,4,&DAT_0044bc44,(int)sVar1 / 2 + (int)sVar2,
                 (sVar3 - iVar8) / 2 + (int)sVar4,(int)*(short *)(*DAT_004495c0 + 0x104),0x84,0);
  }
  if (DAT_004491dc._2_2_ == 0) {
    iVar9 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar9 + 0x108),(int)*(short *)(iVar9 + 0x10a),
                         (int)*(short *)(iVar9 + 0x10c),(int)*(short *)(iVar9 + 0x10e));
    if (CONCAT31(extraout_var_06,bVar7) != 0) {
      iVar9 = *DAT_004495c0;
      FUN_0042f020(DAT_0044b9fc,*(int *)(iVar9 + 0x88),(int)*(short *)(iVar9 + 0x108),
                   (int)*(short *)(iVar9 + 0x10a),0);
    }
  }
  else {
    iVar9 = *(int *)(*(int *)(DAT_0044958c + 0x44) + (uint)DAT_004491dc._2_2_ * 4);
    iVar8 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x108),(int)*(short *)(iVar8 + 0x10a),
                         (int)*(short *)(iVar8 + 0x10c),(int)*(short *)(iVar8 + 0x10e));
    if (CONCAT31(extraout_var_03,bVar7) != 0) {
      FUN_0042f020(DAT_0044b9fc,*(int *)(iVar9 + 0x544),(int)*(short *)(*DAT_004495c0 + 0x108),
                   (int)*(short *)(*DAT_004495c0 + 0x10a),0);
    }
    iVar9 = *DAT_004495c0;
    bVar7 = FUN_00412350(param_1,(int)*(short *)(iVar9 + 0x110),(int)*(short *)(iVar9 + 0x112),
                         (int)*(short *)(iVar9 + 0x114),(int)*(short *)(iVar9 + 0x116));
    if (CONCAT31(extraout_var_04,bVar7) != 0) {
      iVar9 = *DAT_004495c0;
      sVar1 = *(short *)(iVar9 + 0x114);
      sVar2 = *(short *)(iVar9 + 0x110);
      iVar8 = FUN_0042d140(DAT_00448fb0,5,3);
      sVar3 = *(short *)(iVar9 + 0x116);
      sVar4 = *(short *)(iVar9 + 0x112);
      FUN_004381e5(&DAT_0044bc44,(byte *)s_<C_2>_s_00444364);
      FUN_0042bb30(DAT_00448fb0,5,&DAT_0044bc44,(int)sVar1 / 2 + (int)sVar2,
                   (sVar3 - iVar8) / 2 + (int)sVar4,(int)*(short *)(*DAT_004495c0 + 0x114),0x84,0);
    }
  }
  local_5c = 1;
  local_58 = 4;
  local_54 = 0x17a;
  do {
    puVar12 = (undefined4 *)(*(int *)(DAT_00449590 + 0x220c) + local_54);
    puVar14 = (undefined4 *)local_40;
    for (iVar9 = 0xf; iVar9 != 0; iVar9 = iVar9 + -1) {
      *puVar14 = *puVar12;
      puVar12 = puVar12 + 1;
      puVar14 = puVar14 + 1;
    }
    *(undefined2 *)puVar14 = *(undefined2 *)puVar12;
    uVar13 = stack0xffffffc1;
    *(undefined1 *)((int)puVar14 + 2) = *(undefined1 *)((int)puVar12 + 2);
    uVar6 = local_d;
    uVar5 = local_11;
    if (((char)(stack0xffffffc1 >> 8) == '\0') &&
       (bVar7 = FUN_00412350(param_1,local_11,local_d,local_19,local_15),
       CONCAT31(extraout_var_05,bVar7) != 0)) {
      FUN_0042f020(DAT_0044b9fc,*(int *)(*(int *)(*(int *)(DAT_0044958c + 0x44) + local_58) + 0x53c)
                   ,uVar5,uVar6,0x20);
      cVar10 = (char)uVar13;
      if ((cVar10 == '\x01') || (cVar10 == '\x02')) {
        FUN_0042f020(DAT_0044b9fc,aiStack_29[uVar13 & 0xff],uVar5,uVar6,0x20);
      }
      iVar8 = local_5;
      iVar9 = local_9;
      if (*(uint *)((int)param_1 + 0x11c) == local_5c) {
        iVar11 = aiStack_29[1];
        uVar13 = uVar5;
        uVar15 = uVar6;
        if (DAT_004491dc._2_2_ != 0) {
          FUN_0042f020(DAT_0044b9fc,aiStack_29[2],uVar5,uVar6,0x20);
          iVar11 = *(int *)(*DAT_004495c0 + 0x90);
          uVar13 = iVar9 - 0x12;
          uVar15 = iVar8 - 0x12;
        }
        FUN_0042f020(DAT_0044b9fc,iVar11,uVar13,uVar15,0x20);
      }
      if (DAT_004491da == local_5c) {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x8c),iVar9 + -0x12,iVar8 + -0x12,0x20);
      }
      if ((&DAT_004491cc)[local_5c] == '\0') {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x94),uVar5,uVar6,0x20);
      }
    }
    local_54 = local_54 + 0x3f;
    local_58 = local_58 + 4;
    local_5c = local_5c + 1;
  } while (local_54 < 0x46e);
  iVar9 = FUN_00436cd0(DAT_00449588,&local_50);
  if ((iVar9 != 0) &&
     (bVar7 = FUN_00412350(param_1,local_50,local_4c,local_48 - local_50,local_44 - local_4c),
     CONCAT31(extraout_var_07,bVar7) != 0)) {
    FUN_00436b50(DAT_00449588,0,0xffff,0x80);
  }
  bVar7 = FUN_00412350(param_1,*(uint *)((int)param_1 + 0xa04),*(uint *)((int)param_1 + 0xa08),
                       *(int *)((int)param_1 + 0xa0c),*(int *)((int)param_1 + 0xa10));
  if (CONCAT31(extraout_var_08,bVar7) != 0) {
    FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x68),*(int *)((int)param_1 + 0xa04),
                 *(int *)((int)param_1 + 0xa08),0x21);
  }
  return;
}


// ==== FUN_00415480 @ 00415480 size=2332

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_00415480(void *param_1)

{
  short sVar1;
  short sVar2;
  uint uVar3;
  byte bVar4;
  undefined3 extraout_var;
  int iVar5;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  int iVar6;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  uint uVar7;
  char cVar8;
  int iVar9;
  undefined4 *puVar10;
  uint uVar11;
  undefined4 *puVar12;
  uint uVar13;
  uint local_60;
  int local_58;
  int local_54;
  uint local_50;
  uint local_4c;
  int local_48;
  int local_44;
  undefined1 local_40 [2];
  undefined1 auStack_3e [21];
  int aiStack_29 [4];
  int local_19;
  int local_15;
  uint local_11;
  uint local_d;
  int local_9;
  int local_5;
  
  FUN_0042d8c0(DAT_0044b9fc,DAT_004491c0);
  FUN_0042e430(DAT_0044b9fc,(byte *)s__GRAPH__0044443c);
  FUN_00416770(param_1,*(int *)(*DAT_004495c0 + 0x80));
  FUN_004167d0(param_1);
  iVar6 = *DAT_004495c0;
  bVar4 = FUN_00412350(param_1,(int)*(short *)(iVar6 + 0xf0),(int)*(short *)(iVar6 + 0xf2),
                       (int)*(short *)(iVar6 + 0xf4),(int)*(short *)(iVar6 + 0xf6));
  if (CONCAT31(extraout_var,bVar4) != 0) {
    if (*(int *)(DAT_004495b4 + 0x10) < 0x33) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x32);
    }
    FUN_004381e5(&DAT_0044bcc4,(byte *)s_<C_8>_s_0044428c);
    iVar6 = *DAT_004495c0;
    sVar1 = *(short *)(iVar6 + 0xf4);
    sVar2 = *(short *)(iVar6 + 0xf0);
    iVar5 = FUN_0042d140(DAT_00448fb0,5,3);
    FUN_0042bb30(DAT_00448fb0,5,&DAT_0044bcc4,(int)sVar1 / 2 + (int)sVar2,
                 (*(short *)(iVar6 + 0xf6) - iVar5) / 2 + (int)*(short *)(iVar6 + 0xf2),
                 (int)*(short *)(iVar6 + 0xf4),0x84,0);
  }
  if (*(int *)((int)param_1 + 0x170) == 0) {
    iVar6 = *DAT_004495c0;
    bVar4 = FUN_00412350(param_1,(int)*(short *)(iVar6 + 0xf8),(int)*(short *)(iVar6 + 0xfa),
                         (int)*(short *)(iVar6 + 0x1a0),(int)*(short *)(iVar6 + 0x1a2));
    if (CONCAT31(extraout_var_00,bVar4) != 0) {
      iVar6 = *DAT_004495c0;
      iVar9 = (int)*(short *)(iVar6 + 0xfc) / 2 + (int)*(short *)(iVar6 + 0xf8);
      iVar5 = FUN_0042d140(DAT_00448fb0,4,3);
      uVar11 = (*(short *)(iVar6 + 0xfe) - iVar5) / 2 + (int)*(short *)(iVar6 + 0xfa);
      if (*(int *)(DAT_004495b4 + 0x10) < 0x34) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x33);
      }
      FUN_004381e5(&DAT_0044bcc4,(byte *)s_<C_2>_s_00444364);
      sVar1 = *(short *)(*DAT_004495c0 + 0xfc);
LAB_00415783:
      FUN_0042bb30(DAT_00448fb0,4,&DAT_0044bcc4,iVar9,uVar11,(int)sVar1,0x84,0);
    }
LAB_00415797:
    if (DAT_004491e0 != 0) goto LAB_00415885;
    iVar6 = *DAT_004495c0;
    bVar4 = FUN_00412350(param_1,(int)*(short *)(iVar6 + 0x100),(int)*(short *)(iVar6 + 0x102),
                         (int)*(short *)(iVar6 + 0x1a0),(int)*(short *)(iVar6 + 0x1a2));
    if (CONCAT31(extraout_var_02,bVar4) == 0) goto LAB_00415972;
    iVar6 = *DAT_004495c0;
    iVar9 = (int)*(short *)(iVar6 + 0x104) / 2 + (int)*(short *)(iVar6 + 0x100);
    iVar5 = FUN_0042d140(DAT_00448fb0,4,3);
    uVar11 = (*(short *)(iVar6 + 0x106) - iVar5) / 2 + (int)*(short *)(iVar6 + 0x102);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x36) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x35);
    }
    FUN_004381e5(&DAT_0044bcc4,(byte *)s_<C_2>_s_00444364);
    sVar1 = *(short *)(*DAT_004495c0 + 0x104);
  }
  else {
    if (DAT_004491e0 == 0) {
      iVar6 = *DAT_004495c0;
      bVar4 = FUN_00412350(param_1,(int)*(short *)(iVar6 + 0xf8),(int)*(short *)(iVar6 + 0xfa),
                           (int)*(short *)(iVar6 + 0x1a0),(int)*(short *)(iVar6 + 0x1a2));
      if (CONCAT31(extraout_var_01,bVar4) != 0) {
        iVar6 = *DAT_004495c0;
        iVar9 = (int)*(short *)(*DAT_004495c0 + 0xfc) / 2 + (int)*(short *)(*DAT_004495c0 + 0xf8);
        iVar5 = FUN_0042d140(DAT_00448fb0,4,3);
        uVar11 = (*(short *)(iVar6 + 0xfe) - iVar5) / 2 + (int)*(short *)(iVar6 + 0xfa);
        if (*(int *)(DAT_004495b4 + 0x10) < 0x35) {
          FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x34);
        }
        FUN_004381e5(&DAT_0044bcc4,(byte *)s_<C_2>_s_00444364);
        sVar1 = *(short *)(*DAT_004495c0 + 0xfc);
        goto LAB_00415783;
      }
      goto LAB_00415797;
    }
LAB_00415885:
    iVar6 = *DAT_004495c0;
    bVar4 = FUN_00412350(param_1,(int)*(short *)(iVar6 + 0x100),(int)*(short *)(iVar6 + 0x102),
                         (int)*(short *)(iVar6 + 0x1a0),(int)*(short *)(iVar6 + 0x1a2));
    if (CONCAT31(extraout_var_03,bVar4) == 0) goto LAB_00415972;
    iVar6 = *DAT_004495c0;
    iVar9 = (int)*(short *)(*DAT_004495c0 + 0x104) / 2 + (int)*(short *)(*DAT_004495c0 + 0x100);
    iVar5 = FUN_0042d140(DAT_00448fb0,4,3);
    uVar11 = (*(short *)(iVar6 + 0x106) - iVar5) / 2 + (int)*(short *)(iVar6 + 0x102);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x37) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x36);
    }
    FUN_004381e5(&DAT_0044bcc4,(byte *)s_<C_2>_s_00444364);
    sVar1 = *(short *)(*DAT_004495c0 + 0x104);
  }
  FUN_0042bb30(DAT_00448fb0,4,&DAT_0044bcc4,iVar9,uVar11,(int)sVar1,0x84,0);
LAB_00415972:
  uVar7 = (uint)*(short *)(*DAT_004495c0 + 0x11a);
  uVar11 = (uint)*(short *)(*DAT_004495c0 + 0x118);
  bVar4 = FUN_00412350(param_1,uVar11,uVar7,uVar11,uVar7);
  if (CONCAT31(extraout_var_04,bVar4) != 0) {
    uVar11 = 1;
    iVar6 = *DAT_004495c0;
    sVar1 = *(short *)(iVar6 + 0x118);
    iVar5 = (int)*(short *)(iVar6 + 0x11a);
    uVar7 = (uint)*(short *)(iVar6 + 0x122);
    do {
      if ((((&DAT_004491cc)[uVar11] != '\0') && (DAT_004491da != uVar11)) &&
         (DAT_004491dc._2_2_ != uVar11)) {
        iVar6 = *(int *)(iVar6 + 0x98);
        if ((_DAT_004491e0 & 0xffff) == uVar11) {
          iVar6 = iVar6 + 2;
        }
        else if ((*(uint *)((int)param_1 + 0x16c) == uVar11) &&
                (*(int *)((int)param_1 + 0x174) != 0)) {
          iVar6 = iVar6 + 1;
        }
        FUN_0042f020(DAT_0044b9fc,iVar6,(int)sVar1,iVar5,0x20);
        iVar5 = iVar5 + *(int *)(*DAT_004495c0 + 0x128);
        FUN_004381e5(&DAT_0044bcc4,&DAT_0044450c);
        FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bcc4,(int)*(short *)(*DAT_004495c0 + 0x120),uVar7,
                     (int)*(short *)(*DAT_004495c0 + 0x11c),0x84,0);
        FUN_004381e5(&DAT_0044bcc4,&DAT_00444508);
        FUN_0042bb30(DAT_00448fb0,0,&DAT_0044bcc4,(int)*(short *)(*DAT_004495c0 + 0x124),uVar7,
                     (int)*(short *)(*DAT_004495c0 + 0x11c),0x24,0);
        iVar6 = *DAT_004495c0;
        uVar7 = uVar7 + *(int *)(iVar6 + 0x128);
      }
      uVar11 = uVar11 + 1;
    } while ((int)uVar11 < 0xd);
  }
  local_60 = 1;
  local_58 = 4;
  local_54 = 0x17a;
  do {
    puVar10 = (undefined4 *)(*(int *)(DAT_00449590 + 0x220c) + local_54);
    puVar12 = (undefined4 *)local_40;
    for (iVar6 = 0xf; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar12 = *puVar10;
      puVar10 = puVar10 + 1;
      puVar12 = puVar12 + 1;
    }
    *(undefined2 *)puVar12 = *(undefined2 *)puVar10;
    uVar11 = stack0xffffffc1;
    *(undefined1 *)((int)puVar12 + 2) = *(undefined1 *)((int)puVar10 + 2);
    uVar3 = local_d;
    uVar7 = local_11;
    if (((char)(stack0xffffffc1 >> 8) == '\0') &&
       (bVar4 = FUN_00412350(param_1,local_11,local_d,local_19,local_15),
       CONCAT31(extraout_var_05,bVar4) != 0)) {
      FUN_0042f020(DAT_0044b9fc,*(int *)(*(int *)(*(int *)(DAT_0044958c + 0x44) + local_58) + 0x53c)
                   ,uVar7,uVar3,0x20);
      cVar8 = (char)uVar11;
      if ((cVar8 == '\x01') || (cVar8 == '\x02')) {
        FUN_0042f020(DAT_0044b9fc,aiStack_29[uVar11 & 0xff],uVar7,uVar3,0x20);
      }
      iVar5 = local_5;
      iVar6 = local_9;
      if ((short)_DAT_004491e0 == 0) {
        if ((*(uint *)((int)param_1 + 0x16c) == local_60) &&
           (iVar9 = aiStack_29[1], uVar11 = uVar7, uVar13 = uVar3,
           *(int *)((int)param_1 + 0x174) != 0)) goto LAB_00415c2d;
      }
      else if ((_DAT_004491e0 & 0xffff) == local_60) {
        FUN_0042f020(DAT_0044b9fc,aiStack_29[2],uVar7,uVar3,0x20);
        iVar9 = *(int *)(*DAT_004495c0 + 0x90);
        uVar11 = iVar6 - 0x12;
        uVar13 = iVar5 - 0x12;
LAB_00415c2d:
        FUN_0042f020(DAT_0044b9fc,iVar9,uVar11,uVar13,0x20);
      }
      if (DAT_004491da == local_60) {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x8c),iVar6 + -0x12,iVar5 + -0x12,0x20);
      }
      if (DAT_004491dc._2_2_ == local_60) {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x90),iVar6 + -0x12,iVar5 + -0x12,0x20);
      }
      if ((&DAT_004491cc)[local_60] == '\0') {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x94),uVar7,uVar3,0x20);
      }
    }
    local_54 = local_54 + 0x3f;
    local_58 = local_58 + 4;
    local_60 = local_60 + 1;
    if (0x46d < local_54) {
      iVar6 = FUN_00436cd0(DAT_00449588,&local_50);
      if ((iVar6 != 0) &&
         (bVar4 = FUN_00412350(param_1,local_50,local_4c,local_48 - local_50,local_44 - local_4c),
         CONCAT31(extraout_var_06,bVar4) != 0)) {
        FUN_00436b50(DAT_00449588,0,0xffff,0x80);
      }
      bVar4 = FUN_00412350(param_1,*(uint *)((int)param_1 + 0xa04),*(uint *)((int)param_1 + 0xa08),
                           *(int *)((int)param_1 + 0xa0c),*(int *)((int)param_1 + 0xa10));
      if (CONCAT31(extraout_var_07,bVar4) != 0) {
        FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x68),*(int *)((int)param_1 + 0xa04),
                     *(int *)((int)param_1 + 0xa08),0x21);
      }
      return;
    }
  } while( true );
}


// ==== FUN_00415da0 @ 00415da0 size=2509

void __fastcall FUN_00415da0(void *param_1)

{
  char cVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  byte bVar6;
  undefined3 extraout_var;
  int iVar7;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  undefined3 extraout_var_08;
  int iVar8;
  undefined3 extraout_var_09;
  undefined3 extraout_var_10;
  uint uVar9;
  int *piVar10;
  int iVar11;
  uint uVar12;
  char *pcVar13;
  int local_30;
  int local_2c;
  uint local_28;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  uint local_10;
  uint local_c;
  int local_8;
  int local_4;
  
  FUN_0042d8c0(DAT_0044b9fc,DAT_004491c0);
  FUN_0042e430(DAT_0044b9fc,(byte *)s__GRAPH__0044443c);
  FUN_00416770(param_1,*(int *)(*DAT_004495c0 + 0x84));
  FUN_004167d0(param_1);
  iVar8 = *DAT_004495c0;
  bVar6 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0xf0),(int)*(short *)(iVar8 + 0xf2),
                       (int)*(short *)(iVar8 + 0xf4),(int)*(short *)(iVar8 + 0xf6));
  if (CONCAT31(extraout_var,bVar6) != 0) {
    if (*(int *)(DAT_004495b4 + 0x10) < 0x3d) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x3c);
    }
    FUN_004381e5(&DAT_0044ba04,(byte *)s_<C_8>_s_0044428c);
    iVar8 = *DAT_004495c0;
    sVar2 = *(short *)(iVar8 + 0xf4);
    sVar3 = *(short *)(iVar8 + 0xf0);
    iVar7 = FUN_0042d140(DAT_00448fb0,5,3);
    FUN_0042bb30(DAT_00448fb0,5,&DAT_0044ba04,(int)sVar2 / 2 + (int)sVar3,
                 (*(short *)(iVar8 + 0xf6) - iVar7) / 2 + (int)*(short *)(iVar8 + 0xf2),
                 (int)*(short *)(iVar8 + 0xf4),0x84,0);
  }
  if (*(int *)((int)param_1 + 0x8c8) < 0x31) {
    iVar8 = *DAT_004495c0;
    bVar6 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0xf8),(int)*(short *)(iVar8 + 0xfa),
                         (int)*(short *)(iVar8 + 0x1a0),(int)*(short *)(iVar8 + 0x1a2));
    if (CONCAT31(extraout_var_00,bVar6) != 0) {
      iVar8 = *DAT_004495c0;
      sVar2 = *(short *)(iVar8 + 0xfc);
      sVar3 = *(short *)(iVar8 + 0xf8);
      iVar7 = FUN_0042d140(DAT_00448fb0,4,3);
      sVar4 = *(short *)(iVar8 + 0xfe);
      sVar5 = *(short *)(iVar8 + 0xfa);
      if (*(int *)(DAT_004495b4 + 0x10) < 0x3e) {
        FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x3d);
      }
      FUN_004381e5(&DAT_0044ba04,(byte *)s_<C_2>_s_00444364);
      FUN_0042bb30(DAT_00448fb0,4,&DAT_0044ba04,(int)sVar2 / 2 + (int)sVar3,
                   (sVar4 - iVar7) / 2 + (int)sVar5,(int)*(short *)(*DAT_004495c0 + 0xfc),0x84,0);
    }
  }
  if (*(int *)((int)param_1 + 0x188) == 2) {
    iVar8 = *DAT_004495c0;
    bVar6 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x100),(int)*(short *)(iVar8 + 0x102),
                         (int)*(short *)(iVar8 + 0x1a0),(int)*(short *)(iVar8 + 0x1a2));
    if (CONCAT31(extraout_var_01,bVar6) == 0) goto LAB_004161a0;
    iVar8 = *DAT_004495c0;
    iVar11 = (int)*(short *)(*DAT_004495c0 + 0x104) / 2 + (int)*(short *)(*DAT_004495c0 + 0x100);
    iVar7 = FUN_0042d140(DAT_00448fb0,4,3);
    uVar9 = (*(short *)(iVar8 + 0x106) - iVar7) / 2 + (int)*(short *)(iVar8 + 0x102);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x40) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x3f);
    }
    FUN_004381e5(&DAT_0044ba04,(byte *)s_<C_2>_s_00444364);
    sVar2 = *(short *)(*DAT_004495c0 + 0x104);
  }
  else {
    iVar8 = *DAT_004495c0;
    bVar6 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x100),(int)*(short *)(iVar8 + 0x102),
                         (int)*(short *)(iVar8 + 0x1a0),(int)*(short *)(iVar8 + 0x1a2));
    if (CONCAT31(extraout_var_02,bVar6) == 0) goto LAB_004161a0;
    iVar8 = *DAT_004495c0;
    iVar11 = (int)*(short *)(iVar8 + 0x104) / 2 + (int)*(short *)(iVar8 + 0x100);
    iVar7 = FUN_0042d140(DAT_00448fb0,4,3);
    uVar9 = (*(short *)(iVar8 + 0x106) - iVar7) / 2 + (int)*(short *)(iVar8 + 0x102);
    if (*(int *)(DAT_004495b4 + 0x10) < 0x41) {
      FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x40);
    }
    FUN_004381e5(&DAT_0044ba04,(byte *)s_<C_2>_s_00444364);
    sVar2 = *(short *)(*DAT_004495c0 + 0x104);
  }
  FUN_0042bb30(DAT_00448fb0,4,&DAT_0044ba04,iVar11,uVar9,(int)sVar2,0x84,0);
LAB_004161a0:
  if (DAT_004491e2 == 0) {
    iVar8 = *DAT_004495c0;
    bVar6 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x108),(int)*(short *)(iVar8 + 0x10a),
                         (int)*(short *)(iVar8 + 0x10c),(int)*(short *)(iVar8 + 0x10e));
    if (CONCAT31(extraout_var_05,bVar6) != 0) {
      iVar8 = *DAT_004495c0;
      FUN_0042f020(DAT_0044b9fc,*(int *)(iVar8 + 0x88),(int)*(short *)(iVar8 + 0x108),
                   (int)*(short *)(iVar8 + 0x10a),0);
    }
  }
  else {
    iVar8 = *(int *)(*(int *)(DAT_0044958c + 0x44) + (uint)DAT_004491e2 * 4);
    iVar7 = *DAT_004495c0;
    bVar6 = FUN_00412350(param_1,(int)*(short *)(iVar7 + 0x108),(int)*(short *)(iVar7 + 0x10a),
                         (int)*(short *)(iVar7 + 0x10c),(int)*(short *)(iVar7 + 0x10e));
    if (CONCAT31(extraout_var_03,bVar6) != 0) {
      FUN_0042f020(DAT_0044b9fc,*(int *)(iVar8 + 0x544),(int)*(short *)(*DAT_004495c0 + 0x108),
                   (int)*(short *)(*DAT_004495c0 + 0x10a),0);
    }
    iVar8 = *DAT_004495c0;
    bVar6 = FUN_00412350(param_1,(int)*(short *)(iVar8 + 0x110),(int)*(short *)(iVar8 + 0x112),
                         (int)*(short *)(iVar8 + 0x114),(int)*(short *)(iVar8 + 0x116));
    if (CONCAT31(extraout_var_04,bVar6) != 0) {
      iVar8 = *DAT_004495c0;
      sVar2 = *(short *)(iVar8 + 0x114);
      sVar3 = *(short *)(iVar8 + 0x110);
      iVar7 = FUN_0042d140(DAT_00448fb0,5,3);
      sVar4 = *(short *)(iVar8 + 0x116);
      sVar5 = *(short *)(iVar8 + 0x112);
      FUN_004381e5(&DAT_0044ba04,(byte *)s_<C_2>_s_00444364);
      FUN_0042bb30(DAT_00448fb0,5,&DAT_0044ba04,(int)sVar2 / 2 + (int)sVar3,
                   (sVar4 - iVar7) / 2 + (int)sVar5,(int)*(short *)(*DAT_004495c0 + 0x114),0x84,0);
    }
  }
  iVar7 = 0;
  iVar8 = *DAT_004495c0;
  sVar2 = *(short *)(iVar8 + 300);
  uVar9 = (uint)*(short *)(iVar8 + 0x12e);
  if (0 < *(int *)((int)param_1 + 0x188)) {
    piVar10 = (int *)((int)param_1 + 0x19c);
    do {
      iVar11 = *(int *)(*(int *)(DAT_0044958c + 0x44) + *piVar10 * 4);
      bVar6 = FUN_00412350(param_1,(int)sVar2,uVar9,(int)*(short *)(iVar8 + 0x130),
                           (int)*(short *)(iVar8 + 0x132));
      if (CONCAT31(extraout_var_06,bVar6) != 0) {
        FUN_0042f020(DAT_0044b9fc,*(int *)(iVar11 + 0x53c),(int)sVar2,uVar9,0x20);
      }
      piVar10 = piVar10 + 1;
      iVar8 = *DAT_004495c0;
      uVar9 = uVar9 + *(int *)(iVar8 + 0x148);
      iVar7 = iVar7 + 1;
    } while (iVar7 < *(int *)((int)param_1 + 0x188));
  }
  iVar8 = *DAT_004495c0;
  uVar9 = (uint)*(short *)(iVar8 + 0x134);
  uVar12 = (uint)*(short *)(iVar8 + 0x136);
  if (*(int *)((int)param_1 + 0x188) == 2) {
    iVar7 = *(int *)(iVar8 + 0xa0);
  }
  else {
    iVar7 = *(int *)(iVar8 + 0x9c);
  }
  local_2c = 0;
  if (0 < *(int *)((int)param_1 + 0x188)) {
    local_30 = 0;
    do {
      bVar6 = FUN_00412350(param_1,uVar9,uVar12,(int)*(short *)(iVar8 + 0x138),
                           (int)*(short *)(iVar8 + 0x13a));
      if (CONCAT31(extraout_var_07,bVar6) != 0) {
        FUN_0042f020(DAT_0044b9fc,iVar7,uVar9,uVar12,0);
        local_1c = uVar12 + 1;
        local_20 = *(int *)((int)param_1 + (local_30 + *(int *)((int)param_1 + 0x8c8)) * 4 + 0x670)
                   + 1 + uVar9;
        local_18 = *(short *)(*DAT_004495c0 + 0x138) + -1 + uVar9;
        local_14 = *(short *)(*DAT_004495c0 + 0x13a) + -1 + uVar12;
        if (local_20 != local_18) {
          FUN_0042ece0(DAT_0044b9fc,0x16b,&local_20);
        }
      }
      iVar8 = *DAT_004495c0;
      local_30 = local_30 + 0x32;
      uVar12 = uVar12 + *(int *)(iVar8 + 0x148);
      local_2c = local_2c + 1;
    } while (local_2c < *(int *)((int)param_1 + 0x188));
  }
  iVar8 = *DAT_004495c0;
  local_2c = 0;
  sVar2 = *(short *)(iVar8 + 0x13c);
  local_28 = (uint)*(short *)(iVar8 + 0x13e);
  sVar3 = *(short *)(iVar8 + 0x140);
  uVar9 = (uint)*(short *)(iVar8 + 0x142);
  if (0 < *(int *)((int)param_1 + 0x188)) {
    do {
      bVar6 = FUN_00412350(param_1,(int)sVar2,uVar9,(int)*(short *)(iVar8 + 0x144),
                           (int)*(short *)(iVar8 + 0x146));
      if (CONCAT31(extraout_var_08,bVar6) != 0) {
        FUN_004381e5(&DAT_0044ba84,&DAT_0044450c);
        uVar12 = 0xffffffff;
        pcVar13 = &DAT_0044ba84;
        do {
          if (uVar12 == 0) break;
          uVar12 = uVar12 - 1;
          cVar1 = *pcVar13;
          pcVar13 = pcVar13 + 1;
        } while (cVar1 != '\0');
        iVar11 = 0;
        iVar7 = (int)(~uVar12 - 2) / 3;
        iVar8 = iVar7 + (~uVar12 - 1);
        (&DAT_0044ba84)[iVar8] = 0;
        while ((0 < iVar8 && (0 < iVar7))) {
          if (iVar11 < 3) {
            iVar11 = iVar11 + 1;
            (&DAT_0044ba83)[iVar8] = (&DAT_0044ba83)[iVar8 - iVar7];
          }
          else {
            iVar11 = 0;
            (&DAT_0044ba83)[iVar8] = 0x2e;
            iVar7 = iVar7 + -1;
          }
          iVar8 = iVar8 + -1;
        }
        if (*(int *)(DAT_004495b4 + 0x10) < 0x3f) {
          FUN_00429e30(&DAT_004495d0,s_E__WORK_VSS_APP_BBB_______API_Ba_00444244,0x4a,0xa412,0x3e);
        }
        FUN_004381e5(&DAT_0044ba04,(byte *)s_<C_2>_s__s_0044451c);
        FUN_0042bb30(DAT_00448fb0,0,&DAT_0044ba04,(int)sVar2,local_28,
                     (int)*(short *)(*DAT_004495c0 + 0x144),0x24,0);
        FUN_004381e5(&DAT_0044ba04,(byte *)s_<C_2>_d___00444510);
        FUN_0042bb30(DAT_00448fb0,5,&DAT_0044ba04,(int)sVar3,uVar9,
                     (int)*(short *)(*DAT_004495c0 + 0x144),0x44,0);
      }
      iVar8 = *DAT_004495c0;
      local_28 = local_28 + *(int *)(iVar8 + 0x148);
      uVar9 = uVar9 + *(int *)(iVar8 + 0x148);
      local_2c = local_2c + 1;
    } while (local_2c < *(int *)((int)param_1 + 0x188));
  }
  iVar8 = FUN_00436cd0(DAT_00449588,&local_10);
  if ((iVar8 != 0) &&
     (bVar6 = FUN_00412350(param_1,local_10,local_c,local_8 - local_10,local_4 - local_c),
     CONCAT31(extraout_var_09,bVar6) != 0)) {
    FUN_00436b50(DAT_00449588,0,0xffff,0x80);
  }
  bVar6 = FUN_00412350(param_1,*(uint *)((int)param_1 + 0xa04),*(uint *)((int)param_1 + 0xa08),
                       *(int *)((int)param_1 + 0xa0c),*(int *)((int)param_1 + 0xa10));
  if (CONCAT31(extraout_var_10,bVar6) != 0) {
    FUN_0042f020(DAT_0044b9fc,*(int *)(*DAT_004495c0 + 0x68),*(int *)((int)param_1 + 0xa04),
                 *(int *)((int)param_1 + 0xa08),0x21);
  }
  return;
}


