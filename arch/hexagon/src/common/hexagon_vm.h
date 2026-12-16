/****************************************************************************
 * arch/hexagon/src/common/hexagon_vm.h
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 ****************************************************************************/

#ifndef __ARCH_HEXAGON_SRC_COMMON_HEXAGON_VM_H
#define __ARCH_HEXAGON_SRC_COMMON_HEXAGON_VM_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#ifndef __ASSEMBLY__
#  include <stdint.h>
#  include <arch/irq.h>
#endif

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Hexagon Virtual Machine (H2) trap1 call numbers */

#define HEXAGON_VM_VERSION      0
#define HEXAGON_VM_RTE          1
#define HEXAGON_VM_SETVEC       2
/*      HEXAGON_VM_SETIE        3 (arch/irq.h) */
#define HEXAGON_VM_GETIE        4
#define HEXAGON_VM_INTOP        5
#define HEXAGON_VM_CLRMAP       10
#define HEXAGON_VM_NEWMAP       11
#define HEXAGON_VM_CACHE        13
#define HEXAGON_VM_GETTIME      14
#define HEXAGON_VM_SETTIME      15
#define HEXAGON_VM_WAIT         16
#define HEXAGON_VM_YIELD        17
#define HEXAGON_VM_START        18
#define HEXAGON_VM_STOP         19
#define HEXAGON_VM_VPID         20
#define HEXAGON_VM_SETREGS      21
#define HEXAGON_VM_GETREGS      22
#define HEXAGON_VM_TIMEROP      24
#define HEXAGON_VM_GETINFO      26

/* vmintop operations */

#define HEXAGON_VM_INT_NOP      0
#define HEXAGON_VM_INT_GLOBEN   1
#define HEXAGON_VM_INT_GLOBDIS  2
#define HEXAGON_VM_INT_LOCEN    3
#define HEXAGON_VM_INT_LOCDIS   4
#define HEXAGON_VM_INT_AFFINITY 5
#define HEXAGON_VM_INT_GET      6
#define HEXAGON_VM_INT_PEEK     7
#define HEXAGON_VM_INT_STATUS   8
#define HEXAGON_VM_INT_POST     9
#define HEXAGON_VM_INT_CLEAR    10

/* vmtimerop operations */

#define HEXAGON_VM_TIMER_GETFREQ     0
#define HEXAGON_VM_TIMER_GETRES      1
#define HEXAGON_VM_TIMER_GETTIME     2
#define HEXAGON_VM_TIMER_GETTIMEOUT  3
#define HEXAGON_VM_TIMER_SETTIMEOUT  4
#define HEXAGON_VM_TIMER_DELTATIMEOUT 5

/* vmstop status */

#define HEXAGON_VM_STOP_NONE         0
#define HEXAGON_VM_STOP_POWEROFF     1
#define HEXAGON_VM_STOP_HALT         2
#define HEXAGON_VM_STOP_RESTART      3
#define HEXAGON_VM_STOP_MACHINECHECK 4

/* Guest event vector numbers (offset / 4 from the vector base) */

#define HEXAGON_EVENT_RESET     0
#define HEXAGON_EVENT_MACHCHK   1
#define HEXAGON_EVENT_GENERAL   2
#define HEXAGON_EVENT_DEBUG     3
#define HEXAGON_EVENT_TRAP0     5
#define HEXAGON_EVENT_INTERRUPT 7

/****************************************************************************
 * Inline Functions
 ****************************************************************************/

#ifndef __ASSEMBLY__

/* Generic trap1 call with up to four arguments; r0 (and r1 for the 64-bit
 * results) hold the return value.
 */

#define HEXAGON_VM_CALL(nr, a0, a1, a2, a3) \
  ({ \
    register uint32_t r0_ __asm__("r0") = (uint32_t)(a0); \
    register uint32_t r1_ __asm__("r1") = (uint32_t)(a1); \
    register uint32_t r2_ __asm__("r2") = (uint32_t)(a2); \
    register uint32_t r3_ __asm__("r3") = (uint32_t)(a3); \
    __asm__ __volatile__("trap1(#%4)" \
                         : "+r"(r0_), "+r"(r1_), "+r"(r2_), "+r"(r3_) \
                         : "i"(nr) \
                         : "r4", "r5", "r6", "r7", "r8", "r9", "r10", \
                           "r11", "r12", "r13", "r14", "r15", "r28", \
                           "r31", "sa0", "lc0", "sa1", "lc1", "m0", \
                           "m1", "usr", "p0", "p1", "p2", "p3", \
                           "memory"); \
    ((uint64_t)r1_ << 32) | r0_; \
  })

static inline int hexagon_vm_intop(uint32_t op, uint32_t irq)
{
  return (int)HEXAGON_VM_CALL(HEXAGON_VM_INTOP, op, irq, 0, 0);
}

static inline uint64_t hexagon_vm_timerop(uint32_t op, uint64_t arg)
{
  return HEXAGON_VM_CALL(HEXAGON_VM_TIMEROP, op, 0, (uint32_t)arg,
                         (uint32_t)(arg >> 32));
}

static inline uint32_t hexagon_vm_getie(void)
{
  return (uint32_t)HEXAGON_VM_CALL(HEXAGON_VM_GETIE, 0, 0, 0, 0);
}

static inline void hexagon_vm_wait(void)
{
  HEXAGON_VM_CALL(HEXAGON_VM_WAIT, 0, 0, 0, 0);
}

static inline void hexagon_vm_stop(uint32_t status)
{
  HEXAGON_VM_CALL(HEXAGON_VM_STOP, status, 0, 0, 0);
}

static inline uint32_t hexagon_vm_version(void)
{
  return (uint32_t)HEXAGON_VM_CALL(HEXAGON_VM_VERSION, 0, 0, 0, 0);
}

/* The 64-bit UTIMER counter, read from user mode without a trap */

static inline uint64_t hexagon_utimer(void)
{
  uint64_t count;

  __asm__ __volatile__("%0 = utimer" : "=r"(count));
  return count;
}

#endif /* __ASSEMBLY__ */
#endif /* __ARCH_HEXAGON_SRC_COMMON_HEXAGON_VM_H */
