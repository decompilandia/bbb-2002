```c
// 0041c2d0 ApplyAttackEffects
bool __thiscall ApplyAttackEffects(void *this, ushort unitIndex)
{
    int unitEntry;
    int statBase;
    uint counterResult;
    uint randValue;
    int threshold;
    uint index;

    index = (uint)unitIndex;
    if (799999 < *(int *)((int)this + index * 4 + 0x128)) {
        return true;
    }

    unitEntry = *(int *)(*(int *)(DAT_0044958c + 0x40) + index * 4);
    counterResult = TriggerCounterattacks(this, unitIndex, 0);
    statBase = *(int *)((int)this + 4);

    if ((short)counterResult == 0) {
        threshold = *(int *)(*DAT_004495c0 + 0x710);
        // hit-chance style calculation
        threshold = (((int)((*(int *)((int)this + index * 4 + 0x128) / 1000) * threshold +
                      ((5 - (uint)*(byte *)(statBase + 0x54d)) * *(int *)(*DAT_004495c0 + 0x70c) +
                       (*(byte *)(*(int *)(unitEntry + 4) + 0x54d) - 1) * *(int *)(*DAT_004495c0 + 0x714) +
                       (*(byte *)(statBase + 0x54e) - 1) * *(int *)(*DAT_004495c0 + 0x708)) * 0xfa) /
                    (*(int *)(*DAT_004495c0 + 0x708) + *(int *)(*DAT_004495c0 + 0x710) +
                     *(int *)(*DAT_004495c0 + 0x714) + *(int *)(*DAT_004495c0 + 0x70c))) * 0x1e) / 1000 + 0x14;
    } else {
        threshold = (((int)((*(int *)((int)this + index * 4 + 0x128) / 1000) * *(int *)(*DAT_004495c0 + 0x724) +
                      ((5 - (uint)*(byte *)(statBase + 0x54c)) * *(int *)(*DAT_004495c0 + 0x718) +
                       (5 - (uint)*(byte *)(statBase + 0x54d)) * *(int *)(*DAT_004495c0 + 0x720) +
                       (*(byte *)(*(int *)(unitEntry + 4) + 0x54d) - 1) * *(int *)(*DAT_004495c0 + 0x728) +
                       (*(byte *)(statBase + 0x54e) - 1) * *(int *)(*DAT_004495c0 + 0x71c)) * 0xfa) /
                    (*(int *)(*DAT_004495c0 + 0x71c) + *(int *)(*DAT_004495c0 + 0x724) +
                     *(int *)(*DAT_004495c0 + 0x728) + *(int *)(*DAT_004495c0 + 0x718) +
                     *(int *)(*DAT_004495c0 + 0x720))) * 0x1e) / 1000;
    }

    randValue = FUN_004378e0(DAT_004495ac, 100);
    return (int)randValue < threshold;
}

// 0041c4f0 TriggerCounterattacks
uint __thiscall TriggerCounterattacks(void *this, ushort unitIndex, int enableEffects)
{
    int *unitEntry;
    int *otherEntry;
    uint result;
    uint i;
    uint selfIndex;
    int *counterPtr;

    selfIndex = (uint)unitIndex;
    result = 0;
    i = 1;
    unitEntry = (int *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + selfIndex * 4) + 300);

    do {
        if ((((i != selfIndex) && ((&DAT_004491cc)[i] != '\0')) &&
             (i != *(ushort *)((int)this + 10))) &&
            (799999 < *unitEntry && (result = i, enableEffects != 0))) {
            otherEntry = *(int **)(*(int *)(DAT_0044958c + 0x40) + (i & 0xffff) * 4);
            *(undefined4 *)(otherEntry + 500 / 4) = 1; // iVar2 + 500 = 1
            otherEntry[100 + *(ushort *)((int)this + 10)]++; // iVar2 + 400 + target*4
            FUN_0041fb20(this, 1, (ushort)i, unitIndex, *(ushort *)((int)this + 10));
        }
        i++;
        unitEntry++;
    } while ((int)i < 0xd);

    counterPtr = (int *)((int)this + 300);
    i = 1;
    do {
        if (((i != *(ushort *)((int)this + 10)) &&
             ((&DAT_004491cc)[i] != '\0')) &&
            (i != selfIndex &&
             (799999 < *counterPtr && (result = i, enableEffects != 0)))) {
            otherEntry = *(int **)(*(int *)(DAT_0044958c + 0x40) + (i & 0xffff) * 4);
            *(undefined4 *)(otherEntry + 500 / 4) = 1;
            otherEntry[100 + selfIndex]++; // iVar2 + 400 + unitIndex*4
            FUN_0041fb20(this, 1, (ushort)i, *(ushort *)((int)this + 10), unitIndex);
        }
        i++;
        counterPtr++;
    } while ((int)i < 0xd);

    return CONCAT22((short)((uint)counterPtr >> 0x10), (short)result);
}

// 0041c640 ExecuteCombatTurn
void __fastcall ExecuteCombatTurn(int *param_1)
{
    int *unitEntry;
    int combatConstant;
    short sVar3;
    short sVar4;
    int iVar5;
    int iVar6;
    int iVar7;
    int iVar8;

    unitEntry = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
    combatConstant = GetCombatConstant((int)param_1);

    *(ushort *)((int)param_1 + 0xe) = 0x16 - (ushort)(combatConstant != 0);
    iVar7 = *(int *)(*DAT_004495c0 + 0xca8);
    param_1[0x8b] = 0;
    param_1[0x94] = iVar7;
    param_1[0x8a] = iVar7;
    param_1[0x87] = 0;
    iVar7 = FUN_004214c0(DAT_004495cc, 0, 4);
    param_1[0x86] = iVar7;
    param_1[0x88] = (param_1[0x94] * -2) / 3;
    *(int *)(unitEntry + 0x250 / 4) = param_1[0x94];
    *(int *)(unitEntry + 0x228 / 4) = param_1[0x94];
    param_1[0x8c] = 0;
    iVar7 = FUN_00437960(DAT_004495ac, (int)*(short *)(*DAT_004495c0 + 0x854),
                         (int)*(short *)(*DAT_004495c0 + 0x856));
    param_1[0x8d] = iVar7;
    param_1[0x8e] = 0;
    param_1[0x8f] = 0;
    param_1[0x90] = 0;
    iVar7 = FUN_00437960(DAT_004495ac, (int)*(short *)(*DAT_004495c0 + 0x858),
                         (int)*(short *)(*DAT_004495c0 + 0x85a));
    param_1[0x91] = iVar7;
    iVar7 = *DAT_004495c0;

    if (combatConstant == 0) {
        iVar7 = FUN_00437960(DAT_004495ac, (int)*(short *)(iVar7 + 0x864), (int)*(short *)(iVar7 + 0x866));
        param_1[0x92] = iVar7;
        sVar3 = *(short *)(*DAT_004495c0 + 0x862);
        sVar4 = *(short *)(*DAT_004495c0 + 0x860);
    } else {
        iVar7 = FUN_00437960(DAT_004495ac, (int)*(short *)(iVar7 + 0x860), (int)*(short *)(iVar7 + 0x862));
        param_1[0x92] = iVar7;
        sVar3 = *(short *)(*DAT_004495c0 + 0x866);
        sVar4 = *(short *)(*DAT_004495c0 + 0x864);
    }

    iVar7 = FUN_00437960(DAT_004495ac, (int)sVar4, (int)sVar3);
    unitEntry[0x248 / 4] = iVar7;
    iVar7 = unitEntry[0xd0 / 4];
    if (unitEntry[0xd0 / 4] < param_1[0x34]) {
        iVar7 = param_1[0x34];
    }
    FUN_0041a1c0(param_1 + 0x8d, iVar7);
    FUN_0041a1c0(param_1 + 0x91, iVar7);
    FUN_0041a1c0(param_1 + 0x92, iVar7);
    param_1[0x8d] = param_1[0x8d] / param_1[0x94];
    param_1[0x91] = param_1[0x91] / param_1[0x94];
    param_1[0x92] = param_1[0x92] / param_1[0x94];
    param_1[0x34] = param_1[0x34] + *(int *)(*DAT_004495c0 + 0xbe0);

    unitEntry[0x230 / 4] = 0;
    unitEntry[0x234 / 4] = param_1[0x8d];
    unitEntry[0x238 / 4] = 0;
    unitEntry[0x23c / 4] = 0;
    unitEntry[0x240 / 4] = 0;

    iVar8 = FUN_00437960(DAT_004495ac, (int)*(short *)(*DAT_004495c0 + 0x85c),
                         (int)*(short *)(*DAT_004495c0 + 0x85e));
    unitEntry[0x244 / 4] = iVar8;
    FUN_0041a1c0(&unitEntry[0x244 / 4], iVar7);
    FUN_0041a1c0(&unitEntry[0x248 / 4], iVar7);
    unitEntry[0x244 / 4] = unitEntry[0x244 / 4] / unitEntry[0x250 / 4];
    unitEntry[0x248 / 4] = unitEntry[0x248 / 4] / unitEntry[0x250 / 4];
    unitEntry[0xd0 / 4] = unitEntry[0xd0 / 4] + *(int *)(*DAT_004495c0 + 0xbe0);

    iVar7 = *(int *)(*(int *)(DAT_0044958c + 0x40) + 0x34);
    if (combatConstant == 0) {
        param_1[0x93] = (int)*(short *)(*DAT_004495c0 + 0xb1a);
        sVar3 = *(short *)(*DAT_004495c0 + 0xb18);
    } else {
        param_1[0x93] = (int)*(short *)(*DAT_004495c0 + 0xb18);
        sVar3 = *(short *)(*DAT_004495c0 + 0xb1a);
    }
    unitEntry[0x24c / 4] = (int)sVar3;

    iVar6 = *(int *)(iVar7 + 0x3c);
    FUN_0041a1c0(param_1 + 0x93, iVar6);
    FUN_0041a1c0(&unitEntry[0x24c / 4], iVar6);
    *(int *)(iVar7 + 0x3c) = *(int *)(iVar7 + 0x3c) + *(int *)(*DAT_004495c0 + 0xbe0);

    (**(code **)(*param_1 + 0x50))(0, 4);
    FUN_004210a0(param_1, (uint)(6 < *(ushort *)((int)param_1 + 10)), (short)param_1[0x95]);
    *(byte *)((int)param_1 + 0x12) &= 0xfe;
    *(byte *)(unitEntry + 0x12 / 4) &= 0xfe; // preserves original byte-flag intent
}

// 0041c9d0 UpdateCombatState
undefined4 __fastcall UpdateCombatState(int *param_1)
{
    int *unitEntry;
    int iVar2;
    undefined4 uVar3;
    int iVar4;

    FUN_0041a090(param_1, 1);
    iVar4 = param_1[0x8a];
    unitEntry = *(int **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
    param_1[0x8a] = iVar4 - 1;
    unitEntry[0x8a] = iVar4 - 1;
    iVar4 = param_1[0x8a];

    if (iVar4 < 1) {
        *(byte *)((int)param_1 + 0x12) |= 1;
        *(byte *)((int)unitEntry + 0x12) |= 1;
        return 0;
    }

    iVar2 = param_1[0x8b];
    if (iVar2 == 0) {
        if ((param_1[0x94] << 1) / 3 <= iVar4) {
            return 1;
        }
        (**(code **)(*param_1 + 0x50))(0, 4);
        FUN_004210a0(param_1, (uint)(6 < *(ushort *)((int)param_1 + 10)), (short)param_1[0x95]);
    } else if (iVar2 == 1) {
        if (param_1[0x94] >> 1 <= iVar4) {
            return 1;
        }
        if (*(short *)((int)param_1 + 0xe) != 0x15) {
            iVar4 = *unitEntry;
            uVar3 = (**(code **)(*param_1 + 0x48))(0);
            (**(code **)(iVar4 + 0x5c))(0, uVar3);
            unitEntry[0x87] = 0;
            iVar4 = FUN_004214c0(DAT_004495cc, 0, 5);
            unitEntry[0x86] = iVar4;
            unitEntry[0x88] = -(param_1[0x94] >> 1);
            FUN_004210a0(param_1, 0xf - (uint)(*(ushort *)(param_1 + 0x95) < 7),
                         *(ushort *)(param_1 + 0x95));
            unitEntry[0x89] = 1;
            param_1[0x8b]++;
            return 1;
        }
        (**(code **)(*unitEntry + 0x50))(0, 0xe);
        unitEntry[0x87] = 0;
        iVar4 = FUN_004214c0(DAT_004495cc, 0, 0x11);
        unitEntry[0x86] = iVar4;
        unitEntry[0x88] = -(param_1[0x94] >> 1);
        unitEntry[0x89] = 0;
        param_1[0x8b]++;
        return 1;
    } else if (iVar2 == 2) {
        if (param_1[0x94] / 3 <= iVar4) {
            return 1;
        }
        if (*(short *)((int)param_1 + 0xe) == 0x15) {
            uVar3 = (**(code **)(*unitEntry + 0x48))(0);
            (**(code **)(unaff_EBX + 0x5c))(0, uVar3); // preserved from source; unaff_EBX is not declared in cleaned signature
            param_1[0x8b]++;
            return 1;
        }
    }

    param_1[0x8b]++;
    return 1;
}

// 0041cbd0 GetCombatConstant
undefined4 __fastcall GetCombatConstant(int param_1)
{
    return *(undefined4 *)(param_1 + 500);
}

// 0041cbe0 RenderCombatOverlay
void __fastcall RenderCombatOverlay(int *param_1)
{
    int *overlayUnit;
    void *this;
    bool hasTarget;
    undefined3 extraout_var;
    int iVar3;
    int iVar4;
    int iVar5;
    int iVar6;

    this = *(void **)(*(int *)(DAT_0044958c + 0x40) + (uint)*(ushort *)(param_1 + 0x95) * 4);
    hasTarget = ClampCombatIndex(this, (uint)*(ushort *)((int)param_1 + 10));
    iVar3 = CONCAT31(extraout_var, hasTarget);

    *(ushort *)((int)param_1 + 0xe) = 0x18 - (ushort)(iVar3 != 0);
    iVar4 = *(int *)(*DAT_004495c0 + 0xcac);
    param_1[0x8b] = 0;
    param_1[0x94] = iVar4;
    param_1[0x8a] = iVar4;
    param_1[0x87] = 0;
    iVar4 = FUN_004214c0(DAT_004495cc, 0, 8);
    param_1[0x86] = iVar4;
    param_1[0x88] = -(param_1[0x94] >> 1);
    param_1[0x89] = 0;
    overlayUnit = (int *)this;
    *(int *)((int)this + 0x250) = param_1[0x94];
    *(int *)((int)this + 0x228) = param_1[0x94];
    param_1[0x8c] = 0;

    if (iVar3 == 0) {
        param_1[0x8d] = 0;
    } else {
        param_1[0x8d] = FUN_00437960(DAT_004495ac, (int)*(short *)(*DAT_004495c0 + 0x868),
                                     (int)*(short *)(*DAT_004495c0 + 0x86a));
    }
    param_1[0x8e] = 0;
    param_1[0x8f] = 0;
    param_1[0x90] = 0;

    if (iVar3 == 0) {
        param_1[0x91] = 0;
    } else {
        param_1[0x91] = FUN_00437960(DAT_004495ac, (int)*(short *)(*DAT_004495c0 + 0x86c),
                                     (int)*(short *)(*DAT_004495c0 + 0x86e));
    }

    if (iVar3 == 0) {
        param_1[0x92] = 0;
    } else {
        param_1[0x92] = FUN_00437960(DAT_004495ac, (int)*(short *)(*DAT_004495c0 + 0x874),
                                     (int)*(short *)(*DAT_004495c0 + 0x876));
    }

    iVar4 = param_1[0x35];
    if (iVar3 != 0) {
        FUN_0041a1c0(param_1 + 0x8d, iVar4);
        FUN_0041a1c0(param_1 + 0x91, iVar4);
        FUN_0041a1c0(param_1 + 0x92, iVar4);
    }
    param_1[0x8d] /= param_1[0x94];
    param_1[0x91] /= param_1[0x94];
    param_1[0x92] /= param_1[0x94];

    param_1[0x35] += *(int *)(*DAT_004495c0 + 0xbe4);
    *(int *)((int)this + 0x230) = 0;
    *(int *)((int)this + 0x234) = param_1[0x8d];
    *(int *)((int)this + 0x238) = 0;
    *(int *)((int)this + 0x23c) = 0;
    *(int *)((int)this + 0x240) = 0;

    iVar5 = 0;
    if (iVar3 != 0) {
        iVar5 = FUN_00437960(DAT_004495ac, (int)*(short *)(*DAT_004495c0 + 0x870),
                             (int)*(short *)(*DAT_004495c0 + 0x872));
    }
    *(int *)((int)this + 0x244) = iVar5;

    if (iVar3 == 