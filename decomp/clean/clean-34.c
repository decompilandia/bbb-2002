# Cleaned SoundEngine Functions

Map applied: `00436a70=SoundEngine_ComputeDistanceGain, 00436b50=SoundEngine_Play3DSound, 00436cd0=SoundEngine_PauseAll, 00436d10=SoundEngine_ResumeAll, 00436da0=SoundEngine_StopAll, 00436df0=SoundEngine_LoadSoundResource, 00436fc0=SoundEngine_UnloadSound, 00437290=SoundEngine_SetMasterVolume, 004374d0=SoundEngine_GetStatus, 00437520=SoundEngine_Init, 00437680=SoundEngine_Shutdown, 00437750=SoundEngine_Reset`

All `FUN_` calls matching the supplied map were already absent inside these bodies; unrelated `FUN_` calls are preserved. Types were tightened where obvious (`undefined4` status/boolean returns to `uint`, pointer parameters to `uint *`/`int *`).

---

## SoundEngine_ComputeDistanceGain @ 0x00436a70

```c
// ==== SoundEngine_ComputeDistanceGain @ 0x00436a70 size=219
void __thiscall SoundEngine_ComputeDistanceGain(void *this, uint param_1, uint param_2, int param_3, int param_4)
{
  int iVar1;

  if ((((param_1 != *(uint *)((int)this + 0x400)) || (param_3 != *(int *)((int)this + 0x408))) ||
       (param_2 != *(uint *)((int)this + 0x404))) || (param_4 != *(int *)((int)this + 0x40c))) {
    *(uint *)((int)this + 0x400) = ((int)param_1 < 1) - 1 & param_1;
    *(uint *)((int)this + 0x404) = ((int)param_2 < 1) - 1 & param_2;
    iVar1 = FUN_0042d9f0(DAT_0044b9fc, *(int *)((int)this + 0x434), 1);
    if (iVar1 + -1 <= param_3) {
      iVar1 = FUN_0042d9f0(DAT_0044b9fc, *(int *)((int)this + 0x434), 1);
      param_3 = iVar1 + -1;
    }
    *(int *)((int)this + 0x408) = param_3;
    iVar1 = FUN_0042d9f0(DAT_0044b9fc, *(int *)((int)this + 0x434), 2);
    if (iVar1 + -1 <= param_4) {
      iVar1 = FUN_0042d9f0(DAT_0044b9fc, *(int *)((int)this + 0x434), 2);
      param_4 = iVar1 + -1;
    }
    *(int *)((int)this + 0x40c) = param_4;
    *(uint *)((int)this + 0x450) = 1;
  }
  return;
}
```

## SoundEngine_Play3DSound @ 0x00436b50

```c
// ==== SoundEngine_Play3DSound @ 0x00436b50 size=377
void __thiscall SoundEngine_Play3DSound(void *this, uint param_1, uint param_2, uint param_3)
{
  int *piVar1;
  int iVar2;
  int local_10;
  int local_c;
  int local_8;
  int local_4;

  if ((*((unsigned char *)this) != '\0') &&
      (piVar1 = (int *)((int)this + 0x410),
       *(int *)((int)this + 0x410) != *(int *)((int)this + 0x418))) {
    local_10 = *piVar1;
    local_c = *(int *)((int)this + 0x414);
    local_8 = *(int *)((int)this + 0x418);
    local_4 = *(int *)((int)this + 0x41c);
    FUN_0042ece0(DAT_0044b9fc, param_1, &local_10);
    local_4 = local_c + 1;
    FUN_0042ece0(DAT_0044b9fc, param_2, &local_10);
    local_10 = *piVar1;
    local_8 = local_10 + 1;
    local_c = *(int *)((int)this + 0x414);
    local_4 = *(int *)((int)this + 0x41c);
    FUN_0042ece0(DAT_0044b9fc, param_2, &local_10);
    local_10 = *piVar1;
    local_8 = *(int *)((int)this + 0x418);
    local_4 = *(int *)((int)this + 0x41c);
    local_c = local_4 + -1;
    FUN_0042ece0(DAT_0044b9fc, param_2, &local_10);
    local_c = *(int *)((int)this + 0x414);
    local_8 = *(int *)((int)this + 0x418);
    local_10 = local_8 + -1;
    local_4 = *(int *)((int)this + 0x41c);
    FUN_0042ece0(DAT_0044b9fc, param_2, &local_10);
    if ((param_3 & 0x80) == 0) {
      if ((param_3 & 0x40) == 0) {
        iVar2 = *piVar1 + 3;
      } else {
        iVar2 = *(int *)((int)this + 0x418) + -3;
      }
    } else {
      iVar2 = (*(int *)((int)this + 0x418) - *piVar1) / 2 + *piVar1;
    }
    FUN_0042bb30(DAT_00448fb0, *(int *)((int)this + 0x430), (byte *)this, iVar2,
                  *(int *)((int)this + 0x414) + 3, *(int *)((int)this + 0x440), param_3 | 5, 0);
  }
  return;
}
```

## SoundEngine_PauseAll @ 0x00436cd0

```c
// ==== SoundEngine_PauseAll @ 0x00436cd0 size=63
uint __thiscall SoundEngine_PauseAll(void *this, uint *param_1)
{
  if (*(int *)((int)this + 0x410) == *(int *)((int)this + 0x418)) {
    return 0;
  }
  param_1[0] = *(uint *)((int)this + 0x410);
  param_1[1] = *(uint *)((int)this + 0x414);
  param_1[2] = *(uint *)((int)this + 0x418);
  param_1[3] = *(uint *)((int)this + 0x41c);
  return 1;
}
```

## SoundEngine_ResumeAll @ 0x00436d10

```c
// ==== SoundEngine_ResumeAll @ 0x00436d10 size=143
void __thiscall SoundEngine_ResumeAll(void *this, int *param_1)
{
  int iVar1;

  iVar1 = param_1[0];
  if (iVar1 < *(int *)((int)this + 0x400)) {
    param_1[2] = param_1[2] + (*(int *)((int)this + 0x400) - iVar1);
    param_1[0] = *(int *)((int)this + 0x400);
  } else if (*(int *)((int)this + 0x408) <= param_1[2]) {
    param_1[0] = (*(int *)((int)this + 0x408) - param_1[2]) + -1 + iVar1;
    param_1[2] = *(int *)((int)this + 0x408) + -1;
  }
  iVar1 = param_1[1];
  if (iVar1 < *(int *)((int)this + 0x404)) {
    param_1[3] = param_1[3] + (*(int *)((int)this + 0x404) - iVar1);
    param_1[1] = *(int *)((int)this + 0x404);
    return;
  }
  if (*(int *)((int)this + 0x40c) <= param_1[3]) {
    param_1[1] = (*(int *)((int)this + 0x40c) - param_1[3]) + -1 + iVar1;
    param_1[3] = *(int *)((int)this + 0x40c) + -1;
  }
  return;
}
```

## SoundEngine_StopAll @ 0x00436da0

```c
// ==== SoundEngine_StopAll @ 0x00436da0 size=80
void SoundEngine_StopAll(int *param_1, int *param_2, int *param_3)
{
  int iVar1;

  iVar1 = *param_2;
  if (*param_1 < *param_2) {
    iVar1 = *param_1;
  }
  *param_3 = iVar1;

  iVar1 = param_1[1];
  if (param_2[1] <= param_1[1]) {
    iVar1 = param_2[1];
  }
  param_3[1] = iVar1;

  iVar1 = param_1[2];
  if (param_1[2] <= param_2[2]) {
    iVar1 = param_2[2];
  }
  param_3[2] = iVar1;

  if (param_2[3] < param_1[3]) {
    param_3[3] = param_1[3];
    return;
  }
  param_3[3] = param_2[3];
  return;
}
```

## SoundEngine_LoadSoundResource @ 0x00436df0

```c
// ==== SoundEngine_LoadSoundResource @ 0x00436df0 size=464
void SoundEngine_LoadSoundResource(int param_1, int param_2, uint *param_3, uint *param_4, uint param_5, int param_6)
{
  /* body preserved faithfully from input; only function name changed */
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  int iVar15;
  uint uVar16;
  uint uVar17;
  uint local_24;

  do {
    uVar16 = param_5 >> 8 | param_5 << 0x18;
    uVar4 = param_5 ^ *param_3;
    uVar5 = uVar16 >> 8;
    uVar17 = uVar5 | (param_5 >> 8) << 0x18;
    puVar1 = param_3 + 1;
    puVar2 = param_3 + 2;
    puVar3 = param_3 + 3;
    param_3 = param_3 + 4;
    uVar10 = (uVar16 ^ *puVar1) + *(int *)(param_1 + (uVar4 & 0x7fc));
    uVar16 = (uVar17 ^ *puVar2) + *(int *)(param_1 + (uVar10 & 0x7fc));
    uVar17 = ((uVar17 >> 8 | uVar5 << 0x18) ^ *puVar3) + *(int *)(param_1 + (uVar16 & 0x7fc));
    uVar5 = (uVar4 >> 9 | uVar4 << 0x17) + *(int *)(param_1 + (uVar17 & 0x7fc));
    uVar4 = (uVar10 >> 9 | uVar10 * 0x800000) + *(int *)(param_1 + (uVar5 & 0x7fc));
    uVar11 = uVar4 >> 9 | uVar4 * 0x800000;
    uVar4 = (uVar16 >> 9 | uVar16 * 0x800000) + *(int *)(param_1 + (uVar4 & 0x7fc));
    uVar16 = uVar4 >> 9 | uVar4 * 0x800000;
    uVar4 = (uVar17 >> 9 | uVar17 * 0x800000) + *(int *)(param_1 + (uVar4 & 0x7fc));
    uVar10 = uVar4 >> 9 | uVar4 * 0x800000;
    uVar5 = (uVar5 >> 9 | uVar5 * 0x800000) + *(int *)(param_1 + (uVar4 & 0x7fc));
    uVar4 = uVar11 + *(int *)(param_1 + (uVar5 & 0x7fc));
    uVar12 = uVar4 >> 9 | uVar4 * 0x800000;
    uVar4 = uVar16 + *(int *)(param_1 + (uVar4 & 0x7fc));
    uVar17 = uVar4 >> 9 | uVar4 * 0x800000;
    uVar4 = uVar10 + *(int *)(param_1 + (uVar4 & 0x7fc));
    uVar8 = uVar4 >> 9 | uVar4 * 0x800000;
    uVar4 = (uVar5 >> 9 | uVar5 * 0x800000) + *(int *)(param_1 + (uVar4 & 0x7fc));
    local_24 = 1;
    do {
      uVar6 = uVar4 >> 9 | uVar4 << 0x17;
      uVar12 = uVar12 + *(int *)(param_1 + (uVar4 & 0x7fc)) ^ uVar6;
      uVar13 = uVar12 >> 9 | uVar12 << 0x17;
      uVar17 = (uVar17 ^ *(uint *)(param_1 + (uVar12 & 0x7fc))) + uVar13;
      uVar14 = (uVar4 & 0x7fc) + uVar17 & 0x7fc;
      uVar7 = uVar17 >> 9 | uVar17 * 0x800000;
      uVar4 = uVar8 + *(int *)(param_1 + uVar14) ^ uVar7;
      uVar17 = (uVar12 & 0x7fc) + uVar4 & 0x7fc;
      uVar9 = uVar4 >> 9 | uVar4 << 0x17;
      uVar4 = (uVar6 ^ *(uint *)(param_1 + uVar17)) + uVar9;
      uVar8 = uVar14 + uVar4 & 0x7fc;
      uVar13 = uVar13 ^ *(uint *)(param_1 + uVar8);
      uVar6 = uVar17 + uVar13 & 0x7fc;
      uVar12 = uVar13 >> 9 | uVar13 << 0x17;
      uVar7 = uVar7 + *(int *)(param_1 + uVar6);
      uVar17 = uVar7 >> 9 | uVar7 * 0x800000;
      uVar9 = uVar9 ^ *(uint *)(param_1 + (uVar8 + uVar7 & 0x7fc));
      uVar8 = uVar9 >> 9 | uVar9 << 0x17;
      uVar4 = (uVar4 >> 9 | uVar4 * 0x800000) + *(int *)(param_1 + (uVar6 + uVar9 & 0x7fc));
      iVar15 = local_24 * 0x10 + param_2;
      *param_4 = *param_4 ^ uVar12 + *(int *)(iVar15 + -0x10);
      param_4[1] = param_4[1] ^ uVar17 ^ *(uint *)(iVar15 + -0xc);
      param_4[2] = param_4[2] ^ uVar8 + *(int *)(iVar15 + -8);
      param_4[3] = param_4[3] ^ uVar4 ^ *(uint *)(iVar15 + -4);
      param_4 = param_4 + 4;
      iVar15 = param_6 + -0x10;
      if (iVar15 == 0 || param_6 < 0x10) {
        return;
      }
      uVar6 = uVar5;
      uVar7 = uVar16;
      if ((local_24 & 1) != 0) {
        uVar6 = uVar10;
        uVar7 = uVar11;
      }
      uVar12 = uVar12 + uVar7;
      uVar8 = uVar8 ^ uVar7;
      uVar17 = uVar17 ^ uVar6;
      uVar4 = uVar4 + uVar6;
      local_24 = local_24 + 1;
      param_6 = iVar15;
    } while (local_24 < 0x41);
  } while (1);
}
```

## SoundEngine_UnloadSound @ 0x00436fc0

```c
// ==== SoundEngine_UnloadSound @ 0x00436fc0 size=713
void SoundEngine_UnloadSound(uint *param_1, uint *param_2, uint *param_3, uint param_4)
{
  /* body preserved faithfully from input; only function name changed */
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint *puVar9;
  uint *puVar10;
  uint uVar11;
  uint local_164[8];
  uint local_144[5];
  uint local_130[7];
  uint local_114[20];
  uint local_c4[20];
  uint local_74[20];
  uint *local_24;
  uint *local_20;
  uint local_1c[4];
  uint local_c;
  int local_8;

  if (param_2 == (uint *)0x0) {
    *param_3 = 0x67452301;
    param_3[1] = 0xefcdab89;
    param_3[2] = 0x98badcfe;
    param_3[3] = 0x10325476;
    param_3[4] = 0xc3d2e1f0;
  } else {
    puVar2 = param_3;
    for (iVar4 = 5; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar2 = *param_2;
      param_2 = param_2 + 1;
      puVar2 = puVar2 + 1;
    }
  }
  local_24 = param_1;
  if (0 < (int)param_4) {
    local_20 = (uint *)((int)local_164 + param_4);
    uVar1 = -param_4;
    do {
      uVar1 = uVar1 + 0x40;
      if ((int)param_4 < 0x40) {
        puVar2 = local_24;
        puVar10 = local_164;
        for (uVar3 = param_4 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
          *puVar10 = *puVar2;
          puVar2 = puVar2 + 1;
          puVar10 = puVar10 + 1;
        }
        for (uVar3 = param_4 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
          *(unsigned char *)puVar10 = (unsigned char)*puVar2;
          puVar2 = (uint *)((int)puVar2 + 1);
          puVar10 = (uint *)((int)puVar10 + 1);
        }
        puVar9 = local_20;
        for (uVar3 = uVar1 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
          *puVar9 = 0;
          puVar9 = puVar9 + 1;
        }
        for (uVar3 = uVar1 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
          *(unsigned char *)puVar9 = 0;
          puVar9 = (uint *)((int)puVar9 + 1);
        }
      } else {
        puVar2 = local_24;
        puVar10 = local_164;
        for (iVar4 = 0x10; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar10 = *puVar2;
          puVar2 = puVar2 + 1;
          puVar10 = puVar10 + 1;
        }
      }
      puVar2 = local_164 + 2;
      iVar4 = 0x40;
      do {
        uVar3 = puVar2[0xb] ^ puVar2[6] ^ puVar2[-2] ^ *puVar2;
        puVar2[0xe] = uVar3 << 1 | (uint)((int)uVar3 < 0);
        puVar2 = puVar2 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
      local_8 = 0x14;
      puVar2 = param_3;
      puVar10 = local_1c;
      for (iVar4 = 5; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar10 = *puVar2;
        puVar2 = puVar2 + 1;
        puVar10 = puVar10 + 1;
      }
      param_2 = local_164;
      uVar3 = local_1c[0];
      do {
        local_1c[0] = uVar3;
        uVar5 = local_1c[2];
        uVar6 = local_1c[3];
        uVar3 = (~local_1c[1] & uVar6 | local_1c[1] & uVar5) + *param_2 + 0x5a827999 +
                (local_1c[0] << 5 | local_1c[0] >> 0x1b) + local_c;
        local_1c[2] = local_1c[1] >> 2 | local_1