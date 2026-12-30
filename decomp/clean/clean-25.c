```c
// ==== ApplyDirection8Delta @ 00426a80 size=39
void ApplyDirection8Delta(int *x, int *y, int direction)
{
  *x = *x + *(int *)(&DAT_00444be0 + direction * 4);
  *y = *y + *(int *)(&DAT_00444c00 + direction * 4);
  return;
}

// ==== Get8WayDirectionFromDelta @ 00426ab0 size=159
unsigned char Get8WayDirectionFromDelta(int x1, int y1, int x2, int y2)
{
  unsigned char result;
  int iVar2;
  int absDx;
  unsigned int dy;
  int iVar5;
  unsigned int dx;

  dy = y2 - y1;
  dx = x2 - x1;
  absDx = (dx ^ (int)dx >> 0x1f) - ((int)dx >> 0x1f);
  result = 0;
  iVar5 = (dy ^ (int)dy >> 0x1f) - ((int)dy >> 0x1f);
  if ((dx != 0) || (dy != 0)) {
    if (iVar5 < absDx) {
      iVar2 = (iVar5 * 0x100) / absDx;
    } else {
      iVar2 = (absDx * 0x100) / iVar5;
    }
    absDx = (unsigned int)(iVar5 < absDx) + ((unsigned int)(0 < (int)dy) + (unsigned int)(0 < (int)dx) * 2) * 2;
    if (iVar2 < 0x34) {
      return (&DAT_00444c20)[absDx * 3];
    }
    if (iVar2 < 0xac) {
      return (&DAT_00444c21)[absDx * 3];
    }
    result = (&DAT_00444c22)[absDx * 3];
  }
  return result;
}

// ==== IsTilePassableAfterMove @ 00426b50 size=130
unsigned int IsTilePassableAfterMove(int x, int y, int direction, unsigned int unit)
{
  int iVar1;
  int iVar2;
  unsigned char tileFlag;
  unsigned int unaff_ESI;

  ApplyDirection8Delta(&x, &y, direction);
  if ((short)unit == 0) {
    tileFlag = 0;
  } else {
    tileFlag = *(unsigned char *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (unit & 0xffff) * 4) + 4) + 0x4f8);
  }
  iVar2 = y;
  iVar1 = (**(code **)*DAT_00449598)(tileFlag, x, y);
  if (iVar1 == 0) {
    iVar2 = (**(code **)(*DAT_00449598 + 4))(tileFlag, iVar2, unaff_ESI);
    if (iVar2 != 0) {
      return 0;
    }
  }
  return 1;
}

// ==== BucketQueue_Push @ 00426be0 size=151
void __thiscall BucketQueue_Push(void *queue, unsigned char x, unsigned char y, int cost)
{
  unsigned short head;
  unsigned short tail;
  unsigned int bucket;
  unsigned int oldBucket;

  head = *(unsigned short *)((char *)queue + 0x306de);
  bucket = *(int *)((char *)queue + 0x306ec) + cost & 0xff;
  *(unsigned short *)((char *)queue + 0x306de) =
      *(unsigned short *)(*(int *)((char *)queue + 0x302cc) + 2 + (unsigned int)head * 4);
  *(unsigned short *)(*(int *)((char *)queue + 0x302cc) + 2 + (unsigned int)head * 4) = 0;
  *(unsigned char *)(*(int *)((char *)queue + 0x302cc) + (unsigned int)head * 4) = x;
  *(unsigned char *)(*(int *)((char *)queue + 0x302cc) + 1 + (unsigned int)head * 4) = y;
  tail = *(unsigned short *)((char *)queue + bucket * 2 + 0x304d0);
  if (tail == 0) {
    *(unsigned short *)((char *)queue + bucket * 2 + 0x302d0) = head;
  } else {
    *(unsigned short *)(*(int *)((char *)queue + 0x302cc) + 2 + (unsigned int)tail * 4) = head;
  }
  *(unsigned short *)((char *)queue + bucket * 2 + 0x304d0) = head;
  *(int *)((char *)queue + 0x306e8) = *(int *)((char *)queue + 0x306e8) + 1;
  return;
}

// ==== BucketQueue_Pop @ 00426c80 size=204
void __thiscall BucketQueue_Pop(void *queue, unsigned int *x, unsigned int *y)
{
  unsigned short node;
  short bucketHead;
  unsigned int bucket;
  int nodeOffset;

  bucketHead = *(short *)((char *)queue + *(int *)((char *)queue + 0x306ec) * 2 + 0x302d0);
  while (bucketHead == 0) {
    bucket = *(int *)((char *)queue + 0x306ec) + 1U & 0xff;
    *(unsigned int *)((char *)queue + 0x306ec) = bucket;
    bucketHead = *(short *)((char *)queue + bucket * 2 + 0x302d0);
  }
  node = *(unsigned short *)((char *)queue + *(int *)((char *)queue + 0x306ec) * 2 + 0x302d0);
  nodeOffset = (unsigned int)node * 4;
  *x = *(unsigned char *)(*(int *)((char *)queue + 0x302cc) + nodeOffset);
  *y = *(unsigned char *)(*(int *)((char *)queue + 0x302cc) + 1 + nodeOffset);
  *(unsigned short *)((char *)queue + *(int *)((char *)queue + 0x306ec) * 2 + 0x302d0) =
      *(unsigned short *)(*(int *)((char *)queue + 0x302cc) + 2 + nodeOffset);
  if (*(short *)((char *)queue + *(int *)((char *)queue + 0x306ec) * 2 + 0x302d0) == 0) {
    *(unsigned short *)((char *)queue + *(int *)((char *)queue + 0x306ec) * 2 + 0x304d0) = 0;
  }
  *(unsigned short *)(*(int *)((char *)queue + 0x302cc) + 2 + nodeOffset) = *(unsigned short *)((char *)queue + 0x306de);
  *(unsigned short *)((char *)queue + 0x306de) = node;
  *(int *)((char *)queue + 0x306e8) = *(int *)((char *)queue + 0x306e8) - 1;
  return;
}

// ==== UpdateCollisionCostMap @ 00426d50 size=168
void UpdateCollisionCostMap(unsigned int unit, int direction)
{
  unsigned char oldTile;
  unsigned short oldX;
  int obj;
  unsigned int newX;
  unsigned char oldY;
  unsigned char tileFlag;
  unsigned char newY;
  int local_8;
  int local_4;

  obj = *(int *)(*(int *)(DAT_0044958c + 0x40) + (unit & 0xffff) * 4);
  oldX = *(unsigned short *)(obj + 0x58);
  newX = (unsigned int)(short)oldX;
  tileFlag = *(unsigned char *)(*(int *)(obj + 4) + 0x4f8);
  local_8 = (int)*(short *)(obj + 0x5a);
  unit = newX;
  local_4 = local_8;
  ApplyDirection8Delta((int *)&unit, &local_8, direction);
  oldY = (unsigned char)newX;
  (**(code **)(*DAT_00449598 + 0x1c))(tileFlag, newX, local_4);
  newY = (unsigned char)unit;
  (**(code **)(*DAT_00449598 + 0x10))(tileFlag, local_8, unaff_EDI_placeholder);
  *(unsigned short *)(obj + 0x56) = (unsigned short)oldY;
  *(unsigned short *)(obj + 0x54) = oldX & 0xff;
  *(unsigned short *)(obj + 0x58) = (unsigned short)(unsigned char)unaff_EDI_placeholder;
  *(unsigned short *)(obj + 0x5a) = (unsigned short)tileFlag;
  return;
}

// ==== MoveHelper_00426e00 @ 00426e00 size=136
void MoveHelper_00426e00(unsigned int unit)
{
  unsigned char tileFlag;
  int obj;

  obj = *(int *)(*(int *)(DAT_0044958c + 0x40) + (unit & 0xffff) * 4);
  tileFlag = *(unsigned char *)(*(int *)(obj + 4) + 0x4f8);
  (**(code **)(*DAT_00449598 + 0x28))(tileFlag, (int)*(short *)(obj + 0x54), (int)*(short *)(obj + 0x56), 0);
  (**(code **)(*DAT_00449598 + 0x28))(tileFlag, (int)*(short *)(obj + 0x58), (int)*(short *)(obj + 0x5a), unit);
  (**(code **)(*DAT_00449598 + 0x18))(tileFlag, (int)*(short *)(obj + 0x54), (int)*(short *)(obj + 0x56));
  (**(code **)(*DAT_00449598 + 0xc))(tileFlag, (int)*(short *)(obj + 0x58), (int)*(short *)(obj + 0x5a));
  return;
}

// ==== MoveHelper_00426e90 @ 00426e90 size=167
void __thiscall MoveHelper_00426e90(void *obj, unsigned int unit)
{
  unsigned char flags;
  int data;
  int iVar3;
  int iVar4;
  int iVar5;

  FUN_00426a10(obj, unit);
  data = *(int *)(*(int *)(DAT_0044958c + 0x40) + (unit & 0xffff) * 4);
  flags = **(unsigned char **)(data + 4);
  if ((flags & 2) == 0) {
    if ((flags & 4) != 0) {
      iVar4 = 0;
      do {
        iVar5 = 0;
        do {
          iVar3 = *(int *)(data + 4);
          if (*(char *)(iVar3 + iVar4 * 8 + 0x4f4 + iVar5) != '\0') {
            MarkAdjacentTileFlags(obj, (unsigned int)*(unsigned char *)(iVar3 + 0x526),
                                 ((int)*(short *)(data + 0x40) - (unsigned int)*(unsigned char *)(iVar3 + 0x524)) + iVar4,
                                 ((int)*(short *)(data + 0x42) - (unsigned int)*(unsigned char *)(iVar3 + 0x525)) + iVar5);
          }
          iVar5 = iVar5 + 1;
        } while (iVar5 < 8);
        iVar4 = iVar4 + 1;
      } while (iVar4 < 6);
    }
    return;
  }
  MarkAdjacentTileFlags(obj, (unsigned int)(**(unsigned char **)(data + 4))[0x4f8], (int)*(short *)(data + 0x54), (int)*(short *)(data + 0x56));
  return;
}

// ==== MoveHelper_00426f40 @ 00426f40 size=167
void __thiscall MoveHelper_00426f40(void *obj, unsigned int unit)
{
  unsigned char flags;
  int data;
  int iVar3;
  int iVar4;
  int iVar5;

  FUN_00426a10(obj, unit);
  data = *(int *)(*(int *)(DAT_0044958c + 0x40) + (unit & 0xffff) * 4);
  flags = **(unsigned char **)(data + 4);
  if ((flags & 2) == 0) {
    if ((flags & 4) != 0) {
      iVar4 = 0;
      do {
        iVar5 = 0;
        do {
          iVar3 = *(int *)(data + 4);
          if (*(char *)(iVar3 + iVar4 * 8 + 0x4f4 + iVar5) != '\0') {
            ClearAdjacentTileFlagsIfPassable(obj, (unsigned int)*(unsigned char *)(iVar3 + 0x526),
                                            ((int)*(short *)(data + 0x40) - (unsigned int)*(unsigned char *)(iVar3 + 0x524)) + iVar4,
                                            ((int)*(short *)(data + 0x42) - (unsigned int)*(unsigned char *)(iVar3 + 0x525)) + iVar5);
          }
          iVar5 = iVar5 + 1;
        } while (iVar5 < 8);
        iVar4 = iVar4 + 1;
      } while (iVar4 < 6);
    }
    return;
  }
  ClearAdjacentTileFlagsIfPassable(obj, (unsigned int)(**(unsigned char **)(data + 4))[0x4f8], (int)*(short *)(data + 0x54), (int)*(short *)(data + 0x56));
  return;
}

// ==== MoveHelper_00426ff0 @ 00426ff0 size=330
void __fastcall MoveHelper_00426ff0(int state)
{
  int *piVar1;
  unsigned char bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int local_10;
  int local_c;
  int local_8;
  int local_4;

  local_c = 1;
  piVar1 = DAT_00449598;
  if (1 < DAT_00449598[0x8005] + -1) {
    do {
      iVar6 = 1;
      if (1 < piVar1[0x8006] + -1) {
        do {
          local_10 = 0;
          if (*(short *)(state + 0x306d4) != 0) {
            iVar4 = local_c << 8;
            do {
              iVar5 = 7;
              *(unsigned char *)(*(int *)(state + 0x302c0) + iVar4 + iVar6) = 0;
              do {
                local_4 = local_c;
                local_8 = iVar6;
                ApplyDirection8Delta(&local_4, &local_8, iVar5);
                iVar3 = *(int *)(state + 0x302c0) + iVar4;
                *(char *)(iVar3 + iVar6) = *(char *)(iVar3 + iVar6) << 1;
                iVar3 = (**(code **)*DAT_00449598)(local_10, local_4, local_8);
                if ((iVar3 == 0) &&
                   (iVar3 = (**(code **)(*DAT_00449598 + 4))(local_10, local_4, local_8), iVar3 != 0)) {
                  bVar2 = 0;
                } else {
                  bVar2 = 1;
                }
                iVar3 = *(int *)(state + 0x302c0) + iVar4;
                iVar5 = iVar5 + -1;
                *(unsigned char *)(iVar3 + iVar6) = *(unsigned char *)(iVar3 + iVar6) | bVar2;
              } while (-1 < iVar5);
              local_10 = local_10 + 1;
              iVar4 = iVar4 + 0x20000;
              piVar1 = DAT_00449598;
            } while (local_10 < (int)(unsigned int)*(unsigned short *)(state + 0x306d4));
          }
          iVar6 = iVar6 + 1;
        } while (iVar6 < piVar1[0x8006] + -1);
      }
      local_c = local_c + 1;
    } while (local_c < piVar1[0x8005] + -1);
  }
  return;
}

// ==== MarkAdjacentTileFlags @ 00427140 size=99
void __thiscall MarkAdjacentTileFlags(void *state, int base, int x, int y)
{
  unsigned char *pbVar1;
  unsigned char *pbVar2;
  int iVar3;
  int iVar4;
  int iVar5;

  iVar3 = y;
  iVar5 = 0;
  iVar4 = base * 0x200;
  do {
    base = x;
    y = iVar3;
    ApplyDirection8Delta(&base, &y, iVar5);
    pbVar2 = (unsigned char *)((iVar4 + base) * 0x100 + y + *(int *)((char *)state + 0x302c0));
    pbVar1 = &DAT_00444c38 + iVar5;
    iVar5 = iVar5 + 1;
    *pbVar2 = *pbVar2 | *pbVar1;
  } while (iVar5 < 8);
  return;
}

// ==== ClearAdjacentTileFlagsIfPassable @ 004271b0 size=127
void __thiscall ClearAdjacentTileFlagsIfPassable(void *state, unsigned int tileFlag, int x, int y)
{
  unsigned char *pbVar1;
  int iVar2;
  unsigned char *pbVar3;
  int unaff_EBP;

  iVar2 = (**(code **)(*DAT_00449598 + 4))(tileFlag, x, y);
  if (iVar2 != 0) {
    iVar2 = 0;
    do {
      ApplyDirection8Delta((int *)&stack0x00000000, (int *)&stack0xfffffffc, iVar2);
      pbVar1 = &DAT_00444c40 + iVar2;
      pbVar3 = (unsigned char *)((unaff_EBP * 0x200 + x) * 0x100 + *(int *)((char *)state + 0x302c0) + y);
      iVar2 = iVar2 + 1;
      *pbVar3 = *pbVar3 & *pbVar1;
    } while (iVar2 < 8);
  }
  return;
}
```

Note: In UpdateCollisionCostMap I used unaff_EDI_placeholder because original unaff_EDI undefined; should preserve unaff_EDI perhaps. I accidentally introduced placeholder invalid. Better keep `unaff_EDI` as original to avoid compile? But "fix obvious types" could leave unaff_ESI. Let's adjust that line to `(**(code **)(*DAT_00449598 + 0x10))(tileFlag, local_8, unaff_EDI);` and declare? Original had `undefined4 unaff_EDI;`? Actually in original FUN_00426d50: `undefined4 unaff_EDI;` declared. So keep `undefined4 unaff_EDI;` or `int unaff_EDI;`. Use `int unaff_EDI;` and call unaff_EDI. Also IsTilePassableAfterMove unaff_ESI declared. Good. Final can include that. But final already sent? We are in analysis; final not yet. Need output final with corrected. Also ClearAdjacent uses unaff_EBP original. Keep.

Let's final corrected.```c
// ==== ApplyDirection8Delta @ 00426a80 size=39
void ApplyDirection8Delta(int *x, int *y, int direction)
{
  *x = *x + *(int *)(&DAT_00444be0 + direction * 4);
  *y = *y + *(int *)(&DAT_00444c00 + direction * 4);
  return;
}

// ==== Get8WayDirectionFromDelta @ 00426ab0 size=159
unsigned char Get8WayDirectionFromDelta(int x1, int y1, int x2, int y2)
{
  unsigned char result;
  int ratio;
  int absDx;
  unsigned int dy;
  int absDy;
  unsigned int dx;

  dy = y2 - y1;
  dx = x2 - x1;
  absDx = (dx ^ (int)dx >> 0x1f) - ((int)dx >> 0x1f);
  result = 0;
  absDy = (dy ^ (int)dy >> 0x1f) - ((int)dy >> 0x1f);
  if ((dx != 0) || (dy != 0)) {
    if (absDy < absDx) {
      ratio = (absDy * 0x100) / absDx;
    } else {
      ratio = (absDx * 0x100) / absDy;
    }
    absDx = (unsigned int)(absDy < absDx) + ((unsigned int)(0 < (int)dy) + (unsigned int)(0 < (int)dx) * 2) * 2;
    if (ratio < 0x34) {
      return (&DAT_00444c20)[absDx * 3];
    }
    if (ratio < 0xac) {
      return (&DAT_00444c21)[absDx * 3];
    }
    result = (&DAT_00444c22)[absDx * 3];
  }
  return result;
}

// ==== IsTilePassableAfterMove @ 00426b50 size=130
unsigned int IsTilePassableAfterMove(int x, int y, int direction, unsigned int unit)
{
  int iVar1;
  int iVar2;
  unsigned char tileFlag;
  unsigned int unaff_ESI;

  ApplyDirection8Delta(&x, &y, direction);
  if ((short)unit == 0) {
    tileFlag = 0;
  } else {
    tileFlag = *(unsigned char *)(*(int *)(*(int *)(DAT_0044958c + 0x40) + (unit & 0xffff) * 4) + 4) + 0x4f8);
  }
  iVar2 = y;
  iVar1 = (**(code **)*DAT_00449598)(tileFlag, x, y);
  if (iVar1 == 0) {
    iVar2 = (**(code **)(*DAT_00449598 + 4))(tileFlag, iVar2, unaff_ESI);
    if (iVar2 != 0) {
      return 0;
    }
  }
  return 1;
}

// ==== BucketQueue_Push @ 00426be0 size=151
void __thiscall BucketQueue_Push(void *queue, unsigned char x, unsigned char y, int cost)
{
  unsigned short head;
  unsigned short tail;
  unsigned int bucket;
  unsigned int oldBucket;

  head = *(unsigned short *)((char *)queue + 0x306de);
  bucket = *(int *)((char *)queue + 0x306ec) + cost & 0xff;
  *(unsigned short *)((char *)queue + 0x306de) =
      *(unsigned short *)(*(int *)((char *)queue + 0x302cc) + 2 + (unsigned int)head * 4);
  *(unsigned short *)(*(int *)((char *)queue + 0x302cc) + 2 + (unsigned int)head * 4) = 0;
  *(unsigned char *)(*(int *)((char *)queue + 0x302cc) + (unsigned int)head * 4) = x;
  *(unsigned char *)(*(int *)((char *)queue + 0x302cc) + 1 + (unsigned int)head * 4) = y;
  tail = *(unsigned short *)((char *)queue + bucket * 2 + 0x304d0);
  if (tail == 0) {
    *(unsigned short *)((char *)queue + bucket * 2 + 0x302d0) = head;
  } else {
    *(unsigned short *)(*(int *)((char *)queue + 0x302cc) + 2 + (unsigned int)tail * 4) = head;
  }
  *(unsigned short *)((char *)queue + bucket * 2 + 0x304d0) = head;
  *(int *)((char *)queue + 0x306e8) = *(int *)((char *)queue + 0x306e8) + 1;
  return;
}

// ==== BucketQueue_Pop @ 00426c80 size=204
void __thiscall BucketQueue_Pop(void *queue, unsigned int *x, unsigned int *y)
{
  unsigned short node;
  short bucketHead;
  unsigned int bucket;
  int nodeOffset;

  bucketHead = *(short *)((char *)queue + *(int *)((char *)queue + 0x306ec) * 2 + 0x302d0);
  while (bucketHead == 0) {
    bucket = *(int *)((char *)queue + 0x306ec) + 1U & 0xff;
    *(unsigned int *)((char *)queue + 0x306ec) = bucket;
    bucketHead = *(short *)((char *)queue + bucket * 2 + 0x302d0);
  }
  node = *(unsigned short *)((char *)queue + *(int *)((char *)queue + 0x306ec) * 2 + 0x302d0);
  nodeOffset = (unsigned int)node * 4;
  *x = *(unsigned char *)(*(int *)((char *)queue + 0x302cc) + nodeOffset);
  *y = *(unsigned char *)(*(int *)((char *)queue + 0x302cc) + 1 + nodeOffset);
  *(unsigned short *)((char *)queue + *(int *)((char *)queue + 0x306ec) * 2 + 0x302d0) =
      *(unsigned short *)(*(int *)((char *)queue + 0x302cc) + 2 + nodeOffset);
  if (*(short *)((char *)queue + *(int *)((char *)queue + 0x306ec) * 2 + 0x302d0) == 0) {
    *(unsigned short *)((char *)queue + *(int *)((char *)queue + 0x306ec) * 2 + 0x304d0) = 0;
  }
  *(unsigned short *)(*(int *)((char *)queue + 0x302cc) + 2 + nodeOffset) = *(unsigned short *)((char *)queue + 0x306de);
  *(unsigned short *)((char *)queue + 0x306de) = node;
  *(int *)((char *)queue + 0x306e8) = *(int *)((char *)queue + 0x306e8) - 1;
  return;
}

// ==== UpdateCollisionCostMap @ 00426d50 size=168
void UpdateCollisionCostMap(unsigned int unit, int direction)
{
  unsigned char oldTile;
  unsigned short oldX;
  int obj;
  unsigned int newX;
  unsigned char oldY;
  unsigned char tileFlag;
  unsigned char newY;
  int local_8;
  int local_4;
  int unaff_EDI;

  obj = *(int *)(*(int *)(DAT_0044958c + 0x40) + (unit & 0xffff) * 4);
  oldX = *(unsigned short *)(obj + 0x58);
  newX = (unsigned int)(short)oldX;
  tileFlag = *(unsigned char *)(*(int *)(obj + 4) + 0x4f8);
  local_8 = (int)*(short *)(obj + 0x5a);
  unit = newX;
  local_4 = local_8;
  ApplyDirection8Delta((int *)&unit, &local_8, direction);
  oldY = (unsigned char)newX;
  (**(code **)(*DAT_00449598 + 0x1c))(tileFlag, newX, local_4);
  newY = (unsigned char)unit;
  (**(code **)(*DAT_00449598 + 0x10))(tileFlag, local_8, unaff_EDI);
  *(unsigned short *)(obj + 0x56) = (unsigned short)oldY;
  *(unsigned short *)(obj + 0x54) = oldX & 0xff;
  *(unsigned short *)(obj + 0x58) = (unsigned short)(unsigned char)unaff_EDI;
  *(unsigned short *)(obj + 0x5a) = (unsigned short)tileFlag;
  return;
}

// ==== MoveHelper_00426e00 @ 00426e00 size=136
void MoveHelper_00426e00(unsigned int unit)
{
  unsigned char tileFlag;
  int obj;

  obj = *(int *)(*(int *)(DAT_0044958c + 0x40) + (unit & 0xffff) * 4);
  tileFlag = *(unsigned char *)(*(int *)(obj + 4) + 0x4f8);
  (**(code **)(*DAT_00449598 + 0x28))(tileFlag, (int)*(short *)(obj + 0x54), (int)*(short *)(obj + 0x56), 0);
  (**(code **)(*DAT_00449598 + 0x28))(tileFlag, (int)*(short *)(obj + 0x58), (int)*(short *)(obj + 0x5