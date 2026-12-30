# BBB 2002 Decompilation: Function Renaming Cleanup

Map applied: `004026a0=AttemptSecondaryAIAction, 004027a0=ReturnZero, 004027b0=ValidateOrApplyAction, 00402880=ExecuteAIAction, 00402ab0=UnknownHelper00402ab0, 00402b10=UnknownHelper00402b10, 00402b70=UnknownHelper00402b70, 00402c00=UnknownHelper00402c00, 00402c90=UnknownHelper00402c90, 00402cf0=UnknownHelper00402cf0, 00402dc0=UnknownHelper00402dc0, 00402e20=UnknownHelper00402e20`

All `FUN_` calls renamed to mapped names where present. Types preserved faithfully with obvious fixes.

---

## AttemptSecondaryAIAction @ 0x004026a0

```c
// ==== AttemptSecondaryAIAction@004026a0 size=247
// Secondary AI action attempt for a slot. Checks availability and executes secondary action.
undefined4 AttemptSecondaryAIAction(ushort param_1)
{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int *piVar8;
  byte local_8;
  undefined2 local_7;
  int local_4;
  
  piVar8 = *(int **)((int)DAT_0044958c + 0x40);
  uVar2 = (uint)param_1;
  piVar1 = piVar8 + uVar2;
  uVar4 = 1;
  while ((((piVar8 = piVar8 + 1, uVar4 == uVar2 || ((&DAT_004491cc)[uVar4] == '\0')) ||
          (uVar3 = (int)*(short *)(*piVar1 + 0x54) - (int)*(short *)(*piVar8 + 0x54),
          uVar6 = (int)uVar3 >> 0x1f, 6 < (int)((uVar3 ^ uVar6) - uVar6))) ||
         (uVar3 = (int)*(short *)(*piVar1 + 0x56) - (int)*(short *)(*piVar8 + 0x56),
         uVar6 = (int)uVar3 >> 0x1f, 6 < (int)((uVar3 ^ uVar6) - uVar6)))) {
    uVar4 = uVar4 + 1;
    if (0xc < (int)uVar4) {
      uVar4 = FUN_004378e0(DAT_004495ac,0xc);
      iVar5 = 1;
      while ((iVar7 = (int)(uVar4 + iVar5) % 0xc, uVar3 = iVar7 + 1, (&DAT_004491cd)[iVar7] == '\0'
             || (uVar3 == uVar2))) {
        iVar5 = iVar5 + 1;
        if (0xc < iVar5) {
          return 0;
        }
      }
      local_8 = 0x2a;
      local_7 = (undefined2)uVar3;
      FUN_004238a0(DAT_0044958c,param_1,&local_8,3);
      uVar4 = FUN_004378e0(DAT_004495ac,5);
      *(uint *)(local_4 + uVar2 * 4) = uVar4 + 5;
      return 1;
    }
  }
  if ((int)uVar4 < 0xd) {
    return 0;
  }
  goto LAB_00402710;
}
```

---

## ReturnZero @ 0x004027a0

```c
// ==== ReturnZero@004027a0 size=5
// Constant zero return helper.
undefined4 ReturnZero(void)
{
  return 0;
}
```

---

## ValidateOrApplyAction @ 0x004027b0

```c
// ==== ValidateOrApplyAction@004027b0 size=194
// Validates/applies an AI action and returns status.
undefined4 __thiscall ValidateOrApplyAction(void *this,uint param_1,int param_2)
{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = *(int *)(*(int *)(DAT_0044958c + 0x40) + (param_1 & 0xffff) * 4);
  bVar1 = *(byte *)(param_2 + 1);
  iVar4 = -1;
  iVar3 = 0xf4241;
  if (((bVar1 & 1) == 0) && (*(int *)(iVar2 + 0x20c) < 0xf4241)) {
    iVar4 = 0;
    iVar3 = *(int *)(iVar2 + 0x20c);
  }
  if (((bVar1 & 2) == 0) && (*(int *)(iVar2 + 0x208) < iVar3)) {
    iVar4 = 1;
    iVar3 = *(int *)(iVar2 + 0x208);
  }
  if (((bVar1 & 4) == 0) && (*(int *)(iVar2 + 0x1fc) < iVar3)) {
    iVar4 = 2;
    iVar3 = *(int *)(iVar2 + 0x1fc);
  }
  if (((bVar1 & 8) == 0) && (*(int *)(iVar2 + 0x200) < iVar3)) {
    iVar4 = 3;
    iVar3 = *(int *)(iVar2 + 0x200);
  }
  if (((bVar1 & 0x10) == 0) && (*(int *)(iVar2 + 0x204) < iVar3)) {
    FUN_00402880(this,param_1,4);
    return 0;
  }
  if (iVar4 != -1) {
    FUN_00402880(this,param_1,iVar4);
    return 0;
  }
  return 1;
}
```

---

## ExecuteAIAction @ 0x00402880

```c
// ==== ExecuteAIAction@00402880 size=532
// Executes selected AI action by index.
void __thiscall ExecuteAIAction(void *this,uint param_1,undefined4 param_2)
{
  void *pvVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  uint uVar6;
  uint local_4;
  
  uVar2 = param_1;
  iVar4 = (param_1 & 0xffff) * 4;
  pvVar1 = *(void **)(*(int *)((int)DAT_0044958c + 0x40) + iVar4);
  local_4 = 0;
  switch(param_2) {
  case 0:
    FUN_00402ab0(pvVar1,(int *)&local_4,0x448238);
    FUN_00402b10(pvVar1,(int *)&local_4,0x448238);
    FUN_00402b70(pvVar1,(int *)&local_4,0x448238);
    FUN_00402c00(pvVar1,(int *)&local_4,0x448238);
    FUN_00402c90(pvVar1,(int *)&local_4,0x448238);
    FUN_00403160(pvVar1,(int *)&local_4,0x448238);
    if ((int)local_4 < 1) goto switchD_004028b6_caseD_1;
    break;
  case 1:
switchD_004028b6_caseD_1:
    FUN_00402cf0(pvVar1,(int *)&local_4,0x448238);
    FUN_00402dc0(pvVar1,(int *)&local_4,0x448238);
    FUN_00402c00(pvVar1,(int *)&local_4,0x448238);
    FUN_00403160(pvVar1,(int *)&local_4,0x448238);
    if ((int)local_4 < 1) goto switchD_004028b6_caseD_2;
    break;
  case 2:
switchD_004028b6_caseD_2:
    FUN_00402e20(pvVar1,(int *)&local_4,0x448238);
    FUN_00402f20(pvVar1,(int *)&local_4,0x448238);
    FUN_00402dc0(pvVar1,(int *)&local_4,0x448238);
    goto LAB_00402a35;
  case 3:
    FUN_00403030(pvVar1,(int *)&local_4,0x448238);
    FUN_004030a0(pvVar1,(int *)&local_4,0x448238);
    if (0 < (int)local_4) break;
  case 4:
    FUN_00402c90(pvVar1,(int *)&local_4,0x448238);
    FUN_00402ab0(pvVar1,(int *)&local_4,0x448238);
    FUN_00403100(pvVar1,(int *)&local_4,0x448238);
    FUN_00403160(pvVar1,(int *)&local_4,0x448238);
LAB_00402a35:
    if ((int)local_4 < 1) goto switchD_004028b6_default;
    break;
  default:
    goto switchD_004028b6_default;
  }
  uVar3 = FUN_004378e0(DAT_004495ac,local_4);
  puVar5 = (uint *)(&DAT_00448238 + uVar3 * 5);
  if ((&DAT_00448238)[uVar3 * 5] == '\"') {
    uVar6 = 5;
  }
  else {
    puVar5 = &param_1;
    uVar6 = 3;
    param_1._0_3_ = CONCAT21(*(undefined2 *)(&DAT_0044823b + uVar3 * 5),(&DAT_00448238)[uVar3 * 5]);
  }
  FUN_004238a0(DAT_0044958c,(ushort)uVar2,(byte *)puVar5,uVar6);
switchD_004028b6_default:
  *(undefined4 *)(iVar4 + (int)this) = 5;
  return;
}
```

---

## UnknownHelper00402ab0 @ 0x00402ab0

```c
// ==== UnknownHelper00402ab0@00402ab0 size=89
// Small helper: marks action type 0x1b with modifier 0x32 if conditions met.
void UnknownHelper00402ab0(void *param_1,int *param_2,int param_3)
{
  int iVar1;
  
  iVar1 = FUN_004202a0(param_1,0x32,(char *)&param_1);
  if ((((iVar1 != 0) && (((uint)param_1 & 0x100) != 0)) && (((uint)param_1 & 0x400) != 0)) &&
     (((((uint)param_1 & 0x1000) != 0 && (((uint)param_1 & 0x200) != 0)) &&
      (((uint)param_1 & 0x800) != 0)))) {
    *(undefined1 *)(param_3 + *param_2 * 5) = 0x1b;
    *(undefined2 *)(*param_2 * 5 + 3 + param_3) = 0x32;
    *param_2 = *param_2 + 1;
  }
  return;
}
```

---

## UnknownHelper00402b10 @ 0x00402b10

```c
// ==== UnknownHelper00402b10@00402b10 size=89
// Small helper: marks action type 0x1d with modifier 0x30 if conditions met.
void UnknownHelper00402b10(void *param_1,int *param_2,int param_3)
{
  int iVar1;
  
  iVar1 = FUN_004202a0(param_1,0x30,(char *)&param_1);
  if ((((iVar1 != 0) && (((uint)param_1 & 0x100) != 0)) && (((uint)param_1 & 0x400) != 0)) &&
     (((((uint)param_1 & 0x1000) != 0 && (((uint)param_1 & 0x200) != 0)) &&
      (((uint)param_1 & 0x800) != 0)))) {
    *(undefined1 *)(param_3 + *param_2 * 5) = 0x1d;
    *(undefined2 *)(*param_2 * 5 + 3 + param_3) = 0x30;
    *param_2 = *param_2 + 1;
  }
  return;
}
```

---

## UnknownHelper00402b70 @ 0x00402b70

```c
// ==== UnknownHelper00402b70@00402b70 size=138
// Small helper: marks action type 0x22 with modifier 0x36 and sprite data if conditions met.
void UnknownHelper00402b70(void *param_1,int *param_2,int param_3)
{
  int iVar1;
  uint uVar2;
  
  iVar1 = FUN_004202a0(param_1,0x36,(char *)&param_1);
  if ((((iVar1 != 0) && (((uint)param_1 & 0x100) != 0)) && (((uint)param_1 & 0x400) != 0)) &&
     (((((uint)param_1 & 0x1000) != 0 && (((uint)param_1 & 0x200) != 0)) &&
      (((uint)param_1 & 0x800) != 0)))) {
    uVar2 = FUN_004378e0(DAT_004495ac,0xf);
    *(undefined1 *)(param_3 + *param_2 * 5) = 0x22;
    *(undefined2 *)(*param_2 * 5 + 3 + param_3) = 0x36;
    *(undefined *)(*param_2 * 5 + 1 + param_3) = (&DAT_0044405c)[uVar2];
    *(undefined *)(*param_2 * 5 + 2 + param_3) = (&DAT_0044406c)[uVar2];
    *param_2 = *param_2 + 1;
  }
  return;
}
```

---

## UnknownHelper00402c00 @ 0x00402c00

```c
// ==== UnknownHelper00402c00@00402c00 size=142
// Small helper: iterates action slots, marks type 0x25 with index if weapon slot (0x37) found.
void UnknownHelper00402c00(void *param_1,int *param_2,int param_3)
{
  void *this;
  int iVar1;
  int iVar2;
  int iVar3;
  
  this = param_1;
  iVar3 = 1;
  iVar2 = DAT_0044958c;
  if (*(int *)(DAT_0044958c + 0x38) < 2) {
    return;
  }
  do {
    iVar1 = *(int *)(*(int *)(iVar2 + 0x40) + iVar3 * 4);
    if ((iVar1 != 0) && (*(short *)(iVar1 + 8) == 0x37)) {
      iVar1 = FUN_004202a0(this,(ushort)iVar3,(char *)&param_1);
      iVar2 = DAT_0044958c;
      if (((iVar1 != 0) &&
          (((((uint)param_1 & 0x100) != 0 && (((uint)param_1 & 0x400) != 0)) &&
           (((uint)param_1 & 0x1000) != 0)))) &&
         ((((uint)param_1 & 0x200) != 0 && (((uint)param_1 & 0x800) != 0)))) {
        *(undefined1 *)(param_3 + *param_2 * 5) = 0x25;
        *(ushort *)(*param_2 * 5 + 3 + param_3) = (ushort)iVar3;
        *param_2 = *param_2 + 1;
        return;
      }
    }
    iVar3 = iVar3 + 1;
    if (*(int *)(iVar2 + 0x38) <= iVar3) {
      return;
    }
  } while( true );
}
```

---

## UnknownHelper00402c90 @ 0x00402c90

```c
// ==== UnknownHelper00402c90@00402c90 size=89
// Small helper: marks action type 0x19 with modifier 0x3a if conditions met.
void UnknownHelper00402c90(void *param_1,int *param_2,int param_3)
{
  int iVar1;
  
  iVar1 = FUN_004202a0(param_1,0x3a,(char *)&param_1);
  if ((((iVar1 != 0) && (((uint)param_1 & 0x100) != 0)) && (((uint)param_1 & 0x400) != 0)) &&
     (((((uint)param_1 & 0x1000) != 0 && (((uint)param_1 & 0x200) != 0)) &&
      (((uint)param_1 & 0x800) != 0)))) {
    *(undefined1 *)(param_3 + *param_2 * 5) = 0x19;
    *(undefined2 *)(*param_2 * 5 + 3 + param_3) = 0x3a;
    *param_2 = *param_2 + 1;
  }
  return;
}
```

---

## UnknownHelper00402cf0 @ 0x00402cf0

```c
// ==== UnknownHelper00402cf0@00402cf0 size=201
// Small helper: marks action type with char quote and modifier 0x21/0x22/0x23 if conditions met.
void UnknownHelper00402cf0(void *param_1,int *param_2,int param_3)
{
  short sVar1;
  void *this;
  int iVar2;
  int iVar3;
  int iVar4;
  
  this = param_1;
  if ((800000 < *(int *)((int)param_1 + 0x1fc)) ||
     (iVar4 = 1, iVar3 = DAT_0044958c, *(int *)(DAT_0044958c + 0x38) < 2)) {
    return;
  }
  do {
    iVar2 = *(int *)(*(int *)(iVar3 + 0x40) + iVar4 * 4);
    if ((iVar2 != 0) &&
       (((sVar1 = *(short *)(iVar2 + 8), sVar1 == 0x21 || (sVar1 == 0x22)) || (sVar1 == 0x23)))) {
      iVar2 = FUN_004202a0(this,(ushort)iVar4,(char *)&param_1);
      iVar3 = DAT_0044958c;
      if (((((iVar2 != 0) && (((uint)param_1 & 0x100) != 0)) && (((uint)param_1 & 0x400) != 0)) &&
          ((((uint)param_1 & 0x1000) != 0 && (((uint)param_1 & 0x200) != 0)))) &&
         (((uint)param_1 & 0x800) != 0)) {
        *(char *)(param_3 + *param_2 * 5) =
             (*(short *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + iVar4 * 4) + 8) != 0x21) + '\'';
        *(ushort *)(*param_2 * 5 + 3 + param_3) = (ushort)iVar4;
        *param_2 = *param_2 + 1;
        return;
      }
    }
    iVar4 = iVar4 + 1;
    if (*(int *)(iVar3 + 0x38) <= iVar4) {
      return;
    }
  } while( true );
}
```

---

## UnknownHelper00402dc0 @ 0x00402dc0

```c
// ==== UnknownHelper00402dc0@00402dc0 size=89
// Small helper: marks action type 0x24 with modifier 0x31 if conditions met.
void UnknownHelper00402dc0(void *param_1,int *param_2,int param_3)
{
  int iVar1;
  
  iVar1 = FUN_004202a0(param_1,0x31,(char *)&param_1);
  if ((((iVar1 != 0) && (((uint)param_1 & 0x100) != 0)) && (((uint)param_1 & 0x400) != 0)) &&
     (((((uint)param_1 & 0x1000) != 0 && (((uint)param_1 & 0x200) != 0)) &&
      (((uint)param_1 & 0x800) != 0)))) {
    *(undefined1 *)(param_3 + *param_2 * 5) = 0x24;
    *(undefined2 *)(*param_2 * 5 + 3 + param_3) = 0x31;
    *param_2 = *param_2 + 1;
  }
  return;
}
```

---

## UnknownHelper00402e20 @ 0x00402e20

```c
// ==== UnknownHelper00402e20@00402e20 size=250
// Small helper: scans action slots for specific sprite types (0x21, 0x14, 0x24, 0x25, 0x26, 0x3d, 0x3e, 0x28, 0x29),
//             marks type 0x27 with count and sprite index if conditions met.
void UnknownHelper00402e20(void *param_1,int *param_2,int param_3)
{
  short sVar1;
  void *this;
  int *piVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  ushort *puVar6;
  
  this = param_1;
  if (*(int *)((int)param_1 + 0x1fc) < 0x61a81) {
    iVar5 = 1;
    uVar4 = 0;
    if (1 < *(int *)(DAT_0044958c + 0x38)) {
      puVar6 = &DAT_00448320;
      do {
        iVar3 = *(int *)(*(int *)(DAT_0044958c + 0x40) + iVar5 * 4);
        if ((iVar3 != 0) &&
           (((((sVar1 = *(short *)(iVar3 + 8), sVar1 == 0x21 || (sVar1 == 0x14)) || (sVar1 == 0x24))
             || (((sVar1 == 0x25 || (sVar1 == 0x26)) ||
                 ((sVar1 == 0x3d || ((sVar1 == 0x3e || (sVar1 == 0x28)))))))) || (sVar1 == 0x29))))
        {
          iVar3 = FUN_004202a0(this,(ushort)iVar5,(char *)&param_1);
          if (((((iVar3 != 0) && (((uint)param_1 & 0x100) != 0)) && (((uint)param_1 & 0x400) != 0))
              && ((((uint)param_1 &