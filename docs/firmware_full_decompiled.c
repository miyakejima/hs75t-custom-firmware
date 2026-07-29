// =================================================
// HS75T (SN32F240) COMPLETE FIRMWARE DECOMPILATION
// =================================================
// =================================================
// Function name: FUN_000000c0 at 000000c0
// =================================================

void FUN_000000c0(void)

{
  int iVar1;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 *puVar2;
  int iVar3;
  
  FUN_000000c8();
  FUN_00000148();
  iVar1 = DAT_000000fc;
  puVar2 = (undefined4 *)(DAT_000000fc + 0xfc);
  iVar3 = DAT_000000fc + 0xfb;
  if (puVar2 == (undefined4 *)(DAT_00000100 + 0xfc)) {
    FUN_00000148();
  }
  UNRECOVERED_JUMPTABLE = *(code **)(iVar1 + 0x108);
  if (((uint)UNRECOVERED_JUMPTABLE & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)(iVar3 - (int)UNRECOVERED_JUMPTABLE);
  }
                    /* WARNING: Could not recover jumptable at 0x000000fa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(*puVar2,*(undefined4 *)(iVar1 + 0x100),*(undefined4 *)(iVar1 + 0x104));
  return;
}





// =================================================
// Function name: FUN_000000c8 at 000000c8
// =================================================

void FUN_000000c8(void)

{
  int iVar1;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 *puVar2;
  int iVar3;
  
  iVar1 = DAT_000000fc;
  puVar2 = (undefined4 *)(DAT_000000fc + 0xfc);
  iVar3 = DAT_000000fc + 0xfb;
  if (puVar2 == (undefined4 *)(DAT_00000100 + 0xfc)) {
    FUN_00000148();
  }
  UNRECOVERED_JUMPTABLE = *(code **)(iVar1 + 0x108);
  if (((uint)UNRECOVERED_JUMPTABLE & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)(iVar3 - (int)UNRECOVERED_JUMPTABLE);
  }
                    /* WARNING: Could not recover jumptable at 0x000000fa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(*puVar2,*(undefined4 *)(iVar1 + 0x100),*(undefined4 *)(iVar1 + 0x104));
  return;
}





// =================================================
// Function name: FUN_0000013c at 0000013c
// =================================================

undefined8 FUN_0000013c(undefined4 param_1,undefined4 param_2)

{
  FUN_0000590c();
  return CONCAT44(param_2,param_1);
}





// =================================================
// Function name: FUN_00000144 at 00000144
// =================================================

void FUN_00000144(void)

{
  return;
}





// =================================================
// Function name: FUN_00000148 at 00000148
// =================================================

void FUN_00000148(void)

{
  undefined4 uVar1;
  undefined4 extraout_r1;
  undefined4 extraout_r2;
  undefined8 uVar2;
  
  uVar1 = FUN_00005a7c();
  FUN_0000013c(uVar1,extraout_r2);
  FUN_0000051a();
  uVar2 = FUN_00005aba();
  FUN_00000144();
  FUN_00005ad0((int)uVar2,(int)((ulonglong)uVar2 >> 0x20));
  *DAT_00000170 = extraout_r1;
                    /* WARNING: Could not recover jumptable at 0x0000016e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_00000174)();
  return;
}





// =================================================
// Function name: FUN_0000015a at 0000015a
// =================================================

void FUN_0000015a(undefined4 param_1,undefined4 param_2)

{
  undefined4 extraout_r1;
  
  FUN_00000144();
  FUN_00005ad0(param_1,param_2);
  *DAT_00000170 = extraout_r1;
                    /* WARNING: Could not recover jumptable at 0x0000016e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_00000174)();
  return;
}





// =================================================
// Function name: FUN_00000168 at 00000168
// =================================================

void FUN_00000168(undefined4 param_1,undefined4 param_2)

{
  *DAT_00000170 = param_2;
                    /* WARNING: Could not recover jumptable at 0x0000016e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_00000174)();
  return;
}





// =================================================
// Function name: FUN_00000178 at 00000178
// =================================================

uint FUN_00000178(void)

{
  uint *puVar1;
  uint uVar2;
  uint *puVar3;
  int *piVar4;
  uint *puVar5;
  
  puVar1 = DAT_000001ac;
  piVar4 = (int *)*DAT_000001ac;
  puVar3 = (uint *)DAT_000001ac[1];
  uVar2 = *puVar3 + *piVar4;
  *puVar3 = uVar2;
  puVar5 = (uint *)(piVar4 + 1);
  puVar3 = puVar3 + 1;
  if (puVar5 < puVar1) {
    if (puVar1 <= puVar3) {
      puVar3 = puVar1 + -0x37;
    }
  }
  else {
    puVar5 = puVar1 + -0x37;
  }
  *puVar1 = (uint)puVar5;
  puVar1[1] = (uint)puVar3;
  return uVar2 & 0x7fffffff;
}





// =================================================
// Function name: FUN_000001b0 at 000001b0
// =================================================

void FUN_000001b0(void)

{
  char *pcVar1;
  int *piVar2;
  uint *puVar3;
  undefined4 *puVar4;
  uint uVar5;
  int iVar6;
  byte bVar7;
  
  bVar7 = 0;
  FUN_00003f78();
  if (*DAT_0000059c != '\0') {
    *DAT_0000059c = '\0';
    pcVar1 = DAT_000005b0;
    uVar5 = 0;
    do {
      bVar7 = bVar7 | *(byte *)(DAT_000005a0 + uVar5);
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 8);
    uVar5 = 1;
    do {
      bVar7 = bVar7 | *(byte *)(DAT_000005a4 + uVar5);
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 0x10);
    uVar5 = 1;
    do {
      bVar7 = bVar7 | *(byte *)(DAT_000005a8 + uVar5);
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 3);
    if ((*DAT_000005ac != 0) && (iVar6 = *DAT_000005ac + -1, *DAT_000005ac = iVar6, iVar6 == 0)) {
      *pcVar1 = '\0';
    }
    piVar2 = DAT_000005b8;
    if ((*DAT_000005b4 != 0) && (iVar6 = *DAT_000005b4 + -1, *DAT_000005b4 = iVar6, iVar6 == 0)) {
      *DAT_000005bc = 0;
      *DAT_000005c0 = 0;
      *DAT_000005c4 = 0;
      *piVar2 = 5;
    }
    if (*piVar2 != 0) {
      if (*pcVar1 == '\0' && bVar7 == 0) {
        *piVar2 = *piVar2 + -1;
      }
      if (*piVar2 == 0) {
        FUN_00004c20();
        FUN_00004d5a();
        FUN_000050e2();
        *DAT_000005c8 = *DAT_000005c8 & 0xffffffdf;
        FUN_00003316();
        FUN_0000338e();
        *DAT_000005cc = *DAT_000005cc & 0xfffffffe | DAT_000005d0;
        *(undefined4 *)(DAT_000005d4 + 0x10) = 0;
        FUN_00000cfe();
        puVar3 = DAT_000005d8;
        DAT_000005d8[4] = 0;
        puVar3[3] = 1;
        do {
        } while (-1 < (int)(puVar3[3] << 0x1b));
        puVar3[1] = puVar3[1] & 0xffff7fff;
        *puVar3 = *puVar3 & DAT_000005dc;
        iVar6 = DAT_000005e0;
        *(uint *)(DAT_000005e0 + 0x10) = *(uint *)(DAT_000005e0 + 0x10) & 0xb7ffffff;
        *DAT_000005e4 = DAT_000005d0 + 2;
        FUN_0000a9d6();
        *(undefined4 *)(iVar6 + 0x10) = 0;
        puVar4 = DAT_000005e8;
        *DAT_000005e8 = 2;
        WaitForInterrupt();
        *puVar4 = 0;
        FUN_00000e0c();
        *(uint *)(iVar6 + 0x10) = *(uint *)(iVar6 + 0x10) | 0x48000000;
        FUN_00005124();
        FUN_000055b6();
        FUN_00004d08();
        FUN_00003202();
        FUN_000050be();
        *piVar2 = 600;
      }
    }
  }
  return;
}





// =================================================
// Function name: FUN_000002e2 at 000002e2
// =================================================

void FUN_000002e2(void)

{
  short *psVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  undefined1 *puVar6;
  int iVar7;
  
  psVar1 = DAT_000005ec;
  if (*DAT_0000059c != '\0') {
    *DAT_0000059c = '\0';
    if (*psVar1 != 0) {
      *psVar1 = *psVar1 + -1;
    }
  }
  if ((*(int *)(DAT_000005f0 + 0x10) << 0x1e < 0) && (*psVar1 == 0)) {
    FUN_00005182(200);
    FUN_00004c20();
    FUN_00004d5a();
    FUN_000050e2();
    *DAT_000005c8 = *DAT_000005c8 & 0xffffffdf;
    FUN_00003202();
    *DAT_000005cc = *DAT_000005cc & 0xfffffffe | DAT_000005d0;
    FUN_00000bfe();
    FUN_000055b6();
    FUN_00004d08();
    FUN_00003202();
    FUN_000050be();
  }
  FUN_00003d90();
  pcVar2 = DAT_000005f4;
  if ((*DAT_000005f4 == '\x01') && (iVar7 = FUN_000008e8(1,DAT_000005a0,8), iVar7 == 0)) {
    *pcVar2 = '\0';
  }
  pcVar2 = DAT_000005f8;
  if ((*DAT_000005f8 == '\x01') && (iVar7 = FUN_000008e8(2,DAT_000005a4,0x10), iVar7 == 0)) {
    *pcVar2 = '\0';
  }
  puVar6 = DAT_0000060c;
  pcVar5 = DAT_00000608;
  pcVar4 = DAT_00000604;
  pcVar3 = DAT_00000600;
  pcVar2 = DAT_000005fc;
  if (*DAT_000005fc == '\x01') {
    iVar7 = FUN_000008e8(2,DAT_000005a8,3);
    if (iVar7 != 0) {
      return;
    }
    *pcVar2 = '\0';
    return;
  }
  if (*DAT_00000600 == '\x01') {
    iVar7 = FUN_000008e8(2,DAT_00000610);
    if (iVar7 != 0) {
      return;
    }
    *pcVar3 = '\0';
  }
  else {
    if (*DAT_00000604 != '\x01') {
      if (*DAT_00000608 == '\0') {
        return;
      }
      *DAT_0000060c = 5;
      iVar7 = FUN_000008e8(2,puVar6,4);
      if (iVar7 != 0) {
        return;
      }
      *pcVar5 = '\0';
      return;
    }
    iVar7 = FUN_000008e8(2,DAT_00000614,5);
    if (iVar7 == 0) {
      *pcVar4 = '\0';
      iVar7 = DAT_00000614;
      *(undefined1 *)(DAT_00000614 + 2) = 0;
      *(undefined1 *)(iVar7 + 3) = 0;
      *(undefined1 *)(iVar7 + 4) = 0;
      return;
    }
  }
  return;
}





// =================================================
// Function name: FUN_000003f2 at 000003f2
// =================================================

void FUN_000003f2(void)

{
  char cVar1;
  byte bVar2;
  short sVar3;
  char *pcVar4;
  byte *pbVar5;
  char *pcVar6;
  undefined1 *puVar7;
  int iVar8;
  
  if (*(char *)(DAT_00000618 + 2) != '\0') {
    *(undefined1 *)(DAT_00000618 + 2) = 0;
    pcVar4 = DAT_00000620;
    cVar1 = *DAT_0000061c;
    if (((cVar1 != '\0') && (*DAT_00000620 != '\0')) &&
       (*DAT_0000061c = cVar1 + -1, cVar1 == '\x01')) {
      *DAT_00000624 = 0;
      *pcVar4 = '\0';
    }
    pbVar5 = DAT_00000628;
    bVar2 = *DAT_00000628;
    *DAT_00000628 = bVar2 + 1;
    if (199 < (byte)(bVar2 + 1)) {
      *pbVar5 = 0;
      cVar1 = *DAT_0000062c;
      if (cVar1 != '\0') {
        *DAT_0000062c = cVar1 + -1;
        *DAT_00000630 = 1;
        if (cVar1 == '\x01') {
          *DAT_00000634 = 1;
        }
      }
    }
    sVar3 = *DAT_00000638;
    if ((sVar3 != 0) && (*DAT_00000638 = sVar3 + -1, sVar3 == 1)) {
      FUN_0000d31c();
    }
    pbVar5 = DAT_0000063c;
    bVar2 = *DAT_0000063c;
    *DAT_0000063c = bVar2 + 1;
    if (0x31 < (byte)(bVar2 + 1)) {
      *pbVar5 = 0;
      *DAT_0000059c = 1;
      *DAT_00000640 = *DAT_00000640 ^ 0x100;
      cVar1 = *DAT_00000644;
      if ((cVar1 != '\0') && (*DAT_00000644 = cVar1 + -1, cVar1 == '\x01')) {
        *DAT_00000648 = 0;
      }
      if ((*DAT_000005ac != 0) && (iVar8 = *DAT_000005ac + -1, *DAT_000005ac = iVar8, iVar8 == 0)) {
        *DAT_000005b0 = 0;
      }
      pcVar4 = DAT_0000064c;
      cVar1 = *DAT_0000064c;
      if ((cVar1 != '\0') && (*DAT_0000064c = cVar1 + -1, pcVar6 = DAT_00000654, cVar1 == '\x01')) {
        cVar1 = *DAT_00000650;
        if (cVar1 == -0x2e) {
          FUN_0000d31c();
          if (*pcVar6 != '\0') {
            *DAT_00000658 = 1;
          }
        }
        else if (((*DAT_00000654 != '\0') &&
                 ((((cVar1 == -0x5a || (cVar1 == -0x59)) || (cVar1 == -0x18)) || (cVar1 == -0x17))))
                && (*DAT_0000065c != '\0')) {
          *DAT_0000065c = *DAT_0000065c + -1;
          *pcVar4 = '\x03';
          puVar7 = DAT_00000660;
          *DAT_00000660 = 0x51;
          puVar7[1] = 0x89;
          *DAT_00000664 = 1;
        }
      }
    }
    FUN_000018a6();
    FUN_00001976();
  }
  return;
}





// =================================================
// Function name: FUN_0000051a at 0000051a
// =================================================

void FUN_0000051a(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  
  FUN_00000734();
  FUN_00000ab2();
  iVar2 = DAT_000005d8;
  *(uint *)(DAT_000005d8 + 0x20) = *(uint *)(DAT_000005d8 + 0x20) | 1;
  iVar3 = DAT_00000618;
  *(undefined1 *)(DAT_00000618 + 3) = 0;
  if (DAT_0000800c == DAT_00000668) {
    *(undefined1 *)(iVar3 + 3) = 1;
  }
  FUN_00005058();
  FUN_000055b6();
  FUN_00005124();
  FUN_00005000();
  FUN_00005746();
  FUN_00005182(1000);
  if (*(char *)(iVar3 + 3) == '\0') {
    FUN_0000a4c6();
  }
  else {
    FUN_0000d3a8();
  }
  FUN_0000187c();
  *(undefined4 *)(iVar2 + 0x18) = DAT_0000066c;
  *DAT_00000670 = DAT_00008009;
  pcVar4 = DAT_00000654;
  if (*DAT_00000654 == '\0') {
    FUN_000044e2();
    uVar1 = DAT_00000718;
    iVar2 = DAT_00000714;
    iVar3 = DAT_00000710;
  }
  else {
    FUN_00000b7c();
    *DAT_00000630 = 1;
    *DAT_0000062c = 2;
    *DAT_00000634 = 0;
    *DAT_00000628 = 0;
    uVar1 = DAT_00000718;
    iVar2 = DAT_00000714;
    iVar3 = DAT_00000710;
  }
  do {
    *(undefined4 *)(DAT_00000720 + 0xc) = uVar1;
    *(int *)(iVar3 + 8) = DAT_00000714 + 1;
    do {
    } while (*(int *)(iVar3 + 0xc) == 1);
    *(int *)(iVar3 + 8) = iVar2;
    *(int *)(iVar3 + 4) = iVar2;
    FUN_000003f2();
    if (*DAT_0000071c != '\0') {
      FUN_00003190();
    }
    FUN_0000d06c();
    if (*pcVar4 == '\0') {
      FUN_000002e2();
    }
    else {
      FUN_000001b0();
    }
  } while( true );
}





// =================================================
// Function name: FUN_000006bc at 000006bc
// =================================================

void FUN_000006bc(void)

{
  byte bVar1;
  byte *pbVar2;
  
  FUN_0000d21a();
  FUN_0000d490();
  FUN_000047d4();
  FUN_0000480c();
  pbVar2 = DAT_00000724;
  bVar1 = DAT_00000724[1];
  DAT_00000724[1] = bVar1 + 1;
  if (1 < (byte)(bVar1 + 1)) {
    *DAT_00000728 = 1;
    pbVar2[1] = 0;
  }
  bVar1 = *pbVar2;
  *pbVar2 = bVar1 + 1;
  if (3 < (byte)(bVar1 + 1)) {
    FUN_00003dc2();
    *pbVar2 = 0;
    pbVar2[2] = 1;
    FUN_0000d4ac();
  }
  return;
}





// =================================================
// Function name: FUN_00000734 at 00000734
// =================================================

void FUN_00000734(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0000075c;
  *DAT_0000075c = 0;
  puVar1[2] = 0;
  puVar1[1] = 0;
  puVar1[3] = 0;
  puVar1[4] = DAT_00000760;
  puVar1[5] = DAT_00000764;
  puVar1[6] = DAT_00000764 + -0xd0;
  puVar1[8] = DAT_00000768;
  puVar1[9] = DAT_0000076c;
  puVar1[10] = DAT_00000770;
  return;
}





// =================================================
// Function name: FUN_00000784 at 00000784
// =================================================

void FUN_00000784(void)

{
  uint *puVar1;
  
  puVar1 = DAT_000008dc;
  *DAT_000008dc = *DAT_000008dc | 1;
  do {
  } while ((puVar1[2] & 1) == 0);
  return;
}





// =================================================
// Function name: FUN_000007b6 at 000007b6
// =================================================

void FUN_000007b6(void)

{
  uint *puVar1;
  
  puVar1 = DAT_000008dc;
  *DAT_000008dc = *DAT_000008dc | 4;
  do {
  } while (-1 < (int)(puVar1[2] << 0x1d));
  return;
}





// =================================================
// Function name: FUN_00000800 at 00000800
// =================================================

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00000808) */
/* WARNING: Removing unreachable block (ram,0x00000808) */

void FUN_00000800(uint param_1)

{
  *(uint *)(DAT_000008dc + 0xc) = param_1;
                    /* WARNING: Could not recover jumptable at 0x00000808. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (DAT_0000080c <= param_1) {
    param_1 = (uint)DAT_0000080c;
  }
  (*(code *)((uint)*(byte *)(param_1 + 0x80d) * 2 + 0x80d))();
  return;
}





// =================================================
// Function name: FUN_000008e8 at 000008e8
// =================================================

undefined4 FUN_000008e8(uint param_1,int param_2,uint param_3,undefined4 param_4)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  
  puVar1 = (uint *)(param_1 * 4 + DAT_00000980);
  if (-1 < (int)*puVar1) {
    return 2;
  }
  if (((param_1 == 0) || (6 < param_1)) || (0x40 < param_3)) {
    return 4;
  }
  if (*puVar1 >> 0x1d != 4) {
    return 1;
  }
  if (*(char *)(DAT_00000984 + param_1) != '\0') {
    FUN_000009cc();
    return 3;
  }
  if (*(uint *)(param_1 * 4 + DAT_00000988) < param_3) {
    return 5;
  }
  iVar2 = *(int *)(DAT_0000098c + (param_1 - 1) * 4);
  for (uVar3 = 0; uVar3 < param_3; uVar3 = uVar3 + 4) {
    *(uint *)(iVar2 + uVar3) = (uint)*(byte *)(param_2 + uVar3);
    *(uint *)(iVar2 + uVar3) = *(uint *)(iVar2 + uVar3) | (uint)*(byte *)(param_2 + uVar3 + 1) << 8;
    *(uint *)(iVar2 + uVar3) =
         *(uint *)(iVar2 + uVar3) | (uint)*(byte *)(param_2 + uVar3 + 2) << 0x10;
    *(uint *)(iVar2 + uVar3) =
         *(uint *)(iVar2 + uVar3) | (uint)*(byte *)(param_2 + uVar3 + 3) << 0x18;
  }
  FUN_00000bb0(param_1,param_3 & 0xff,param_3,iVar2,param_4);
  return 0;
}





// =================================================
// Function name: FUN_00000990 at 00000990
// =================================================

void FUN_00000990(void)

{
  *(undefined4 *)(DAT_00000d74 + 8) = 0x2000;
  return;
}





// =================================================
// Function name: FUN_0000099a at 0000099a
// =================================================

void FUN_0000099a(void)

{
  *(undefined4 *)(DAT_00000d74 + 8) = 0x1000;
  return;
}





// =================================================
// Function name: FUN_000009a4 at 000009a4
// =================================================

void FUN_000009a4(void)

{
  *(undefined4 *)(DAT_00000d74 + 8) = 0x800;
  return;
}





// =================================================
// Function name: FUN_000009ae at 000009ae
// =================================================

void FUN_000009ae(void)

{
  *(undefined4 *)(DAT_00000d74 + 8) = 0x400;
  return;
}





// =================================================
// Function name: FUN_000009b8 at 000009b8
// =================================================

void FUN_000009b8(void)

{
  *(undefined4 *)(DAT_00000d74 + 8) = 0x200;
  return;
}





// =================================================
// Function name: FUN_000009c2 at 000009c2
// =================================================

void FUN_000009c2(void)

{
  *(undefined4 *)(DAT_00000d74 + 8) = 0x100;
  return;
}





// =================================================
// Function name: FUN_000009cc at 000009cc
// =================================================

void FUN_000009cc(uint param_1)

{
  if ((param_1 < 7) && ((param_1 != 0 || (-1 < *(int *)(DAT_00000d74 + 4) << 7)))) {
    *(undefined4 *)(param_1 * 4 + DAT_00000d74 + 0x18) = 0xe0000000;
  }
  return;
}





// =================================================
// Function name: FUN_000009ec at 000009ec
// =================================================

void FUN_000009ec(void)

{
  uint uVar1;
  uint extraout_r2;
  uint extraout_r2_00;
  uint extraout_r2_01;
  uint extraout_r2_02;
  uint extraout_r2_03;
  
  uVar1 = *(uint *)(DAT_00000d74 + 4);
  if ((int)(uVar1 << 6) < 0) {
    FUN_00000e98();
    return;
  }
  if (uVar1 >> 0x1d != 0) {
    if ((int)uVar1 < 0) {
      FUN_00000e50();
      return;
    }
    if ((int)(uVar1 << 1) < 0) {
      FUN_00000e7a();
    }
    else if ((int)(uVar1 << 2) < 0) {
      FUN_00000e86();
      return;
    }
    return;
  }
  if ((uVar1 & 0xffffff) >> 0x13 == 0) {
    if ((uVar1 & 0x3fff) >> 8 != 0) {
      if ((int)(uVar1 << 0x17) < 0) {
        FUN_000009c2();
        uVar1 = extraout_r2;
      }
      if ((int)(uVar1 << 0x16) < 0) {
        FUN_000009b8();
        uVar1 = extraout_r2_00;
      }
      if ((int)(uVar1 << 0x15) < 0) {
        FUN_000009ae();
        uVar1 = extraout_r2_01;
      }
      if ((int)(uVar1 << 0x14) < 0) {
        FUN_000009a4();
        uVar1 = extraout_r2_02;
      }
      if ((int)(uVar1 << 0x13) < 0) {
        FUN_0000099a();
        uVar1 = extraout_r2_03;
      }
      if ((int)(uVar1 << 0x12) < 0) {
        FUN_00000990();
        return;
      }
    }
    return;
  }
  if ((int)(uVar1 << 8) < 0) {
    FUN_00001334();
    return;
  }
  if (-1 < (int)(uVar1 << 9)) {
    if ((int)(uVar1 << 10) < 0) {
      FUN_0000142a();
    }
    else if ((uVar1 & 0x1fffff) >> 0x13 != 0) {
      *(undefined4 *)(DAT_00000d74 + 8) = 0x180000;
      FUN_000009cc(0);
      return;
    }
    return;
  }
  FUN_0000138a();
  return;
}





// =================================================
// Function name: FUN_00000a9e at 00000a9e
// =================================================

void FUN_00000a9e(int param_1,undefined4 param_2)

{
  if (param_1 - 1U < 6) {
    *(undefined4 *)(param_1 * 4 + DAT_00000d74 + 0x44) = param_2;
  }
  return;
}





// =================================================
// Function name: FUN_00000ab2 at 00000ab2
// =================================================

void FUN_00000ab2(void)

{
  int *piVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined4 *extraout_r3;
  
  FUN_000014c2();
  FUN_000017e0();
  FUN_00000e0c();
  *DAT_00000d78 = *DAT_00000d78 | 2;
  *(uint *)(DAT_00000d74 + 0x10) = *(uint *)(DAT_00000d74 + 0x10) | 0x48000000;
  FUN_00000a9e(1,0x40);
  FUN_00000a9e(2,0x80);
  FUN_00000a9e(3,0xc0);
  FUN_00000a9e(4,0x100);
  FUN_00000a9e(5,0x140);
  FUN_00000a9e(6,0x180);
  piVar1 = DAT_00000d7c;
  *DAT_00000d7c = DAT_00000d80;
  piVar1[1] = DAT_00000d80 + 0x40;
  piVar1[2] = DAT_00000d80 + 0x80;
  piVar1[3] = DAT_00000d80 + 0xc0;
  piVar1[4] = DAT_00000d84;
  piVar1[5] = DAT_00000d84 + 0x40;
  puVar2 = DAT_00000d88;
  *DAT_00000d88 = 0x40;
  puVar2[1] = 8;
  puVar2[2] = 0x10;
  puVar2[3] = 8;
  puVar2[4] = 8;
  puVar2[5] = 8;
  puVar2[6] = 8;
  *extraout_r3 = 0xa0000000;
  extraout_r3[5] = 2;
  extraout_r3[4] = 0xff000000;
  puVar2 = DAT_00000d8c;
  *DAT_00000d8c = 2;
  uVar3 = 0;
  do {
    uVar3 = uVar3 + 1;
  } while (uVar3 < DAT_00000d90);
  *puVar2 = 0;
  extraout_r3[4] = 0xfe000000;
  *(undefined4 *)(DAT_00000d74 + 100) = 0x80000000;
  *DAT_00000d94 = 2;
  return;
}





// =================================================
// Function name: FUN_00000b7c at 00000b7c
// =================================================

void FUN_00000b7c(void)

{
  *(undefined4 *)(DAT_00000d74 + 0x10) = 0;
  *(undefined4 *)(DAT_00000d94 + 0x80) = 2;
  return;
}





// =================================================
// Function name: FUN_00000b8c at 00000b8c
// =================================================

void FUN_00000b8c(uint param_1)

{
  if (param_1 < 7) {
    *(undefined4 *)(param_1 * 4 + DAT_00000d74 + 0x18) = 0;
  }
  return;
}





// =================================================
// Function name: FUN_00000b9e at 00000b9e
// =================================================

void FUN_00000b9e(uint param_1)

{
  if (param_1 < 7) {
    *(int *)(param_1 * 4 + DAT_00000d74 + 0x18) = (DAT_00000d74 + 0x18) * 0x10000000;
  }
  return;
}





// =================================================
// Function name: FUN_00000bb0 at 00000bb0
// =================================================

void FUN_00000bb0(uint param_1,int param_2)

{
  if (param_1 < 7) {
    *(int *)(param_1 * 4 + DAT_00000d74 + 0x18) = param_2 + -0x60000000;
  }
  return;
}





// =================================================
// Function name: FUN_00000bc6 at 00000bc6
// =================================================

void FUN_00000bc6(void)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    uVar1 = uVar1 + 1;
  } while (uVar1 < DAT_00000d90);
  return;
}





// =================================================
// Function name: FUN_00000bd2 at 00000bd2
// =================================================

void FUN_00000bd2(void)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    uVar1 = uVar1 + 1;
  } while (uVar1 < 300);
  return;
}





// =================================================
// Function name: FUN_00000be0 at 00000be0
// =================================================

void FUN_00000be0(void)

{
  int extraout_r2;
  int extraout_r2_00;
  
  *(undefined4 *)(DAT_00000d74 + 0x14) = 6;
  FUN_00000bd2();
  *(undefined4 *)(extraout_r2 + 0x14) = 5;
  FUN_00000bc6();
  *(uint *)(extraout_r2_00 + 0x14) = *(uint *)(extraout_r2_00 + 0x14) & 0xfffffffb;
  return;
}





// =================================================
// Function name: FUN_00000bfe at 00000bfe
// =================================================

void FUN_00000bfe(void)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  *(uint *)(DAT_00000d98 + 0x10) = *(uint *)(DAT_00000d98 + 0x10) & 0xfffffffd;
  puVar2 = DAT_00000da0;
  iVar1 = DAT_00000d74;
  uVar4 = *DAT_00000d9c;
  uVar5 = *DAT_00000d8c;
  uVar3 = (int)DAT_00000d8c >> 0x16;
  if (*(int *)(DAT_00000d74 + 4) << 1 < 0) {
    DAT_00000da0[4] = 0;
    puVar2[3] = 1;
    do {
    } while (-1 < (int)(puVar2[3] << 0x1b));
    puVar2[1] = puVar2[1] & 0xffff7fff;
    *puVar2 = *puVar2 & DAT_00000da4;
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) & 0xb7ffffff;
    *DAT_00000dac = DAT_00000da8;
    FUN_0000a9d6();
    FUN_0000338e();
    FUN_00003316();
    *(undefined4 *)(DAT_00000db0 + 0x10) = 0;
    *DAT_00000d78 = *DAT_00000d78 & 0xffffffdf;
    while (*(int *)(iVar1 + 4) << 1 < 0) {
      if ((*(int *)(DAT_00000d98 + 0x10) << 0x18 < 0) &&
         ((((*DAT_00000d9c & 0x7c00) != (uVar4 & 0x7c00) ||
           ((*DAT_00000d8c & 0x100) != (uVar5 & uVar3))) && (*(int *)(DAT_00000d98 + 8) == 1)))) {
        FUN_00000e0c();
        *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | 0x48000000;
        FUN_00000be0();
        FUN_00005124();
        return;
      }
    }
    FUN_00000e0c();
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | 0x48000000;
    FUN_00005124();
  }
  return;
}





// =================================================
// Function name: FUN_00000cc8 at 00000cc8
// =================================================

void FUN_00000cc8(void)

{
  FUN_00000df4(0x1c);
  *(undefined4 *)(DAT_00000d9c + 0x20) = 0x7c00;
  *(undefined4 *)(DAT_00000d94 + 0x80) = 0x10000000;
  return;
}





// =================================================
// Function name: FUN_00000ce4 at 00000ce4
// =================================================

void FUN_00000ce4(void)

{
  FUN_00000df4(0x1f);
  *(undefined4 *)(DAT_00000d8c + 0x20) = 0x100;
  *(undefined4 *)(DAT_00000d94 + 0x80) = 0x80000000;
  return;
}





// =================================================
// Function name: FUN_00000cfe at 00000cfe
// =================================================

void FUN_00000cfe(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar1 = DAT_00000d9c;
  *(undefined4 *)(DAT_00000d9c + 0xc) = 0;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  iVar3 = DAT_00000db4;
  *(int *)(iVar1 + 0x20) = DAT_00000db4;
  *(undefined4 *)(iVar1 + 0x18) = 0x7c00;
  FUN_00000df4(0x1c);
  piVar2 = DAT_00000d94;
  *DAT_00000d94 = 0x10000000;
  iVar1 = DAT_00000d8c;
  *(undefined4 *)(DAT_00000d8c + 0xc) = 0;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(int *)(iVar1 + 0x20) = iVar3;
  *(int *)(iVar1 + 0x18) = iVar1 >> 0x16;
  FUN_00000df4(0x1f);
  *piVar2 = iVar3 << 0x1f;
  return;
}





// =================================================
// Function name: FUN_00000df4 at 00000df4
// =================================================

void FUN_00000df4(uint param_1)

{
  *DAT_00000e08 = 1 << (param_1 & 0x1f);
  return;
}





// =================================================
// Function name: FUN_00000e0c at 00000e0c
// =================================================

void FUN_00000e0c(void)

{
  uint *puVar1;
  
  *DAT_00000e48 = DAT_00000e44;
  puVar1 = DAT_00000e4c;
  DAT_00000e4c[1] = 0x8000;
  *puVar1 = *puVar1 | 1;
  puVar1[1] = puVar1[1] | 0x78;
  do {
  } while (-1 < (int)(puVar1[2] << 0x19));
  puVar1[3] = 4;
  do {
  } while ((puVar1[3] & 0x7f) >> 4 != 4);
  puVar1[4] = 0;
  return;
}





// =================================================
// Function name: FUN_00000e50 at 00000e50
// =================================================

void FUN_00000e50(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_00001250;
  *(undefined4 *)(DAT_00001250 + 8) = 0xffffffff;
  *(undefined4 *)(DAT_00001254 + 0x10) = 1;
  *(undefined4 *)(iVar1 + 0xc) = 0;
  FUN_000009cc(0);
  uVar2 = 1;
  do {
    FUN_00000b8c(uVar2);
    uVar2 = uVar2 + 1;
  } while (uVar2 < 7);
  return;
}





// =================================================
// Function name: FUN_00000e7a at 00000e7a
// =================================================

void FUN_00000e7a(void)

{
  *(uint *)(DAT_00001254 + 0x10) = *(uint *)(DAT_00001254 + 0x10) | 2;
  return;
}





// =================================================
// Function name: FUN_00000e86 at 00000e86
// =================================================

void FUN_00000e86(void)

{
  *(uint *)(DAT_00001254 + 0x10) = *(uint *)(DAT_00001254 + 0x10) | 4;
  *(undefined4 *)(DAT_00001250 + 8) = 0x20000000;
  return;
}





// =================================================
// Function name: FUN_00000e98 at 00000e98
// =================================================

void FUN_00000e98(void)

{
  int iVar1;
  
  FUN_00000e0c();
  iVar1 = DAT_00001250;
  *(uint *)(DAT_00001250 + 0x10) = *(uint *)(DAT_00001250 + 0x10) | 0x48000000;
  *(undefined4 *)(iVar1 + 8) = 0x2000000;
  return;
}





// =================================================
// Function name: FUN_00001014 at 00001014
// =================================================

uint FUN_00001014(uint param_1,int param_2,int param_3,int param_4)

{
  return param_4 << 0x18 | param_3 << 0x10 | param_2 << 8 | param_1;
}





// =================================================
// Function name: FUN_00001026 at 00001026
// =================================================

void FUN_00001026(void)

{
  uint *puVar1;
  undefined4 uVar2;
  undefined4 in_r3;
  undefined1 *puVar3;
  byte bVar4;
  undefined4 *puVar5;
  
  puVar1 = DAT_00001264;
  puVar5 = DAT_00001260;
  puVar3 = (undefined1 *)*DAT_00001268;
  if ((uint)*(ushort *)(DAT_00001254 + 6) < *DAT_00001264) {
    *DAT_00001264 = (uint)*(ushort *)(DAT_00001254 + 6);
  }
  if (*puVar1 == 0) {
    FUN_00000bb0(0);
    *(uint *)(DAT_00001250 + 0x18) = *(uint *)(DAT_00001250 + 0x18) | 0x10000000;
    return;
  }
  bVar4 = 0;
  do {
    uVar2 = FUN_00001014(*puVar3,puVar3[1],puVar3[2],puVar3[3],in_r3);
    *puVar5 = uVar2;
    puVar5 = puVar5 + 1;
    puVar3 = puVar3 + 4;
    bVar4 = bVar4 + 1;
  } while (bVar4 < 0x10);
  if (0x3f < *puVar1) {
    FUN_00000bb0(0,0x40);
    *DAT_00001268 = *DAT_00001268 + 0x40;
    *puVar1 = *puVar1 - 0x40;
    return;
  }
  FUN_00000bb0(0,*puVar1 & 0xff);
  *puVar1 = 0;
  return;
}





// =================================================
// Function name: FUN_000010a0 at 000010a0
// =================================================

void FUN_000010a0(void)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  
  bVar1 = false;
  uVar2 = 0;
  while (((*(char *)(DAT_00001254 + 3) != *(char *)(DAT_0000126c + uVar2 * 0xc) ||
          (iVar3 = uVar2 * 0xc + DAT_0000126c, *(char *)(DAT_00001254 + 4) != *(char *)(iVar3 + 1)))
         || (*(char *)(DAT_00001254 + 2) != *(char *)(iVar3 + 2)))) {
    uVar2 = uVar2 + 1;
    if (0xf < uVar2) {
LAB_000010e6:
      if (bVar1) {
        *(uint *)(DAT_00001254 + 0x10) = *(uint *)(DAT_00001254 + 0x10) | 0x8000;
        FUN_00001026();
        return;
      }
      FUN_000009cc(0);
      return;
    }
  }
  *DAT_00001264 = (uint)*(ushort *)(uVar2 * 0xc + DAT_0000126c + 4);
  *DAT_00001268 = *(undefined4 *)(iVar3 + 8);
  bVar1 = true;
  goto LAB_000010e6;
}





// =================================================
// Function name: FUN_00001104 at 00001104
// =================================================

void FUN_00001104(void)

{
  int iVar1;
  
  iVar1 = DAT_00001254;
  *(uint *)(DAT_00001254 + 0x10) = *(uint *)(DAT_00001254 + 0x10) & 0xffffffdf;
  *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | 0x40;
  if (*(char *)(iVar1 + 2) != '\0') {
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | 0x20;
  }
  *(char *)(iVar1 + 0xc) = *(char *)(iVar1 + 2);
  *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) | 0x10000;
  FUN_00000bb0(0);
  return;
}





// =================================================
// Function name: FUN_0000113a at 0000113a
// =================================================

void FUN_0000113a(void)

{
  byte bVar1;
  byte *pbVar2;
  
  pbVar2 = DAT_00001254;
  bVar1 = *DAT_00001254;
  if ((int)((uint)bVar1 << 0x18) < 0) {
    FUN_000009cc(0);
  }
  if ((bVar1 & 0x7f) == 0) {
    if (pbVar2[2] == 1) {
      *(uint *)(pbVar2 + 0x10) = *(uint *)(pbVar2 + 0x10) | DAT_00001270;
      FUN_00000bb0(0);
      return;
    }
  }
  else if (((((bVar1 & 0x7f) == 2) && (pbVar2[2] == 0)) && ((pbVar2[4] & 0x7f) - 1 < 2)) &&
          (*(int *)(pbVar2 + 8) == 1)) {
    *(undefined1 *)(DAT_00001258 + (pbVar2[4] & 0x7f)) = 1;
    FUN_000009cc();
    *(uint *)(pbVar2 + 0x10) = *(uint *)(pbVar2 + 0x10) | 0x10000;
    FUN_00000bb0(0);
  }
  return;
}





// =================================================
// Function name: FUN_000011a0 at 000011a0
// =================================================

void FUN_000011a0(void)

{
  byte bVar1;
  byte *pbVar2;
  uint uVar3;
  
  pbVar2 = DAT_00001254;
  bVar1 = *DAT_00001254;
  if ((int)((uint)bVar1 << 0x18) < 0) {
    FUN_000009cc(0);
  }
  if ((bVar1 & 0x7f) == 0) {
    if (pbVar2[2] == 1) {
      *(uint *)(pbVar2 + 0x10) = *(uint *)(pbVar2 + 0x10) & 0xffffff7f;
      *(uint *)(pbVar2 + 0x10) = *(uint *)(pbVar2 + 0x10) | DAT_00001270 - 0x80U;
      FUN_00000bb0(0);
      return;
    }
  }
  else if (((bVar1 & 0x7f) == 2) && (pbVar2[2] == 0)) {
    uVar3 = pbVar2[4] & 0x7f;
    if ((pbVar2[4] & 0x7f) == 0) {
      if (-1 < *(int *)(pbVar2 + 0x10) << 0x1a) {
        return;
      }
      *DAT_00001258 = 0;
      *(uint *)(pbVar2 + 0x10) = *(uint *)(pbVar2 + 0x10) | 0x10000;
      FUN_00000bb0(0);
      return;
    }
    if ((uVar3 < 3) && (*(int *)(pbVar2 + 8) == 1)) {
      DAT_00001258[uVar3] = 0;
      *(uint *)(pbVar2 + 0x10) = *(uint *)(pbVar2 + 0x10) | 0x10000;
      FUN_00000bb0(0);
    }
  }
  return;
}





// =================================================
// Function name: FUN_00001228 at 00001228
// =================================================

void FUN_00001228(void)

{
  byte bVar1;
  byte *pbVar2;
  
  pbVar2 = DAT_00001254;
  bVar1 = *DAT_00001254;
  if (-1 < (char)bVar1) {
    FUN_000009cc();
  }
  if ((bVar1 & 0x7f) == 0) {
    if (*(int *)(pbVar2 + 0x10) << 0x18 < 0) {
      *DAT_00001260 = 2;
    }
    else {
      *DAT_00001260 = 0;
    }
    *(uint *)(pbVar2 + 0x10) = *(uint *)(pbVar2 + 0x10) | 0x8000;
    FUN_00000bb0(0,2);
  }
  else {
    if ((bVar1 & 0x7f) != 1) {
      if (((bVar1 & 0x7f) == 2) && ((pbVar2[4] & 0x7f) < 3)) {
        *DAT_00001260 = (uint)*(byte *)(DAT_000014fc + (pbVar2[4] & 0x7f));
        *(uint *)(pbVar2 + 0x10) = *(uint *)(pbVar2 + 0x10) | 0x8000;
        FUN_00000bb0(0,2);
      }
      return;
    }
    if (((*(int *)(pbVar2 + 8) == 1) && (pbVar2[5] == 0)) && (pbVar2[4] < 2)) {
      *DAT_00001260 = 0;
      *(uint *)(pbVar2 + 0x10) = *(uint *)(pbVar2 + 0x10) | 0x8000;
      FUN_00000bb0(0,2);
      return;
    }
  }
  return;
}





// =================================================
// Function name: FUN_000012d6 at 000012d6
// =================================================

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000012de) */
/* WARNING: Removing unreachable block (ram,0x000012de) */

void FUN_000012d6(void)

{
  uint uVar1;
  
  uVar1 = (uint)*(byte *)(DAT_00001500 + 1);
                    /* WARNING: Could not recover jumptable at 0x000012de. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (DAT_000012e2 <= uVar1) {
    uVar1 = (uint)DAT_000012e2;
  }
  (*(code *)((uint)*(byte *)(uVar1 + 0x12e3) * 2 + 0x12e3))();
  return;
}





// =================================================
// Function name: FUN_00001334 at 00001334
// =================================================

void FUN_00001334(void)

{
  byte *pbVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = DAT_00001508;
  puVar2 = DAT_00001504;
  pbVar1 = DAT_00001500;
  *(undefined4 *)(DAT_00001508 + 8) = 0x1980000;
  FUN_00000b9e(0);
  if (*(int *)(iVar3 + 4) << 0xd < 0) {
    *(undefined4 *)(iVar3 + 8) = 0x40000;
  }
  else {
    *(uint *)(pbVar1 + 0x10) = *(uint *)(pbVar1 + 0x10) & 0xfffe7fff;
    uVar4 = *puVar2;
    *(undefined4 *)(pbVar1 + 4) = puVar2[1];
    *(undefined4 *)pbVar1 = uVar4;
    if ((*pbVar1 & 0x60) == 0) {
      FUN_000012d6();
      return;
    }
    if ((*pbVar1 & 0x60) == 0x20) {
      FUN_0000177c();
      return;
    }
  }
  FUN_000009cc(0);
  return;
}





// =================================================
// Function name: FUN_0000138a at 0000138a
// =================================================

void FUN_0000138a(void)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = DAT_00001508;
  puVar2 = DAT_00001504;
  *(undefined4 *)(DAT_00001508 + 8) = 0x400000;
  iVar1 = DAT_0000150c;
  if (*(char *)(DAT_0000150c + 0x12) == '\x02') {
    *(undefined1 *)(DAT_0000150c + 0x12) = 0;
    if ((*(int *)(iVar1 + 0x14) == DAT_00001510) && (*(int *)(iVar1 + 0x18) == DAT_00001514)) {
      *puVar2 = 0;
      while (*puVar2 < 0x100) {
        *(undefined4 *)(*puVar2 * 4 + 0x20000000) = 0;
        *puVar2 = *puVar2 + 1;
      }
      FUN_00004c20();
      FUN_00004d5a();
      FUN_000050e2();
      *DAT_00001518 = *DAT_00001518 & 0xffffffdf;
      FUN_00000168();
    }
    *(undefined1 *)(iVar1 + 0x12) = 4;
  }
  uVar4 = DAT_0000151c;
  iVar1 = DAT_00001500;
  if (*(int *)(DAT_00001500 + 0x10) << 0x19 < 0) {
    *(uint *)(DAT_00001500 + 0x10) = *(uint *)(DAT_00001500 + 0x10) & 0xffffffbf;
    *(uint *)(iVar3 + 0xc) = (uint)*(byte *)(iVar1 + 0xc);
    FUN_000009cc(0);
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) & ~uVar4;
    return;
  }
  if ((*(short *)(DAT_00001500 + 6) != 0) && (-1 < *(int *)(DAT_00001500 + 0x10) << 0xf)) {
    FUN_00001026();
    *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) & ~uVar4;
    return;
  }
  FUN_000009cc(0);
  return;
}





// =================================================
// Function name: FUN_0000142a at 0000142a
// =================================================

void FUN_0000142a(void)

{
  int iVar1;
  int iVar2;
  undefined1 *puVar3;
  uint uVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  
  iVar2 = DAT_00001508;
  puVar5 = DAT_00001504;
  *(undefined4 *)(DAT_00001508 + 8) = 0x200000;
  puVar3 = DAT_0000150c;
  if (DAT_0000150c[0x12] == '\x01') {
    uVar4 = 0;
    do {
      uVar6 = *puVar5;
      puVar5 = puVar5 + 1;
      *(undefined4 *)(puVar3 + uVar4 * 4 + 0x14) = uVar6;
      uVar4 = uVar4 + 1;
    } while (uVar4 < 0x10);
    puVar3[0x12] = 2;
    if ((*(int *)(puVar3 + 0x14) != DAT_00001510) || (*(int *)(puVar3 + 0x18) != DAT_00001514)) {
      *DAT_00001520 = *DAT_00001520 | 1;
      if (*DAT_00001524 == '\x04') {
        FUN_000036ec();
      }
    }
  }
  else if (*(int *)(DAT_0000150c + 0x54) << 0x16 < 0) {
    *(uint *)(DAT_0000150c + 0x54) = *(uint *)(DAT_0000150c + 0x54) & ~((int)puVar5 >> 0x15);
    *puVar3 = *(undefined1 *)puVar5;
    *(uint *)(puVar3 + 0x54) = *(uint *)(puVar3 + 0x54) | ((int)puVar5 >> 0x15) << 4;
  }
  iVar1 = DAT_00001500;
  if (*(int *)(DAT_00001500 + 0x10) << 0x10 < 0) {
    if (-1 < *(int *)(iVar2 + 4) << 7) {
      *(uint *)(iVar2 + 0x18) = *(uint *)(iVar2 + 0x18) | 0x8000000;
    }
  }
  else {
    FUN_00000bb0(0);
  }
  *(uint *)(iVar1 + 0x10) = *(uint *)(iVar1 + 0x10) & 0xffff7fff;
  return;
}





// =================================================
// Function name: FUN_000014c2 at 000014c2
// =================================================

void FUN_000014c2(void)

{
  int iVar1;
  undefined1 *puVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = DAT_000014fc;
  uVar4 = 0;
  do {
    *(undefined1 *)(iVar1 + uVar4) = 0;
    iVar3 = DAT_00001528;
    uVar4 = uVar4 + 1;
  } while (uVar4 < 7);
  uVar4 = 0;
  do {
    *(undefined1 *)(iVar3 + uVar4) = 0;
    puVar2 = DAT_00001500;
    uVar4 = uVar4 + 1;
  } while (uVar4 < 6);
  *DAT_00001500 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  *(undefined2 *)(puVar2 + 6) = 0;
  *(undefined4 *)(puVar2 + 8) = 0;
  puVar2[0xc] = 0;
  *(uint *)(puVar2 + 0x10) = *(uint *)(puVar2 + 0x10) | 0x20000;
  return;
}





// =================================================
// Function name: FUN_0000152c at 0000152c
// =================================================

void FUN_0000152c(void)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  
  iVar3 = DAT_000017f8;
  pcVar2 = DAT_000017f4;
  if (*DAT_000017f4 == '!') {
    *(uint *)(DAT_000017f8 + 0x54) = *(uint *)(DAT_000017f8 + 0x54) | 0x1000;
    if ((byte)pcVar2[4] < 2) {
      cVar1 = pcVar2[2];
      if (cVar1 == '\0') {
        *(uint *)(iVar3 + 0x54) = *(uint *)(iVar3 + 0x54) & 0xfffff3ff;
      }
      *(char *)(iVar3 + 0x11) = cVar1;
      *(uint *)(pcVar2 + 0x10) = *(uint *)(pcVar2 + 0x10) | 0x10000;
      FUN_00000bb0(0);
      return;
    }
  }
  FUN_000009cc(0);
  return;
}





// =================================================
// Function name: FUN_00001576 at 00001576
// =================================================

void FUN_00001576(void)

{
  char *pcVar1;
  int iVar2;
  
  pcVar1 = DAT_000017f4;
  if (*DAT_000017f4 == '!') {
    *(uint *)(DAT_000017f4 + 0x10) = *(uint *)(DAT_000017f4 + 0x10) | 0x10000;
    iVar2 = DAT_000017f8;
    *(uint *)(DAT_000017f8 + 0x54) = *(uint *)(DAT_000017f8 + 0x54) | 0x800;
    if ((byte)pcVar1[4] < 2) {
      *(char *)(iVar2 + 0x10) = pcVar1[3];
      FUN_00000bb0(0);
      return;
    }
  }
  FUN_000009cc(0);
  return;
}





// =================================================
// Function name: FUN_000015b2 at 000015b2
// =================================================

void FUN_000015b2(void)

{
  *(undefined1 *)(DAT_000017f8 + 0x12) = 1;
  FUN_00000bb0(0);
  return;
}





// =================================================
// Function name: FUN_000015c4 at 000015c4
// =================================================

void FUN_000015c4(void)

{
  *(uint *)(DAT_000017f4 + 0x10) = *(uint *)(DAT_000017f4 + 0x10) | 0x10000;
  *(uint *)(DAT_000017f8 + 0x54) = *(uint *)(DAT_000017f8 + 0x54) | 0x200;
  FUN_00000bb0(0);
  return;
}





// =================================================
// Function name: FUN_000015e6 at 000015e6
// =================================================

void FUN_000015e6(void)

{
  if ((*DAT_000017f4 == '!') && (DAT_000017f4[4] == '\0')) {
    if (DAT_000017f4[3] == '\x02') {
      FUN_000015c4();
      return;
    }
    if (DAT_000017f4[3] == '\x03') {
      FUN_000015b2();
      return;
    }
  }
  FUN_000009cc(0);
  return;
}





// =================================================
// Function name: FUN_00001614 at 00001614
// =================================================

void FUN_00001614(void)

{
  char *pcVar1;
  int iVar2;
  
  iVar2 = DAT_000017f8;
  pcVar1 = DAT_000017f4;
  if (*DAT_000017f4 == -0x5f) {
    if (-1 < *(int *)(DAT_000017f8 + 0x54) << 0x13) {
      *(undefined1 *)(DAT_000017f8 + 0x11) = 1;
    }
    if ((byte)pcVar1[4] < 2) {
      *DAT_000017fc = (uint)*(byte *)(iVar2 + 0x11);
      *(uint *)(pcVar1 + 0x10) = *(uint *)(pcVar1 + 0x10) | 0x8000;
      FUN_00000bb0(0,1);
      return;
    }
  }
  FUN_000009cc(0);
  return;
}





// =================================================
// Function name: FUN_00001652 at 00001652
// =================================================

void FUN_00001652(void)

{
  char *pcVar1;
  int iVar2;
  
  iVar2 = DAT_000017f8;
  pcVar1 = DAT_000017f4;
  if (*DAT_000017f4 == -0x5f) {
    *(uint *)(DAT_000017f8 + 0x54) = *(uint *)(DAT_000017f8 + 0x54) | 0x800;
    if (pcVar1[4] == '\0') {
      *DAT_000017fc = (uint)*(byte *)(iVar2 + 0x10);
      *(uint *)(pcVar1 + 0x10) = *(uint *)(pcVar1 + 0x10) | 0x8000;
      FUN_00000bb0(0,1);
      return;
    }
  }
  FUN_000009cc(0);
  return;
}





// =================================================
// Function name: FUN_00001690 at 00001690
// =================================================

void FUN_00001690(void)

{
  *DAT_00001800 = 0;
  *(uint *)(DAT_000017f4 + 0x10) = *(uint *)(DAT_000017f4 + 0x10) | 0x8000;
  FUN_00000bb0(0,5);
  return;
}





// =================================================
// Function name: FUN_000016ae at 000016ae
// =================================================

void FUN_000016ae(void)

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  
  puVar3 = DAT_000017fc;
  *DAT_00001804 = *DAT_00001804 | 2;
  iVar1 = DAT_000017f8;
  uVar2 = 0;
  do {
    *puVar3 = *(undefined4 *)(uVar2 * 4 + iVar1 + 0x14);
    puVar3 = puVar3 + 1;
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 0x10);
  *(uint *)(DAT_000017f4 + 0x10) = *(uint *)(DAT_000017f4 + 0x10) | 0x8000;
  FUN_00000bb0(0,0x40);
  return;
}





// =================================================
// Function name: FUN_000016e6 at 000016e6
// =================================================

void FUN_000016e6(void)

{
  *DAT_000017fc = (uint)*DAT_000017f8;
  *(uint *)(DAT_000017f4 + 0x10) = *(uint *)(DAT_000017f4 + 0x10) | 0x8000;
  FUN_00000bb0(0,1);
  return;
}





// =================================================
// Function name: FUN_00001706 at 00001706
// =================================================

void FUN_00001706(void)

{
  *DAT_00001800 = 0;
  *(uint *)(DAT_000017f4 + 0x10) = *(uint *)(DAT_000017f4 + 0x10) | 0x8000;
  FUN_00000bb0(0,8);
  return;
}





// =================================================
// Function name: FUN_00001724 at 00001724
// =================================================

void FUN_00001724(void)

{
  char cVar1;
  
  if ((*DAT_000017f4 == -0x5f) && (*(int *)(DAT_000017f4 + 8) == 1)) {
    cVar1 = DAT_000017f4[3];
    if (DAT_000017f4[4] == '\0') {
      if (cVar1 == '\x01') {
        FUN_00001706();
        return;
      }
      if (cVar1 == '\x02') {
        FUN_000016e6();
        return;
      }
      if (cVar1 == '\x03') {
        FUN_000016ae();
        return;
      }
    }
    else if (((DAT_000017f4[4] == '\x01') && (*(char *)(DAT_000017f8 + 0x11) == '\x01')) &&
            (cVar1 == '\x01')) {
      FUN_00001690();
      return;
    }
  }
  FUN_000009cc(0);
  return;
}





// =================================================
// Function name: FUN_0000177c at 0000177c
// =================================================

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00001784) */
/* WARNING: Removing unreachable block (ram,0x00001784) */

void FUN_0000177c(void)

{
  uint uVar1;
  
  uVar1 = (uint)*(byte *)(DAT_000017f4 + 1);
                    /* WARNING: Could not recover jumptable at 0x00001784. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (DAT_00001788 <= uVar1) {
    uVar1 = (uint)DAT_00001788;
  }
  (*(code *)((uint)*(byte *)(uVar1 + 0x1789) * 2 + 0x1789))();
  return;
}





// =================================================
// Function name: FUN_000017e0 at 000017e0
// =================================================

void FUN_000017e0(void)

{
  int iVar1;
  
  iVar1 = DAT_000017f8;
  *(undefined1 *)(DAT_000017f8 + 0x10) = 0x7d;
  *(undefined1 *)(iVar1 + 0x11) = 1;
  *(undefined1 *)(iVar1 + 0x12) = 0;
  *(undefined4 *)(iVar1 + 0x54) = 0;
  return;
}





// =================================================
// Function name: FUN_0000187c at 0000187c
// =================================================

void FUN_0000187c(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  char cVar5;
  byte bVar6;
  
  iVar2 = DAT_00001bec;
  *(undefined1 *)(DAT_00001bec + 0x3a) = 0;
  *(undefined1 *)(iVar2 + 0x10) = 3;
  *(undefined1 *)(iVar2 + 0xc) = 2;
  *DAT_00001bfc = 1;
  iVar2 = DAT_00001bec;
  *(undefined1 *)(DAT_00001bec + 0x2c) = 6;
  *(undefined1 *)(iVar2 + 0x20) = 5;
  iVar2 = DAT_00001bec;
  piVar1 = DAT_00001be8;
  cVar5 = '\x14';
  do {
    cVar5 = cVar5 + -1;
    FUN_00005182(2);
    bVar6 = *piVar1 << 0x1a < 0;
    if (*DAT_00001bf0 << 0x18 < 0) {
      bVar6 = bVar6 | 2;
    }
    if (*(byte *)(iVar2 + 4) != bVar6) {
      *(byte *)(iVar2 + 4) = bVar6;
      cVar5 = '\x14';
    }
    puVar4 = DAT_00001bf4;
  } while (cVar5 != '\0');
  if ((*(byte *)(iVar2 + 4) & 1) == 0) {
    *DAT_00001bf4 = 0;
  }
  else {
    *DAT_00001bf8 = DAT_00008009;
    *puVar4 = DAT_0000800a;
    FUN_000048b2();
  }
  iVar3 = DAT_00001bec;
  *(undefined1 *)(DAT_00001bec + -0x10) = 1;
  bVar6 = *(byte *)(iVar2 + 4);
  if ((int)((uint)bVar6 << 0x1e) < 0) {
    *(undefined1 *)(iVar3 + -0x10) = 0;
  }
  if (*(char *)(iVar3 + -0x10) != '\0') {
    *(undefined1 *)(iVar3 + -0x13) = 0;
  }
  *(byte *)(iVar2 + 5) = bVar6;
  return;
}





// =================================================
// Function name: FUN_000018a6 at 000018a6
// =================================================

void FUN_000018a6(void)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  byte bVar7;
  
  iVar3 = DAT_00001bec;
  bVar7 = *DAT_00001be8 * 0x4000000 < 0;
  if (*DAT_00001bf0 << 0x18 < 0) {
    bVar7 = bVar7 | 2;
  }
  bVar1 = *(byte *)(DAT_00001bec + 4);
  if (bVar1 == bVar7) {
    cVar2 = *(char *)(DAT_00001bec + 6);
    if ((cVar2 != '\0') && (*(char *)(DAT_00001bec + 6) = cVar2 + -1, cVar2 == '\x01')) {
      bVar7 = bVar1 ^ *(byte *)(iVar3 + 5);
      if (bVar7 != 0) {
        *(byte *)(iVar3 + 5) = bVar1;
        if ((bVar7 & 1) != 0) {
          if ((bVar1 & 1) == 0) {
            *DAT_00001c14 = 0;
            *DAT_00001bf4 = '\0';
            FUN_000044e2();
            FUN_00000ab2();
          }
          else {
            FUN_00000b7c();
            *DAT_00001bf8 = DAT_00008009;
            *DAT_00001bf4 = DAT_0000800a;
            *DAT_00001c00 = 0;
            FUN_000048b2();
            puVar6 = DAT_00001c0c;
            puVar5 = DAT_00001c08;
            if (*DAT_00001bf4 == '\x01') {
              *DAT_00001c04 = 1;
              *puVar5 = 2;
              *puVar6 = 0;
              *DAT_00001c10 = 0;
              FUN_00003ee8();
            }
            else if (*DAT_00001bf4 == '\x02') {
              *DAT_00001c04 = 1;
              *puVar5 = 2;
              *puVar6 = 0;
              *DAT_00001c10 = 0;
              FUN_00003e7c();
            }
          }
        }
        iVar4 = DAT_00001bec;
        if ((int)((uint)bVar7 << 0x1e) < 0) {
          *(undefined1 *)(DAT_00001bec + -0x13) = 0;
          *(undefined1 *)(iVar4 + -0x10) = 1;
          if ((int)((uint)*(byte *)(iVar3 + 4) << 0x1e) < 0) {
            *(undefined1 *)(iVar4 + -0x10) = 0;
            return;
          }
        }
      }
    }
  }
  else {
    *(undefined1 *)(DAT_00001bec + 6) = 10;
    *(byte *)(iVar3 + 4) = bVar7;
  }
  return;
}





// =================================================
// Function name: FUN_00001976 at 00001976
// =================================================

void FUN_00001976(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  
  iVar4 = DAT_00001bec;
  uVar5 = (uint)(*DAT_00001be8 * 0x400000 < 0);
  if (*DAT_00001bf0 << 0x16 < 0) {
    uVar5 = uVar5 | 2;
  }
  bVar1 = *(byte *)(DAT_00001bec + 7);
  if (bVar1 == uVar5) {
    cVar2 = *(char *)(DAT_00001bec + 9);
    if ((cVar2 != '\0') && (*(char *)(DAT_00001bec + 9) = cVar2 + -1, cVar2 == '\x01')) {
      bVar3 = bVar1 ^ *(byte *)(iVar4 + 8);
      if (bVar3 != 0) {
        *(byte *)(iVar4 + 8) = bVar1;
        if ((bVar3 & 1) != 0) {
          if ((bVar1 & 1) == 0) {
            *(undefined1 *)(iVar4 + 10) = 0;
          }
          else {
            *(undefined1 *)(iVar4 + 10) = 1;
          }
        }
        if ((int)((uint)bVar3 << 0x1e) < 0) {
          if ((int)((uint)bVar1 << 0x1e) < 0) {
            *(undefined1 *)(iVar4 + 0xb) = 1;
            return;
          }
          *(undefined1 *)(iVar4 + 0xb) = 0;
          return;
        }
      }
    }
  }
  else {
    *(undefined1 *)(DAT_00001bec + 9) = 10;
    *(char *)(iVar4 + 7) = (char)uVar5;
  }
  return;
}





// =================================================
// Function name: FUN_000019e2 at 000019e2
// =================================================

void FUN_000019e2(void)

{
  int iVar1;
  uint uVar2;
  byte bVar3;
  int iVar4;
  
  iVar1 = DAT_00001bec;
  bVar3 = 0;
  uVar2 = 0;
  iVar4 = DAT_00001bec + 0x39;
  do {
    bVar3 = bVar3 | *(byte *)(iVar4 + uVar2);
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 8);
  if (bVar3 != 0) {
    *(undefined1 *)(DAT_00001bec + -0xd) = 1;
    *(undefined1 *)(iVar1 + -0x18) = 0;
    uVar2 = 0;
    do {
      *(undefined1 *)(iVar4 + uVar2) = 0;
      uVar2 = uVar2 + 1 & 0xff;
    } while (uVar2 < 8);
  }
  iVar4 = DAT_00001bfc;
  bVar3 = 0;
  uVar2 = 1;
  do {
    bVar3 = bVar3 | *(byte *)(DAT_00001bfc + uVar2);
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 0x10);
  if (bVar3 != 0) {
    *(undefined1 *)(iVar1 + -9) = 1;
    uVar2 = 1;
    do {
      *(undefined1 *)(iVar4 + uVar2) = 0;
      uVar2 = uVar2 + 1 & 0xff;
    } while (uVar2 < 0x10);
  }
  bVar3 = 0;
  uVar2 = 1;
  iVar4 = DAT_00001bec + 0x10;
  do {
    bVar3 = bVar3 | *(byte *)(iVar4 + uVar2);
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 3);
  if (bVar3 != 0) {
    *(undefined1 *)(iVar1 + -0xb) = 1;
    uVar2 = 1;
    do {
      *(undefined1 *)(iVar4 + uVar2) = 0;
      uVar2 = uVar2 + 1 & 0xff;
    } while (uVar2 < 3);
  }
  iVar4 = DAT_00001bec;
  if (*(char *)(DAT_00001bec + 0xd) != '\0') {
    *(undefined1 *)(iVar1 + -10) = 1;
    *(undefined1 *)(iVar4 + 0xd) = 0;
  }
  bVar3 = 0;
  uVar2 = 1;
  iVar4 = DAT_00001bec + 0x2c;
  do {
    bVar3 = bVar3 | *(byte *)(iVar4 + uVar2);
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 5);
  if (bVar3 != 0) {
    *(undefined1 *)(iVar1 + -0xc) = 1;
    uVar2 = 1;
    do {
      *(undefined1 *)(iVar4 + uVar2) = 0;
      uVar2 = uVar2 + 1 & 0xff;
    } while (uVar2 < 5);
  }
  return;
}





// =================================================
// Function name: FUN_00001a94 at 00001a94
// =================================================

void FUN_00001a94(void)

{
  byte *pbVar1;
  byte bVar2;
  undefined2 uVar3;
  byte bVar4;
  int iVar5;
  undefined1 *puVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  char cVar11;
  uint uVar12;
  
  puVar6 = DAT_00001bfc;
  iVar5 = DAT_00001bec;
  uVar7 = (uint)*(byte *)(DAT_00001bec + -0x19);
  cVar11 = *(char *)(DAT_00001bec + -0x16);
  uVar10 = uVar7 & 7;
  if (uVar7 - 0xe0 < 8) {
    *(undefined1 *)(DAT_00001bec + -0xd) = 1;
    if (cVar11 != '\x01') {
      *(byte *)(iVar5 + 0x39) = *(byte *)(iVar5 + 0x39) & (*(byte *)(DAT_00001c18 + uVar10) ^ 0xff);
      return;
    }
    *(byte *)(DAT_00001bec + 0x39) = *(byte *)(iVar5 + 0x39) | *(byte *)(DAT_00001c18 + uVar10);
    return;
  }
  if (uVar7 - 0xb0 < 0x20) {
    *(undefined1 *)(DAT_00001bec + -0xb) = 1;
    iVar5 = DAT_00001bec;
    if (cVar11 != '\x01') {
      *(undefined1 *)(DAT_00001bec + 0x10) = 3;
      *(undefined1 *)(iVar5 + 0x11) = 0;
      *(undefined1 *)(iVar5 + 0x12) = 0;
      return;
    }
    uVar3 = *(undefined2 *)(DAT_00001c1c + (uVar7 - 0xb0) * 2);
    *(undefined1 *)(DAT_00001bec + 0x10) = 3;
    *(char *)(iVar5 + 0x11) = (char)uVar3;
    *(char *)(iVar5 + 0x12) = (char)((ushort)uVar3 >> 8);
    return;
  }
  if (uVar7 - 0xa8 < 3) {
    *(undefined1 *)(DAT_00001bec + -10) = 1;
    iVar5 = DAT_00001bec;
    iVar8 = DAT_00001c18 + (uint)*(byte *)(DAT_00001bec + -0x19);
    pbVar1 = (byte *)(DAT_00001bec + 0xd);
    if (cVar11 == '\x01') {
      *(undefined1 *)(DAT_00001bec + 0xc) = 2;
      *(byte *)(iVar5 + 0xd) = *pbVar1 | *(byte *)(iVar8 + -0xa8);
      return;
    }
    *(undefined1 *)(DAT_00001bec + 0xc) = 2;
    *(byte *)(iVar5 + 0xd) = *pbVar1 & (*(byte *)(iVar8 + -0xa8) ^ 0xff);
    return;
  }
  bVar2 = *(byte *)(DAT_00001bec + -0x18);
  uVar9 = (uint)bVar2;
  iVar8 = DAT_00001bec + 0x39 + uVar9;
  bVar4 = *(byte *)(DAT_00001bec + -0x19) >> 3;
  if (cVar11 != '\x01') {
    if (uVar9 != 0) {
      cVar11 = *(char *)(DAT_00001bec + -0x18) + -1;
      if (*(byte *)(iVar8 + 2) == uVar7) {
        *(undefined1 *)(iVar8 + 2) = 0;
        *(undefined1 *)(iVar5 + -0xd) = 1;
        *(char *)(iVar5 + -0x18) = cVar11;
      }
      else {
        iVar8 = DAT_00001bec + 0x39;
        for (uVar12 = 0; uVar12 < uVar9; uVar12 = uVar12 + 1 & 0xffff) {
          if (*(byte *)(iVar8 + uVar12 + 2) == uVar7) {
            for (; uVar12 < uVar9; uVar12 = uVar12 + 1 & 0xffff) {
              *(undefined1 *)(iVar8 + uVar12 + 2) = *(undefined1 *)(iVar8 + uVar12 + 3);
            }
            *(undefined1 *)(iVar8 + uVar12 + 2) = 0;
            *(undefined1 *)(iVar5 + -0xd) = 1;
            *(char *)(iVar5 + -0x18) = cVar11;
            return;
          }
        }
      }
    }
    if (0x77 < uVar7) {
      return;
    }
    *(undefined1 *)(DAT_00002028 + 0x17) = 1;
    *DAT_0000202c = 1;
    puVar6[bVar4 + 1] = puVar6[bVar4 + 1] & (*(byte *)(DAT_00002030 + uVar10) ^ 0xff);
    return;
  }
  if (*DAT_00001bf4 == '\x01') {
    uVar12 = 6;
  }
  else {
    uVar12 = 5;
  }
  if (uVar9 < uVar12) {
    if (uVar9 != 0) {
      for (uVar10 = 0; uVar10 < uVar9; uVar10 = uVar10 + 1 & 0xffff) {
        if (*(byte *)(DAT_00001bec + uVar10 + 0x3b) == uVar7) {
          return;
        }
      }
    }
    *(byte *)(iVar8 + 2) = *(byte *)(DAT_00001bec + -0x19);
    *(byte *)(iVar5 + -0x18) = bVar2 + 1;
    *(undefined1 *)(iVar5 + -0xd) = 1;
  }
  else if (uVar7 < 0x78) {
    *(undefined1 *)(DAT_00001bec + -9) = 1;
    *DAT_00001bfc = 1;
    puVar6[bVar4 + 1] = puVar6[bVar4 + 1] | *(byte *)(DAT_00001c18 + uVar10);
    return;
  }
  return;
}





// =================================================
// Function name: FUN_00001c60 at 00001c60
// =================================================

void FUN_00001c60(void)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  byte bVar6;
  uint uVar7;
  int iVar8;
  undefined2 *puVar9;
  ushort *puVar10;
  byte bVar11;
  uint *puVar12;
  
  iVar3 = DAT_00002028;
  if (*(char *)(DAT_00002028 + 0x21) != '\0') {
    puVar12 = (uint *)(DAT_00002028 + 100);
    uVar7 = *puVar12;
    *puVar12 = uVar7 + 1;
    if (*(uint *)(iVar3 + 0x68) <= uVar7 + 1) {
      *puVar12 = 0;
      iVar4 = DAT_00002028;
      iVar8 = (uint)*(ushort *)(iVar3 + 0x44) * 4 + *(int *)(DAT_00002028 + 0x48);
      *(uint *)(iVar3 + 0x68) = *(uint *)(iVar8 + 4) & 0xfffffff;
      iVar5 = DAT_00002028;
      bVar6 = *(byte *)(iVar8 + 3);
      bVar1 = *(byte *)(iVar8 + 2);
      bVar11 = bVar6 & 0x70;
      if (bVar11 == 0x10) {
        *(undefined1 *)(iVar4 + 0x14) = 1;
        if ((char)bVar6 < '\0') {
          *(byte *)(iVar5 + 0x4d) = *(byte *)(DAT_00002028 + 0x4d) | bVar1;
        }
        else {
          *(byte *)(iVar5 + 0x4d) = *(byte *)(DAT_00002028 + 0x4d) & ~bVar1;
        }
      }
      else if (bVar11 == 0x20) {
        *(byte *)(DAT_00002028 + 0x50) = bVar1;
      }
      else if (bVar11 == 0x30) {
        *(byte *)(iVar4 + 7) = bVar1;
        *(undefined1 *)(iVar4 + 10) = 0;
        if ((char)bVar6 < '\0') {
          *(undefined1 *)(iVar4 + 10) = 1;
        }
        FUN_00001a94();
      }
      iVar5 = DAT_00002028;
      puVar10 = (ushort *)(DAT_00002028 + 0x44);
      uVar2 = *puVar10;
      *puVar10 = uVar2 + 2;
      iVar8 = DAT_00002028;
      if (*(ushort *)(iVar5 + 0x46) <= (ushort)(uVar2 + 2)) {
        if (*(char *)(iVar4 + 0x1f) != '\0') {
          if ((*(char *)(iVar4 + 0x1f) == '\x01') &&
             (bVar6 = *(byte *)(DAT_00002028 + 0x2e) + 1, *(byte *)(DAT_00002028 + 0x2e) = bVar6,
             *(byte *)(iVar8 + 0x2f) <= bVar6)) {
            *(undefined1 *)(iVar3 + 0x21) = 0;
            FUN_000019e2();
            return;
          }
          puVar9 = (undefined2 *)
                   (*(int *)((uint)*(byte *)(iVar4 + 0x1e) * 4 + DAT_00002034 + 0x40) +
                   DAT_00002034 + 0x40);
          *puVar12 = 0;
          *(undefined4 *)(iVar3 + 0x68) = 10;
          *puVar10 = 0;
          *(undefined2 *)(iVar5 + 0x46) = *puVar9;
          *(undefined2 **)(iVar4 + 0x48) = puVar9 + 4;
          return;
        }
        *(undefined1 *)(iVar3 + 0x21) = 0;
        FUN_000019e2();
      }
    }
  }
  return;
}





// =================================================
// Function name: FUN_00001d52 at 00001d52
// =================================================

void FUN_00001d52(void)

{
  byte *pbVar1;
  byte bVar2;
  undefined1 *puVar3;
  uint uVar4;
  byte *pbVar5;
  
  pbVar1 = DAT_00002028;
  bVar2 = *DAT_00002028;
  *DAT_00002028 = bVar2 + 1;
  if (0x1d < (byte)(bVar2 + 1)) {
    *pbVar1 = 0;
    if (pbVar1[0xb] == 1) {
      bVar2 = pbVar1[0x1b];
      puVar3 = DAT_00002038;
      if (bVar2 != 0) {
        if (bVar2 == 1) {
          puVar3 = &DAT_00008a00;
        }
        else {
          puVar3 = DAT_0000203c;
          if ((bVar2 != 2) && (puVar3 = (undefined1 *)0x0, bVar2 == 3)) {
            puVar3 = &DAT_00008b00;
          }
        }
      }
      uVar4 = (uint)pbVar1[0x1a];
      if (puVar3[uVar4] == '\0') {
        pbVar1[0xb] = 0;
        return;
      }
      pbVar1[7] = puVar3[uVar4];
      bVar2 = (byte)(uVar4 + 1);
      pbVar1[0x1a] = bVar2;
      pbVar1[10] = puVar3[uVar4 + 1 & 0xff];
      pbVar1[0x1a] = bVar2 + 1;
      FUN_00001a94();
    }
    else if (pbVar1[0xc] != 0) {
      pbVar5 = pbVar1 + 0x20;
      bVar2 = *pbVar5 + 1;
      *pbVar5 = bVar2;
      if ((bVar2 & 1) == 0) {
        pbVar1[10] = 1;
        pbVar1[7] = *(byte *)(*(int *)(pbVar1 + 0x48) + (uint)(bVar2 >> 1));
        FUN_00001a94();
      }
      else {
        FUN_000019e2();
      }
      if (*pbVar5 < 7) {
        return;
      }
      pbVar1[0xc] = 0;
      return;
    }
  }
  return;
}





// =================================================
// Function name: FUN_00001dee at 00001dee
// =================================================

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00001e94) */
/* WARNING: Removing unreachable block (ram,0x00001e94) */

undefined4 FUN_00001dee(void)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = (uint)*(byte *)(DAT_00002028 + 6);
  if (*DAT_00002040 == '\0') {
    if (*(char *)(DAT_00002028 + 9) == '\0') {
      if (*(int *)(DAT_00002044 + 0x3c) != DAT_00002050) {
        return 1;
      }
      uVar1 = *(uint *)((uint)*(byte *)(DAT_00002048 + uVar1) * 4 + DAT_0000204c + 0x40);
    }
    else {
      if (DAT_0000a43c != DAT_00002050) {
        return 1;
      }
      uVar1 = *(uint *)(&DAT_0000a200 + (uint)*(byte *)(DAT_00002048 + uVar1) * 4);
    }
  }
  else if (*DAT_00002054 == '\0') {
    if (*(int *)(DAT_00002044 + 0x3c) != DAT_00002050) {
      return 1;
    }
    uVar1 = *(uint *)((uint)*(byte *)(DAT_00002048 + uVar1) * 4 + DAT_0000204c + 0x40);
  }
  else {
    if (DAT_0000a43c != DAT_00002050) {
      return 1;
    }
    uVar1 = *(uint *)(&DAT_0000a200 + (uint)*(byte *)(DAT_00002048 + uVar1) * 4);
  }
  uVar1 = uVar1 & 0xff;
  if (uVar1 != 0) {
                    /* WARNING: Could not recover jumptable at 0x00001e94. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    if (DAT_00001e98 <= uVar1) {
      uVar1 = (uint)DAT_00001e98;
    }
    uVar2 = (*(code *)((uint)*(byte *)(uVar1 + 0x1e99) * 2 + 0x1e99))
                      (*(undefined1 *)(DAT_00002028 + 10));
    return uVar2;
  }
  return 1;
}





// =================================================
// Function name: FUN_00001fc6 at 00001fc6
// =================================================

void FUN_00001fc6(void)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  undefined1 *puVar4;
  
  iVar2 = DAT_00002028;
  puVar4 = (undefined1 *)(DAT_0000202c + 0x10);
  if (*(char *)(DAT_00002028 + 0x1c) == '\0') {
    *(undefined1 *)(DAT_00002028 + 0x1a) = 0;
    *(undefined1 *)(iVar2 + 0x1c) = 1;
    *DAT_00002058 = 0;
    uVar3 = 0;
    do {
      puVar4[uVar3] = 0;
      uVar3 = uVar3 + 1 & 0xff;
    } while (uVar3 < 0x78);
    return;
  }
  *(undefined1 *)(DAT_00002028 + 0x1c) = 0;
  *puVar4 = *(undefined1 *)(iVar2 + 0x1a);
  cVar1 = *(char *)(iVar2 + 0x1b);
  if (cVar1 == '\0') {
    FUN_0000364a(&DAT_00008800,DAT_0000202c + 0x10,0x180,0x79);
    return;
  }
  if (cVar1 == '\x01') {
    FUN_0000364a(&DAT_00008800,DAT_0000245c,0x200,0x79);
    return;
  }
  if (cVar1 != '\x02') {
    if (cVar1 == '\x03') {
      FUN_0000364a(&DAT_00008800,DAT_0000202c + 0x10,0x300,0x79);
    }
    return;
  }
  FUN_0000364a(&DAT_00008800,DAT_0000245c,0x280,0x79);
  return;
}





// =================================================
// Function name: FUN_00002078 at 00002078
// =================================================

void FUN_00002078(void)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  byte bVar6;
  int iVar7;
  undefined1 *puVar8;
  char *pcVar9;
  char *pcVar10;
  byte *pbVar11;
  byte *pbVar12;
  uint uVar13;
  byte bVar14;
  undefined1 *puVar15;
  char cVar16;
  bool bVar17;
  
  puVar15 = DAT_00002460;
  iVar7 = DAT_0000245c;
  cVar1 = DAT_00002460[0x1c];
  cVar2 = DAT_00002460[9];
  cVar16 = DAT_00002460[10];
  if ((cVar1 != '\0') && (cVar2 == '\0')) {
    cVar3 = DAT_00002460[7];
    if ((cVar3 != -0x51) &&
       ((((cVar3 != ':' && (cVar3 != ';')) && (cVar3 != '<')) && (cVar3 != '=')))) {
      if ((byte)DAT_00002460[0x1a] < 0x78) {
        uVar13 = (uint)(byte)(DAT_00002460[0x1a] + 1);
        *(char *)(DAT_0000245c + uVar13) = cVar3;
        uVar13 = uVar13 + 1;
        puVar15[0x1a] = (char)uVar13;
        *(char *)(iVar7 + (uVar13 & 0xff)) = cVar16;
        puVar15[7] = 0;
        goto LAB_000020c6;
      }
      DAT_00002460[7] = 0;
      FUN_0000d4f2(7);
    }
    return;
  }
LAB_000020c6:
  pbVar12 = DAT_00002488;
  pbVar11 = DAT_00002474;
  pcVar10 = DAT_00002470;
  pcVar9 = DAT_00002468;
  puVar8 = DAT_00002460;
  if (((cVar1 == '\0') || (cVar2 == '\0')) || (cVar16 != '\x01')) {
    bVar17 = cVar16 == '\0';
    do {
      if (bVar17) {
        return;
      }
      if (*DAT_00002464 != '\0') {
        return;
      }
      cVar1 = puVar15[7];
      if (cVar1 == -0x62) {
        puVar15[7] = 0;
        if (*DAT_0000248c != '\0') {
          *DAT_0000248c = '\0';
          return;
        }
        *DAT_0000248c = '\x01';
        return;
      }
      cVar2 = *DAT_00002468;
      if (cVar1 == -0x61) {
        puVar15[7] = 0;
        if (cVar2 != '\0') {
          *pcVar9 = '\0';
          return;
        }
        *pcVar9 = '\x01';
        return;
      }
      cVar2 = *DAT_00002468;
      cVar3 = DAT_00002460[0xf];
      cVar4 = *DAT_0000246c;
      cVar5 = *DAT_00002470;
      if (cVar1 == -0x2d) {
        puVar15[7] = 0;
        if ((cVar3 != '\0' || cVar2 != '\0') || cVar4 != '\0') {
          return;
        }
        *pcVar10 = cVar5 + '\x01';
        if (0x12 < (byte)(cVar5 + 1U)) {
          *pcVar10 = '\0';
        }
        *DAT_00002484 = DAT_00007004;
        *DAT_00002480 = DAT_00007005;
        FUN_0000a440();
        *DAT_00002490 = 1;
        *DAT_00002494 = 0;
        FUN_0000d234();
        FUN_0000ce7e();
        FUN_0000d436();
        *DAT_00002498 = 0;
        return;
      }
      bVar14 = *DAT_00002474;
      if (cVar1 == -0x26) {
        DAT_00002460[7] = 0;
        if (cVar4 != '\0') {
          return;
        }
        *pbVar11 = bVar14 + 1;
        if (*DAT_0000249c < (byte)(bVar14 + 1)) {
          *pbVar11 = 0;
        }
        FUN_0000ce7e();
        FUN_0000d436();
        *DAT_00002498 = 0;
        return;
      }
      if (cVar1 == -0x69) {
        DAT_00002460[7] = 0;
        if (cVar3 != '\0' || cVar2 != '\0') {
          return;
        }
        *pcVar10 = '\0';
        *DAT_00002484 = DAT_00007004;
        *DAT_00002480 = DAT_00007005;
        FUN_0000a440();
        *DAT_00002490 = 1;
        *DAT_00002494 = 0;
        FUN_0000d234();
        FUN_0000ce7e();
        FUN_0000d436();
        return;
      }
      if (cVar1 == -0x68) {
        DAT_00002460[7] = 0;
        if (cVar3 != '\0' || cVar2 != '\0') {
          return;
        }
        *pcVar10 = '\x06';
        *DAT_00002484 = DAT_00007004;
        *DAT_00002480 = DAT_00007005;
        FUN_0000a440();
        *DAT_00002490 = 1;
        *DAT_00002494 = 0;
        FUN_0000d234();
        FUN_0000ce7e();
        FUN_0000d436();
        return;
      }
      if (cVar1 == -0x67) {
        DAT_00002460[7] = 0;
        if (cVar5 == '\n') {
          *pcVar10 = '\t';
        }
        else if (cVar5 == '\t') {
          *pcVar10 = '\v';
        }
        else if (cVar5 == '\v') {
          *pcVar10 = '\b';
        }
        else if (cVar5 == '\b') {
          *pcVar10 = '\x03';
        }
        else if (cVar5 == '\x03') {
          *pcVar10 = '\x10';
        }
        else if (cVar5 == '\x10') {
          *pcVar10 = '\x04';
        }
        else if (cVar5 == '\x04') {
          *pcVar10 = '\x11';
        }
        else if (cVar5 == '\x11') {
          *pcVar10 = '\x0f';
        }
        else if (cVar5 == '\x0f') {
          *pcVar10 = '\x12';
        }
        else {
          *pcVar10 = '\n';
        }
        *DAT_00002484 = DAT_00007004;
        *DAT_00002480 = DAT_00007005;
        FUN_0000a440();
        *DAT_00002490 = 1;
        *DAT_00002494 = 0;
        FUN_0000d234();
        FUN_0000ce7e();
        FUN_0000d436();
        return;
      }
      if (cVar1 == -0x66) {
        DAT_00002460[7] = 0;
        if (cVar5 == '\x01') {
          *pcVar10 = '\r';
        }
        else if (cVar5 == '\r') {
          *pcVar10 = '\x0e';
        }
        else if (cVar5 == '\x0e') {
          *pcVar10 = '\f';
        }
        else if (cVar5 == '\f') {
          *pcVar10 = '\x02';
        }
        else {
          *pcVar10 = '\x01';
        }
        *DAT_00002484 = DAT_00007004;
        *DAT_00002480 = DAT_00007005;
        FUN_0000a440();
        *DAT_00002490 = 1;
        *DAT_00002494 = 0;
        FUN_0000d234();
        FUN_0000ce7e();
        FUN_0000d436();
        return;
      }
      cVar2 = *DAT_00002478;
      bVar6 = *DAT_0000247c;
      if (cVar1 == -0x30) {
        DAT_00002460[7] = 0;
        if (cVar2 != '\x12') {
          return;
        }
        if (5 < bVar6) {
          return;
        }
        if (bVar6 == 0) {
          return;
        }
        if (cVar4 == '\0') {
          *DAT_0000246c = '\x01';
          *DAT_00002888 = 0;
          iVar7 = DAT_0000288c;
          uVar13 = 0;
          do {
            *(undefined1 *)(iVar7 + uVar13) = 0xff;
            uVar13 = uVar13 + 1 & 0xff;
          } while (uVar13 < 0x7e);
          return;
        }
        *DAT_0000246c = '\0';
        if (bVar14 < 8) {
          return;
        }
        if (bVar6 == 1) {
          FUN_0000364a(0x8000,DAT_0000288c,0x200,0x7e);
          return;
        }
        if (bVar6 == 2) {
          FUN_0000364a(0x8000,DAT_0000288c,0x280,0x7e);
          return;
        }
        if (bVar6 != 3) {
          if (bVar6 == 4) {
            FUN_0000364a(0x8000,DAT_0000288c,0x380,0x7e);
            return;
          }
          if (bVar6 != 5) {
            return;
          }
          FUN_0000364a(&DAT_00008400,DAT_000024a0,0,0x7e);
          return;
        }
        FUN_0000364a(0x8000,DAT_0000288c,0x300,0x7e);
        return;
      }
      if (cVar1 == -0x28) {
        DAT_00002460[7] = 0;
        if (*DAT_00002890 != '\x01') {
          *DAT_00002890 = '\x01';
          return;
        }
        *DAT_00002890 = '\0';
        return;
      }
      if (cVar1 == -0x14) {
        DAT_00002460[7] = 0;
        puVar8[0xb] = 1;
        puVar8[0x1a] = 0;
        return;
      }
      bVar14 = *DAT_00002480;
      if (cVar1 == -0x2a) {
        *(undefined1 *)(DAT_00002894 + 7) = 0;
        if (bVar14 < 5) {
          *DAT_00002898 = bVar14 + 1;
          *DAT_0000289c = 1;
          FUN_0000d436();
        }
        else {
          FUN_0000d4f2(7);
        }
        *DAT_000028a0 = 0;
        return;
      }
      if (cVar1 == -0x29) {
        *(undefined1 *)(DAT_00002894 + 7) = 0;
        if (bVar14 < 2) {
          FUN_0000d4f2(7);
        }
        else {
          *DAT_00002898 = bVar14 - 1;
          *DAT_0000289c = 1;
          FUN_0000d436();
        }
        *DAT_000028a0 = 0;
        return;
      }
      bVar14 = *DAT_00002484;
      if (cVar1 == -0x2c) {
        *(undefined1 *)(DAT_00002894 + 7) = 0;
        if (cVar16 != '\x01') {
          return;
        }
        if (bVar14 < 5) {
          *DAT_000028a4 = bVar14 + 1;
          FUN_0000a440();
          FUN_0000d436();
        }
        else {
          FUN_0000d4f2(7);
        }
        *DAT_000028a0 = 0;
        return;
      }
      if (cVar1 == -0x2b) {
        *(undefined1 *)(DAT_00002894 + 7) = 0;
        if (cVar16 != '\x01') {
          return;
        }
        if (bVar14 < 2) {
          FUN_0000d4f2(7);
        }
        else {
          *DAT_000028a4 = bVar14 - 1;
          FUN_0000a440();
          FUN_0000d436();
        }
        *DAT_000028a0 = 0;
        return;
      }
      bVar14 = *DAT_00002488;
      if (cVar1 == -0x12) {
        *(undefined1 *)(DAT_00002894 + 7) = 0;
        if (bVar14 < 5) {
          *pbVar12 = bVar14 + 1;
          FUN_0000d20c();
          return;
        }
        FUN_0000d4f2(7);
        return;
      }
      if (cVar1 == -0x13) {
        *(undefined1 *)(DAT_00002894 + 7) = 0;
        if (bVar14 != 0) {
          *pbVar12 = bVar14 - 1;
          FUN_0000d20c();
          return;
        }
        FUN_0000d4f2(7);
        return;
      }
      if (cVar1 == -0x6d) {
        DAT_00002460[0x1b] = 0;
        FUN_00001fc6();
        return;
      }
      if (cVar1 == -0x6c) {
        DAT_00002460[0x1b] = 1;
        FUN_00001fc6();
        return;
      }
      if (cVar1 == -0x6b) {
        DAT_00002460[0x1b] = 2;
        FUN_00001fc6();
        return;
      }
      if (cVar1 == -0x6a) {
        DAT_00002460[0x1b] = 3;
        FUN_00001fc6();
        return;
      }
      cVar16 = '\x13';
      bVar14 = *DAT_0000247c + 1;
      if (cVar1 == -0x24) {
        if (cVar4 != '\0') {
          return;
        }
        if (bVar6 < 4) {
          *DAT_000028a8 = bVar14;
        }
        else {
          *DAT_000028a8 = 1;
        }
        *pcVar10 = '\x13';
        FUN_0000d234();
        FUN_0000ce7e();
        FUN_0000d436();
        *DAT_000028a0 = 0;
        return;
      }
      if (cVar1 == -0x23) {
        if ((bVar6 == 2) && (cVar2 == '\x12')) {
          return;
        }
        *DAT_000028a8 = 2;
        *DAT_000028ac = 0;
        *pcVar10 = '\x13';
        FUN_0000d234();
        FUN_0000ce7e();
        FUN_0000d436();
        return;
      }
      if (cVar1 == -0x22) {
        if ((bVar6 == 3) && (cVar2 == '\x12')) {
          return;
        }
        *DAT_000028a8 = 3;
        *DAT_000028ac = 0;
        *pcVar10 = '\x13';
        FUN_0000d234();
        FUN_0000ce7e();
        FUN_0000d436();
        return;
      }
      if (cVar1 == -0x21) {
        if ((bVar6 == 4) && (cVar2 == '\x12')) {
          return;
        }
        *DAT_000028a8 = 4;
        *DAT_000028ac = 0;
        *pcVar10 = '\x13';
        FUN_0000d234();
        FUN_0000ce7e();
        FUN_0000d436();
        return;
      }
      if (cVar1 == -0x60) {
        if ((bVar6 == 5) && (cVar2 == '\x12')) {
          return;
        }
        *DAT_000028a8 = 5;
        *DAT_000028ac = 0;
        *pcVar10 = '\x13';
        FUN_0000d234();
        FUN_0000ce7e();
        FUN_0000d436();
        return;
      }
      if (cVar1 == -0x5f) {
        *(undefined1 *)(DAT_00002894 + 7) = 0;
        pbVar11 = DAT_000028a8;
        if (cVar2 == '\x12') {
          *DAT_000028a8 = bVar14;
          if (5 < bVar14) {
            *pbVar11 = 1;
          }
        }
        else {
          *pcVar10 = '\x13';
        }
        *DAT_000028a4 = DAT_00007004;
        *DAT_00002898 = DAT_00007005;
        FUN_0000a440();
        *DAT_0000289c = 1;
        *DAT_00002890 = '\0';
        *DAT_000028b0 = 0;
        FUN_0000d234();
        FUN_0000ce7e();
        FUN_0000d436();
        return;
      }
      if (cVar1 == -0x5e) {
        if ((bVar6 == 7) && (cVar2 == '\x12')) {
          return;
        }
        *DAT_000028a8 = 7;
        *DAT_000028ac = 0;
        *pcVar10 = '\x13';
        FUN_0000d234();
        FUN_0000ce7e();
        FUN_0000d436();
        return;
      }
      if (cVar1 == -0x5d) {
        if ((bVar6 == 8) && (cVar2 == '\x12')) {
          return;
        }
        *DAT_000028a8 = 8;
        *DAT_000028ac = 0;
        *pcVar10 = '\x13';
        FUN_0000d234();
        FUN_0000ce7e();
        FUN_0000d436();
        return;
      }
      if (cVar1 == ':') {
        if (*DAT_000028b4 == '\0') {
          return;
        }
        *DAT_00002460 = 0;
        puVar8[0xb] = 1;
        puVar8[0x1b] = 0;
        puVar8[7] = 0;
        puVar8[0x1a] = 1;
        return;
      }
      if (cVar1 == ';') {
        if (DAT_00008a00 == '\0') {
          return;
        }
        *DAT_00002460 = 0;
        puVar8[0xb] = 1;
        puVar8[0x1b] = 1;
        puVar8[7] = 0;
        puVar8[0x1a] = 1;
        return;
      }
      if (cVar1 == '<') {
        if (*DAT_000028b8 == '\0') {
          return;
        }
        *DAT_00002460 = 0;
        puVar8[0xb] = 1;
        puVar8[0x1b] = 2;
        puVar8[7] = 0;
        puVar8[0x1a] = 1;
        return;
      }
      if (cVar1 != '=') {
        return;
      }
      bVar17 = true;
      puVar15 = DAT_00002460;
    } while (DAT_00008b00 == '\0');
    *DAT_00002460 = 0;
    puVar8[0xb] = 1;
    puVar8[0x1b] = 3;
    puVar8[7] = 0;
    puVar8[0x1a] = 1;
  }
  else {
    cVar1 = puVar15[7];
    if (cVar1 == -0x6d) {
      puVar15[0x1b] = 0;
      FUN_00001fc6();
    }
    else if (cVar1 == -0x6c) {
      puVar15[0x1b] = 1;
      FUN_00001fc6();
    }
    else if (cVar1 == -0x6b) {
      puVar15[0x1b] = 2;
      FUN_00001fc6();
    }
    else if (cVar1 == -0x6a) {
      puVar15[0x1b] = 3;
      FUN_00001fc6();
    }
    puVar15[7] = 0;
  }
  return;
}





// =================================================
// Function name: FUN_00002774 at 00002774
// =================================================

undefined4 FUN_00002774(void)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  int iVar6;
  int iVar7;
  char *pcVar8;
  char *pcVar9;
  undefined1 *puVar10;
  
  pcVar9 = DAT_000028c0;
  pcVar8 = DAT_000028bc;
  iVar6 = DAT_00002894;
  cVar1 = *(char *)(DAT_00002894 + 7);
  cVar2 = *(char *)(DAT_00002894 + 10);
  if (cVar1 == -0x2e) {
    if (cVar2 == '\0') {
      *(undefined1 *)(DAT_00002894 + 0x23) = 0;
    }
    else if (*DAT_000028c4 == '\0') {
      *(undefined1 *)(DAT_00002894 + 0x23) = 0x1e;
    }
    else {
      *DAT_000028c4 = '\0';
      FUN_0000356c();
      FUN_0000a4c6();
    }
    return 0;
  }
  cVar3 = *DAT_000028bc;
  if (cVar1 == -0x17) {
    if (cVar3 != '\0') {
      if (cVar2 == '\0') {
        *(undefined1 *)(DAT_00002894 + 0x23) = 0;
      }
      else {
        *DAT_000028c8 = 0;
        *DAT_000028cc = 0;
        if (cVar3 != '\x02') {
          *pcVar8 = '\x02';
          *DAT_000028d0 = 1;
          *DAT_000028d4 = 2;
          *DAT_000028d8 = 0;
          *DAT_000028dc = 0;
          FUN_000048b2();
        }
        *(undefined1 *)(iVar6 + 0x23) = 0x32;
        *DAT_000028e0 = 3;
        FUN_0000d436();
        *DAT_000028e4 = 0;
      }
      return 0;
    }
  }
  else {
    cVar4 = *(char *)(DAT_00002894 + 0x23);
    cVar5 = *DAT_000028c0;
    if (cVar1 == -0x5a) {
      if (cVar2 == '\0') {
        if (cVar4 != '\0') {
          *(undefined1 *)(DAT_00002894 + 0x23) = 0;
        }
      }
      else if (cVar3 != '\0') {
        *DAT_000028c8 = 0;
        *DAT_000028cc = 0;
        if ((cVar3 != '\x01') || (cVar5 != '\x01')) {
          FUN_000048b2();
        }
        iVar7 = DAT_00002894;
        if (*(char *)(DAT_00002894 + 0x10) != '\0') {
          *(undefined1 *)(DAT_00002894 + 0x13) = 1;
          *(undefined1 *)(iVar7 + 0x60) = 0;
        }
        *DAT_000028bc = '\x01';
        *DAT_000028d0 = 1;
        *DAT_000028d4 = 2;
        *DAT_000028d8 = 0;
        *DAT_000028dc = 0;
        *pcVar9 = '\x01';
        puVar10 = DAT_000028e8;
        *DAT_000028e8 = 0x51;
        puVar10[1] = 0x81;
        *DAT_000028ec = 1;
        *(undefined1 *)(iVar6 + 0x23) = 0x32;
        FUN_0000d436();
        *DAT_000028e0 = 3;
        *DAT_000028e4 = 0;
      }
      return 0;
    }
    if (cVar1 == -0x59) {
      if (cVar2 == '\0') {
        if (cVar4 != '\0') {
          *(undefined1 *)(DAT_00002894 + 0x23) = 0;
        }
      }
      else if (cVar3 != '\0') {
        *DAT_00002cd8 = 0;
        *DAT_00002cdc = 0;
        if ((cVar3 != '\x01') || (cVar5 != '\x02')) {
          FUN_000048b2();
        }
        iVar7 = DAT_00002ce0;
        if (*(char *)(DAT_00002ce0 + 0x10) != '\0') {
          *(undefined1 *)(DAT_00002ce0 + 0x13) = 1;
          *(undefined1 *)(iVar7 + 0x60) = 0;
        }
        *DAT_00002ce4 = 1;
        *DAT_00002ce8 = 1;
        *DAT_00002cec = 2;
        *DAT_00002cf0 = 0;
        *DAT_00002cf4 = 0;
        *pcVar9 = '\x02';
        puVar10 = DAT_00002cf8;
        *DAT_00002cf8 = 0x51;
        puVar10[1] = 0x82;
        *DAT_00002cfc = 1;
        *(undefined1 *)(iVar6 + 0x23) = 0x32;
        FUN_0000d436();
        *DAT_00002d00 = 3;
        *DAT_00002d04 = 0;
      }
      return 0;
    }
    if (cVar1 == -0x18) {
      if (cVar2 == '\0') {
        if (cVar4 != '\0') {
          *(undefined1 *)(DAT_00002894 + 0x23) = 0;
        }
      }
      else if (cVar3 != '\0') {
        *DAT_00002cd8 = 0;
        *DAT_00002cdc = 0;
        if ((cVar3 != '\x01') || (cVar5 != '\x04')) {
          FUN_000048b2();
        }
        iVar7 = DAT_00002ce0;
        if (*(char *)(DAT_00002ce0 + 0x10) != '\0') {
          *(undefined1 *)(DAT_00002ce0 + 0x13) = 1;
          *(undefined1 *)(iVar7 + 0x60) = 0;
        }
        *DAT_00002ce4 = 1;
        *DAT_00002ce8 = 1;
        *DAT_00002cec = 2;
        *DAT_00002cf0 = 0;
        *DAT_00002cf4 = 0;
        *pcVar9 = '\x04';
        puVar10 = DAT_00002cf8;
        *DAT_00002cf8 = 0x51;
        puVar10[1] = 0x83;
        *DAT_00002cfc = 1;
        *(undefined1 *)(iVar6 + 0x23) = 0x32;
        FUN_0000d436();
        *DAT_00002d00 = 3;
        *DAT_00002d04 = 0;
      }
      return 0;
    }
  }
  return 1;
}





// =================================================
// Function name: FUN_000029d6 at 000029d6
// =================================================

uint FUN_000029d6(void)

{
  uint uVar1;
  
  uVar1 = 0;
  while( true ) {
    if (*DAT_00002d0c <= uVar1) {
      return 0xff;
    }
    if (*(char *)(DAT_00002d08 + uVar1 * 2) == *(char *)(DAT_00002ce0 + 7)) break;
    uVar1 = uVar1 + 1 & 0xff;
  }
  return uVar1;
}





// =================================================
// Function name: FUN_000029fa at 000029fa
// =================================================

void FUN_000029fa(void)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  
  iVar5 = DAT_00002d14;
  iVar4 = DAT_00002d10;
  iVar3 = DAT_00002ce0;
  iVar7 = DAT_00002ce0 + 0x51;
  if (*(char *)(DAT_00002ce0 + 10) == '\0') {
    uVar6 = FUN_000029d6();
    if (uVar6 != 0xff) {
      bVar1 = *(byte *)(iVar7 + (uVar6 >> 3));
      bVar2 = *(byte *)(iVar5 + (uVar6 & 7));
      if ((bVar1 & bVar2) != 0) {
        if (*(char *)(iVar3 + 0x10) == '\0') {
          *(undefined1 *)(iVar3 + 7) = *(undefined1 *)(uVar6 * 2 + DAT_00002d08 + 1);
        }
        else {
          *(undefined1 *)(iVar3 + 7) = *(undefined1 *)(uVar6 * 2 + iVar4 + 1);
        }
        *(byte *)(iVar7 + (uVar6 >> 3)) = bVar1 & ~bVar2;
        return;
      }
    }
  }
  else if ((*(char *)(DAT_00002ce0 + 9) != '\0') && (uVar6 = FUN_000029d6(), uVar6 != 0xff)) {
    if (*(char *)(iVar3 + 0x10) == '\0') {
      *(undefined1 *)(iVar3 + 7) = *(undefined1 *)(uVar6 * 2 + DAT_00002d08 + 1);
    }
    else {
      *(undefined1 *)(iVar3 + 7) = *(undefined1 *)(uVar6 * 2 + iVar4 + 1);
    }
    *(byte *)(iVar7 + (uVar6 >> 3)) =
         *(byte *)(iVar7 + (uVar6 >> 3)) | *(byte *)(iVar5 + (uVar6 & 7));
  }
  return;
}





// =================================================
// Function name: FUN_00002a7a at 00002a7a
// =================================================

void FUN_00002a7a(void)

{
  char cVar1;
  int iVar2;
  undefined1 *puVar3;
  char *pcVar4;
  byte bVar5;
  int iVar6;
  uint uVar7;
  byte *pbVar8;
  
  if (*DAT_00002ce4 != '\0') {
    if (*DAT_00002d18 == '\0') {
      FUN_000048b2();
    }
    else {
      *DAT_00002d1c = 600;
    }
  }
  iVar2 = DAT_00002ce0;
  if (*(char *)(DAT_00002ce0 + 7) != '\0') {
    FUN_000029fa();
    iVar6 = FUN_00002774();
    if (iVar6 != 0) {
      *(undefined1 *)(iVar2 + 0x23) = 0;
      FUN_00002078();
      cVar1 = *(char *)(iVar2 + 7);
      if (cVar1 != '\0') {
        pbVar8 = (byte *)(iVar2 + 0x59);
        if (*(char *)(iVar2 + 0x10) != '\0') {
          if (cVar1 == -0x1d) {
            *(undefined1 *)(iVar2 + 7) = 0xe2;
          }
          else if (cVar1 == -0x1e) {
            *(undefined1 *)(iVar2 + 7) = 0xe3;
          }
          else if (cVar1 == -0x1a) {
            *(undefined1 *)(iVar2 + 7) = 0xe7;
          }
          else if (cVar1 == 'e') {
            *(undefined1 *)(iVar2 + 7) = 0xe6;
          }
          else if (cVar1 == 'F') {
            *(undefined1 *)(iVar2 + 7) = 0x21;
            if (*(char *)(iVar2 + 10) == '\0') {
              *pbVar8 = *pbVar8 & 0xf5;
            }
            else {
              *pbVar8 = *pbVar8 | 10;
            }
          }
        }
        if (*(char *)(iVar2 + 7) == -0x16) {
          *(undefined1 *)(iVar2 + 7) = 7;
          if (*(char *)(iVar2 + 10) == '\0') {
            *pbVar8 = *pbVar8 & 0xf7;
          }
          else {
            *pbVar8 = *pbVar8 | 8;
          }
        }
        cVar1 = *(char *)(iVar2 + 7);
        if (cVar1 == -0x52) {
          if (*(char *)(iVar2 + 10) == '\x01') {
            if (*(char *)(iVar2 + 0xf) == '\0') {
              *(undefined1 *)(iVar2 + 0xf) = 1;
            }
            else {
              *(undefined1 *)(iVar2 + 0xf) = 0;
            }
          }
        }
        else if (cVar1 == -0x2f) {
          if ((*(char *)(iVar2 + 10) == '\x01') && (*(char *)(iVar2 + 0x10) == '\0')) {
            if (*(char *)(iVar2 + 0xd) == '\x01') {
              *(undefined1 *)(iVar2 + 0xd) = 0;
            }
            else {
              *(undefined1 *)(iVar2 + 0xd) = 1;
            }
          }
        }
        else if (((*(char *)(iVar2 + 0xd) != '\x01') && (-1 < (int)((uint)*DAT_00002d20 << 0x18)))
                || ((cVar1 != -0x1d && ((cVar1 != -0x19 && (cVar1 != 'e')))))) {
          if (cVar1 == -9) {
            if (*(char *)(iVar2 + 10) == '\x01') {
              if (*(char *)(iVar2 + 0xe) == '\0') {
                *(undefined1 *)(iVar2 + 0xe) = 1;
              }
              else {
                *(undefined1 *)(iVar2 + 0xe) = 0;
              }
            }
          }
          else if (cVar1 == -0x10) {
            if (*(char *)(iVar2 + 10) == '\x01') {
              bVar5 = *(char *)(iVar2 + 0x11) + 1;
              *(byte *)(iVar2 + 0x11) = bVar5;
              if (2 < bVar5) {
                *(undefined1 *)(iVar2 + 0x11) = 0;
              }
              FUN_000019e2();
            }
          }
          else if (cVar1 == -0xf) {
            if (*(char *)(iVar2 + 10) == '\x01') {
              if (*(char *)(iVar2 + 0x12) == '\0') {
                *(undefined1 *)(iVar2 + 0x12) = 1;
              }
              else {
                *(undefined1 *)(iVar2 + 0x12) = 0;
              }
              FUN_000019e2();
            }
            *(undefined1 *)(iVar2 + 7) = 0;
          }
          else if (cVar1 == -0xe) {
            if (*(char *)(iVar2 + 10) != '\0') {
              FUN_0000d4f2(7);
              *(undefined1 *)(iVar2 + 0x10) = 1;
              FUN_000019e2();
            }
          }
          else if (cVar1 == -0xd) {
            if (*(char *)(iVar2 + 10) != '\0') {
              FUN_0000d4f2(7);
              *(undefined1 *)(iVar2 + 0x10) = 0;
              FUN_000019e2();
            }
          }
          else if ((cVar1 == -0x5c) &&
                  (*(undefined1 *)(iVar2 + 7) = 0, puVar3 = DAT_00002d24, *DAT_00002ce4 != '\0')) {
            if (*(char *)(iVar2 + 10) == '\0') {
              *DAT_00002d24 = 0;
              *DAT_00002d28 = 0;
            }
            else {
              FUN_00004774();
              FUN_00005182(10);
              *puVar3 = 1;
            }
          }
          else {
            uVar7 = (uint)*(byte *)(iVar2 + 7);
            if (0xf7 < uVar7) {
              if (*(char *)(iVar2 + 0xe) == '\0') {
                *(undefined1 *)(iVar2 + 7) = *(undefined1 *)(DAT_00002d2c + (uVar7 & 7) * 2);
              }
              else {
                *(undefined1 *)(iVar2 + 7) = *(undefined1 *)((uVar7 & 7) * 2 + DAT_00002d2c + 1);
              }
            }
            if ((*DAT_00002d30 != '\0') || (iVar6 = FUN_00001dee(), iVar6 != 0)) {
              if ((int)((uint)*DAT_00002d20 << 0x1a) < 0) {
                if (*(char *)(iVar2 + 7) == -0x1e) {
                  *(undefined1 *)(iVar2 + 7) = 0;
                  return;
                }
                if (*(char *)(iVar2 + 7) == '+') {
                  *(undefined1 *)(iVar2 + 7) = 0;
                  return;
                }
              }
              if ((int)((uint)*DAT_00002d20 << 0x19) < 0) {
                if (*(char *)(iVar2 + 7) == -0x1e) {
                  *(undefined1 *)(iVar2 + 7) = 0;
                  return;
                }
                if (*(char *)(iVar2 + 7) == '=') {
                  *(undefined1 *)(iVar2 + 7) = 0;
                  return;
                }
              }
              if (*(char *)(iVar2 + 7) == -0x51) {
                *(undefined1 *)(iVar2 + 3) = 1;
                *(undefined1 *)(iVar2 + 9) = 0;
                if (*(char *)(iVar2 + 10) == '\x01') {
                  *(undefined1 *)(iVar2 + 9) = 1;
                }
                if (*(char *)(iVar2 + 0x10) != '\0') {
                  if (*DAT_00002ce4 == '\x01') {
                    *(undefined1 *)(iVar2 + 0x18) = 1;
                  }
                  else {
                    *(undefined1 *)(iVar2 + 0x13) = 1;
                    *(undefined1 *)(iVar2 + 0x60) = 0;
                    if (*(char *)(iVar2 + 10) != '\0') {
                      *(undefined1 *)(iVar2 + 0x60) = 1;
                    }
                  }
                }
              }
              else {
                if (*(char *)(iVar2 + 7) == -99) {
                  if (*(char *)(iVar2 + 10) == '\x01') {
                    if (*(char *)(iVar2 + 0x10) == '\0') {
                      *(undefined1 *)(DAT_0000313c + 0x13) = 1;
                      *pbVar8 = 8;
                      *(undefined1 *)(iVar2 + 0x5b) = 6;
                      pcVar4 = DAT_00003138;
                      if (*DAT_00003138 == '\0') {
                        FUN_000008e8(1,DAT_0000313c + 0x59,8);
                      }
                      else {
                        FUN_00003f78();
                      }
                      FUN_00005182(10);
                      *(undefined1 *)(DAT_0000313c + 0x13) = 1;
                      *pbVar8 = 0;
                      *(undefined1 *)(iVar2 + 0x5b) = 0;
                      if (*pcVar4 == '\0') {
                        FUN_000008e8(1,DAT_0000313c + 0x59,8);
                      }
                      else {
                        FUN_00003f78();
                      }
                      FUN_00005182(10);
                      return;
                    }
                    *(undefined1 *)(iVar2 + 0x60) = 1;
                    cVar1 = *DAT_00003138;
                    if (cVar1 == '\x01') {
                      *(undefined1 *)(iVar2 + 0x18) = 1;
                    }
                    else {
                      *(undefined1 *)(iVar2 + 0x13) = 1;
                      *(undefined1 *)(iVar2 + 0x5b) = 0;
                      *(undefined1 *)(iVar2 + 0x60) = 1;
                    }
                    if (cVar1 == '\0') {
                      FUN_000008e8(1,DAT_0000313c + 0x59,8);
                    }
                    else {
                      FUN_00003f78();
                    }
                    FUN_00005182(10);
                    *(undefined1 *)(DAT_0000313c + 0x13) = 1;
                    *(undefined1 *)(iVar2 + 0x5b) = 0x2c;
                    *(undefined1 *)(iVar2 + 0x60) = 1;
                    pcVar4 = DAT_00003138;
                    if (*DAT_00003138 == '\0') {
                      FUN_000008e8(1,DAT_0000313c + 0x59,8);
                    }
                    else {
                      FUN_00003f78();
                    }
                    FUN_00005182(10);
                    *(undefined1 *)(DAT_0000313c + 0x13) = 1;
                    *(undefined1 *)(iVar2 + 0x5b) = 0;
                    *(undefined1 *)(iVar2 + 0x60) = 0;
                    if (*pcVar4 == '\0') {
                      FUN_000008e8(1,DAT_0000313c + 0x59,8);
                    }
                    else {
                      FUN_00003f78();
                    }
                    FUN_00005182(10);
                    return;
                  }
                  FUN_000019e2();
                }
                else if ((*DAT_00002d34 == '\x12') && (*DAT_00003140 == '\x01')) {
                  return;
                }
                if (*(char *)(iVar2 + 0xf) == '\0') {
                  FUN_00001a94();
                }
                else {
                  FUN_000019e2();
                }
              }
            }
          }
        }
      }
    }
  }
  return;
}





// =================================================
// Function name: FUN_00002e42 at 00002e42
// =================================================

void FUN_00002e42(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  
  iVar9 = DAT_0000313c;
  *(undefined1 *)(DAT_0000313c + 0x1d) = 1;
  iVar8 = DAT_0000317c;
  iVar7 = DAT_0000316c;
  iVar6 = DAT_00003154;
  iVar5 = DAT_0000314c;
  cVar1 = *(char *)(iVar9 + 10);
  cVar2 = *DAT_00003144;
  iVar9 = (uint)*(byte *)(iVar9 + 6) * 2;
  iVar11 = iVar9 + DAT_00003148;
  bVar3 = *DAT_00003150;
  if (cVar2 == '\a') {
    uVar10 = (uint)*(byte *)((uint)*(byte *)(DAT_00003148 + iVar9) * 8 + DAT_00003154 +
                            (uint)*(byte *)(iVar11 + 1));
    if (cVar1 == '\0') {
      *(char *)(DAT_0000314c + uVar10) = *DAT_00003158 + -2;
    }
    else {
      *(char *)(DAT_0000314c + uVar10) = *DAT_00003158 + -1;
      if (bVar3 == 8) {
        FUN_0000b01e(uVar10);
      }
      else if ((bVar3 == 0xff) && (*(char *)(DAT_0000315c + 4) == '\x01')) {
        FUN_0000b01e(uVar10);
      }
    }
    *(undefined1 *)(DAT_00003164 + uVar10) =
         *(undefined1 *)(DAT_00003160 + (uint)*(byte *)(iVar5 + uVar10));
  }
  else if ((cVar2 == '\b') && (cVar1 != '\0')) {
    uVar10 = (uint)*(byte *)(DAT_00003148 + iVar9);
    bVar3 = *(byte *)(DAT_00003168 + (uint)*(byte *)(iVar11 + 1));
    *(byte *)(DAT_0000316c + uVar10) = *(byte *)(DAT_0000316c + uVar10) | bVar3;
    *(byte *)(DAT_00003170 + uVar10) = *(byte *)(DAT_00003170 + uVar10) | bVar3;
    uVar10 = 1;
    do {
      iVar9 = iVar7 + uVar10;
      *(byte *)(iVar9 + -1) = *(byte *)(iVar9 + -1) | *(byte *)(iVar7 + uVar10);
      iVar9 = 0x13 - uVar10;
      *(byte *)(DAT_00003170 + iVar9) =
           *(byte *)(DAT_00003170 + iVar9) | *(byte *)(iVar9 + DAT_00003170 + -1);
      uVar10 = uVar10 + 1 & 0xff;
    } while (uVar10 < 0x13);
    uVar10 = 0;
    do {
      uVar13 = (uint)(*(byte *)(DAT_0000316c + uVar10) | *(byte *)(DAT_00003170 + uVar10));
      uVar12 = 0;
      do {
        if ((uVar13 & 1) != 0) {
          *(undefined1 *)(DAT_00003164 + (uint)*(byte *)(uVar10 * 8 + iVar6 + uVar12)) = 0xff;
          if (*DAT_00003150 == 8) {
            FUN_0000b01e();
          }
          else if ((*DAT_00003150 == 0xff) && (*(char *)(DAT_0000315c + 4) == '\x01')) {
            FUN_0000b01e();
          }
        }
        uVar13 = uVar13 >> 1;
        uVar12 = uVar12 + 1 & 0xff;
      } while (uVar12 < 6);
      uVar10 = uVar10 + 1 & 0xff;
    } while (uVar10 < 0x13);
  }
  else if (cVar2 == '\t') {
    uVar10 = (uint)*(byte *)((uint)*(byte *)(DAT_00003148 + iVar9) * 8 + DAT_00003154 +
                            (uint)*(byte *)(iVar11 + 1));
    if (cVar1 == '\0') {
      *(undefined1 *)(DAT_0000314c + uVar10) = 1;
      if (bVar3 == 8) {
        FUN_0000b01e(uVar10);
      }
      else if ((bVar3 == 0xff) && (*(char *)(DAT_0000315c + 4) == '\x01')) {
        FUN_0000b01e(uVar10);
      }
    }
    else {
      *(undefined1 *)(DAT_0000314c + uVar10) = 0;
    }
    *(undefined1 *)(DAT_00003164 + uVar10) =
         *(undefined1 *)(DAT_00003160 + (uint)*(byte *)(iVar5 + uVar10));
  }
  else if ((cVar2 == '\x0f') && (cVar1 != '\0')) {
    uVar10 = (uint)*(byte *)(DAT_00003148 + iVar9);
    uVar4 = *(undefined1 *)(DAT_00003168 + (uint)*(byte *)(iVar11 + 1));
    *(undefined1 *)(DAT_0000316c + uVar10) = uVar4;
    *(undefined1 *)(DAT_00003170 + uVar10) = uVar4;
    *(undefined1 *)(DAT_00003174 + uVar10) = uVar4;
    *(undefined1 *)(DAT_00003178 + uVar10) = uVar4;
    uVar10 = 0;
    do {
      uVar13 = (uint)(byte)(*(byte *)(DAT_0000316c + uVar10) | *(byte *)(DAT_00003170 + uVar10) |
                           *(byte *)(DAT_00003174 + uVar10) | *(byte *)(DAT_00003178 + uVar10));
      uVar12 = 0;
      do {
        if ((uVar13 & 1) != 0) {
          *(undefined1 *)(DAT_00003164 + (uint)*(byte *)(uVar10 * 8 + iVar6 + uVar12)) = 0xff;
          if (*DAT_00003150 == 8) {
            FUN_0000b01e();
          }
          else if ((*DAT_00003150 == 0xff) && (*(char *)(DAT_0000315c + 4) == '\x01')) {
            FUN_0000b01e();
          }
        }
        uVar13 = uVar13 >> 1;
        uVar12 = uVar12 + 1 & 0xff;
      } while (uVar12 < 6);
      uVar10 = uVar10 + 1 & 0xff;
    } while (uVar10 < 0x13);
  }
  else if ((cVar2 == '\x12') && (cVar1 != '\0')) {
    if (((*(char *)(DAT_0000313c + 7) != -0x51) && (*DAT_00003140 == '\x01')) &&
       (*(char *)(DAT_0000313c + 9) == '\0')) {
      uVar10 = (uint)*(byte *)((uint)*(byte *)(DAT_00003148 + iVar9) * 8 + DAT_00003154 +
                              (uint)*(byte *)(iVar11 + 1));
      if (bVar3 < 8) {
        if (*(char *)(DAT_0000317c + uVar10) == -1) {
          *(byte *)(DAT_0000317c + uVar10) = bVar3;
        }
        else {
          *(undefined1 *)(DAT_0000317c + uVar10) = 0xff;
        }
      }
      else {
        if (*(char *)(DAT_0000317c + uVar10) == -1) {
          *(undefined1 *)(DAT_0000317c + uVar10) = 0;
        }
        else {
          *(char *)(DAT_0000317c + uVar10) = *(char *)(DAT_0000317c + uVar10) + '\x01';
        }
        if (7 < *(byte *)(iVar8 + uVar10)) {
          *(undefined1 *)(iVar8 + uVar10) = 0xff;
        }
      }
      *DAT_00003180 = 1;
    }
  }
  else if ((cVar2 == '\x13') && (cVar1 != '\0')) {
    bVar3 = *(byte *)(DAT_00003148 + iVar9);
    *(undefined1 *)(DAT_0000316c + (uint)bVar3) = 0x3f;
    *(undefined1 *)(DAT_00003170 + (uint)bVar3) = 0x3f;
    uVar10 = 0;
    do {
      uVar13 = (uint)(*(byte *)(DAT_0000316c + uVar10) | *(byte *)(DAT_00003170 + uVar10));
      uVar12 = 0;
      do {
        if ((uVar13 & 1) != 0) {
          *(undefined1 *)(DAT_00003164 + (uint)*(byte *)(uVar10 * 8 + iVar6 + uVar12)) = 0xff;
          if (*DAT_00003150 == 8) {
            FUN_0000b01e();
          }
          else if ((*DAT_00003150 == 0xff) && (*(char *)(DAT_0000315c + 4) == '\x01')) {
            FUN_0000b01e();
          }
        }
        uVar13 = uVar13 >> 1;
        uVar12 = uVar12 + 1 & 0xff;
      } while (uVar12 < 6);
      uVar10 = uVar10 + 1 & 0xff;
    } while (uVar10 < 0x13);
  }
  return;
}





// =================================================
// Function name: FUN_000030d8 at 000030d8
// =================================================

void FUN_000030d8(void)

{
  int iVar1;
  byte bVar2;
  
  iVar1 = DAT_0000313c;
  *(undefined4 *)(DAT_00003184 + (uint)*(byte *)(DAT_0000313c + 4) * 4) =
       *(undefined4 *)(DAT_0000313c + 0x34);
  *(undefined1 *)(iVar1 + 5) = 0;
  do {
    if ((*(ushort *)(iVar1 + 0x3c) & 1) != 0) {
      bVar2 = *(char *)(iVar1 + 4) * '\b' + *(char *)(iVar1 + 5);
      *(byte *)(iVar1 + 6) = bVar2;
      *(undefined1 *)(iVar1 + 10) = 0;
      *DAT_00003188 = 600;
      if ((*(ushort *)(iVar1 + 0x34) & 1) != 0) {
        *(undefined1 *)(iVar1 + 10) = 1;
      }
      *(undefined1 *)(iVar1 + 7) = *(undefined1 *)(DAT_0000318c + (uint)bVar2);
      FUN_00002e42();
      FUN_00002a7a();
    }
    *(uint *)(iVar1 + 0x34) = *(uint *)(iVar1 + 0x34) >> 1;
    *(uint *)(iVar1 + 0x3c) = *(uint *)(iVar1 + 0x3c) >> 1;
    bVar2 = *(char *)(iVar1 + 5) + 1;
    *(byte *)(iVar1 + 5) = bVar2;
  } while (bVar2 < 8);
  return;
}





// =================================================
// Function name: FUN_00003190 at 00003190
// =================================================

void FUN_00003190(void)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  iVar3 = DAT_00003538;
  if (*(char *)(DAT_00003538 + 1) != '\0') {
    bVar1 = *(byte *)(DAT_00003538 + 4);
    uVar4 = *(uint *)(DAT_00003538 + 0x34);
    uVar5 = *(uint *)(DAT_0000353c + (uint)bVar1 * 4) ^ uVar4;
    *(uint *)(DAT_00003538 + 0x3c) = uVar5;
    if (uVar5 == 0) {
      *(undefined1 *)(iVar3 + 2) = 0;
      uVar4 = bVar1 + 1;
      *(char *)(iVar3 + 4) = (char)uVar4;
      if (0x13 < (uVar4 & 0xff)) {
        *(undefined1 *)(iVar3 + 4) = 0;
      }
    }
    else {
      cVar2 = *(char *)(iVar3 + 2);
      if (cVar2 == '\0') {
        *(undefined1 *)(iVar3 + 2) = 2;
        *(uint *)(iVar3 + 0x38) = uVar4;
      }
      else if (*(uint *)(iVar3 + 0x38) == uVar4) {
        *(char *)(iVar3 + 2) = cVar2 + -1;
        if (cVar2 == '\x01') {
          *(undefined4 *)(iVar3 + 0x38) = 0;
          FUN_000030d8();
        }
      }
      else {
        *(undefined1 *)(iVar3 + 2) = 2;
        *(uint *)(iVar3 + 0x38) = uVar4;
      }
    }
    FUN_00001d52();
    *(undefined1 *)(iVar3 + 1) = 0;
  }
  if (*(char *)(DAT_00003538 + 0x22) != '\0') {
    *(undefined1 *)(DAT_00003538 + 0x22) = 0;
    FUN_00001c60();
  }
  return;
}





// =================================================
// Function name: FUN_00003202 at 00003202
// =================================================

void FUN_00003202(void)

{
  *(undefined4 *)(DAT_00003540 + 4) = *(undefined4 *)(DAT_00003540 + 4);
  *(uint *)(DAT_00003544 + 4) = *(uint *)(DAT_00003544 + 4) & DAT_00003548;
  *(uint *)(DAT_0000354c + 4) = *(uint *)(DAT_0000354c + 4) & DAT_00003550;
  return;
}





// =================================================
// Function name: FUN_0000321e at 0000321e
// =================================================

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00003232) */
/* WARNING: Removing unreachable block (ram,0x00003232) */

void FUN_0000321e(void)

{
  uint uVar1;
  
  uVar1 = (uint)*(byte *)(DAT_00003538 + 4);
                    /* WARNING: Could not recover jumptable at 0x00003232. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (DAT_00003236 <= uVar1) {
    uVar1 = (uint)DAT_00003236;
  }
  (*(code *)((uint)*(byte *)(uVar1 + 0x3237) * 2 + 0x3237))(DAT_00003544,DAT_0000354c,0x10);
  return;
}





// =================================================
// Function name: FUN_000032fa at 000032fa
// =================================================

void FUN_000032fa(void)

{
  *DAT_00003540 = *DAT_00003540;
  *DAT_00003544 = *DAT_00003544 & DAT_00003548;
  *DAT_0000354c = *DAT_0000354c & DAT_00003550;
  return;
}





// =================================================
// Function name: FUN_00003316 at 00003316
// =================================================

void FUN_00003316(void)

{
  *(undefined4 *)(DAT_00003540 + 4) = *(undefined4 *)(DAT_00003540 + 4);
  *(uint *)(DAT_00003544 + 4) = *(uint *)(DAT_00003544 + 4) | ~DAT_00003548;
  *(uint *)(DAT_0000354c + 4) = *(uint *)(DAT_0000354c + 4) | ~DAT_00003550;
  return;
}





// =================================================
// Function name: FUN_00003336 at 00003336
// =================================================

byte FUN_00003336(void)

{
  byte bVar1;
  
  FUN_00003316();
  FUN_000032fa();
  FUN_0000321e();
  FUN_00005158(10);
  bVar1 = *DAT_0000354c << 0x11 < 0;
  if (*DAT_0000354c << 0x12 < 0) {
    bVar1 = bVar1 | 2;
  }
  if (*DAT_0000354c << 0x13 < 0) {
    bVar1 = bVar1 | 4;
  }
  if (*DAT_0000354c << 0x14 < 0) {
    bVar1 = bVar1 | 8;
  }
  if (*DAT_0000354c << 0x15 < 0) {
    bVar1 = bVar1 | 0x10;
  }
  if (*DAT_00003554 << 0x17 < 0) {
    bVar1 = bVar1 | 0x20;
  }
  return bVar1;
}





// =================================================
// Function name: FUN_0000338e at 0000338e
// =================================================

void FUN_0000338e(void)

{
  *DAT_00003540 = *DAT_00003540;
  *DAT_00003544 = *DAT_00003544 | ~DAT_00003548;
  *DAT_0000354c = *DAT_0000354c | ~DAT_00003550;
  return;
}





// =================================================
// Function name: FUN_000033ae at 000033ae
// =================================================

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000033c2) */
/* WARNING: Removing unreachable block (ram,0x000033c2) */

void FUN_000033ae(void)

{
  uint uVar1;
  
  uVar1 = (uint)*(byte *)(DAT_00003538 + 4);
                    /* WARNING: Could not recover jumptable at 0x000033c2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (DAT_000033c6 <= uVar1) {
    uVar1 = (uint)DAT_000033c6;
  }
  (*(code *)((uint)*(byte *)(uVar1 + 0x33c7) * 2 + 0x33c7))(DAT_00003544,DAT_0000354c,0x8000);
  return;
}





// =================================================
// Function name: FUN_00003558 at 00003558
// =================================================

void FUN_00003558(void)

{
  FUN_000053f2(0,8);
  FUN_000053f2(8,4);
  return;
}





// =================================================
// Function name: FUN_0000356c at 0000356c
// =================================================

void FUN_0000356c(void)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  FUN_00005182(5);
  iVar1 = DAT_000036d8;
  uVar3 = 0;
  do {
    *(undefined1 *)(iVar1 + uVar3) = *(undefined1 *)(uVar3 + 0x7000);
    uVar3 = uVar3 + 1 & 0xffff;
  } while (uVar3 < 0xc);
  FUN_00003558();
  iVar1 = DAT_000036e0;
  uVar2 = DAT_000036dc;
  *(undefined4 *)(DAT_000036e0 + 0xc) = DAT_000036dc;
  FUN_000051b0(0x8000);
  *(undefined4 *)(iVar1 + 0xc) = uVar2;
  FUN_000051b0(&DAT_00008400);
  *(undefined4 *)(iVar1 + 0xc) = uVar2;
  iVar5 = DAT_000036e4;
  uVar3 = 0;
  uVar6 = iVar1 >> 0x14;
  do {
    *(undefined1 *)(iVar5 + uVar3) = *(undefined1 *)(uVar3 + 0x7000);
    uVar3 = uVar3 + 1 & 0xffff;
  } while (uVar3 < uVar6);
  iVar4 = FUN_0000522e(0x8000,uVar6,DAT_000036e4);
  if (iVar4 == 1) {
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  *(undefined4 *)(iVar1 + 0xc) = uVar2;
  uVar3 = 0;
  do {
    *(undefined1 *)(iVar5 + uVar3) = (&DAT_00007400)[uVar3];
    uVar3 = uVar3 + 1 & 0xffff;
  } while (uVar3 < uVar6);
  iVar4 = FUN_0000522e(&DAT_00008400,uVar6,DAT_000036e4);
  if (iVar4 != 1) {
    *(undefined4 *)(iVar1 + 0xc) = uVar2;
    uVar3 = 0;
    do {
      *(undefined1 *)(iVar5 + uVar3) = 0;
      uVar3 = uVar3 + 1 & 0xffff;
    } while (uVar3 < uVar6);
    FUN_000051b0(&DAT_00008800);
    iVar5 = FUN_0000522e(&DAT_00008800,uVar6,DAT_000036e4);
    if (iVar5 != 1) {
      *(undefined4 *)(iVar1 + 0xc) = uVar2;
      return;
    }
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}





// =================================================
// Function name: FUN_00003624 at 00003624
// =================================================

void FUN_00003624(void)

{
  undefined1 *puVar1;
  int iVar2;
  
  puVar1 = DAT_000036e4;
  *DAT_000036e4 = 0x12;
  puVar1[1] = 0x34;
  puVar1[2] = 0x56;
  puVar1[3] = 0x78;
  iVar2 = FUN_0000522e(DAT_000036e8,4,puVar1);
  if (iVar2 == 1) {
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  return;
}





// =================================================
// Function name: FUN_0000364a at 0000364a
// =================================================

void FUN_0000364a(int param_1,int param_2,int param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_000036e4;
  uVar2 = 0;
  do {
    *(undefined1 *)(iVar1 + uVar2) = *(undefined1 *)(param_1 + uVar2);
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0x400);
  for (uVar2 = 0; uVar2 < param_4; uVar2 = uVar2 + 1 & 0xffff) {
    *(undefined1 *)(iVar1 + uVar2 + param_3) = *(undefined1 *)(param_2 + uVar2);
  }
  FUN_000051b0(param_1);
  iVar1 = FUN_0000522e(param_1,0x400,DAT_000036e4);
  if (iVar1 == 1) {
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  return;
}





// =================================================
// Function name: FUN_00003690 at 00003690
// =================================================

void FUN_00003690(void)

{
  FUN_000054e6(0,8);
  FUN_000054e6(8,4);
  return;
}





// =================================================
// Function name: FUN_000036a6 at 000036a6
// =================================================

void FUN_000036a6(undefined4 param_1,uint param_2,undefined4 *param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 local_410 [256];
  
  for (uVar2 = 0; uVar2 < param_2; uVar2 = uVar2 + 1 & 0xffff) {
    uVar3 = *param_3;
    param_3 = param_3 + 1;
    local_410[uVar2] = uVar3;
  }
  iVar1 = FUN_0000529c(param_1,param_2,local_410);
  if (iVar1 == 1) {
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  return;
}





// =================================================
// Function name: FUN_000036ec at 000036ec
// =================================================

void FUN_000036ec(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  
  if ((*DAT_00003ac8 & 1) != 0) {
    *DAT_00003ac8 = *DAT_00003ac8 & 0xfe;
    uVar2 = FUN_00005b40(DAT_00003acc);
    puVar1 = DAT_00003ad0;
    *(undefined4 *)(DAT_00003ad0 + 0xc) = uVar2;
    *puVar1 = 3;
  }
  return;
}





// =================================================
// Function name: FUN_0000370c at 0000370c
// =================================================

void FUN_0000370c(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  char cVar4;
  byte *pbVar5;
  char *pcVar6;
  undefined1 *puVar7;
  undefined4 uVar8;
  
  puVar7 = DAT_00003ad0;
  pcVar6 = DAT_00003acc;
  pbVar5 = DAT_00003ac8;
  bVar1 = *DAT_00003ac8;
  bVar2 = DAT_00003ad0[5];
  if ((bVar1 & 1) == 0) {
    if (((int)((uint)bVar1 << 0x1e) < 0) && ((int)((uint)bVar2 << 0x1b) < 0)) {
      *(undefined2 *)(DAT_00003ad0 + 10) = 0;
      puVar7[5] = 0;
      *pbVar5 = 0;
      *(undefined4 *)(puVar7 + 0xc) = 0;
      *(undefined4 *)(puVar7 + 0x10) = 0;
      *puVar7 = 0;
      puVar7[9] = 0;
      return;
    }
  }
  else {
    cVar3 = *DAT_00003acc;
    cVar4 = DAT_00003acc[1];
    *DAT_00003ac8 = bVar1 & 0xfe;
    if ((cVar3 == '\x04') && (cVar4 == '\x02')) {
      pcVar6[3] = '\x01';
      uVar8 = *(undefined4 *)(puVar7 + 0xc);
      pcVar6[4] = (char)uVar8;
      pcVar6[5] = (char)((uint)uVar8 >> 8);
      pcVar6[6] = (char)((uint)uVar8 >> 0x10);
      pcVar6[7] = (char)((uint)uVar8 >> 0x18);
      puVar7[5] = bVar2 | 0x10;
    }
    else {
      pcVar6[3] = -1;
    }
    *(undefined2 *)(puVar7 + 10) = 0;
    puVar7[5] = 0;
    *pbVar5 = 0;
    *(undefined4 *)(puVar7 + 0xc) = 0;
    *puVar7 = 0;
    puVar7[9] = 0;
  }
  return;
}





// =================================================
// Function name: FUN_0000377e at 0000377e
// =================================================

void FUN_0000377e(void)

{
  int iVar1;
  char *pcVar2;
  undefined1 *puVar3;
  char *pcVar4;
  
  pcVar2 = DAT_00003ad4;
  iVar1 = DAT_00003ad0;
  pcVar4 = (char *)(DAT_00003ad0 + 0x18);
  *pcVar4 = *DAT_00003ad4;
  *(char *)(iVar1 + 0x19) = pcVar2[1];
  *(char *)(iVar1 + 0x1a) = pcVar2[2];
  *(char *)(iVar1 + 0x1b) = pcVar2[3];
  *(char *)(iVar1 + 0x1c) = pcVar2[8];
  *(char *)(iVar1 + 0x1d) = pcVar2[9];
  *(char *)(iVar1 + 0x1e) = pcVar2[10];
  *(char *)(iVar1 + 0x1f) = pcVar2[0xb];
  puVar3 = DAT_00003ad8;
  *DAT_00003ad8 = 0;
  if (*(char *)(iVar1 + 0x1f) == '\x01') {
    *puVar3 = 1;
  }
  else if (*(char *)(iVar1 + 0x1f) == '\x02') {
    *puVar3 = 1;
  }
  if ((*pcVar4 == '\0') || (*pcVar4 == -0x80)) {
    *DAT_00003adc = '\x13';
  }
  else {
    *DAT_00003adc = *pcVar4 + -1;
  }
  *DAT_00003ae0 = *(undefined1 *)(iVar1 + 0x1d);
  FUN_0000a440();
  FUN_0000d234();
  *DAT_00003ae4 = *(undefined1 *)(iVar1 + 0x1e);
  *DAT_00003ae8 = 1;
  FUN_0000a51c();
  return;
}





// =================================================
// Function name: FUN_000037fa at 000037fa
// =================================================

void FUN_000037fa(void)

{
  char cVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  byte bVar4;
  uint uVar5;
  int iVar6;
  uint *puVar7;
  int iVar8;
  int iVar9;
  undefined4 in_r3;
  uint uVar10;
  int iVar11;
  
  puVar2 = DAT_00003ad0;
  DAT_00003ad0[7] = 0;
  if ((*DAT_00003ac8 & 1) != 0) {
    *DAT_00003ac8 = *DAT_00003ac8 & 0xfe;
    *(undefined2 *)(puVar2 + 10) = 0;
    iVar9 = DAT_00003aec;
    if (puVar2[2] == '\0') {
      FUN_0000529c(*(int *)(puVar2 + 0x14) * 4 + *(int *)(puVar2 + 0x10),0x10,DAT_00003acc,in_r3,
                   in_r3);
      puVar7 = *(uint **)(puVar2 + 0x10);
      uVar5 = puVar7[*(int *)(puVar2 + 0x14)];
      if (puVar7 == DAT_00003afc) {
        uVar10 = (uint)(ushort)((ushort)*DAT_00003afc >> 4) | *DAT_00003afc >> 0xb |
                 *DAT_00003afc >> 0x12 | (uint)(byte)DAT_00003afc[1] << 7 |
                 (uint)(byte)*DAT_00003afc;
        puVar2[1] = (char)uVar10;
        puVar3 = DAT_00003b00;
        *DAT_00003b00 = 0;
        if ((int)(uVar10 << 0x18) < 0) {
          *puVar3 = 1;
        }
        puVar2[8] = PTR_DAT_00003b04[5];
      }
      bVar4 = 0;
      do {
        *(uint *)(puVar2 + 0xc) =
             (uVar5 & 0xff) + ((uVar5 & 0xffff) >> 8) + ((uVar5 & 0xffffff) >> 0x10) +
             (uVar5 >> 0x18) + *(int *)(puVar2 + 0xc);
        iVar9 = *(int *)(puVar2 + 0x14);
        *(int *)(puVar2 + 0x14) = iVar9 + 1;
        uVar5 = puVar7[iVar9 + 1];
        bVar4 = bVar4 + 4;
      } while (bVar4 < 0x40);
      cVar1 = puVar2[6];
      puVar2[6] = cVar1 + -1;
      if ((char)(cVar1 + -1) == '\0') {
        *puVar2 = 3;
        if (puVar7 == (uint *)PTR_DAT_00003b08) {
          *DAT_00003b0c = 0xff;
          FUN_0000377e();
          puVar2[7] = 1;
        }
        FUN_00004df4();
        return;
      }
    }
    else {
      uVar5 = 0;
      iVar11 = DAT_00003acc + -0x14;
      do {
        iVar6 = uVar5 * 4 + iVar11;
        iVar8 = (uint)*(byte *)(DAT_00003af0 + (uint)*(byte *)(iVar6 + 0x14)) * 2;
        *(ushort *)(DAT_00003af4 + iVar8) = (ushort)*(byte *)(iVar6 + 0x15);
        *(ushort *)(iVar9 + iVar8) = (ushort)*(byte *)(iVar6 + 0x16);
        *(ushort *)(DAT_00003af8 + iVar8) = (ushort)*(byte *)(iVar6 + 0x17);
        uVar5 = uVar5 + 1 & 0xff;
      } while (uVar5 < 0x10);
      cVar1 = puVar2[6];
      puVar2[6] = cVar1 + -1;
      if ((char)(cVar1 + -1) == '\0') {
        *puVar2 = 3;
        FUN_00004df4();
      }
    }
  }
  return;
}





// =================================================
// Function name: FUN_00003906 at 00003906
// =================================================

void FUN_00003906(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  if ((int)((uint)*DAT_00003ac8 << 0x1e) < 0) {
    *DAT_00003ac8 = *DAT_00003ac8 & 0xfd;
    puVar4 = DAT_00003ad0;
    *(undefined2 *)(DAT_00003ad0 + 10) = 0;
    cVar1 = puVar4[6];
    if (cVar1 != '\0') {
      if (puVar4[9] == '\0') {
        uVar5 = 0;
        iVar7 = *(int *)(puVar4 + 0x10);
        do {
          iVar9 = *(int *)(puVar4 + 0x14);
          uVar6 = *(uint *)(iVar7 + iVar9 * 4);
          iVar8 = DAT_00003acc + -0x14 + uVar5;
          *(char *)(iVar8 + 0x14) = (char)uVar6;
          *(char *)(iVar8 + 0x15) = (char)((uVar6 & 0xffff) >> 8);
          *(char *)(iVar8 + 0x16) = (char)((uVar6 & 0xffffff) >> 0x10);
          *(char *)(iVar8 + 0x17) = (char)(uVar6 >> 0x18);
          *(uint *)(puVar4 + 0xc) =
               (uVar6 & 0xff) + ((uVar6 & 0xffff) >> 8) + ((uVar6 & 0xffffff) >> 0x10) +
               (uVar6 >> 0x18) + *(int *)(puVar4 + 0xc);
          *(int *)(puVar4 + 0x14) = iVar9 + 1;
          uVar5 = uVar5 + 4 & 0xff;
        } while (uVar5 < 0x40);
      }
      else {
        bVar2 = puVar4[3];
        uVar5 = 0;
        do {
          uVar6 = uVar5 + (bVar2 & 0xf) * 0x10;
          bVar3 = *(byte *)(DAT_00003af0 + (uVar6 & 0xff));
          iVar8 = uVar5 * 4 + DAT_00003acc + -0x14;
          *(char *)(iVar8 + 0x14) = (char)uVar6;
          iVar7 = (uint)bVar3 * 2;
          *(undefined1 *)(iVar8 + 0x15) = *(undefined1 *)(DAT_00003af4 + iVar7);
          *(undefined1 *)(iVar8 + 0x16) = *(undefined1 *)(DAT_00003aec + iVar7);
          *(undefined1 *)(iVar8 + 0x17) = *(undefined1 *)(DAT_00003af8 + iVar7);
          uVar5 = uVar5 + 1 & 0xff;
        } while (uVar5 < 0x10);
        puVar4[3] = bVar2 + 1;
      }
    }
    puVar4[6] = cVar1 + -1;
    if (cVar1 == '\x01') {
      *puVar4 = 3;
    }
  }
  return;
}





// =================================================
// Function name: FUN_00003d90 at 00003d90
// =================================================

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00003d98) */
/* WARNING: Removing unreachable block (ram,0x00003d98) */

void FUN_00003d90(void)

{
  uint uVar1;
  
  uVar1 = (uint)*DAT_00003e00;
                    /* WARNING: Could not recover jumptable at 0x00003d98. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (DAT_00003d9c <= uVar1) {
    uVar1 = (uint)DAT_00003d9c;
  }
  (*(code *)((uint)*(byte *)(uVar1 + 0x3d9d) * 2 + 0x3d9d))();
  return;
}





// =================================================
// Function name: FUN_00003dc2 at 00003dc2
// =================================================

void FUN_00003dc2(void)

{
  short sVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  uint uVar5;
  
  puVar4 = DAT_00003e00;
  sVar1 = *(short *)(DAT_00003e00 + 10);
  *(ushort *)(DAT_00003e00 + 10) = sVar1 + 1U;
  iVar2 = DAT_00003df8;
  if (2000 < (ushort)(sVar1 + 1U)) {
    uVar5 = 0;
    do {
      *(undefined4 *)(uVar5 * 4 + iVar2 + 0x14) = 0;
      puVar3 = DAT_00003dfc;
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 0x10);
    *(undefined2 *)(puVar4 + 10) = 0;
    *puVar3 = 0;
    *puVar4 = 0;
    FUN_00004df4();
  }
  return;
}





// =================================================
// Function name: FUN_00003e20 at 00003e20
// =================================================

void FUN_00003e20(void)

{
  int iVar1;
  
  *DAT_0000421c = 0;
  *DAT_00004220 = 0;
  iVar1 = DAT_00004224;
  *(undefined1 *)(DAT_00004224 + 8) = 1;
  *(undefined4 *)(iVar1 + 0x34) = 0x708;
  return;
}





// =================================================
// Function name: FUN_00003e38 at 00003e38
// =================================================

void FUN_00003e38(void)

{
  int iVar1;
  
  iVar1 = DAT_00004224;
  *(undefined1 *)(DAT_00004224 + 7) = 0;
  *(undefined2 *)(iVar1 + 0x20) = 0;
  return;
}





// =================================================
// Function name: FUN_00003e42 at 00003e42
// =================================================

void FUN_00003e42(void)

{
  int iVar1;
  
  *DAT_00004220 = 0;
  iVar1 = DAT_00004224;
  *(undefined1 *)(DAT_00004224 + 7) = 1;
  *DAT_0000421c = 0;
  *(undefined2 *)(iVar1 + 0x20) = 600;
  return;
}





// =================================================
// Function name: FUN_00003e5a at 00003e5a
// =================================================

void FUN_00003e5a(void)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  bVar1 = *(byte *)(DAT_00004224 + 5);
  *(byte *)(DAT_00004224 + 6) = bVar1;
  iVar2 = DAT_00004228;
  iVar4 = DAT_00004228 + 0x80;
  for (uVar3 = 0; uVar3 < bVar1; uVar3 = uVar3 + 1 & 0xff) {
    *(undefined2 *)(iVar4 + uVar3 * 2) = *(undefined2 *)(iVar2 + uVar3 * 2);
  }
  return;
}





// =================================================
// Function name: FUN_00003e7c at 00003e7c
// =================================================

void FUN_00003e7c(void)

{
  int iVar1;
  ushort *puVar2;
  uint *puVar3;
  uint uVar4;
  
  iVar1 = DAT_00004224;
  *(undefined1 *)(DAT_00004224 + 8) = 0;
  *(undefined1 *)(iVar1 + 5) = 3;
  puVar2 = DAT_00004228;
  *DAT_00004228 = 0xa6;
  *(undefined1 *)(iVar1 + 0x30) = 0x51;
  *(undefined1 *)(iVar1 + 0x31) = 99;
  uVar4 = 0;
  do {
    puVar2[uVar4 + 1] = (ushort)(byte)((undefined1 *)(iVar1 + 0x30))[uVar4];
    puVar3 = DAT_0000422c;
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 2);
  do {
  } while ((int)(DAT_0000422c[3] << 0x1b) < 0);
  *DAT_0000422c = *DAT_0000422c | 0xc0;
  do {
  } while ((*puVar3 & 0xff) >> 6 == 3);
  puVar3[7] = (uint)*puVar2;
  *(uint *)(DAT_00004230 + 0x24) = *(uint *)(DAT_00004230 + 0x24) | 1;
  *(undefined4 *)(iVar1 + 0x24) = 1;
  *(undefined4 *)(iVar1 + 0x28) = 0;
  *(undefined1 *)(iVar1 + 1) = 0;
  *(undefined1 *)(iVar1 + 2) = 10;
  *(undefined2 *)(iVar1 + 0x1c) = 0x14;
  FUN_00003e5a();
  *(undefined1 *)(iVar1 + 8) = 0;
  return;
}





// =================================================
// Function name: FUN_00003ee8 at 00003ee8
// =================================================

void FUN_00003ee8(void)

{
  char cVar1;
  int iVar2;
  ushort *puVar3;
  uint *puVar4;
  uint uVar5;
  
  iVar2 = DAT_00004224;
  *(undefined1 *)(DAT_00004224 + 5) = 3;
  puVar3 = DAT_00004228;
  *DAT_00004228 = 0xa6;
  *(undefined1 *)(iVar2 + 0x30) = 0x51;
  cVar1 = *(char *)(iVar2 + 10);
  if (cVar1 == '\x01') {
    *(undefined1 *)(iVar2 + 0x31) = 0x81;
  }
  else if (cVar1 == '\x02') {
    *(undefined1 *)(iVar2 + 0x31) = 0x82;
  }
  else if (cVar1 == '\x04') {
    *(undefined1 *)(iVar2 + 0x31) = 0x83;
  }
  else if (cVar1 == '\b') {
    *(undefined1 *)(iVar2 + 0x31) = 0x84;
  }
  else {
    *(undefined1 *)(iVar2 + 0x31) = 0x85;
  }
  uVar5 = 0;
  do {
    puVar3[uVar5 + 1] = (ushort)(byte)((undefined1 *)(iVar2 + 0x30))[uVar5];
    puVar4 = DAT_0000422c;
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 2);
  do {
  } while ((int)(DAT_0000422c[3] << 0x1b) < 0);
  *DAT_0000422c = *DAT_0000422c | 0xc0;
  do {
  } while ((*puVar4 & 0xff) >> 6 == 3);
  puVar4[7] = (uint)*puVar3;
  *(uint *)(DAT_00004230 + 0x24) = *(uint *)(DAT_00004230 + 0x24) | 1;
  *(undefined4 *)(iVar2 + 0x24) = 1;
  *(undefined4 *)(iVar2 + 0x28) = 0;
  *(undefined1 *)(iVar2 + 1) = 0;
  *(undefined1 *)(iVar2 + 2) = 10;
  FUN_00003e5a();
  *(undefined1 *)(iVar2 + 8) = 0;
  return;
}





// =================================================
// Function name: FUN_00003f78 at 00003f78
// =================================================

void FUN_00003f78(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  char *pcVar5;
  int iVar6;
  ushort *puVar7;
  uint *puVar8;
  int *piVar9;
  uint uVar10;
  int extraout_r2;
  
  pcVar5 = DAT_00004678;
  piVar9 = DAT_00004230;
  iVar6 = DAT_00004224;
  if (-1 < *DAT_00004230 * 0x40000000) {
    cVar1 = *(char *)(DAT_00004224 + 0x11);
    cVar2 = *(char *)(DAT_00004224 + 1);
    if (((*DAT_00004234 == '\0') || (cVar2 == '\0')) || (cVar1 == '\0')) {
      if (((*DAT_0000423c == '\0') || (cVar2 == '\0')) || (cVar1 == '\0')) {
        if (((*DAT_00004244 == '\0') || (cVar2 == '\0')) || (cVar1 == '\0')) {
          if (((*DAT_0000424c == '\0') || (cVar2 == '\0')) || (cVar1 == '\0')) {
            if ((*(char *)(DAT_00004224 + 4) == '\0') || (cVar2 == '\0')) {
              if ((*DAT_00004254 == '\0') || ((cVar2 == '\0' || (cVar1 == '\0')))) {
                if ((*DAT_0000425c == '\0') || ((cVar2 == '\0' || (cVar1 == '\0')))) {
                  if ((*DAT_0000467c == '\0') || (cVar2 == '\0')) {
                    if ((DAT_00004678[0xd] == '\0') || (cVar2 == '\0')) {
                      if ((DAT_00004678[0x10] != '\0') && (cVar2 != '\0')) {
                        DAT_00004678[0x10] = '\0';
                        if (pcVar5[9] == '\x01') {
                          FUN_00003ee8();
                        }
                        else if (pcVar5[9] == '\x02') {
                          FUN_00003e7c();
                        }
                      }
                    }
                    else {
                      DAT_00004678[0xd] = '\0';
                      bVar3 = pcVar5[6];
                      pcVar5[5] = bVar3;
                      *DAT_00004674 = 0xa9;
                      for (uVar10 = 0; puVar8 = DAT_00004680, uVar10 < bVar3;
                          uVar10 = uVar10 + 1 & 0xff) {
                        DAT_00004674[uVar10] = DAT_00004674[uVar10 + 0x40];
                      }
                      do {
                      } while ((int)(DAT_00004680[3] << 0x1b) < 0);
                      *DAT_00004680 = *DAT_00004680 | 0xc0;
                      do {
                      } while ((*puVar8 & 0xff) >> 6 == 3);
                      puVar8[7] = (uint)*DAT_00004674;
                      piVar9[9] = piVar9[9] | 1;
                      pcVar5 = DAT_00004678;
                      pcVar5[0x24] = '\x01';
                      pcVar5[0x25] = '\0';
                      pcVar5[0x26] = '\0';
                      pcVar5[0x27] = '\0';
                      pcVar5[0x28] = '\0';
                      pcVar5[0x29] = '\0';
                      pcVar5[0x2a] = '\0';
                      pcVar5[0x2b] = '\0';
                      pcVar5[1] = '\0';
                      pcVar5[2] = '\n';
                      FUN_00003e5a();
                    }
                  }
                  else {
                    *DAT_0000467c = '\0';
                    DAT_00004678[5] = '\x13';
                    *DAT_00004674 = 0xa9;
                    uVar10 = 1;
                    do {
                      DAT_00004674[uVar10] = (ushort)(byte)DAT_00004678[uVar10 + 0x3f];
                      puVar8 = DAT_00004680;
                      uVar10 = uVar10 + 1 & 0xff;
                    } while (uVar10 < 0x13);
                    do {
                    } while ((int)(DAT_00004680[3] << 0x1b) < 0);
                    *DAT_00004680 = *DAT_00004680 | 0xc0;
                    do {
                    } while ((*puVar8 & 0xff) >> 6 == 3);
                    puVar8[7] = (uint)*DAT_00004674;
                    piVar9[9] = piVar9[9] | 1;
                    pcVar5 = DAT_00004678;
                    pcVar5[0x24] = '\x01';
                    pcVar5[0x25] = '\0';
                    pcVar5[0x26] = '\0';
                    pcVar5[0x27] = '\0';
                    pcVar5[0x28] = '\0';
                    pcVar5[0x29] = '\0';
                    pcVar5[0x2a] = '\0';
                    pcVar5[0x2b] = '\0';
                    pcVar5[1] = '\0';
                    pcVar5[2] = '\n';
                    FUN_00003e5a();
                  }
                }
                else {
                  *DAT_0000425c = '\0';
                  *(undefined1 *)(DAT_00004224 + 5) = 6;
                  *DAT_00004228 = 0xa8;
                  uVar10 = 1;
                  do {
                    DAT_00004228[uVar10] = (ushort)*(byte *)(DAT_00004260 + uVar10);
                    puVar8 = DAT_0000422c;
                    uVar10 = uVar10 + 1 & 0xff;
                  } while (uVar10 < 6);
                  do {
                  } while ((int)(DAT_0000422c[3] << 0x1b) < 0);
                  *DAT_0000422c = *DAT_0000422c | 0xc0;
                  do {
                  } while ((*puVar8 & 0xff) >> 6 == 3);
                  puVar8[7] = (uint)*DAT_00004674;
                  piVar9[9] = piVar9[9] | 1;
                  pcVar5 = DAT_00004678;
                  pcVar5[0x24] = '\x01';
                  pcVar5[0x25] = '\0';
                  pcVar5[0x26] = '\0';
                  pcVar5[0x27] = '\0';
                  pcVar5[0x28] = '\0';
                  pcVar5[0x29] = '\0';
                  pcVar5[0x2a] = '\0';
                  pcVar5[0x2b] = '\0';
                  pcVar5[1] = '\0';
                  pcVar5[2] = '\n';
                  FUN_00003e5a();
                }
              }
              else {
                *DAT_00004254 = '\0';
                *(undefined1 *)(DAT_00004224 + 5) = 2;
                puVar7 = DAT_00004228;
                *DAT_00004228 = 0xa5;
                puVar7[1] = 0;
                if (*DAT_00004258 != '\0') {
                  puVar7[1] = 0x10;
                }
                do {
                  puVar8 = DAT_0000422c;
                } while ((int)(DAT_0000422c[3] << 0x1b) < 0);
                *DAT_0000422c = *DAT_0000422c | 0xc0;
                do {
                } while ((*puVar8 & 0xff) >> 6 == 3);
                puVar8[7] = 0xa5;
                piVar9[9] = piVar9[9] | 1;
                iVar6 = DAT_00004224;
                *(undefined4 *)(DAT_00004224 + 0x24) = 1;
                *(undefined4 *)(iVar6 + 0x28) = 0;
                *(undefined1 *)(iVar6 + 1) = 0;
                *(undefined1 *)(iVar6 + 2) = 10;
                FUN_00003e5a();
              }
            }
            else {
              *(undefined1 *)(DAT_00004224 + 4) = 0;
              *(undefined1 *)(iVar6 + 5) = 3;
              puVar7 = DAT_00004228;
              *DAT_00004228 = 0xa6;
              uVar10 = 0;
              do {
                puVar7[uVar10 + 1] = (ushort)*(byte *)(DAT_00004224 + 0x30 + uVar10);
                puVar8 = DAT_0000422c;
                uVar10 = uVar10 + 1 & 0xff;
              } while (uVar10 < 2);
              do {
              } while ((int)(DAT_0000422c[3] << 0x1b) < 0);
              *DAT_0000422c = *DAT_0000422c | 0xc0;
              do {
              } while ((*puVar8 & 0xff) >> 6 == 3);
              puVar8[7] = (uint)*puVar7;
              piVar9[9] = piVar9[9] | 1;
              iVar6 = DAT_00004224;
              *(undefined4 *)(DAT_00004224 + 0x24) = 1;
              *(undefined4 *)(iVar6 + 0x28) = 0;
              *(undefined1 *)(iVar6 + 1) = 0;
              *(undefined1 *)(iVar6 + 2) = 10;
              FUN_00003e5a();
            }
          }
          else {
            *DAT_0000424c = '\0';
            *(undefined1 *)(DAT_00004224 + 5) = 2;
            *DAT_00004228 = 0xa4;
            uVar10 = 1;
            do {
              DAT_00004228[uVar10] = (ushort)*(byte *)(DAT_00004250 + uVar10);
              puVar8 = DAT_0000422c;
              uVar10 = uVar10 + 1 & 0xff;
            } while (uVar10 < 2);
            do {
            } while ((int)(DAT_0000422c[3] << 0x1b) < 0);
            *DAT_0000422c = *DAT_0000422c | 0xc0;
            do {
            } while ((*puVar8 & 0xff) >> 6 == 3);
            puVar8[7] = (uint)*DAT_00004228;
            piVar9[9] = piVar9[9] | 1;
            iVar6 = DAT_00004224;
            *(undefined4 *)(DAT_00004224 + 0x24) = 1;
            *(undefined4 *)(iVar6 + 0x28) = 0;
            *(undefined1 *)(iVar6 + 1) = 0;
            *(undefined1 *)(iVar6 + 2) = 10;
            FUN_00003e5a();
          }
        }
        else {
          *DAT_00004244 = '\0';
          *(undefined1 *)(iVar6 + 5) = 3;
          puVar7 = DAT_00004228;
          *DAT_00004228 = 0xa3;
          puVar7[2] = (ushort)*(byte *)(DAT_00004248 + 1);
          puVar7[1] = (ushort)*(byte *)(DAT_00004248 + 2);
          puVar8 = DAT_0000422c;
          do {
          } while ((int)(DAT_0000422c[3] << 0x1b) < 0);
          *DAT_0000422c = *DAT_0000422c | 0xc0;
          do {
          } while ((*puVar8 & 0xff) >> 6 == 3);
          puVar8[7] = 0xa3;
          piVar9[9] = piVar9[9] | 1;
          *(undefined4 *)(iVar6 + 0x24) = 1;
          *(undefined4 *)(iVar6 + 0x28) = 0;
          *(undefined1 *)(iVar6 + 1) = 0;
          *(undefined1 *)(iVar6 + 2) = 10;
          FUN_00003e5a();
        }
      }
      else {
        *DAT_0000423c = '\0';
        *(undefined1 *)(DAT_00004224 + 5) = 0x10;
        *DAT_00004228 = 0xa2;
        uVar10 = 1;
        do {
          DAT_00004228[uVar10] = (ushort)*(byte *)(DAT_00004240 + uVar10);
          puVar8 = DAT_0000422c;
          uVar10 = uVar10 + 1 & 0xff;
        } while (uVar10 < 0x10);
        do {
        } while ((int)(DAT_0000422c[3] << 0x1b) < 0);
        *DAT_0000422c = *DAT_0000422c | 0xc0;
        do {
        } while ((*puVar8 & 0xff) >> 6 == 3);
        puVar8[7] = (uint)*DAT_00004228;
        piVar9[9] = piVar9[9] | 1;
        iVar6 = DAT_00004224;
        *(undefined4 *)(DAT_00004224 + 0x24) = 1;
        *(undefined4 *)(iVar6 + 0x28) = 0;
        *(undefined1 *)(iVar6 + 1) = 0;
        *(undefined1 *)(iVar6 + 2) = 10;
        FUN_00003e5a();
      }
    }
    else {
      *DAT_00004234 = '\0';
      *(undefined1 *)(DAT_00004224 + 5) = 9;
      puVar7 = DAT_00004228;
      *DAT_00004228 = 0xa1;
      uVar10 = 0;
      do {
        puVar7[uVar10 + 1] = (ushort)*(byte *)(DAT_00004238 + uVar10);
        puVar8 = DAT_0000422c;
        uVar10 = uVar10 + 1 & 0xff;
      } while (uVar10 < 8);
      do {
      } while ((int)(DAT_0000422c[3] << 0x1b) < 0);
      *DAT_0000422c = *DAT_0000422c | 0xc0;
      do {
      } while ((*puVar8 & 0xff) >> 6 == 3);
      puVar8[7] = (uint)*puVar7;
      piVar9[9] = piVar9[9] | 1;
      iVar6 = DAT_00004224;
      *(undefined4 *)(DAT_00004224 + 0x24) = 1;
      *(undefined4 *)(iVar6 + 0x28) = 0;
      *(undefined1 *)(iVar6 + 1) = 0;
      *(undefined1 *)(iVar6 + 2) = 10;
      FUN_00003e5a();
    }
  }
  pcVar5 = DAT_00004678;
  puVar7 = DAT_00004674;
  if (*DAT_00004678 != '\0') {
    uVar4 = DAT_00004674[0x20];
    if ((uVar4 == 0xb1) && (*(int *)(DAT_00004678 + 0x28) == 2)) {
      *DAT_00004678 = '\0';
      pcVar5[0x28] = '\0';
      pcVar5[0x29] = '\0';
      pcVar5[0x2a] = '\0';
      pcVar5[0x2b] = '\0';
      *DAT_00004684 = (byte)puVar7[0x21] & 7;
      pcVar5[0x11] = '\x01';
    }
    else if (2 < *(uint *)(DAT_00004678 + 0x28)) {
      pcVar5[0x28] = '\0';
      pcVar5[0x29] = '\0';
      pcVar5[0x2a] = '\0';
      pcVar5[0x2b] = '\0';
      *pcVar5 = '\0';
      if ((uVar4 == 0xb3) && (uVar10 = (uint)puVar7[0x21], uVar10 + puVar7[0x22] == 100)) {
        if (uVar10 < 0xb) {
          pcVar5[0x13] = '\x01';
          pcVar5[0x12] = '\x01';
          return;
        }
        if (uVar10 < 0x15) {
          pcVar5[0x13] = '\x02';
          pcVar5[0x12] = '\x01';
          return;
        }
        if (uVar10 < 0x1f) {
          pcVar5[0x13] = '\x03';
          pcVar5[0x12] = '\x01';
          return;
        }
        if (uVar10 < 0x29) {
          pcVar5[0x13] = '\x04';
          pcVar5[0x12] = '\x01';
          return;
        }
        if (uVar10 < 0x33) {
          pcVar5[0x13] = '\x05';
          pcVar5[0x12] = '\x01';
          return;
        }
        if (uVar10 < 0x3d) {
          pcVar5[0x13] = '\x06';
          pcVar5[0x12] = '\x01';
          return;
        }
        if (uVar10 < 0x47) {
          pcVar5[0x13] = '\a';
          pcVar5[0x12] = '\x01';
          return;
        }
        if (uVar10 < 0x51) {
          pcVar5[0x13] = '\b';
          pcVar5[0x12] = '\x01';
          return;
        }
        if (uVar10 < 0x5b) {
          pcVar5[0x13] = '\t';
          pcVar5[0x12] = '\x01';
          return;
        }
        pcVar5[0x13] = '\n';
        pcVar5[0x12] = '\x01';
      }
      else {
        if ((uVar4 == 0xb6) && (puVar7[0x21] == 0x5a)) {
          uVar4 = puVar7[0x22];
          if (uVar4 == 6) {
            FUN_00003e42();
            return;
          }
          if ((uVar4 != 7) && (uVar4 == 10)) {
            FUN_00003e38();
            return;
          }
          return;
        }
        if ((uVar4 == 0xb6) && (puVar7[0x21] == 0x51)) {
          uVar4 = puVar7[0x22];
          if (uVar4 == 0x77) {
            *DAT_00004684 = 0;
            pcVar5[3] = '\0';
            *DAT_00004688 = 0;
            FUN_00003e20();
            *(undefined1 *)(extraout_r2 + 0x1a) = 0;
            *(undefined4 *)(extraout_r2 + 0x38) = 0;
            return;
          }
          if (uVar4 == 0x76) {
            pcVar5[0x34] = '\0';
            pcVar5[0x35] = '\0';
            pcVar5[0x36] = '\0';
            pcVar5[0x37] = '\0';
            pcVar5[0x1e] = '\0';
            pcVar5[0x1f] = '\0';
            pcVar5[0x11] = '\x01';
            pcVar5[0x10] = '\0';
            pcVar5[0xf] = '\0';
            pcVar5[8] = '\0';
            pcVar5[0xb] = '\x01';
            pcVar5[0x16] = '\x01';
            pcVar5[0x38] = '\0';
            pcVar5[0x39] = '\0';
            pcVar5[0x3a] = '\0';
            pcVar5[0x3b] = '\0';
            pcVar5[0x1a] = '\0';
            pcVar5[0x2c] = 'X';
            pcVar5[0x2d] = '\x02';
            pcVar5[0x2e] = '\0';
            pcVar5[0x2f] = '\0';
            return;
          }
          if (uVar4 == 0x75) {
            pcVar5[0x34] = '\0';
            pcVar5[0x35] = '\0';
            pcVar5[0x36] = '\0';
            pcVar5[0x37] = '\0';
            pcVar5[0x1e] = '\0';
            pcVar5[0x1f] = '\0';
            pcVar5[0x11] = '\x01';
            pcVar5[0x10] = '\0';
            pcVar5[0xf] = '\0';
            pcVar5[8] = '\0';
            pcVar5[0xb] = '\x01';
            pcVar5[0x16] = '\x01';
            pcVar5[0x38] = '\0';
            pcVar5[0x39] = '\0';
            pcVar5[0x3a] = '\0';
            pcVar5[0x3b] = '\0';
            pcVar5[0x1a] = '\0';
            pcVar5[0x2c] = 'X';
            pcVar5[0x2d] = '\x02';
            pcVar5[0x2e] = '\0';
            pcVar5[0x2f] = '\0';
            return;
          }
          if (uVar4 == 0x78) {
            pcVar5[0x2c] = -0x70;
            pcVar5[0x2d] = '\x01';
            pcVar5[0x2e] = '\0';
            pcVar5[0x2f] = '\0';
            pcVar5[0x1e] = '\0';
            pcVar5[0x1f] = '\0';
            pcVar5[0xb] = '\0';
            pcVar5[0x16] = '\0';
            return;
          }
          if ((uVar4 != 0x79) && (uVar4 == 0x71)) {
            pcVar5[0x10] = '\0';
            pcVar5[0xf] = '\0';
            pcVar5[0x11] = '\x01';
            return;
          }
        }
      }
      return;
    }
  }
  return;
}





// =================================================
// Function name: FUN_000044e2 at 000044e2
// =================================================

void FUN_000044e2(void)

{
  ushort *puVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  
  iVar2 = DAT_00004678;
  *(undefined1 *)(DAT_00004678 + 8) = 0;
  *(undefined1 *)(iVar2 + 5) = 3;
  puVar1 = DAT_00004674;
  *DAT_00004674 = 0xa6;
  *(undefined1 *)(iVar2 + 0x30) = 0x58;
  *(undefined1 *)(iVar2 + 0x31) = 1;
  uVar4 = 0;
  do {
    puVar1[uVar4 + 1] = (ushort)(byte)((undefined1 *)(iVar2 + 0x30))[uVar4];
    puVar3 = DAT_00004680;
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 2);
  do {
  } while ((int)(DAT_00004680[3] << 0x1b) < 0);
  *DAT_00004680 = *DAT_00004680 | 0xc0;
  do {
  } while ((*puVar3 & 0xff) >> 6 == 3);
  puVar3[7] = (uint)*puVar1;
  *(uint *)(DAT_0000468c + 0x24) = *(uint *)(DAT_0000468c + 0x24) | 1;
  *(undefined4 *)(iVar2 + 0x24) = 1;
  *(undefined4 *)(iVar2 + 0x28) = 0;
  *(undefined1 *)(iVar2 + 1) = 0;
  *(undefined1 *)(iVar2 + 2) = 10;
  *(undefined2 *)(iVar2 + 0x1c) = 0x14;
  FUN_00003e5a();
  return;
}





// =================================================
// Function name: FUN_0000454a at 0000454a
// =================================================

void FUN_0000454a(void)

{
  ushort *puVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  
  iVar2 = DAT_00004678;
  *(undefined1 *)(DAT_00004678 + 5) = 3;
  puVar1 = DAT_00004674;
  *DAT_00004674 = 0xa6;
  *(undefined1 *)(iVar2 + 0x30) = 0x51;
  *(undefined1 *)(iVar2 + 0x31) = 0x30;
  uVar4 = 0;
  do {
    puVar1[uVar4 + 1] = (ushort)(byte)((undefined1 *)(iVar2 + 0x30))[uVar4];
    puVar3 = DAT_00004680;
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 2);
  do {
  } while ((int)(DAT_00004680[3] << 0x1b) < 0);
  *DAT_00004680 = *DAT_00004680 | 0xc0;
  do {
  } while ((*puVar3 & 0xff) >> 6 == 3);
  puVar3[7] = (uint)*puVar1;
  *(uint *)(DAT_0000468c + 0x24) = *(uint *)(DAT_0000468c + 0x24) | 1;
  *(undefined4 *)(iVar2 + 0x24) = 1;
  *(undefined4 *)(iVar2 + 0x28) = 0;
  *(undefined1 *)(iVar2 + 1) = 0;
  *(undefined1 *)(iVar2 + 2) = 10;
  *(undefined2 *)(iVar2 + 0x1c) = 0x14;
  FUN_00003e5a();
  return;
}





// =================================================
// Function name: FUN_000045b2 at 000045b2
// =================================================

void FUN_000045b2(void)

{
  ushort *puVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  uint uVar5;
  
  *DAT_00004690 = 0;
  iVar2 = DAT_00004678;
  *(undefined1 *)(DAT_00004678 + 5) = 9;
  puVar1 = DAT_00004674;
  *DAT_00004674 = 0xa1;
  iVar4 = DAT_00004694;
  uVar5 = 0;
  do {
    puVar1[uVar5 + 1] = (ushort)*(byte *)(iVar4 + uVar5);
    puVar3 = DAT_00004680;
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 8);
  do {
  } while ((int)(DAT_00004680[3] << 0x1b) < 0);
  *DAT_00004680 = *DAT_00004680 | 0xc0;
  do {
  } while ((*puVar3 & 0xff) >> 6 == 3);
  puVar3[7] = (uint)*puVar1;
  *(uint *)(DAT_0000468c + 0x24) = *(uint *)(DAT_0000468c + 0x24) | 1;
  *(undefined4 *)(iVar2 + 0x24) = 1;
  *(undefined4 *)(iVar2 + 0x28) = 0;
  *(undefined1 *)(iVar2 + 1) = 0;
  *(undefined1 *)(iVar2 + 2) = 10;
  FUN_00003e5a();
  return;
}





// =================================================
// Function name: FUN_00004610 at 00004610
// =================================================

void FUN_00004610(void)

{
  ushort *puVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  
  iVar2 = DAT_00004678;
  *(undefined1 *)(DAT_00004678 + 5) = 3;
  puVar1 = DAT_00004674;
  *DAT_00004674 = 0xa6;
  *(undefined1 *)(iVar2 + 0x30) = 0x58;
  *(undefined1 *)(iVar2 + 0x31) = 10;
  uVar4 = 0;
  do {
    puVar1[uVar4 + 1] = (ushort)(byte)((undefined1 *)(iVar2 + 0x30))[uVar4];
    puVar3 = DAT_00004680;
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 2);
  do {
  } while ((int)(DAT_00004680[3] << 0x1b) < 0);
  *DAT_00004680 = *DAT_00004680 | 0xc0;
  do {
  } while ((*puVar3 & 0xff) >> 6 == 3);
  puVar3[7] = (uint)*puVar1;
  *(uint *)(DAT_0000468c + 0x24) = *(uint *)(DAT_0000468c + 0x24) | 1;
  *(undefined4 *)(iVar2 + 0x24) = 1;
  *(undefined4 *)(iVar2 + 0x28) = 0;
  *(undefined1 *)(iVar2 + 1) = 0;
  *(undefined1 *)(iVar2 + 2) = 10;
  *(undefined2 *)(iVar2 + 0x1c) = 0x14;
  FUN_00003e5a();
  *(undefined1 *)(iVar2 + 8) = 0;
  return;
}





// =================================================
// Function name: FUN_000046a0 at 000046a0
// =================================================

void FUN_000046a0(void)

{
  int iVar1;
  ushort *puVar2;
  uint *puVar3;
  uint uVar4;
  
  iVar1 = DAT_000048c4;
  *(undefined1 *)(DAT_000048c4 + 5) = 3;
  puVar2 = DAT_000048c8;
  *DAT_000048c8 = 0xa6;
  *(undefined1 *)(iVar1 + 0x30) = 0x51;
  *(undefined1 *)(iVar1 + 0x31) = 0x62;
  uVar4 = 0;
  do {
    puVar2[uVar4 + 1] = (ushort)(byte)((undefined1 *)(iVar1 + 0x30))[uVar4];
    puVar3 = DAT_000048cc;
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 2);
  do {
  } while ((int)(DAT_000048cc[3] << 0x1b) < 0);
  *DAT_000048cc = *DAT_000048cc | 0xc0;
  do {
  } while ((*puVar3 & 0xff) >> 6 == 3);
  puVar3[7] = (uint)*puVar2;
  *(uint *)(DAT_000048d0 + 0x24) = *(uint *)(DAT_000048d0 + 0x24) | 1;
  *(undefined4 *)(iVar1 + 0x24) = 1;
  *(undefined4 *)(iVar1 + 0x28) = 0;
  *(undefined1 *)(iVar1 + 1) = 0;
  *(undefined1 *)(iVar1 + 2) = 10;
  *(undefined2 *)(iVar1 + 0x1c) = 0x14;
  FUN_00003e5a();
  *(undefined1 *)(iVar1 + 8) = 0;
  return;
}





// =================================================
// Function name: FUN_0000470a at 0000470a
// =================================================

void FUN_0000470a(void)

{
  int iVar1;
  ushort *puVar2;
  uint *puVar3;
  uint uVar4;
  
  iVar1 = DAT_000048c4;
  *(undefined1 *)(DAT_000048c4 + 5) = 3;
  puVar2 = DAT_000048c8;
  *DAT_000048c8 = 0xa6;
  *(undefined1 *)(iVar1 + 0x30) = 0x51;
  *(undefined1 *)(iVar1 + 0x31) = 0x70;
  uVar4 = 0;
  do {
    puVar2[uVar4 + 1] = (ushort)(byte)((undefined1 *)(iVar1 + 0x30))[uVar4];
    puVar3 = DAT_000048cc;
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 2);
  do {
  } while ((int)(DAT_000048cc[3] << 0x1b) < 0);
  *DAT_000048cc = *DAT_000048cc | 0xc0;
  do {
  } while ((*puVar3 & 0xff) >> 6 == 3);
  puVar3[7] = (uint)*puVar2;
  *(uint *)(DAT_000048d0 + 0x24) = *(uint *)(DAT_000048d0 + 0x24) | 1;
  *(undefined4 *)(iVar1 + 0x24) = 1;
  *(undefined4 *)(iVar1 + 0x28) = 0;
  *(undefined1 *)(iVar1 + 1) = 0;
  *(undefined1 *)(iVar1 + 2) = 10;
  *(undefined2 *)(iVar1 + 0x1c) = 0x14;
  FUN_00003e5a();
  *(undefined1 *)(iVar1 + 8) = 0;
  return;
}





// =================================================
// Function name: FUN_00004774 at 00004774
// =================================================

void FUN_00004774(void)

{
  int iVar1;
  ushort *puVar2;
  uint *puVar3;
  uint uVar4;
  
  iVar1 = DAT_000048c4;
  *(undefined1 *)(DAT_000048c4 + 5) = 3;
  puVar2 = DAT_000048c8;
  *DAT_000048c8 = 0xa6;
  *(undefined1 *)(iVar1 + 0x30) = 0x51;
  *(undefined1 *)(iVar1 + 0x31) = 0x30;
  uVar4 = 0;
  do {
    puVar2[uVar4 + 1] = (ushort)(byte)((undefined1 *)(iVar1 + 0x30))[uVar4];
    puVar3 = DAT_000048cc;
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 2);
  do {
  } while ((int)(DAT_000048cc[3] << 0x1b) < 0);
  *DAT_000048cc = *DAT_000048cc | 0xc0;
  do {
  } while ((*puVar3 & 0xff) >> 6 == 3);
  puVar3[7] = (uint)*puVar2;
  *(uint *)(DAT_000048d0 + 0x24) = *(uint *)(DAT_000048d0 + 0x24) | 1;
  *(undefined4 *)(iVar1 + 0x24) = 1;
  *(undefined4 *)(iVar1 + 0x28) = 0;
  *(undefined1 *)(iVar1 + 1) = 0;
  *(undefined1 *)(iVar1 + 2) = 10;
  return;
}





// =================================================
// Function name: FUN_000047d4 at 000047d4
// =================================================

void FUN_000047d4(void)

{
  char cVar1;
  int iVar2;
  
  iVar2 = DAT_000048c4;
  cVar1 = *(char *)(DAT_000048c4 + 2);
  if ((cVar1 != '\0') &&
     (*(char *)(DAT_000048c4 + 2) = cVar1 + -1, cVar1 == '\x01' && *(char *)(iVar2 + 1) == '\0')) {
    *(undefined1 *)(iVar2 + 0xe) = 2;
    *(uint *)(DAT_000048d0 + 0x28) = *(uint *)(DAT_000048d0 + 0x28) | 1;
    *(undefined1 *)(iVar2 + 0xd) = 1;
    iVar2 = DAT_000048cc;
    *(uint *)(DAT_000048cc + 0x10) = *(uint *)(DAT_000048cc + 0x10) & 0xfffffff7;
    *(uint *)(iVar2 + 0x10) = *(uint *)(iVar2 + 0x10) | 4;
  }
  return;
}





// =================================================
// Function name: FUN_0000480c at 0000480c
// =================================================

void FUN_0000480c(void)

{
  char cVar1;
  int iVar2;
  
  iVar2 = DAT_000048c4;
  cVar1 = *(char *)(DAT_000048c4 + 0xe);
  if ((cVar1 != '\0') && (*(char *)(DAT_000048c4 + 0xe) = cVar1 + -1, cVar1 == '\x01')) {
    *(undefined1 *)(iVar2 + 1) = 1;
  }
  return;
}





// =================================================
// Function name: FUN_00004824 at 00004824
// =================================================

void FUN_00004824(void)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  
  iVar2 = DAT_000048cc;
  puVar1 = DAT_000048c4;
  if (*DAT_000048d0 * 0x40000000 < 0) {
    if (*(int *)(DAT_000048cc + 0x14) << 0x1d < 0) {
      uVar5 = *(undefined4 *)(DAT_000048cc + 0x1c);
      iVar3 = *(int *)(DAT_000048c4 + 0x28);
      *(int *)(DAT_000048c4 + 0x28) = iVar3 + 1;
      *(short *)(DAT_000048c8 + 0x40 + iVar3 * 2) = (short)uVar5;
      *puVar1 = 1;
      puVar1[0xc] = 2;
      *(uint *)(iVar2 + 0x18) = *(uint *)(iVar2 + 0x18) | 4;
    }
  }
  else if (*(int *)(DAT_000048cc + 0x14) << 0x1d < 0) {
    uVar4 = *(uint *)(DAT_000048c4 + 0x24);
    if (uVar4 < (byte)DAT_000048c4[5]) {
      *(uint *)(DAT_000048c4 + 0x24) = uVar4 + 1;
      *(uint *)(iVar2 + 0x1c) = (uint)*(ushort *)(DAT_000048c8 + uVar4 * 2);
    }
    else {
      DAT_000048d0[10] = DAT_000048d0[10] | 1;
      puVar1[0xe] = 2;
      *(undefined4 *)(puVar1 + 0x24) = 0;
    }
    *(uint *)(iVar2 + 0x18) = *(uint *)(iVar2 + 0x18) | 4;
    return;
  }
  return;
}





// =================================================
// Function name: FUN_000048b2 at 000048b2
// =================================================

void FUN_000048b2(void)

{
  int iVar1;
  
  iVar1 = DAT_000048c4;
  *(undefined4 *)(DAT_000048c4 + 0x3c) = 0;
  *(undefined1 *)(iVar1 + 0x1a) = 1;
  *(undefined1 *)(iVar1 + 0x1b) = 0;
  *(undefined4 *)(iVar1 + 0x38) = 100;
  return;
}





// =================================================
// Function name: FUN_000048dc at 000048dc
// =================================================

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000048f4) */
/* WARNING: Removing unreachable block (ram,0x000048f4) */

void FUN_000048dc(void)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = (uint)*DAT_00004cc0;
                    /* WARNING: Could not recover jumptable at 0x000048f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar1 = uVar2;
  if (DAT_000048f8 <= uVar2) {
    uVar1 = (uint)DAT_000048f8;
  }
  (*(code *)((uint)*(byte *)(uVar1 + 0x48f9) * 2 + 0x48f9))(uVar2,DAT_00004ccc,DAT_00004cc4);
  return;
}





// =================================================
// Function name: FUN_00004b1a at 00004b1a
// =================================================

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00004b22) */
/* WARNING: Removing unreachable block (ram,0x00004b22) */

void FUN_00004b1a(void)

{
  uint uVar1;
  
  uVar1 = (uint)*DAT_00004cc0;
                    /* WARNING: Could not recover jumptable at 0x00004b22. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (DAT_00004b26 <= uVar1) {
    uVar1 = (uint)DAT_00004b26;
  }
  (*(code *)((uint)*(byte *)(uVar1 + 0x4b27) * 2 + 0x4b27))();
  return;
}





// =================================================
// Function name: FUN_00004c20 at 00004c20
// =================================================

void FUN_00004c20(void)

{
  *(uint *)(DAT_00004cc8 + 0x28) = *(uint *)(DAT_00004cc8 + 0x28) | 0xc000;
  *(uint *)(DAT_00004ccc + 0x28) = *(uint *)(DAT_00004ccc + 0x28) | DAT_00004cfc;
  *(uint *)(DAT_00004cd0 + 0x28) = *(uint *)(DAT_00004cd0 + 0x28) | 0x146;
  return;
}





// =================================================
// Function name: FUN_00004c44 at 00004c44
// =================================================

void FUN_00004c44(void)

{
  uint *puVar1;
  
  puVar1 = DAT_00004ce0;
  *DAT_00004ce0 = 0;
  FUN_00004b1a();
  *puVar1 = *puVar1 | 2;
  do {
  } while ((int)(*puVar1 << 0x1e) < 0);
  *puVar1 = *puVar1 | 1;
  FUN_000050be();
  FUN_00004df4();
  return;
}





// =================================================
// Function name: FUN_00004c70 at 00004c70
// =================================================

void FUN_00004c70(void)

{
  byte bVar1;
  byte *pbVar2;
  undefined4 uVar3;
  
  FUN_00004c20();
  FUN_00005074();
  pbVar2 = DAT_00004cc0;
  bVar1 = DAT_00004cc0[1];
  DAT_00004cc0[1] = bVar1 + 1;
  if (9 < (byte)(bVar1 + 1)) {
    if (*DAT_00004d00 == '\0') {
      *DAT_00004d00 = '\x01';
      pbVar2[1] = 0;
      FUN_000050e2();
      FUN_00003202();
      uVar3 = FUN_00003336();
      *DAT_00004d04 = uVar3;
    }
  }
  FUN_00004c44();
  FUN_000048dc();
  bVar1 = *pbVar2;
  *pbVar2 = bVar1 + 1;
  if (0x11 < (byte)(bVar1 + 1)) {
    *pbVar2 = 0;
  }
  return;
}





// =================================================
// Function name: FUN_00004d08 at 00004d08
// =================================================

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00004d08(void)

{
  uint *puVar1;
  
  puVar1 = DAT_00004da0;
  *DAT_00004da0 = *DAT_00004da0 | 0x20;
  puVar1[1] = puVar1[1] & 0xfffffff8;
  _DAT_40000008 = 0x17;
  _DAT_40000034 = DAT_00004da4;
  _DAT_40000018 = 0;
  _DAT_4000001c = 0;
  _DAT_40000020 = 0;
  _DAT_40000024 = 0xfe;
  _DAT_40000014 = 0x200;
  do {
  } while ((int)((_DAT_40000000 & 0xffffff8f | 2) << 0x1e) < 0);
  _DAT_40000000 = _DAT_40000000 & 0xffffff8f | 3;
  *DAT_00004da8 = 0x8000;
  return;
}





// =================================================
// Function name: FUN_00004d5a at 00004d5a
// =================================================

void FUN_00004d5a(void)

{
  *(undefined4 *)(DAT_00004da8 + 0x80) = 0x8000;
  return;
}





// =================================================
// Function name: FUN_00004db0 at 00004db0
// =================================================

void FUN_00004db0(void)

{
  uint *puVar1;
  
  puVar1 = DAT_00004e0c;
  *DAT_00004e0c = *DAT_00004e0c | 0x40;
  puVar1[1] = puVar1[1] & 0xffffff8f;
  puVar1 = DAT_00004e10;
  *DAT_00004e10 = *DAT_00004e10 & 0xffffff8f;
  puVar1[2] = 0x17;
  puVar1[0xd] = DAT_00004e14;
  puVar1[6] = 0;
  puVar1[7] = 0;
  puVar1[8] = 0;
  puVar1[9] = 0;
  *puVar1 = *puVar1 | 2;
  do {
  } while ((int)(*puVar1 << 0x1e) < 0);
  *puVar1 = *puVar1 | 1;
  return;
}





// =================================================
// Function name: FUN_00004df4 at 00004df4
// =================================================

void FUN_00004df4(void)

{
  *DAT_00004e18 = 0x10000;
  return;
}





// =================================================
// Function name: FUN_00004e20 at 00004e20
// =================================================

void FUN_00004e20(void)

{
  uint *puVar1;
  
  puVar1 = DAT_00004e8c;
  *DAT_00004e8c = *DAT_00004e8c | 0x80;
  puVar1[2] = puVar1[2] & 0x8fffffff;
  puVar1 = DAT_00004e90;
  *DAT_00004e90 = *DAT_00004e90 & 0xffffff8f;
  puVar1[2] = 0x17;
  puVar1[0xd] = DAT_00004e94;
  puVar1[6] = 0;
  puVar1[7] = 0;
  puVar1[8] = 0;
  puVar1[9] = 0;
  *puVar1 = *puVar1 | 2;
  do {
  } while ((int)(*puVar1 << 0x1e) < 0);
  *puVar1 = *puVar1 | 1;
  return;
}





// =================================================
// Function name: FUN_00004eae at 00004eae
// =================================================

void FUN_00004eae(void)

{
  uint *puVar1;
  
  puVar1 = DAT_00004f08;
  *DAT_00004f08 = *DAT_00004f08 | (int)DAT_00004f08 >> 0x16;
  puVar1[1] = puVar1[1] & 0xfffff8ff;
  puVar1 = DAT_00004f0c;
  *DAT_00004f0c = *DAT_00004f0c & 0xffffff8f;
  puVar1[2] = 0x17;
  puVar1[0xd] = DAT_00004f10;
  puVar1[6] = 0;
  puVar1[7] = 0;
  puVar1[8] = 0;
  puVar1[9] = 0;
  *puVar1 = *puVar1 | 2;
  do {
  } while ((int)(*puVar1 << 0x1e) < 0);
  *puVar1 = *puVar1 | 1;
  *DAT_00004f04 = 0x80000;
  return;
}





// =================================================
// Function name: FUN_00004f18 at 00004f18
// =================================================

void FUN_00004f18(void)

{
  uint *puVar1;
  
  puVar1 = DAT_00004f78;
  *DAT_00004f78 = *DAT_00004f78 | (int)DAT_00004f78 >> 0x15;
  puVar1[1] = puVar1[1] & 0xffff8fff;
  puVar1 = DAT_00004f7c;
  *DAT_00004f7c = *DAT_00004f7c & 0xffffff8f;
  puVar1[2] = 0x17;
  puVar1[0xd] = DAT_00004f80;
  puVar1[6] = 0;
  puVar1[7] = 0;
  puVar1[8] = 0;
  puVar1[9] = 0;
  *puVar1 = *puVar1 | 2;
  do {
  } while ((int)(*puVar1 << 0x1e) < 0);
  *puVar1 = *puVar1 | 1;
  return;
}





// =================================================
// Function name: FUN_00004f8c at 00004f8c
// =================================================

void FUN_00004f8c(void)

{
  uint *puVar1;
  
  puVar1 = DAT_00004fec;
  *DAT_00004fec = *DAT_00004fec | (int)DAT_00004fec >> 0x14;
  puVar1[1] = puVar1[1] & 0x8fffffff;
  puVar1 = DAT_00004ff0;
  *DAT_00004ff0 = *DAT_00004ff0 & 0xffffff8f;
  puVar1[2] = 0x17;
  puVar1[0xd] = DAT_00004ff4;
  puVar1[6] = 0;
  puVar1[7] = 0;
  puVar1[8] = 0;
  puVar1[9] = 0;
  *puVar1 = *puVar1 | 2;
  do {
  } while ((int)(*puVar1 << 0x1e) < 0);
  *puVar1 = *puVar1 | 1;
  return;
}





// =================================================
// Function name: FUN_00005000 at 00005000
// =================================================

void FUN_00005000(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_00005034;
  *DAT_00005034 = 0xe;
  puVar1[2] = 0x90000;
  puVar1[1] = DAT_00005038;
  puVar1 = DAT_0000503c;
  *DAT_0000503c = 0;
  puVar1[2] = 0;
  puVar1[1] = DAT_00005040;
  puVar1 = DAT_00005044;
  *DAT_00005044 = 0;
  puVar1[2] = 0;
  puVar1[1] = DAT_00005048;
  puVar1 = DAT_0000504c;
  *DAT_0000504c = 0;
  puVar1[2] = DAT_00005050;
  puVar1[1] = DAT_00005054;
  return;
}





// =================================================
// Function name: FUN_00005058 at 00005058
// =================================================

void FUN_00005058(void)

{
  FUN_00004d08();
  FUN_00004db0();
  FUN_00004e20();
  FUN_00004eae();
  FUN_00004f18();
  FUN_00004f8c();
  return;
}





// =================================================
// Function name: FUN_00005074 at 00005074
// =================================================

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00005074(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = DAT_00005100;
  _DAT_40000004 = 0;
  *(undefined4 *)(DAT_00005100 + 4) = 0;
  iVar2 = DAT_00005104;
  *(undefined4 *)(DAT_00005104 + 4) = 0;
  iVar3 = DAT_00005108;
  *(undefined4 *)(DAT_00005108 + 4) = 0;
  iVar4 = DAT_0000510c;
  *(undefined4 *)(DAT_0000510c + 4) = 0;
  iVar5 = DAT_00005110;
  *(undefined4 *)(DAT_00005110 + 4) = 0;
  *(undefined4 *)(iVar1 + 0x18) = 0;
  *(undefined4 *)(iVar4 + 0x1c) = 0;
  *(undefined4 *)(iVar3 + 0x24) = 0;
  *(undefined4 *)(iVar3 + 0x18) = 0;
  *(undefined4 *)(iVar2 + 0x20) = 0;
  *(undefined4 *)(iVar4 + 0x20) = 0;
  *(undefined4 *)(iVar5 + 0x18) = 0;
  *(undefined4 *)(iVar2 + 0x18) = 0;
  *(undefined4 *)(iVar4 + 0x18) = 0;
  *(undefined4 *)(iVar5 + 0x1c) = 0;
  *(undefined4 *)(iVar1 + 0x1c) = 0;
  *(undefined4 *)(iVar5 + 0x24) = 0;
  _DAT_40000020 = 0;
  *(undefined4 *)(iVar3 + 0x20) = 0;
  *(undefined4 *)(iVar1 + 0x20) = 0;
  *(undefined4 *)(iVar4 + 0x24) = 0;
  _DAT_40000018 = 0;
  _DAT_4000001c = 0;
  *(undefined4 *)(iVar5 + 0x20) = 0;
  *(undefined4 *)(iVar3 + 0x1c) = 0;
  *(undefined4 *)(iVar2 + 0x1c) = 0;
  return;
}





// =================================================
// Function name: FUN_000050be at 000050be
// =================================================

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000050be(void)

{
  undefined4 uVar1;
  
  uVar1 = DAT_00005114;
  _DAT_40000034 = DAT_00005114;
  *(undefined4 *)(DAT_00005100 + 0x34) = DAT_00005114;
  *(undefined4 *)(DAT_00005104 + 0x34) = uVar1;
  *(undefined4 *)(DAT_00005108 + 0x34) = DAT_00005118;
  *(undefined4 *)(DAT_0000510c + 0x34) = DAT_0000511c;
  *(undefined4 *)(DAT_00005110 + 0x34) = DAT_00005120;
  return;
}





// =================================================
// Function name: FUN_000050e2 at 000050e2
// =================================================

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000050e2(void)

{
  _DAT_40000034 = 0;
  *(undefined4 *)(DAT_00005100 + 0x34) = 0;
  *(undefined4 *)(DAT_00005104 + 0x34) = 0;
  *(undefined4 *)(DAT_00005108 + 0x34) = 0;
  *(undefined4 *)(DAT_0000510c + 0x34) = 0;
  *(undefined4 *)(DAT_00005110 + 0x34) = 0;
  return;
}





// =================================================
// Function name: FUN_00005124 at 00005124
// =================================================

void FUN_00005124(void)

{
  int iVar1;
  
  iVar1 = DAT_00005148;
  *(undefined4 *)(DAT_00005148 + 0x14) = DAT_00005144;
  *(undefined4 *)(iVar1 + 0x18) = 0xff;
  *(undefined4 *)(iVar1 + 0x10) = 7;
  return;
}





// =================================================
// Function name: FUN_00005134 at 00005134
// =================================================

void FUN_00005134(void)

{
  *(undefined4 *)(DAT_00005148 + 0x18) = 0xff;
  FUN_000006bc();
  return;
}





// =================================================
// Function name: FUN_0000514c at 0000514c
// =================================================

void FUN_0000514c(void)

{
  short sVar1;
  
  sVar1 = 0xd;
  do {
    sVar1 = sVar1 + -1;
  } while (sVar1 != 0);
  return;
}





// =================================================
// Function name: FUN_00005158 at 00005158
// =================================================

void FUN_00005158(uint param_1)

{
  uint extraout_r1;
  
  param_1 = param_1 >> 1;
  while ((param_1 - 1 & 0xffff) != 0) {
    FUN_0000514c();
    param_1 = extraout_r1;
  }
  return;
}





// =================================================
// Function name: FUN_00005170 at 00005170
// =================================================

void FUN_00005170(undefined4 param_1)

{
  uint uVar1;
  undefined8 uVar2;
  
  uVar1 = 0x31;
  do {
    uVar2 = FUN_0000514c(param_1,uVar1);
    param_1 = (undefined4)uVar2;
    uVar1 = (int)((ulonglong)uVar2 >> 0x20) - 1U & 0xffff;
  } while (uVar1 != 0);
  return;
}





// =================================================
// Function name: FUN_00005182 at 00005182
// =================================================

void FUN_00005182(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  int extraout_r2;
  int extraout_r3;
  undefined8 uVar4;
  
  iVar2 = DAT_000051ac;
  uVar1 = DAT_000051a8;
  while (uVar4 = CONCAT44(param_2,param_1), param_1 != 0) {
    *(undefined4 *)(iVar2 + 0xc) = uVar1;
    uVar3 = 9;
    do {
      uVar4 = FUN_00005170((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),uVar3);
      param_2 = (undefined4)((ulonglong)uVar4 >> 0x20);
      uVar3 = extraout_r2 - 1U & 0xffff;
      param_1 = extraout_r3;
    } while (uVar3 != 0);
  }
  return;
}





// =================================================
// Function name: FUN_000051b0 at 000051b0
// =================================================

void FUN_000051b0(uint param_1)

{
  uint *puVar1;
  int iVar2;
  undefined4 *puVar3;
  
  if (0x7fff < param_1) {
    *(undefined4 *)(DAT_00005308 + 0x10) = 2;
    puVar1 = DAT_00005310;
    DAT_00005310[3] = DAT_0000530c;
    iVar2 = DAT_00005314;
    *(undefined4 *)(DAT_00005314 + 8) = 2;
    *(uint *)(iVar2 + 0x10) = param_1;
    puVar3 = DAT_00005318;
    *DAT_00005318 = 2;
    *puVar3 = 0x8000;
    FUN_000052f8(0xf);
    *puVar3 = 0x40;
    FUN_000052f8(6);
    *(undefined4 *)(DAT_0000531c + 0x10) = 0;
    *puVar1 = *puVar1 & 0xfffffffe | DAT_00005320;
    thunk_EXT_FUN_20000000();
    puVar3 = DAT_00005318 + -0x20;
    if (*DAT_00005324 == '\0') {
      FUN_000052f8(1);
      *puVar3 = 2;
    }
    FUN_000052f8(0xf);
    *puVar3 = 0x8000;
    FUN_000052f8(6);
    *puVar3 = 0x40;
    *(undefined4 *)(DAT_0000531c + 0x10) = 7;
    FUN_000055b6();
    *(undefined4 *)(DAT_00005308 + 0x10) = 0;
  }
  return;
}





// =================================================
// Function name: FUN_0000522e at 0000522e
// =================================================

undefined4 FUN_0000522e(uint param_1,int param_2,undefined4 *param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = DAT_00005308;
  if (param_1 < 0x8000) {
    return 1;
  }
  *(undefined4 *)(DAT_00005308 + 0x10) = 2;
  *(undefined4 *)(DAT_00005310 + 0xc) = DAT_0000530c;
  iVar3 = DAT_00005314;
  while( true ) {
    if (param_2 == 0) {
      *(undefined4 *)(iVar2 + 0x10) = 0;
      return 0;
    }
    uVar1 = *param_3;
    *(undefined4 *)(iVar3 + 8) = 1;
    *(uint *)(iVar3 + 0x10) = param_1;
    *(undefined4 *)(iVar3 + 0xc) = uVar1;
    do {
    } while ((*(uint *)(iVar3 + 4) & 1) != 0);
    if (*(int *)(iVar3 + 4) << 0x1d < 0) break;
    param_1 = param_1 + 4;
    param_3 = param_3 + 1;
    param_2 = param_2 + -4;
  }
  *(uint *)(iVar3 + 4) = *(uint *)(iVar3 + 4) & 0xfffffffb;
  return 1;
}





// =================================================
// Function name: FUN_0000529c at 0000529c
// =================================================

undefined4 FUN_0000529c(uint param_1,int param_2,undefined4 *param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = DAT_00005308;
  if (param_1 < 0x8000) {
    return 1;
  }
  *(undefined4 *)(DAT_00005308 + 0x10) = 2;
  *(undefined4 *)(DAT_00005310 + 0xc) = DAT_0000530c;
  iVar2 = DAT_00005314;
  while( true ) {
    if (param_2 == 0) {
      *(undefined4 *)(iVar1 + 0x10) = 0;
      return 0;
    }
    uVar3 = *param_3;
    *(undefined4 *)(iVar2 + 8) = 1;
    *(uint *)(iVar2 + 0x10) = param_1;
    *(undefined4 *)(iVar2 + 0xc) = uVar3;
    do {
    } while ((*(uint *)(iVar2 + 4) & 1) != 0);
    if (*(int *)(iVar2 + 4) << 0x1d < 0) break;
    param_1 = param_1 + 4;
    param_3 = param_3 + 1;
    param_2 = param_2 + -1;
  }
  *(uint *)(iVar2 + 4) = *(uint *)(iVar2 + 4) & 0xfffffffb;
  return 1;
}





// =================================================
// Function name: FUN_000052f8 at 000052f8
// =================================================

void FUN_000052f8(uint param_1)

{
  *DAT_00005328 = 1 << (param_1 & 0x1f);
  return;
}





// =================================================
// Function name: FUN_0000532c at 0000532c
// =================================================

void FUN_0000532c(void)

{
  int iVar1;
  
  iVar1 = DAT_00005550;
  *(uint *)(DAT_00005550 + 4) = *(uint *)(DAT_00005550 + 4) | 0x80;
  *(undefined4 *)(iVar1 + 0x28) = 0x80;
  FUN_00005158(10);
  *(int *)(iVar1 + 0x24) = iVar1 >> 0x15;
  FUN_00005158(10);
  *(undefined4 *)(iVar1 + 0x24) = 0x80;
  return;
}





// =================================================
// Function name: FUN_0000534e at 0000534e
// =================================================

bool FUN_0000534e(void)

{
  int *piVar1;
  
  piVar1 = DAT_00005550;
  DAT_00005550[9] = 0x80;
  piVar1[1] = piVar1[1] & 0xffffff7f;
  FUN_00005158(10);
  piVar1[9] = (int)piVar1 >> 0x15;
  FUN_00005158(10);
  piVar1[10] = (int)piVar1 >> 0x15;
  piVar1[1] = piVar1[1] | 0x80;
  return -1 < *piVar1 << 0x18;
}





// =================================================
// Function name: FUN_00005382 at 00005382
// =================================================

void FUN_00005382(uint param_1)

{
  int iVar1;
  byte bVar2;
  
  iVar1 = DAT_00005550;
  *(uint *)(DAT_00005550 + 4) = *(uint *)(DAT_00005550 + 4) | 0x80;
  bVar2 = 0;
  do {
    *(undefined4 *)(iVar1 + 0x28) = 0x200;
    if (param_1 >> 7 == 0) {
      *(undefined4 *)(iVar1 + 0x28) = 0x80;
    }
    else {
      *(undefined4 *)(iVar1 + 0x24) = 0x80;
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_00005158(10);
    *(undefined4 *)(iVar1 + 0x24) = 0x200;
    FUN_00005158(10);
    bVar2 = bVar2 + 1;
  } while (bVar2 < 8);
  *(undefined4 *)(iVar1 + 0x28) = 0x200;
  return;
}





// =================================================
// Function name: FUN_000053c2 at 000053c2
// =================================================

void FUN_000053c2(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_00005550;
  uVar2 = DAT_00005550 >> 0x15;
  *(uint *)(DAT_00005550 + 4) = *(uint *)(DAT_00005550 + 4) | uVar2;
  *(uint *)(iVar1 + 0x24) = uVar2;
  FUN_00005158(10);
  *(uint *)(iVar1 + 4) = *(uint *)(iVar1 + 4) | 0x80;
  *(undefined4 *)(iVar1 + 0x24) = 0x80;
  FUN_00005158(10);
  *(undefined4 *)(iVar1 + 0x28) = 0x80;
  FUN_00005158(10);
  *(uint *)(iVar1 + 0x28) = uVar2;
  return;
}





// =================================================
// Function name: FUN_000053f2 at 000053f2
// =================================================

void FUN_000053f2(int param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  FUN_000053c2();
  FUN_00005382(0xa0);
  iVar1 = FUN_0000534e();
  if (iVar1 != 0) {
    FUN_00005382(param_1);
    iVar2 = FUN_0000534e();
    iVar1 = DAT_00005554;
    if (iVar2 != 0) {
      for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 1 & 0xff) {
        FUN_00005382(*(undefined1 *)(iVar1 + param_1 + uVar3));
        iVar2 = FUN_0000534e();
        if (iVar2 == 0) {
          return;
        }
      }
      FUN_0000532c();
      FUN_00005182(10);
    }
  }
  return;
}





// =================================================
// Function name: FUN_00005442 at 00005442
// =================================================

void FUN_00005442(void)

{
  int iVar1;
  
  iVar1 = DAT_00005550;
  *(uint *)(DAT_00005550 + 4) = *(uint *)(DAT_00005550 + 4) | 0x80;
  *(undefined4 *)(iVar1 + 0x28) = 0x80;
  FUN_00005158(10);
  *(int *)(iVar1 + 0x24) = iVar1 >> 0x15;
  FUN_00005158(10);
  *(int *)(iVar1 + 0x28) = iVar1 >> 0x15;
  *(undefined4 *)(iVar1 + 0x24) = 0x80;
  *(uint *)(iVar1 + 4) = *(uint *)(iVar1 + 4) & 0xffffff7f;
  FUN_00005158(10);
  FUN_00005158(10);
  return;
}





// =================================================
// Function name: FUN_00005478 at 00005478
// =================================================

void FUN_00005478(void)

{
  int iVar1;
  
  iVar1 = DAT_00005550;
  *(uint *)(DAT_00005550 + 4) = *(uint *)(DAT_00005550 + 4) | 0x80;
  *(undefined4 *)(iVar1 + 0x24) = 0x80;
  FUN_00005158(10);
  *(int *)(iVar1 + 0x24) = iVar1 >> 0x15;
  FUN_00005158(10);
  FUN_00005158(10);
  *(int *)(iVar1 + 0x28) = iVar1 >> 0x15;
  *(undefined4 *)(iVar1 + 0x28) = 0x80;
  FUN_00005158(10);
  return;
}





// =================================================
// Function name: FUN_000054a8 at 000054a8
// =================================================

uint FUN_000054a8(void)

{
  int *piVar1;
  uint unaff_r4;
  byte bVar2;
  
  piVar1 = DAT_00005550;
  DAT_00005550[9] = 0x80;
  piVar1[1] = piVar1[1] & 0xffffff7f;
  bVar2 = 0;
  do {
    piVar1[10] = 0x200;
    FUN_00005158(10);
    piVar1[9] = 0x200;
    FUN_00005158(10);
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    if (*piVar1 << 0x18 < 0) {
      unaff_r4 = unaff_r4 | 1;
    }
    bVar2 = bVar2 + 1;
  } while (bVar2 < 8);
  piVar1[10] = 0x200;
  return unaff_r4;
}





// =================================================
// Function name: FUN_000054e6 at 000054e6
// =================================================

void FUN_000054e6(int param_1,uint param_2)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  
  FUN_000053c2();
  FUN_00005382(0xa0);
  iVar2 = FUN_0000534e();
  if (iVar2 != 0) {
    FUN_00005382(param_1);
    iVar2 = FUN_0000534e();
    if (iVar2 != 0) {
      FUN_000053c2();
      FUN_00005382(0xa1);
      iVar2 = FUN_0000534e();
      if (iVar2 != 0) {
        for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 1 & 0xff) {
          uVar1 = FUN_000054a8();
          *(undefined1 *)(DAT_00005554 + uVar3 + param_1) = uVar1;
          if (uVar3 == param_2 - 1) {
            FUN_00005478();
          }
          else {
            FUN_00005442();
          }
        }
        FUN_0000532c();
        FUN_00005182(10);
      }
    }
  }
  return;
}





// =================================================
// Function name: FUN_0000556c at 0000556c
// =================================================

void FUN_0000556c(void)

{
  *DAT_000055f4 = 0x2000000;
  *DAT_000055f8 = 0x2000000;
  *DAT_000055fc = *DAT_000055fc & 0xffff00ff;
  return;
}





// =================================================
// Function name: FUN_00005586 at 00005586
// =================================================

void FUN_00005586(uint param_1)

{
  int iVar1;
  
  iVar1 = DAT_000055ec;
  *(uint *)(DAT_000055ec + 8) = param_1 | DAT_000055f0;
  *(undefined4 *)(iVar1 + 0xc) = DAT_000055e8;
  return;
}





// =================================================
// Function name: FUN_00005594 at 00005594
// =================================================

void FUN_00005594(uint param_1)

{
  if (param_1 == 0) {
    FUN_00000784();
  }
  else if (param_1 == 3) {
    FUN_000007b6();
  }
  *(uint *)(DAT_000055ec + 4) = param_1 | DAT_000055f0;
  return;
}





// =================================================
// Function name: FUN_000055b6 at 000055b6
// =================================================

void FUN_000055b6(void)

{
  uint *extraout_r3;
  
  FUN_00005594(2);
  *DAT_000055ec = DAT_000055f0;
  FUN_00005586(0x3e);
  FUN_0000556c();
  *extraout_r3 = *extraout_r3 | DAT_000055f0 + 1U;
  return;
}





// =================================================
// Function name: FUN_00005600 at 00005600
// =================================================

void FUN_00005600(uint param_1,uint param_2)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = (param_1 & 3) << 3;
  uVar3 = 0xff << iVar4;
  uVar2 = ((param_2 & 3) << 6) << iVar4;
  if ((int)param_1 < 0) {
    iVar4 = ((param_1 & 0xf) - 8 & 0xfffffffc) + DAT_00005814;
    *(uint *)(iVar4 + 0x1c) = *(uint *)(iVar4 + 0x1c) & ~uVar3 | uVar2;
    return;
  }
  puVar1 = (uint *)((param_1 & 0xfffffffc) + DAT_00005818);
  *puVar1 = *puVar1 & ~uVar3 | uVar2;
  return;
}





// =================================================
// Function name: FUN_0000563c at 0000563c
// =================================================

void FUN_0000563c(void)

{
  int iVar1;
  
  iVar1 = DAT_0000581c;
  *(undefined4 *)(DAT_0000581c + 0x18) = 0xf;
  *(undefined4 *)(iVar1 + 0x10) = 4;
  return;
}





// =================================================
// Function name: FUN_00005648 at 00005648
// =================================================

void FUN_00005648(void)

{
  uint *puVar1;
  
  *DAT_00005820 = *DAT_00005820 | 0x1000;
  puVar1 = DAT_0000581c;
  *DAT_0000581c = (*DAT_0000581c & 0xfffff0ff) + 0x700;
  *puVar1 = *puVar1 | 8;
  *puVar1 = *puVar1 & 0xfffffffd;
  *puVar1 = *puVar1 & 0xfffffffb;
  *puVar1 = *puVar1 & 0xfffc7fff;
  *puVar1 = *puVar1 & 0xffff8fff;
  puVar1[2] = (puVar1[2] & 0xffffff00) + 2;
  puVar1[1] = 0;
  *puVar1 = *puVar1 & 0xfffbffff;
  *puVar1 = *puVar1 | 0xc0;
  FUN_0000563c();
  *DAT_00005824 = 0x40;
  *DAT_00005828 = 0x40;
  FUN_00005600(6,0);
  *puVar1 = *puVar1 | 1;
  return;
}





// =================================================
// Function name: FUN_00005746 at 00005746
// =================================================

void FUN_00005746(void)

{
  uint *puVar1;
  
  puVar1 = DAT_00005820;
  *DAT_00005820 = *DAT_00005820 | 0x1000;
  puVar1[1] = puVar1[1];
  puVar1 = DAT_0000581c;
  *DAT_0000581c = (*DAT_0000581c & 0xfffff0ff) + 0x700;
  *puVar1 = *puVar1 & 0xffffffef;
  *puVar1 = *puVar1 | 8;
  *puVar1 = *puVar1 & 0xfffffffd;
  *puVar1 = *puVar1 & 0xfffffffb;
  *puVar1 = *puVar1 & 0xfffc7fff;
  *puVar1 = *puVar1 & 0xffff8fff;
  puVar1[2] = (puVar1[2] & 0xffffff00) + 2;
  puVar1[1] = 0;
  *puVar1 = *puVar1 & 0xfffbffff;
  *puVar1 = *puVar1 | 0xc0;
  FUN_0000563c();
  *DAT_00005824 = 0x40;
  *DAT_00005828 = 0x40;
  FUN_00005600(6,0);
  *puVar1 = *puVar1 | 1;
  return;
}





// =================================================
// Function name: thunk_FUN_000000c0 at 000058b4
// =================================================

void thunk_FUN_000000c0(void)

{
  (*DAT_000058d0)();
  return;
}





// =================================================
// Function name: FUN_000058c4 at 000058c4
// =================================================

undefined8 FUN_000058c4(void)

{
  return CONCAT44(DAT_000058d8,DAT_000058d4);
}





// =================================================
// Function name: FUN_000058e0 at 000058e0
// =================================================

void FUN_000058e0(uint param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = DAT_00005914;
  iVar2 = DAT_00005910;
  iVar3 = DAT_00005910 + -0x7c;
  *(int *)(DAT_00005910 + 0x60) = DAT_00005910;
  *(int *)(iVar2 + 100) = iVar3;
  iVar2 = 0x37;
  while (0 < iVar2) {
    *(uint *)(iVar3 + (iVar2 + -1) * 4) = (param_1 >> 0x10) + param_1;
    param_1 = DAT_00005918 * param_1 + iVar1;
    iVar2 = iVar2 + -1;
  }
  return;
}





// =================================================
// Function name: FUN_0000590c at 0000590c
// =================================================

void FUN_0000590c(void)

{
  FUN_000058e0(1);
  return;
}





// =================================================
// Function name: FUN_0000591c at 0000591c
// =================================================

/* WARNING: Removing unreachable block (ram,0x00005a60) */
/* WARNING: Removing unreachable block (ram,0x00005a5a) */
/* WARNING: Removing unreachable block (ram,0x00005a6a) */

longlong FUN_0000591c(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  bool bVar12;
  
  iVar6 = 0;
  if (param_2 <= param_1 >> 4) {
    if (param_2 <= param_1 >> 8) {
      uVar5 = param_2 << 6;
      iVar6 = -0x4000000;
      uVar7 = param_1 >> 8;
      if (uVar5 <= uVar7) {
        uVar5 = param_2 << 0xc;
        iVar6 = -0x100000;
        if (uVar5 <= uVar7) {
          uVar5 = param_2 << 0x12;
          iVar6 = -0x4000;
          if (uVar5 <= uVar7) {
            uVar5 = param_2 << 0x18;
            if (uVar5 == 0) {
              return (ulonglong)param_1 << 0x20;
            }
            iVar6 = -0x100;
          }
        }
      }
      while( true ) {
        bVar8 = uVar5 <= param_1 >> 7;
        uVar7 = param_1;
        if (bVar8) {
          uVar7 = param_1 + uVar5 * -0x80;
        }
        bVar9 = uVar5 <= uVar7 >> 6;
        uVar1 = uVar7;
        if (bVar9) {
          uVar1 = uVar7 + uVar5 * -0x40;
        }
        bVar10 = uVar5 <= uVar1 >> 5;
        uVar2 = uVar1;
        if (bVar10) {
          uVar2 = uVar1 + uVar5 * -0x20;
        }
        bVar11 = uVar5 <= uVar2 >> 4;
        uVar3 = uVar2;
        if (bVar11) {
          uVar3 = uVar2 + uVar5 * -0x10;
        }
        bVar12 = uVar5 <= uVar3 >> 3;
        uVar4 = uVar3;
        if (bVar12) {
          uVar4 = uVar3 + uVar5 * -8;
        }
        uVar7 = ((((iVar6 * 2 + (uint)(bVar8 && uVar5 * 0x80 <= param_1)) * 2 +
                  (uint)(bVar9 && uVar5 * 0x40 <= uVar7)) * 2 +
                 (uint)(bVar10 && uVar5 * 0x20 <= uVar1)) * 2 +
                (uint)(bVar11 && uVar5 * 0x10 <= uVar2)) * 2 + (uint)(bVar12 && uVar5 * 8 <= uVar3);
        bVar8 = uVar5 <= uVar4 >> 2;
        param_1 = uVar4;
        if (bVar8) {
          param_1 = uVar4 + uVar5 * -4;
        }
        bVar8 = bVar8 && uVar5 * 4 <= uVar4;
        iVar6 = uVar7 * 2 + (uint)bVar8;
        if (!CARRY4(uVar7,uVar7) && !CARRY4(uVar7 * 2,(uint)bVar8)) break;
        uVar5 = uVar5 >> 6;
      }
      bVar8 = uVar5 <= param_1 >> 1;
      uVar7 = param_1;
      if (bVar8) {
        uVar7 = param_1 + uVar5 * -2;
      }
      uVar1 = uVar7 - uVar5;
      if (uVar5 > uVar7) {
        uVar1 = uVar7;
      }
      return CONCAT44(uVar1,(iVar6 * 2 + (uint)(bVar8 && uVar5 * 2 <= param_1)) * 2 +
                            (uint)(uVar5 <= uVar7));
    }
    bVar8 = param_2 <= param_1 >> 7;
    uVar5 = param_1;
    if (bVar8) {
      uVar5 = param_1 + param_2 * -0x80;
    }
    bVar9 = param_2 * 0x80 <= param_1;
    bVar10 = param_2 <= uVar5 >> 6;
    uVar7 = uVar5;
    if (bVar10) {
      uVar7 = uVar5 + param_2 * -0x40;
    }
    bVar11 = param_2 <= uVar7 >> 5;
    uVar1 = uVar7;
    if (bVar11) {
      uVar1 = uVar7 + param_2 * -0x20;
    }
    bVar12 = param_2 <= uVar1 >> 4;
    param_1 = uVar1;
    if (bVar12) {
      param_1 = uVar1 + param_2 * -0x10;
    }
    iVar6 = (((uint)(bVar8 && bVar9) * 2 + (uint)(bVar10 && param_2 * 0x40 <= uVar5)) * 2 +
            (uint)(bVar11 && param_2 * 0x20 <= uVar7)) * 2 +
            (uint)(bVar12 && param_2 * 0x10 <= uVar1);
  }
  bVar8 = param_2 <= param_1 >> 3;
  uVar5 = param_1;
  if (bVar8) {
    uVar5 = param_1 + param_2 * -8;
  }
  bVar9 = param_2 <= uVar5 >> 2;
  uVar7 = uVar5;
  if (bVar9) {
    uVar7 = uVar5 + param_2 * -4;
  }
  bVar10 = param_2 <= uVar7 >> 1;
  uVar1 = uVar7;
  if (bVar10) {
    uVar1 = uVar7 + param_2 * -2;
  }
  uVar2 = uVar1 - param_2;
  if (param_2 > uVar1) {
    uVar2 = uVar1;
  }
  return CONCAT44(uVar2,(((iVar6 * 2 + (uint)(bVar8 && param_2 * 8 <= param_1)) * 2 +
                         (uint)(bVar9 && param_2 * 4 <= uVar5)) * 2 +
                        (uint)(bVar10 && param_2 * 2 <= uVar7)) * 2 + (uint)(param_2 <= uVar1));
}





// =================================================
// Function name: FUN_00005a7c at 00005a7c
// =================================================

void FUN_00005a7c(void)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 unaff_lr;
  uint *puVar3;
  
  uVar1 = FUN_00005ac8();
  *(undefined4 *)((uVar1 & 0xfffffff8) + 0x5c) = unaff_lr;
  puVar3 = (uint *)((uVar1 & 0xfffffff8) + 0x58);
  *puVar3 = uVar1;
  FUN_000058c4();
  puVar2 = (undefined4 *)*puVar3;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  puVar2[8] = 0;
  puVar2[9] = 0;
  puVar2[10] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0;
  return;
}





// =================================================
// Function name: FUN_00005aba at 00005aba
// =================================================

undefined4 FUN_00005aba(undefined4 param_1)

{
  FUN_0000015a(param_1);
  return DAT_00005acc;
}





// =================================================
// Function name: FUN_00005ac8 at 00005ac8
// =================================================

undefined4 FUN_00005ac8(void)

{
  return DAT_00005acc;
}





// =================================================
// Function name: FUN_00005ad0 at 00005ad0
// =================================================

void FUN_00005ad0(void)

{
  software_bkpt(0xab);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}





// =================================================
// Function name: thunk_EXT_FUN_20000000 at 00005b34
// =================================================

void thunk_EXT_FUN_20000000(undefined4 param_1)

{
                    /* WARNING: Could not recover jumptable at 0x00005b3a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_00005b3c)(param_1);
  return;
}





// =================================================
// Function name: FUN_00005b40 at 00005b40
// =================================================

uint FUN_00005b40(int param_1)

{
  return *(uint *)(DAT_00005b80 + 0x3c) ^
         ((uint)(byte)(*(char *)(param_1 + 0xc) + *(char *)(param_1 + 3)) << 0x18 |
          (*(byte *)(param_1 + 0x3f) & 0x1f) << 0x13 |
          ((uint)*(byte *)(param_1 + 6) - (uint)*(byte *)(param_1 + 0xd) & 0xff) << 8 |
         *(byte *)(param_1 + 0x24) & 0xa5);
}





// =================================================
// Function name: __ARM_common_switch8 at 00005b84
// =================================================

/* WARNING: This is an inlined function */

void __ARM_common_switch8(void)

{
  uint in_r3;
  uint uVar1;
  int unaff_lr;
  
  uVar1 = (uint)*(byte *)(unaff_lr + -1);
  if (in_r3 < *(byte *)(unaff_lr + -1)) {
    uVar1 = in_r3;
  }
                    /* WARNING: Could not recover jumptable at 0x00005b9c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(unaff_lr + (uint)*(byte *)(unaff_lr + uVar1) * 2))();
  return;
}





// =================================================
// Function name: FUN_0000a440 at 0000a440
// =================================================

void FUN_0000a440(void)

{
  if (*DAT_0000a820 != -1) {
    DAT_0000a820[0x18] = *(char *)(DAT_0000a824 + (uint)(byte)DAT_0000a820[0x17]);
    return;
  }
  DAT_0000a820[0x18] = *(char *)(DAT_0000a828 + (uint)(byte)DAT_0000a820[0x17]);
  return;
}





// =================================================
// Function name: FUN_0000a45c at 0000a45c
// =================================================

void FUN_0000a45c(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = DAT_0000a82c;
  *(undefined1 *)(DAT_0000a830 + param_1) = *(undefined1 *)(DAT_0000a82c + param_2 * 3);
  iVar1 = param_2 * 3 + iVar1;
  *(undefined1 *)(DAT_0000a834 + param_1) = *(undefined1 *)(iVar1 + 1);
  *(undefined1 *)(DAT_0000a838 + param_1) = *(undefined1 *)(iVar1 + 2);
  return;
}





// =================================================
// Function name: FUN_0000a47a at 0000a47a
// =================================================

void FUN_0000a47a(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_0000a83c;
  uVar2 = 0;
  do {
    *(undefined1 *)(iVar1 + uVar2) = 0;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0x7e);
  return;
}





// =================================================
// Function name: FUN_0000a48c at 0000a48c
// =================================================

void FUN_0000a48c(void)

{
  int iVar1;
  uint uVar2;
  
  FUN_0000a47a();
  iVar1 = DAT_0000a820;
  *(undefined2 *)(DAT_0000a820 + 0x3c) = 300;
  *(undefined1 *)(iVar1 + 6) = 1;
  *(undefined1 *)(iVar1 + 1) = 0;
  *(undefined1 *)(iVar1 + 10) = 0;
  *(undefined1 *)(iVar1 + 0xb) = 0;
  *(undefined1 *)(iVar1 + 0x11) = 1;
  *(undefined1 *)(iVar1 + 9) = 0;
  iVar1 = DAT_0000a83c;
  uVar2 = 0;
  do {
    FUN_0000a45c(uVar2,uVar2 + 2 & 7);
    *(undefined1 *)(iVar1 + uVar2) = 0;
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 0x7e);
  return;
}





// =================================================
// Function name: FUN_0000a4c6 at 0000a4c6
// =================================================

void FUN_0000a4c6(void)

{
  int iVar1;
  int extraout_r3;
  
  FUN_0000a47a();
  iVar1 = DAT_0000a820;
  *(undefined1 *)(DAT_0000a820 + 7) = 8;
  *(undefined1 *)(iVar1 + 8) = 8;
  FUN_0000a48c();
  *(undefined1 *)(iVar1 + 0x24) = 0;
  *(undefined1 *)(iVar1 + 0x25) = 0x40;
  *(undefined1 *)(iVar1 + 0x26) = 0x80;
  *(undefined1 *)(iVar1 + 0x21) = 4;
  *(undefined1 *)(iVar1 + 0x22) = 4;
  *(undefined1 *)(iVar1 + 0x23) = 4;
  *(undefined1 *)(iVar1 + 0x17) = DAT_00007004;
  *(undefined1 *)(iVar1 + 0x19) = DAT_00007005;
  FUN_0000a440();
  *(undefined1 *)(iVar1 + 6) = 1;
  *(undefined1 *)(extraout_r3 + 0x13) = 0;
  *DAT_0000a840 = 0;
  *DAT_0000a844 = 1;
  *DAT_0000a848 = 0;
  *DAT_0000a84c = 0;
  *DAT_0000a850 = 0;
  return;
}





// =================================================
// Function name: FUN_0000a51c at 0000a51c
// =================================================

void FUN_0000a51c(void)

{
  char *pcVar1;
  undefined2 uVar2;
  
  pcVar1 = DAT_0000a820;
  if (DAT_0000a820[6] != '\0') {
    DAT_0000a820[6] = '\0';
    if (*pcVar1 == -1) {
      pcVar1[0x1a] = *(char *)(DAT_0000a858 + (uint)(byte)pcVar1[0x19]);
    }
    else {
      pcVar1[0x1a] = *(char *)(DAT_0000a854 + (uint)(byte)pcVar1[0x19]);
    }
    uVar2 = FUN_0000591c((uint)(byte)pcVar1[0x1a] * (uint)*(ushort *)(pcVar1 + 0x3c),400);
    *(undefined2 *)(pcVar1 + 0x3e) = uVar2;
    *(undefined2 *)(DAT_0000a820 + 0x40) = uVar2;
  }
  return;
}





// =================================================
// Function name: FUN_0000a55a at 0000a55a
// =================================================

void FUN_0000a55a(void)

{
  char cVar1;
  char cVar2;
  char cVar3;
  byte bVar4;
  ushort uVar5;
  int iVar6;
  int iVar7;
  undefined2 uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  char *pcVar12;
  uint uVar13;
  uint uVar14;
  uint local_1c;
  
  iVar7 = DAT_0000a868;
  iVar11 = DAT_0000a864;
  iVar6 = DAT_0000a860;
  cVar1 = *DAT_0000a85c;
  if (cVar1 == '\0') {
    *(undefined2 *)(DAT_0000a860 + 0x1a) = 0;
    *(undefined2 *)(iVar11 + 0x1a) = 0;
    *(undefined2 *)(iVar7 + 0x1a) = 0;
  }
  uVar9 = *(uint *)(DAT_0000a820 + 0x4c);
  if (cVar1 != '\0') {
    cVar2 = *DAT_0000a870;
    if (*DAT_0000a86c == '\0') {
      if (*DAT_0000a874 == '\0') {
        if (*DAT_0000a878 != '\0') {
          cVar3 = *DAT_0000a87c;
          if (cVar1 == '\x01') {
            if (cVar2 == '\x01') {
              *(undefined2 *)(iVar6 + 0x1a) = 0;
              *(undefined2 *)(iVar11 + 0x1a) = 0;
              if (cVar3 == '\0') {
                uVar8 = 0;
              }
              else {
                uVar8 = 0xff;
              }
              *(undefined2 *)(iVar7 + 0x1a) = uVar8;
            }
            else if (cVar2 == '\x02') {
              if (cVar3 == '\0') {
                uVar8 = 0;
              }
              else {
                uVar8 = 0xff;
              }
              *(undefined2 *)(iVar6 + 0x1a) = uVar8;
              if (cVar3 == '\0') {
                uVar8 = 0;
              }
              else {
                uVar8 = 0xff;
              }
              *(undefined2 *)(iVar11 + 0x1a) = uVar8;
              *(undefined2 *)(iVar7 + 0x1a) = 0;
            }
            else if (cVar2 == '\x04') {
              if (cVar3 == '\0') {
                uVar8 = 0;
              }
              else {
                uVar8 = 0xff;
              }
              *(undefined2 *)(iVar6 + 0x1a) = uVar8;
              if (cVar3 == '\0') {
                uVar8 = 0;
              }
              else {
                uVar8 = 0xff;
              }
              *(undefined2 *)(iVar11 + 0x1a) = uVar8;
              if (cVar3 == '\0') {
                uVar8 = 0;
              }
              else {
                uVar8 = 0xff;
              }
              *(undefined2 *)(iVar7 + 0x1a) = uVar8;
            }
          }
          else if (cVar1 == '\x02') {
            *(undefined2 *)(iVar6 + 0x1a) = 0;
            if (cVar3 == '\0') {
              uVar8 = 0;
            }
            else {
              uVar8 = 0xff;
            }
            *(undefined2 *)(iVar11 + 0x1a) = uVar8;
            *(undefined2 *)(iVar7 + 0x1a) = 0;
          }
        }
      }
      else if (cVar1 == '\x01') {
        if (cVar2 == '\x01') {
          *(undefined2 *)(iVar6 + 0x1a) = 0;
          *(undefined2 *)(iVar11 + 0x1a) = 0;
          *(undefined2 *)(iVar7 + 0x1a) = 0xff;
        }
        else if (cVar2 == '\x02') {
          *(undefined2 *)(iVar6 + 0x1a) = 0xff;
          *(undefined2 *)(iVar11 + 0x1a) = 0xff;
          *(undefined2 *)(iVar7 + 0x1a) = 0;
        }
        else if (cVar2 == '\x04') {
          *(undefined2 *)(iVar6 + 0x1a) = 0xff;
          *(undefined2 *)(iVar11 + 0x1a) = 0xff;
          *(undefined2 *)(iVar7 + 0x1a) = 0xff;
        }
      }
      else if (cVar1 == '\x02') {
        *(undefined2 *)(iVar6 + 0x1a) = 0;
        *(undefined2 *)(iVar11 + 0x1a) = 0xff;
        *(undefined2 *)(iVar7 + 0x1a) = 0;
      }
    }
    else if (cVar1 == '\x01') {
      if (cVar2 == '\x01') {
        *(undefined2 *)(iVar6 + 0x1a) = 0;
        *(undefined2 *)(iVar11 + 0x1a) = 0;
        *(ushort *)(iVar7 + 0x1a) = (ushort)(byte)((int)(uVar9 << 0x1b) >> 0x1f);
      }
      else if (cVar2 == '\x02') {
        uVar5 = (ushort)(byte)((int)(uVar9 << 0x1b) >> 0x1f);
        *(ushort *)(iVar6 + 0x1a) = uVar5;
        *(ushort *)(iVar11 + 0x1a) = uVar5;
        *(undefined2 *)(iVar7 + 0x1a) = 0;
      }
      else if (cVar2 == '\x04') {
        bVar4 = (byte)((int)(uVar9 << 0x1b) >> 0x1f);
        *(ushort *)(iVar6 + 0x1a) = (ushort)bVar4;
        *(ushort *)(iVar11 + 0x1a) = (ushort)bVar4;
        *(ushort *)(iVar7 + 0x1a) = (ushort)bVar4;
      }
    }
    else if (cVar1 == '\x02') {
      *(undefined2 *)(iVar6 + 0x1a) = 0;
      *(ushort *)(iVar11 + 0x1a) = (ushort)(byte)((int)(uVar9 << 0x1b) >> 0x1f);
      *(undefined2 *)(iVar7 + 0x1a) = 0;
    }
  }
  *(undefined2 *)(iVar6 + 0xda) = 0;
  *(undefined2 *)(iVar11 + 0xda) = 0;
  *(undefined2 *)(iVar7 + 0xda) = 0;
  if ((*DAT_0000a880 != '\0') && ((int)(uVar9 << 0x18) < 0)) {
    *(undefined2 *)(iVar6 + 0xda) = 0xff;
  }
  if ((*DAT_0000a884 == '\0') || (*DAT_0000a888 != '\0')) {
    if ((*DAT_0000a884 != '\0') && (*DAT_0000a888 != '\0')) {
      *(undefined2 *)(iVar11 + 0xda) = 0xff;
    }
  }
  else {
    *(undefined2 *)(iVar6 + 0xda) = 0xff;
  }
  if ((uVar9 & 1) == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = 0xff;
  }
  *(undefined2 *)(iVar6 + 0xf4) = uVar8;
  cVar2 = *DAT_0000a88c;
  if (cVar2 == '\0') {
    uVar8 = 0;
  }
  else {
    uVar8 = 0xff;
  }
  *(undefined2 *)(DAT_0000a864 + 0xf4) = uVar8;
  *(ushort *)(DAT_0000a868 + 0xf4) = (ushort)(byte)((int)(uVar9 << 0x1e) >> 0x1f);
  if (cVar2 == '\0') {
    uVar8 = 0xff;
  }
  else {
    uVar8 = 0;
  }
  *(undefined2 *)(DAT_0000a860 + 0xa0) = uVar8;
  iVar6 = DAT_0000a820;
  local_1c = 0;
  cVar2 = *DAT_0000a890;
  pcVar12 = (char *)(DAT_0000a820 + 0x20);
  bVar4 = *DAT_0000a894;
  for (; local_1c < *DAT_0000acc4; local_1c = local_1c + 1 & 0xff) {
    uVar10 = (uint)*(byte *)(DAT_0000a898 + local_1c);
    if ((uVar10 == 0x6a) && ((int)(uVar9 << 0x1c) < 0)) {
      *(undefined2 *)(DAT_0000a860 + 0xd4) = 0xff;
      *(undefined2 *)(DAT_0000a864 + 0xd4) = 0xff;
      *(undefined2 *)(DAT_0000a868 + 0xd4) = 0xff;
    }
    else if ((uVar10 == 0x16) && (((cVar2 != '\0' && (*pcVar12 != '\0')) && (cVar1 != '\0')))) {
      if (bVar4 != 0) {
        *(undefined2 *)(DAT_0000a860 + 0x2c) = 0xff;
        *(undefined2 *)(DAT_0000a864 + 0x2c) = 0xff;
        *(undefined2 *)(DAT_0000a868 + 0x2c) = 0xff;
      }
    }
    else if ((((uVar10 == 0x17) && (cVar2 != '\0')) && (*pcVar12 != '\0')) && (cVar1 != '\0')) {
      if (1 < bVar4) {
        *(undefined2 *)(DAT_0000a860 + 0x2e) = 0xff;
        *(undefined2 *)(DAT_0000a864 + 0x2e) = 0xff;
        *(undefined2 *)(DAT_0000a868 + 0x2e) = 0xff;
      }
    }
    else if (((uVar10 == 0x18) && (cVar2 != '\0')) && ((*pcVar12 != '\0' && (cVar1 != '\0')))) {
      if (2 < bVar4) {
        *(undefined2 *)(DAT_0000a860 + 0x30) = 0xff;
        *(undefined2 *)(DAT_0000a864 + 0x30) = 0xff;
        *(undefined2 *)(DAT_0000a868 + 0x30) = 0xff;
      }
    }
    else if ((((uVar10 == 0x19) && (cVar2 != '\0')) && (*pcVar12 != '\0')) && (cVar1 != '\0')) {
      if (3 < bVar4) {
        *(undefined2 *)(DAT_0000a860 + 0x32) = 0xff;
        *(undefined2 *)(DAT_0000a864 + 0x32) = 0xff;
        *(undefined2 *)(DAT_0000a868 + 0x32) = 0xff;
      }
    }
    else if (((uVar10 == 0x1a) && (cVar2 != '\0')) && ((*pcVar12 != '\0' && (cVar1 != '\0')))) {
      if (4 < bVar4) {
        *(undefined2 *)(DAT_0000a860 + 0x34) = 0xff;
        *(undefined2 *)(DAT_0000a864 + 0x34) = 0xff;
        *(undefined2 *)(DAT_0000a868 + 0x34) = 0xff;
      }
    }
    else if (((uVar10 == 0x1b) && (cVar2 != '\0')) && ((*pcVar12 != '\0' && (cVar1 != '\0')))) {
      if (5 < bVar4) {
        *(undefined2 *)(DAT_0000acb0 + 0x36) = 0xff;
        *(undefined2 *)(DAT_0000acb4 + 0x36) = 0xff;
        *(undefined2 *)(DAT_0000acb8 + 0x36) = 0xff;
      }
    }
    else if ((((uVar10 == 0x1c) && (cVar2 != '\0')) && (*pcVar12 != '\0')) && (cVar1 != '\0')) {
      if (6 < bVar4) {
        *(undefined2 *)(DAT_0000acb0 + 0x38) = 0xff;
        *(undefined2 *)(DAT_0000acb4 + 0x38) = 0xff;
        *(undefined2 *)(DAT_0000acb8 + 0x38) = 0xff;
      }
    }
    else if (((uVar10 == 0x1d) && (cVar2 != '\0')) && ((*pcVar12 != '\0' && (cVar1 != '\0')))) {
      if (7 < bVar4) {
        *(undefined2 *)(DAT_0000acb0 + 0x3a) = 0xff;
        *(undefined2 *)(DAT_0000acb4 + 0x3a) = 0xff;
        *(undefined2 *)(DAT_0000acb8 + 0x3a) = 0xff;
      }
    }
    else if ((((uVar10 == 0x1e) && (cVar2 != '\0')) && (*pcVar12 != '\0')) && (cVar1 != '\0')) {
      if (8 < bVar4) {
        *(undefined2 *)(DAT_0000acb0 + 0x3c) = 0xff;
        *(undefined2 *)(DAT_0000acb4 + 0x3c) = 0xff;
        *(undefined2 *)(DAT_0000acb8 + 0x3c) = 0xff;
      }
    }
    else if ((((uVar10 == 0x1f) && (cVar2 != '\0')) && (*pcVar12 != '\0')) && (cVar1 != '\0')) {
      if (bVar4 == 10) {
        *(undefined2 *)(DAT_0000acb0 + 0x3e) = 0xff;
        *(undefined2 *)(DAT_0000acb4 + 0x3e) = 0xff;
        *(undefined2 *)(DAT_0000acb8 + 0x3e) = 0xff;
      }
    }
    else if (*DAT_0000acbc == '\0') {
      uVar13 = (uint)*(byte *)(DAT_0000acc0 + uVar10);
      if ((uVar13 == 0) || (*(char *)(iVar6 + 0x33) != '\0')) {
        iVar11 = uVar10 * 2;
        *(undefined2 *)(DAT_0000acb0 + iVar11) = 0;
        *(undefined2 *)(DAT_0000acb4 + iVar11) = 0;
        *(undefined2 *)(DAT_0000acb8 + iVar11) = 0;
      }
      else {
        uVar14 = (uint)*(byte *)(DAT_0000accc + 0x18);
        iVar11 = uVar10 * 2;
        *(short *)(DAT_0000acb0 + iVar11) =
             (short)(uVar14 * uVar13 * *(byte *)(DAT_0000acc8 + uVar10) >> 0x10);
        *(short *)(DAT_0000acb4 + iVar11) =
             (short)(uVar14 * uVar13 * *(byte *)(DAT_0000acd0 + uVar10) >> 0x10);
        *(short *)(DAT_0000acb8 + iVar11) =
             (short)(uVar14 * uVar13 * *(byte *)(DAT_0000acd4 + uVar10) >> 0x10);
      }
    }
  }
  return;
}





// =================================================
// Function name: FUN_0000a9d6 at 0000a9d6
// =================================================

void FUN_0000a9d6(void)

{
  *(undefined4 *)(DAT_0000accc + 0x4c) = 0;
  return;
}





// =================================================
// Function name: FUN_0000a9de at 0000a9de
// =================================================

void FUN_0000a9de(void)

{
  *(undefined4 *)(DAT_0000accc + 0x4c) = 0xf;
  return;
}





// =================================================
// Function name: FUN_0000a9e6 at 0000a9e6
// =================================================

void FUN_0000a9e6(void)

{
  char *pcVar1;
  char *pcVar2;
  byte *pbVar3;
  byte bVar4;
  uint uVar5;
  char cVar6;
  int extraout_r2;
  int extraout_r2_00;
  int iVar7;
  undefined1 uVar8;
  undefined1 extraout_r3;
  undefined1 extraout_r3_00;
  undefined1 extraout_r3_01;
  undefined1 extraout_r3_02;
  undefined1 extraout_r3_03;
  undefined1 uVar9;
  
  iVar7 = DAT_0000accc;
  if ((*DAT_0000acd8 != '\0') && (*(short *)(DAT_0000accc + 0x3a) == 0)) {
    *(undefined2 *)(DAT_0000accc + 0x3a) = 0x78;
    bVar4 = *(char *)(iVar7 + 0x15) + 1;
    *(byte *)(iVar7 + 0x15) = bVar4;
    if ((bVar4 & 1) == 0) {
      *(uint *)(iVar7 + 0x4c) = *(uint *)(iVar7 + 0x4c) & 0xffffff7f;
    }
    else {
      *(uint *)(iVar7 + 0x4c) = *(uint *)(iVar7 + 0x4c) | 0x80;
    }
  }
  pcVar1 = DAT_0000acec;
  uVar9 = 0;
  uVar8 = 0;
  if (*(char *)(iVar7 + 0x13) == '\0') {
    if (*(char *)(iVar7 + 0x12) == '\0') {
      uVar9 = uVar8;
      if (*DAT_0000acdc == '\0') {
        if (*DAT_0000ace0 == '\0') {
          if (*DAT_0000acec == '\0') {
            uVar5 = *(uint *)(iVar7 + 0x4c) & 0xfffffff0;
            *(uint *)(iVar7 + 0x4c) = uVar5;
            pbVar3 = DAT_0000acfc;
            if ((*DAT_0000acfc & 1) == 0) {
              *(uint *)(iVar7 + 0x4c) = uVar5;
            }
            else {
              *(uint *)(iVar7 + 0x4c) = uVar5 | 1;
            }
            if ((int)((uint)*pbVar3 * 0x40000000) < 0) {
              *(uint *)(iVar7 + 0x4c) = *(uint *)(iVar7 + 0x4c) | 2;
            }
            else {
              *(uint *)(iVar7 + 0x4c) = *(uint *)(iVar7 + 0x4c) & 0xfffffffd;
            }
            if ((int)((uint)*pbVar3 * 0x20000000) < 0) {
              *(uint *)(iVar7 + 0x4c) = *(uint *)(iVar7 + 0x4c) | 4;
            }
            else {
              *(uint *)(iVar7 + 0x4c) = *(uint *)(iVar7 + 0x4c) & 0xfffffffb;
            }
            if (*DAT_0000ad00 == '\x01') {
              *(uint *)(iVar7 + 0x4c) = *(uint *)(iVar7 + 0x4c) | 8;
            }
            else {
              *(uint *)(iVar7 + 0x4c) = *(uint *)(iVar7 + 0x4c) & 0xfffffff7;
            }
          }
          else if (*DAT_0000acf0 == 0) {
            *DAT_0000acf0 = 0x78;
            cVar6 = *DAT_0000acf4;
            *DAT_0000acf4 = cVar6 + -1;
            pcVar2 = DAT_0000acf8;
            if (*DAT_0000acf8 == '\0') {
              *DAT_0000acf8 = '\x01';
            }
            else {
              *DAT_0000acf8 = '\0';
            }
            if ((char)(cVar6 + -1) == '\0') {
              *pcVar1 = '\0';
              *pcVar2 = '\0';
            }
          }
        }
        else if (*DAT_0000ace4 == 0) {
          *DAT_0000ace4 = 0x78;
          if (*DAT_0000ace8 == '\0') {
            *DAT_0000ace8 = '\x01';
          }
          else {
            *DAT_0000ace8 = '\0';
          }
        }
      }
      else if (*(short *)(iVar7 + 0x38) == 0) {
        *(undefined2 *)(iVar7 + 0x38) = 0x3c;
        bVar4 = *(char *)(iVar7 + 0x14) + 1;
        *(byte *)(iVar7 + 0x14) = bVar4;
        if ((bVar4 & 1) == 0) {
          *(uint *)(iVar7 + 0x4c) = *(uint *)(iVar7 + 0x4c) & 0xffffffef;
        }
        else {
          *(uint *)(iVar7 + 0x4c) = *(uint *)(iVar7 + 0x4c) | 0x10;
        }
      }
    }
    else if (*(short *)(iVar7 + 0x38) == 0) {
      *(undefined2 *)(iVar7 + 0x38) = 0x78;
      bVar4 = *(char *)(iVar7 + 0x16) - 1;
      *(byte *)(iVar7 + 0x16) = bVar4;
      if ((bVar4 & 1) == 0) {
        FUN_0000a9d6();
        iVar7 = extraout_r2_00;
        uVar9 = extraout_r3_02;
      }
      else {
        FUN_0000a9de();
        iVar7 = extraout_r2;
        uVar9 = extraout_r3_01;
      }
      if ((*(char *)(iVar7 + 0x12) != '\0') && (*(char *)(iVar7 + 0x16) == '\0')) {
        *(undefined1 *)(iVar7 + 0x12) = uVar9;
        FUN_0000a9d6();
        uVar9 = extraout_r3_03;
      }
    }
  }
  else if (*(short *)(iVar7 + 0x38) == 0) {
    *(undefined2 *)(iVar7 + 0x38) = 0x78;
    bVar4 = *(char *)(iVar7 + 0x14) + 1;
    *(byte *)(iVar7 + 0x14) = bVar4;
    if ((bVar4 & 1) == 0) {
      FUN_0000a9de();
      uVar9 = extraout_r3_00;
    }
    else {
      FUN_0000a9d6();
      uVar9 = extraout_r3;
    }
  }
  iVar7 = DAT_0000accc;
  if ((*DAT_0000ad04 != '\0') && (*(short *)(DAT_0000accc + 0x42) == 0)) {
    *(undefined2 *)(DAT_0000accc + 0x42) = 0x78;
    if (*(char *)(iVar7 + 0x2c) == '\0') {
      *(undefined1 *)(iVar7 + 0x2c) = 1;
    }
    else {
      *(undefined1 *)(iVar7 + 0x2c) = uVar9;
    }
  }
  if ((*(char *)(iVar7 + 0x2e) != '\0') && (*(short *)(iVar7 + 0x46) == 0)) {
    *(short *)(iVar7 + 0x46) = *(short *)(iVar7 + 0x48) << 1;
    cVar6 = *(char *)(iVar7 + 0x2d) + -1;
    *(char *)(iVar7 + 0x2d) = cVar6;
    if (*(char *)(iVar7 + 0x2f) == '\0') {
      *(undefined1 *)(iVar7 + 0x2f) = 1;
    }
    else {
      *(undefined1 *)(iVar7 + 0x2f) = uVar9;
    }
    if (cVar6 == '\0') {
      *(undefined1 *)(iVar7 + 0x2e) = uVar9;
      *(undefined1 *)(iVar7 + 0x2f) = uVar9;
    }
  }
  return;
}





// =================================================
// Function name: FUN_0000abb6 at 0000abb6
// =================================================

void FUN_0000abb6(void)

{
  char cVar1;
  undefined1 *puVar2;
  byte bVar3;
  
  puVar2 = DAT_0000accc;
  cVar1 = DAT_0000accc[10];
  if (cVar1 == '\0') {
    *DAT_0000accc = 3;
    bVar3 = 0;
    do {
      FUN_0000a45c(bVar3,*puVar2);
      bVar3 = bVar3 + 1;
    } while (bVar3 < 0x7e);
    puVar2[10] = 1;
    return;
  }
  if (cVar1 != '\x01') {
    if (cVar1 != '\x02') {
      if (cVar1 == '\x03') {
        *DAT_0000accc = 7;
        bVar3 = 0;
        do {
          FUN_0000a45c(bVar3,*puVar2);
          bVar3 = bVar3 + 1;
        } while (bVar3 < 0x7e);
        puVar2[10] = 0;
      }
      return;
    }
    *DAT_0000accc = 0;
    bVar3 = 0;
    do {
      FUN_0000a45c(bVar3,*puVar2);
      bVar3 = bVar3 + 1;
    } while (bVar3 < 0x7e);
    puVar2[10] = 3;
    return;
  }
  *DAT_0000accc = 5;
  bVar3 = 0;
  do {
    FUN_0000a45c(bVar3,*puVar2);
    bVar3 = bVar3 + 1;
  } while (bVar3 < 0x7e);
  puVar2[10] = 2;
  return;
}





// =================================================
// Function name: FUN_0000ac3a at 0000ac3a
// =================================================

void FUN_0000ac3a(void)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  iVar4 = DAT_0000accc;
  iVar3 = DAT_0000acc0;
  bVar1 = *(byte *)(DAT_0000accc + 10);
  if ((bVar1 & 1) == 0) {
    uVar5 = 0;
    do {
      *(undefined1 *)(iVar3 + uVar5) = 0xff;
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 0x7e);
  }
  else {
    uVar5 = 0;
    do {
      *(undefined1 *)(iVar3 + uVar5) = 0;
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 0x7e);
  }
  cVar2 = bVar1 + 1;
  *(char *)(iVar4 + 10) = cVar2;
  if ('\x05' < cVar2) {
    FUN_0000a47a();
    FUN_0000356c();
    FUN_0000a4c6();
  }
  return;
}





// =================================================
// Function name: FUN_0000b01e at 0000b01e
// =================================================

void FUN_0000b01e(int param_1)

{
  char cVar1;
  int iVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  iVar2 = DAT_0000b0fc;
  cVar1 = *(char *)(DAT_0000b0fc + 0x36);
  bVar3 = cVar1 + 1;
  *(byte *)(DAT_0000b0fc + 0x36) = bVar3;
  if (100 < bVar3) {
    *(char *)(iVar2 + 0x36) = cVar1 + -99;
  }
  FUN_000058e0(*(uint *)(DAT_0000b128 + 0x18) & 0xff);
  iVar4 = FUN_00000178();
  iVar5 = DAT_0000b130;
  uVar6 = iVar4 + (uint)*(byte *)(iVar2 + 0x36) & 0x7f;
  if (*DAT_0000b12c < uVar6) {
    uVar6 = uVar6 - *DAT_0000b12c & 0xff;
  }
  *(undefined1 *)(DAT_0000b110 + param_1) = *(undefined1 *)(DAT_0000b130 + uVar6 * 3);
  iVar5 = uVar6 * 3 + iVar5;
  *(undefined1 *)(DAT_0000b114 + param_1) = *(undefined1 *)(iVar5 + 1);
  *(undefined1 *)(DAT_0000b118 + param_1) = *(undefined1 *)(iVar5 + 2);
  return;
}





// =================================================
// Function name: FUN_0000b076 at 0000b076
// =================================================

void FUN_0000b076(void)

{
  char cVar1;
  byte bVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  pcVar3 = DAT_0000b0fc;
  DAT_0000b0fc[9] = DAT_0000b0fc[9] + '\x01';
  uVar5 = 0;
  do {
    if (pcVar3[0x1b] == '\0') {
      iVar4 = DAT_0000b104 + 0xc0;
      bVar2 = *(byte *)(iVar4 + uVar5) >> 1;
      *(byte *)(iVar4 + uVar5) = bVar2;
      if (bVar2 == 0) {
        *(undefined1 *)(iVar4 + uVar5) = 0x20;
      }
    }
    else {
      iVar4 = DAT_0000b104 + 0xc0;
      bVar2 = *(byte *)(iVar4 + uVar5);
      *(char *)(iVar4 + uVar5) = (char)((bVar2 & 0x7f) << 1);
      if ((bVar2 & 0x7f) >> 6 != 0) {
        *(undefined1 *)(iVar4 + uVar5) = 1;
      }
    }
    uVar7 = (uint)*(byte *)(DAT_0000b104 + 0xc0 + uVar5);
    uVar6 = 0;
    do {
      if ((uVar7 & 1) != 0) {
        *(undefined1 *)(DAT_0000b124 + (uint)(byte)PTR_DAT_0000b108[uVar6 + uVar5 * 8]) = 0xff;
        cVar1 = *pcVar3;
        if (cVar1 == '\b') {
          FUN_0000b01e();
        }
        else if ((cVar1 == -1) && (*(char *)(DAT_0000b134 + 4) == '\x01')) {
          FUN_0000b01e();
        }
      }
      uVar7 = uVar7 >> 1;
      uVar6 = uVar6 + 1 & 0xff;
    } while (uVar6 < 6);
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 0x13);
  return;
}





// =================================================
// Function name: FUN_0000b9ee at 0000b9ee
// =================================================

void FUN_0000b9ee(void)

{
  char cVar1;
  int iVar2;
  byte *pbVar3;
  undefined *puVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  puVar4 = PTR_LAB_0000bdc0;
  pbVar3 = DAT_0000bdb8;
  iVar2 = DAT_0000bdb0;
  if (*DAT_0000bdb8 != 0xff) {
    uVar7 = 0;
    do {
      cVar1 = *(char *)(DAT_0000bdbc + uVar7);
      if (cVar1 == -1) {
        *(undefined1 *)(iVar2 + uVar7) = 0;
      }
      else {
        *(undefined1 *)(iVar2 + uVar7) = 0xff;
        if (*pbVar3 < 8) {
          FUN_0000a45c(uVar7);
        }
        else {
          FUN_0000a45c(uVar7,cVar1);
        }
      }
      uVar7 = uVar7 + 1 & 0xff;
    } while (uVar7 < 0x7e);
    return;
  }
  uVar7 = 0;
  do {
    uVar5 = *(uint *)(PTR_DAT_0000bdc4 + uVar7 * 4);
    if ((uVar5 & 0xff) == 0x80) {
      uVar6 = (uint)(byte)puVar4[uVar7];
      *(char *)(DAT_0000bdc8 + uVar6) = (char)(uVar5 >> 8);
      *(char *)(DAT_0000bdcc + uVar6) = (char)(uVar5 >> 0x10);
      *(char *)(DAT_0000bdd0 + uVar6) = (char)(uVar5 >> 0x18);
      *(undefined1 *)(iVar2 + uVar6) = 0xff;
    }
    else {
      *(undefined1 *)(iVar2 + (uint)(byte)puVar4[uVar7]) = 0;
    }
    uVar7 = uVar7 + 1 & 0xff;
  } while (uVar7 < 0x90);
  return;
}





// =================================================
// Function name: FUN_0000bea0 at 0000bea0
// =================================================

void FUN_0000bea0(void)

{
  int iVar1;
  undefined *puVar2;
  undefined *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  
  FUN_0000a47a();
  iVar1 = DAT_0000c21c;
  *(undefined2 *)(DAT_0000c21c + 0x3c) = 0x50;
  *(undefined1 *)(iVar1 + 6) = 1;
  *(undefined1 *)(iVar1 + 9) = 0;
  *(undefined1 *)(iVar1 + 1) = 0x1a;
  *(undefined1 *)(iVar1 + 0x11) = 0;
  *(undefined1 *)(iVar1 + 0x1d) = 0x40;
  *(undefined1 *)(iVar1 + 0x1e) = 0x80;
  *(undefined1 *)(iVar1 + 0x1f) = 0;
  uVar4 = 0;
  do {
    iVar1 = DAT_0000c22c;
    puVar2 = PTR_DAT_0000c228;
    uVar9 = (uint)(byte)PTR_DAT_0000c224[uVar4];
    uVar5 = uVar9 + 0x40;
    if ((byte)*PTR_DAT_0000c228 <= uVar5) {
      uVar5 = uVar5 - (byte)*PTR_DAT_0000c228 & 0xffff;
    }
    *(char *)(DAT_0000c22c + uVar4) = (char)uVar5;
    *(char *)(iVar1 + 0x87 + uVar4) = (char)uVar5;
    iVar1 = DAT_0000c22c;
    uVar6 = uVar9 + 0x80;
    if ((byte)*puVar2 <= uVar6) {
      uVar6 = uVar6 - (byte)*puVar2 & 0xffff;
    }
    *(char *)(DAT_0000c22c + 0x2d + uVar4) = (char)uVar6;
    *(char *)(iVar1 + 0x9a + uVar4) = (char)uVar6;
    iVar1 = DAT_0000c22c;
    if ((byte)*puVar2 <= uVar9) {
      uVar9 = uVar9 - (byte)*puVar2 & 0xffff;
    }
    *(char *)(DAT_0000c22c + 0x5a + uVar4) = (char)uVar9;
    *(char *)(iVar1 + 0xad + uVar4) = (char)uVar9;
    puVar2 = PTR_DAT_0000c230;
    uVar7 = 0;
    do {
      puVar3 = PTR_DAT_0000c234;
      uVar8 = (uint)(byte)puVar2[uVar7 + uVar4 * 8];
      *(undefined *)(DAT_0000c238 + uVar8) = PTR_DAT_0000c234[uVar5 & 0xff];
      *(undefined *)(DAT_0000c20c + uVar8) = puVar3[uVar6 & 0xff];
      *(undefined *)(DAT_0000c210 + uVar8) = puVar3[uVar9 & 0xff];
      iVar1 = DAT_0000c214;
      uVar7 = uVar7 + 1 & 0xff;
    } while (uVar7 < 6);
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 0x13);
  uVar4 = 0;
  do {
    *(undefined1 *)(iVar1 + uVar4) = 0xff;
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 0x7e);
  return;
}





// =================================================
// Function name: FUN_0000bf6c at 0000bf6c
// =================================================

void FUN_0000bf6c(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  int iVar5;
  uint uVar6;
  byte bVar7;
  
  pbVar4 = DAT_0000c21c;
  if (DAT_0000c21c[1] != 0x17) {
    FUN_0000a47a();
    pbVar4[0x3c] = 0x5e;
    pbVar4[0x3d] = 1;
    pbVar4[6] = 1;
    pbVar4[1] = 0x17;
    pbVar4[10] = 0;
    pbVar4[9] = 0;
    pbVar4[0xb] = 0;
    pbVar4[0x11] = 1;
  }
  iVar5 = DAT_0000c238;
  iVar3 = DAT_0000c210;
  iVar2 = DAT_0000c20c;
  iVar1 = DAT_0000c204;
  bVar7 = *pbVar4;
  if (bVar7 < 8) {
    bVar7 = 0;
    do {
      FUN_0000a45c(bVar7,*pbVar4);
      bVar7 = bVar7 + 1;
    } while (bVar7 < 0x7e);
  }
  else {
    if ((bVar7 == 0xff) && (*(char *)(DAT_0000c204 + 4) == '\0')) {
      uVar6 = 0;
      do {
        *(undefined1 *)(iVar5 + uVar6) = *(undefined1 *)(iVar1 + 1);
        *(undefined1 *)(iVar2 + uVar6) = *(undefined1 *)(iVar1 + 2);
        *(undefined1 *)(iVar3 + uVar6) = *(undefined1 *)(iVar1 + 3);
        uVar6 = uVar6 + 1 & 0xff;
      } while (uVar6 < 0x7e);
      return;
    }
    if (bVar7 == 8) {
      FUN_0000bea0();
      return;
    }
    if ((bVar7 == 0xff) && (*(char *)(DAT_0000c204 + 4) == '\x01')) {
      FUN_0000bea0();
      return;
    }
  }
  return;
}





// =================================================
// Function name: FUN_0000bff0 at 0000bff0
// =================================================

void FUN_0000bff0(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined1 *in_r3;
  undefined1 *extraout_r3;
  undefined *puVar8;
  
  pcVar3 = DAT_0000c21c;
  if (DAT_0000c21c[1] != '\x12') {
    DAT_0000c21c[1] = '\x12';
    pcVar3[5] = '\x01';
    pcVar3[0x13] = '\0';
    FUN_0000a47a();
    pcVar3[0x11] = '\0';
    in_r3 = extraout_r3;
  }
  puVar8 = PTR_LAB_0000c254;
  iVar4 = DAT_0000c250;
  iVar2 = DAT_0000c214;
  if (*pcVar3 == -1) {
    uVar5 = 0;
    do {
      uVar6 = *(uint *)(PTR_DAT_0000c258 + uVar5 * 4);
      if ((uVar6 & 0xff) == uVar5) {
        uVar7 = (uint)(byte)puVar8[uVar5];
        *(char *)(DAT_0000c238 + uVar7) = (char)(uVar6 >> 8);
        *(char *)(DAT_0000c20c + uVar7) = (char)(uVar6 >> 0x10);
        *(char *)(DAT_0000c210 + uVar7) = (char)(uVar6 >> 0x18);
        *(undefined1 *)(iVar2 + uVar7) = 0xff;
      }
      else {
        *(undefined1 *)(iVar2 + (uint)(byte)puVar8[uVar5]) = 0;
      }
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 0x90);
  }
  else {
    cVar1 = pcVar3[0x1c];
    if (cVar1 == '\x01') {
      puVar8 = &DAT_00008200;
    }
    else {
      puVar8 = PTR_DAT_0000c23c;
      if (cVar1 != '\x02') {
        if (cVar1 == '\x03') {
          puVar8 = &DAT_00008300;
        }
        else {
          puVar8 = PTR_DAT_0000c240;
          if (cVar1 != '\x04') {
            if (cVar1 == '\x05') {
              puVar8 = &DAT_00008400;
            }
            else {
              puVar8 = PTR_DAT_0000c244;
              if (cVar1 != '\x06') {
                if (cVar1 == '\a') {
                  puVar8 = &DAT_00008500;
                }
                else {
                  puVar8 = PTR_DAT_0000c248;
                  if (cVar1 != '\b') {
                    if (cVar1 == '\t') {
                      puVar8 = &DAT_00008100;
                    }
                    else {
                      puVar8 = PTR_DAT_0000c24c;
                      if (cVar1 != '\0') {
                        puVar8 = in_r3;
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    uVar5 = 0;
    do {
      *(undefined *)(iVar4 + uVar5) = puVar8[uVar5];
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 0x7e);
  }
  pcVar3[5] = '\x01';
  return;
}





// =================================================
// Function name: FUN_0000c0c2 at 0000c0c2
// =================================================

void FUN_0000c0c2(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  int iVar5;
  byte bVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  
  pbVar4 = DAT_0000c21c;
  if (DAT_0000c21c[1] != 0x18) {
    FUN_0000a47a();
    pbVar4[0x3c] = 0x58;
    pbVar4[0x3d] = 2;
    pbVar4[6] = 1;
    pbVar4[9] = 0;
    pbVar4[1] = 0x18;
    pbVar4[0x11] = 1;
    pbVar4[0x1b] = 0;
  }
  iVar5 = DAT_0000c238;
  iVar3 = DAT_0000c210;
  iVar2 = DAT_0000c20c;
  iVar1 = DAT_0000c204;
  if (*pbVar4 < 8) {
    bVar6 = 0;
    do {
      FUN_0000a45c(bVar6,*pbVar4);
      bVar6 = bVar6 + 1;
    } while (bVar6 < 0x7e);
  }
  else if ((*pbVar4 == 0xff) && (*(char *)(DAT_0000c204 + 4) == '\0')) {
    uVar7 = 0;
    do {
      *(undefined1 *)(iVar5 + uVar7) = *(undefined1 *)(iVar1 + 1);
      *(undefined1 *)(iVar2 + uVar7) = *(undefined1 *)(iVar1 + 2);
      *(undefined1 *)(iVar3 + uVar7) = *(undefined1 *)(iVar1 + 3);
      uVar7 = uVar7 + 1 & 0xff;
    } while (uVar7 < 0x7e);
  }
  uVar7 = 0;
  do {
    uVar9 = (uint)(byte)PTR_DAT_0000c25c[uVar7];
    *(undefined *)(DAT_0000c250 + -0x5f + uVar7) = PTR_DAT_0000c25c[uVar7];
    uVar8 = 0;
    do {
      if ((uVar9 & 1) != 0) {
        *(undefined1 *)(DAT_0000c214 + (uint)(byte)PTR_DAT_0000c230[uVar8 + uVar7 * 8]) = 0xff;
        if (*pbVar4 == 8) {
          FUN_0000b01e();
        }
        else if ((*pbVar4 == 0xff) && (*(char *)(DAT_0000c204 + 4) == '\x01')) {
          FUN_0000b01e();
        }
      }
      uVar9 = uVar9 >> 1;
      uVar8 = uVar8 + 1 & 0xff;
    } while (uVar8 < 6);
    uVar7 = uVar7 + 1 & 0xff;
  } while (uVar7 < 0x13);
  return;
}





// =================================================
// Function name: FUN_0000c178 at 0000c178
// =================================================

void FUN_0000c178(void)

{
  int extraout_r3;
  
  if (*(char *)(DAT_0000c21c + 1) != '\x11') {
    FUN_0000a47a();
    *(undefined2 *)(extraout_r3 + 0x3c) = 200;
    *(undefined1 *)(extraout_r3 + 6) = 1;
    *(undefined1 *)(extraout_r3 + 1) = 0x11;
    *(undefined1 *)(extraout_r3 + 10) = 0;
    *(undefined1 *)(extraout_r3 + 9) = 0;
    *(undefined1 *)(extraout_r3 + 0xb) = 0;
    *(undefined1 *)(extraout_r3 + 0x11) = 1;
    *(undefined1 *)(extraout_r3 + 0x1b) = 0;
  }
  return;
}





// =================================================
// Function name: FUN_0000c1a0 at 0000c1a0
// =================================================

void FUN_0000c1a0(void)

{
  byte *pbVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  byte bVar9;
  int iVar10;
  
  pbVar1 = DAT_0000c21c;
  if (DAT_0000c21c[1] != 0xe) {
    FUN_0000a47a();
    pbVar1[0x3c] = 0x90;
    pbVar1[0x3d] = 1;
    pbVar1[6] = 1;
    pbVar1[9] = 0;
    pbVar1[1] = 0xe;
    pbVar1[0x11] = 1;
    iVar10 = DAT_0000c214;
    uVar7 = 0;
    do {
      uVar8 = (uint)(byte)PTR_DAT_0000c260[uVar7];
      *(undefined *)(DAT_0000c250 + -0x13 + uVar7) = PTR_DAT_0000c260[uVar7];
      puVar2 = PTR_DAT_0000c230;
      uVar6 = 0;
      do {
        if ((int)(uVar8 << 0x1e) < 0) {
          *(undefined1 *)(iVar10 + (uint)(byte)puVar2[uVar6 + uVar7 * 8]) = 0xff;
        }
        uVar8 = uVar8 >> 1;
        uVar6 = uVar6 + 1 & 0xff;
      } while (uVar6 < 6);
      uVar7 = uVar7 + 1 & 0xff;
    } while (uVar7 < 0x13);
    pbVar1[0x10] = 1;
  }
  iVar5 = DAT_0000c690;
  iVar4 = DAT_0000c68c;
  iVar3 = DAT_0000c688;
  iVar10 = DAT_0000c674;
  if (*pbVar1 < 8) {
    bVar9 = 0;
    do {
      FUN_0000a45c(bVar9,*pbVar1);
      bVar9 = bVar9 + 1;
    } while (bVar9 < 0x7e);
  }
  else if ((*pbVar1 == 0xff) && (*(char *)(DAT_0000c674 + 4) == '\0')) {
    uVar7 = 0;
    do {
      *(undefined1 *)(iVar3 + uVar7) = *(undefined1 *)(iVar10 + 1);
      *(undefined1 *)(iVar4 + uVar7) = *(undefined1 *)(iVar10 + 2);
      *(undefined1 *)(iVar5 + uVar7) = *(undefined1 *)(iVar10 + 3);
      uVar7 = uVar7 + 1 & 0xff;
    } while (uVar7 < 0x7e);
  }
  else {
    uVar7 = 0;
    do {
      uVar8 = (uint)*(byte *)(DAT_0000c678 + uVar7);
      uVar6 = 0;
      iVar10 = uVar7 * 8 + DAT_0000c67c;
      do {
        if (((int)(uVar8 << 0x1e) < 0) &&
           (*(undefined1 *)(DAT_0000c680 + (uint)*(byte *)(iVar10 + uVar6)) = 0xff,
           *DAT_0000c684 == '\b')) {
          FUN_0000b01e();
        }
        uVar8 = uVar8 >> 1;
        uVar6 = uVar6 + 1 & 0xff;
      } while (uVar6 < 6);
      uVar7 = uVar7 + 1 & 0xff;
    } while (uVar7 < 0x13);
  }
  return;
}





// =================================================
// Function name: FUN_0000ce7e at 0000ce7e
// =================================================

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0000ce98) */
/* WARNING: Removing unreachable block (ram,0x0000ce98) */

void FUN_0000ce7e(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_0000cf24;
  if (0x13 < *(byte *)(DAT_0000cf24 + 2)) {
    *(undefined1 *)(DAT_0000cf24 + 2) = DAT_00008001;
  }
  *(undefined1 *)(iVar1 + 6) = 1;
  uVar2 = (uint)*(byte *)(iVar1 + 2);
                    /* WARNING: Could not recover jumptable at 0x0000ce98. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (DAT_0000ce9c <= uVar2) {
    uVar2 = (uint)DAT_0000ce9c;
  }
  (*(code *)((uint)*(byte *)(uVar2 + 0xce9d) * 2 + 0xce9d))();
  return;
}





// =================================================
// Function name: FUN_0000d04c at 0000d04c
// =================================================

void FUN_0000d04c(void)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = DAT_0000d358;
  if (*(char *)(DAT_0000d354 + 0x11) != '\0') {
    uVar3 = 0;
    do {
      cVar1 = *(char *)(iVar2 + uVar3);
      if (cVar1 != '\0') {
        *(char *)(iVar2 + uVar3) = cVar1 + -1;
      }
      uVar3 = uVar3 + 1 & 0xff;
    } while (uVar3 < 0x7e);
  }
  return;
}





// =================================================
// Function name: FUN_0000d06c at 0000d06c
// =================================================

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0000d09c) */
/* WARNING: Removing unreachable block (ram,0x0000d09c) */

void FUN_0000d06c(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int extraout_r3;
  int unaff_r4;
  
  iVar3 = DAT_0000d354 + 0x20;
  if ((*(char *)(DAT_0000d354 + 0x30) != '\0') && (*(char *)(DAT_0000d354 + 0x32) == '\0')) {
    *(undefined1 *)(DAT_0000d354 + 0x30) = 0;
    FUN_0000d04c();
    unaff_r4 = 1;
    iVar3 = extraout_r3;
  }
  iVar1 = DAT_0000d354;
  if ((*(char *)(DAT_0000d354 + 5) != '\0') && (*(char *)(iVar3 + 0x12) == '\0')) {
    *(undefined1 *)(DAT_0000d354 + 5) = 0;
    uVar2 = (uint)*(byte *)(iVar1 + 1);
                    /* WARNING: Could not recover jumptable at 0x0000d09c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    if (DAT_0000d0a0 <= uVar2) {
      uVar2 = (uint)DAT_0000d0a0;
    }
    (*(code *)((uint)*(byte *)(uVar2 + 0xd0a1) * 2 + 0xd0a1))();
    return;
  }
  FUN_0000a9e6();
  if (unaff_r4 != 0) {
    FUN_0000a55a();
  }
  FUN_0000a51c();
  return;
}





// =================================================
// Function name: FUN_0000d20c at 0000d20c
// =================================================

void FUN_0000d20c(void)

{
  *(undefined *)(DAT_0000d354 + 0x35) = PTR_DAT_0000d380[*(byte *)(DAT_0000d354 + 0x34)];
  return;
}





// =================================================
// Function name: FUN_0000d21a at 0000d21a
// =================================================

void FUN_0000d21a(void)

{
  int iVar1;
  byte bVar2;
  
  iVar1 = DAT_0000d354;
  bVar2 = *(char *)(DAT_0000d354 + 0x31) + 1;
  *(byte *)(DAT_0000d354 + 0x31) = bVar2;
  if (2 < bVar2) {
    *(undefined1 *)(iVar1 + 0x31) = 0;
    *(undefined1 *)(iVar1 + 0x30) = 1;
  }
  return;
}





// =================================================
// Function name: FUN_0000d234 at 0000d234
// =================================================

void FUN_0000d234(void)

{
  byte *pbVar1;
  undefined1 *puVar2;
  int iVar3;
  
  iVar3 = DAT_0000d370;
  puVar2 = DAT_0000d354;
  pbVar1 = DAT_0000d354 + 2;
  *DAT_0000d354 = *(undefined1 *)(DAT_0000d370 + (uint)*pbVar1 * 2);
  puVar2[0xe] = *(undefined1 *)((uint)*pbVar1 * 2 + iVar3 + 1);
  return;
}





// =================================================
// Function name: FUN_0000d248 at 0000d248
// =================================================

void FUN_0000d248(int param_1,int param_2)

{
  undefined *puVar1;
  
  puVar1 = PTR_DAT_0000d384;
  param_2 = param_2 * 3;
  *(undefined *)(DAT_0000d388 + param_1) = PTR_DAT_0000d384[param_2];
  *(undefined *)(DAT_0000d38c + param_1) = puVar1[param_2 + 1];
  *(undefined *)(DAT_0000d390 + param_1) = puVar1[param_2 + 2];
  return;
}





// =================================================
// Function name: FUN_0000d266 at 0000d266
// =================================================

void FUN_0000d266(void)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  byte bVar5;
  
  FUN_0000a47a();
  pbVar1 = DAT_0000d354;
  pbVar1[0x3c] = 0xa0;
  pbVar1[0x3d] = 0;
  pbVar1[6] = 1;
  pbVar1[1] = 0x1b;
  pbVar1[0x11] = 0;
  if (*pbVar1 < 8) {
    bVar5 = 0;
    do {
      FUN_0000a45c(bVar5,*pbVar1);
      bVar5 = bVar5 + 1;
    } while (bVar5 < 0x7e);
  }
  iVar3 = DAT_0000d394;
  iVar2 = DAT_0000d358;
  uVar4 = 0;
  do {
    *(undefined1 *)(iVar2 + uVar4) = 0;
    *(undefined1 *)(iVar3 + uVar4) = 0;
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 0x7e);
  return;
}





// =================================================
// Function name: FUN_0000d2aa at 0000d2aa
// =================================================

void FUN_0000d2aa(void)

{
  byte *pbVar1;
  int iVar2;
  undefined *puVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  byte bVar7;
  
  pbVar1 = DAT_0000d354;
  if (DAT_0000d354[1] != 0x19) {
    FUN_0000a47a();
    pbVar1[0x3c] = 0x50;
    pbVar1[0x3d] = 0;
    pbVar1[6] = 1;
    pbVar1[9] = 0;
    pbVar1[1] = 0x19;
    pbVar1[0xf] = 0;
    pbVar1[0x11] = 0;
  }
  if (*pbVar1 < 8) {
    bVar7 = 0;
    do {
      FUN_0000a45c(bVar7,*pbVar1);
      puVar3 = PTR_DAT_0000d398;
      iVar2 = DAT_0000d358;
      bVar7 = bVar7 + 1;
    } while (bVar7 < 0x7e);
    uVar4 = 0;
    do {
      iVar6 = DAT_0000d3a0;
      bVar7 = PTR_DAT_0000d39c[uVar4];
      *(byte *)(DAT_0000d3a0 + uVar4) = bVar7;
      *(byte *)(iVar6 + 0x2d + uVar4) = bVar7;
      uVar5 = 0;
      iVar6 = uVar4 * 8 + DAT_0000d3a4;
      do {
        *(undefined *)(iVar2 + (uint)*(byte *)(iVar6 + uVar5)) = puVar3[bVar7];
        uVar5 = uVar5 + 1 & 0xff;
      } while (uVar5 < 6);
      uVar4 = uVar4 + 1 & 0xff;
    } while (uVar4 < 0x13);
    return;
  }
  FUN_0000bea0();
  return;
}





// =================================================
// Function name: FUN_0000d31c at 0000d31c
// =================================================

void FUN_0000d31c(void)

{
  undefined1 *puVar1;
  byte bVar2;
  
  FUN_0000a47a();
  puVar1 = DAT_0000d354;
  *(undefined2 *)(DAT_0000d354 + 0x3e) = 600;
  *(undefined2 *)(puVar1 + 0x40) = 600;
  puVar1[9] = 0;
  puVar1[1] = 0x1d;
  puVar1[0x11] = 0;
  puVar1[10] = 0;
  *puVar1 = 4;
  bVar2 = 0;
  do {
    FUN_0000a45c(bVar2,*puVar1);
    bVar2 = bVar2 + 1;
  } while (bVar2 < 0x7e);
  return;
}





// =================================================
// Function name: FUN_0000d3a8 at 0000d3a8
// =================================================

void FUN_0000d3a8(void)

{
  undefined1 *puVar1;
  int iVar2;
  uint uVar3;
  
  FUN_0000a47a();
  puVar1 = DAT_0000d528;
  DAT_0000d528[0x17] = 3;
  puVar1[0x19] = DAT_00007005;
  FUN_0000a440();
  puVar1[6] = 1;
  *(undefined2 *)(puVar1 + 0x3c) = 8000;
  puVar1[9] = 0;
  puVar1[1] = 0x1e;
  puVar1[0x11] = 0;
  puVar1[10] = 0;
  *puVar1 = 0;
  iVar2 = DAT_0000d52c;
  uVar3 = 0;
  do {
    FUN_0000a45c(uVar3,*puVar1);
    *(undefined1 *)(iVar2 + uVar3) = 0xff;
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x7e);
  return;
}





// =================================================
// Function name: FUN_0000d436 at 0000d436
// =================================================

void FUN_0000d436(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  
  puVar2 = DAT_0000d530;
  *DAT_0000d530 = 0xa5;
  puVar1 = DAT_0000d528;
  puVar2[1] = DAT_0000d528[2];
  puVar2[2] = *puVar1;
  puVar2[3] = puVar1[0x1c];
  puVar2[4] = puVar1[0x17];
  puVar2[5] = puVar1[0x19];
  puVar2[6] = puVar1[3];
  puVar2[7] = puVar1[4];
  puVar2[8] = puVar1[0x23];
  puVar2[9] = *DAT_0000d534;
  if (*DAT_0000d538 == '\0') {
    puVar2[10] = DAT_0000800a;
  }
  else {
    puVar2[10] = *DAT_0000d538;
  }
  FUN_0000364a(0x8000,DAT_0000d530,0,0xc);
  *DAT_0000d53c = puVar1[2];
  return;
}





// =================================================
// Function name: FUN_0000d490 at 0000d490
// =================================================

void FUN_0000d490(void)

{
  int iVar1;
  short sVar2;
  
  iVar1 = DAT_0000d528;
  sVar2 = *(short *)(DAT_0000d528 + 0x3e) + -1;
  *(short *)(DAT_0000d528 + 0x3e) = sVar2;
  if (sVar2 == 0) {
    *(undefined2 *)(iVar1 + 0x3e) = *(undefined2 *)(iVar1 + 0x40);
    *(undefined1 *)(iVar1 + 5) = 1;
  }
  return;
}





// =================================================
// Function name: FUN_0000d4ac at 0000d4ac
// =================================================

void FUN_0000d4ac(void)

{
  short sVar1;
  int iVar2;
  
  iVar2 = DAT_0000d528;
  if (*(short *)(DAT_0000d528 + 0x38) != 0) {
    *(short *)(DAT_0000d528 + 0x38) = *(short *)(DAT_0000d528 + 0x38) + -1;
  }
  sVar1 = *(short *)(iVar2 + 0x3a);
  if (sVar1 != 0) {
    *(short *)(iVar2 + 0x3a) = sVar1 + -1;
  }
  iVar2 = DAT_0000d528;
  if (*(short *)(DAT_0000d528 + 0x42) != 0) {
    *(short *)(DAT_0000d528 + 0x42) = *(short *)(DAT_0000d528 + 0x42) + -1;
  }
  if (*(short *)(iVar2 + 0x44) != 0) {
    *(short *)(iVar2 + 0x44) = *(short *)(iVar2 + 0x44) + -1;
  }
  if (*(short *)(iVar2 + 0x46) != 0) {
    *(short *)(iVar2 + 0x46) = *(short *)(iVar2 + 0x46) + -1;
  }
  if (*DAT_0000d540 != 0) {
    *DAT_0000d540 = *DAT_0000d540 + -1;
  }
  return;
}





// =================================================
// Function name: FUN_0000d4f2 at 0000d4f2
// =================================================

void FUN_0000d4f2(undefined1 param_1)

{
  int iVar1;
  
  iVar1 = DAT_0000d528;
  if (*(char *)(DAT_0000d528 + 0x12) == '\0') {
    *(undefined2 *)(DAT_0000d528 + 0x38) = 0;
    *(undefined1 *)(iVar1 + 0x16) = param_1;
    *(undefined1 *)(iVar1 + 0x12) = 1;
  }
  return;
}





// =================================================
// Function name: FUN_0000d504 at 0000d504
// =================================================

void FUN_0000d504(char param_1,undefined2 param_2)

{
  int iVar1;
  
  iVar1 = DAT_0000d528;
  if (*(char *)(DAT_0000d528 + 0x2e) == '\0') {
    *(undefined2 *)(DAT_0000d528 + 0x46) = 0;
    *(char *)(iVar1 + 0x2d) = param_1 * '\x02' + '\x01';
    *(undefined2 *)(iVar1 + 0x48) = param_2;
    *(undefined1 *)(iVar1 + 0x2e) = 1;
    *(undefined1 *)(iVar1 + 0x2f) = 0;
  }
  return;
}





