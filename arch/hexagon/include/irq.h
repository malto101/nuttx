/****************************************************************************
 * arch/hexagon/include/irq.h
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 ****************************************************************************/

/* This file should never be included directly but, rather, only indirectly
 * through nuttx/irq.h
 */

#ifndef __ARCH_HEXAGON_INCLUDE_IRQ_H
#define __ARCH_HEXAGON_INCLUDE_IRQ_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <sys/types.h>
#ifndef __ASSEMBLY__
#  include <stdbool.h>
#endif

#include <nuttx/irq.h>
#include <arch/chip/irq.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Register save area, stored by the event entry code and by the context
 * switch.  R0-R31 are kept as consecutive pairs so they can be saved with
 * memd; R29 holds the stack pointer of the saved context (before the frame
 * push), REG_PC the guest event return address (GELR) and REG_GSR the guest
 * status (UM, IE and the event cause).
 */

#define REG_R0              0
#define REG_R1              1
#define REG_R2              2
#define REG_R3              3
#define REG_R4              4
#define REG_R5              5
#define REG_R6              6
#define REG_R7              7
#define REG_R8              8
#define REG_R9              9
#define REG_R10             10
#define REG_R11             11
#define REG_R12             12
#define REG_R13             13
#define REG_R14             14
#define REG_R15             15
#define REG_R16             16
#define REG_R17             17
#define REG_R18             18
#define REG_R19             19
#define REG_R20             20
#define REG_R21             21
#define REG_R22             22
#define REG_R23             23
#define REG_R24             24
#define REG_R25             25
#define REG_R26             26
#define REG_R27             27
#define REG_R28             28
#define REG_R29             29
#define REG_R30             30
#define REG_R31             31
#define REG_SA0             32
#define REG_LC0             33
#define REG_SA1             34
#define REG_LC1             35
#define REG_M0              36
#define REG_M1              37
#define REG_USR             38
#define REG_P3_0            39
#define REG_UGP             40
#define REG_GP              41
#define REG_CS0             42
#define REG_CS1             43
#define REG_PC              44
#define REG_GSR             45
#define REG_BADVA           46
#define REG_PAD             47

#define XCPTCONTEXT_REGS    48
#define XCPTCONTEXT_SIZE    (4 * XCPTCONTEXT_REGS)

#define REG_SP              REG_R29
#define REG_FP              REG_R30
#define REG_LR              REG_R31
#define REG_A0              REG_R0

/* The stack pointer is kept 8-byte aligned */

#define STACKFRAME_ALIGN    8

/* Guest status register (GSR) bits */

#define HEXAGON_GSR_UM      (1u << 31)  /* Event taken from user mode */
#define HEXAGON_GSR_IE      (1u << 30)  /* Interrupts were enabled */
#define HEXAGON_GSR_SS      (1u << 29)  /* Single step */
#define HEXAGON_GSR_CAUSE   0xffu       /* Cause or interrupt number */

/* The H2 trap1 calls clobber the caller saved registers */

#define HEXAGON_VM_CLOBBERS \
  "r2", "r3", "r4", "r5", "r6", "r7", "r8", "r9", "r10", "r11", "r12", \
  "r13", "r14", "r15", "r28", "r31", "sa0", "lc0", "sa1", "lc1", "m0", \
  "m1", "usr", "p0", "p1", "p2", "p3", "memory"

#define HEXAGON_VM_SETIE    3

/****************************************************************************
 * Public Types
 ****************************************************************************/

#ifndef __ASSEMBLY__

struct xcptcontext
{
#ifdef CONFIG_ENABLE_ALL_SIGNALS
  /* Saved copy of the context used during signal processing */

  uintptr_t *saved_regs;
#endif

  /* Register save area of XCPTCONTEXT_SIZE, valid while the task is not
   * running or is interrupted.
   */

  uintptr_t *regs;
};

/****************************************************************************
 * Public Data
 ****************************************************************************/

#ifdef __cplusplus
extern "C"
{
#endif

extern volatile bool g_interrupt_context;

/****************************************************************************
 * Inline Functions
 ****************************************************************************/

static inline_function uintptr_t up_getsp(void)
{
  uintptr_t sp;

  __asm__ __volatile__("%0 = r29" : "=r"(sp));
  return sp;
}

/* vmsetie: r0 = 1 enables, 0 disables the guest interrupts, returns the
 * previous state in r0.
 */

noinstrument_function static inline_function irqstate_t
hexagon_vm_setie(irqstate_t enable)
{
  register irqstate_t r0 __asm__("r0") = enable;
  register uint32_t r1 __asm__("r1");

  __asm__ __volatile__("trap1(#%2)"
                       : "+r"(r0), "=r"(r1)
                       : "i"(HEXAGON_VM_SETIE)
                       : HEXAGON_VM_CLOBBERS);
  return r0;
}

/* Save the current interrupt state and disable interrupts */

noinstrument_function static inline_function irqstate_t up_irq_save(void)
{
  return hexagon_vm_setie(0);
}

/* Restore the saved interrupt state */

noinstrument_function static inline_function
void up_irq_restore(irqstate_t flags)
{
  hexagon_vm_setie(flags & 1);
}

noinstrument_function
static inline_function void up_set_interrupt_context(bool flag)
{
  g_interrupt_context = flag;
}

noinstrument_function static inline_function bool up_interrupt_context(void)
{
  return g_interrupt_context;
}

static inline_function uintptr_t up_getusrsp(void *regs)
{
  return ((uintptr_t *)regs)[REG_SP];
}

static inline_function uintptr_t up_getusrpc(void *regs)
{
  return ((uintptr_t *)regs)[REG_PC];
}

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

void up_irq_enable(void);

#ifdef __cplusplus
}
#endif

#endif /* __ASSEMBLY__ */
#endif /* __ARCH_HEXAGON_INCLUDE_IRQ_H */
