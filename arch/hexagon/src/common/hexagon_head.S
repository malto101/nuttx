/****************************************************************************
 * arch/hexagon/src/common/hexagon_head.S
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <arch/irq.h>

#include "hexagon_vm.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define OFF(r)      ((r) * 4)

/****************************************************************************
 * Public Symbols
 ****************************************************************************/

  .global __start
  .global hexagon_switchcontext
  .global hexagon_fullcontextrestore

/****************************************************************************
 * Macros
 ****************************************************************************/

/* Save r2-r31 and the control registers in the frame at r29.  r0:r1 are
 * already saved; r1 is preserved, r2-r7 are used as scratch after they are
 * saved.
 */

  .macro SAVE_CONTEXT
  {
    memd(r29 + #OFF(REG_R2)) = r3:2
    memd(r29 + #OFF(REG_R4)) = r5:4
  }
  {
    memd(r29 + #OFF(REG_R6)) = r7:6
    memd(r29 + #OFF(REG_R8)) = r9:8
  }
  {
    memd(r29 + #OFF(REG_R10)) = r11:10
    memd(r29 + #OFF(REG_R12)) = r13:12
  }
  {
    memd(r29 + #OFF(REG_R14)) = r15:14
    memd(r29 + #OFF(REG_R16)) = r17:16
  }
  {
    memd(r29 + #OFF(REG_R18)) = r19:18
    memd(r29 + #OFF(REG_R20)) = r21:20
  }
  {
    memd(r29 + #OFF(REG_R22)) = r23:22
    memd(r29 + #OFF(REG_R24)) = r25:24
  }
  {
    memd(r29 + #OFF(REG_R26)) = r27:26
    memd(r29 + #OFF(REG_R30)) = r31:30
  }
  {
    memw(r29 + #OFF(REG_R28)) = r28
    r2 = add(r29, #XCPTCONTEXT_SIZE)
  }
  memw(r29 + #OFF(REG_R29)) = r2

  r2 = sa0
  r3 = lc0
  memd(r29 + #OFF(REG_SA0)) = r3:2
  r2 = sa1
  r3 = lc1
  memd(r29 + #OFF(REG_SA1)) = r3:2
  r2 = m0
  r3 = m1
  memd(r29 + #OFF(REG_M0)) = r3:2
  r2 = usr
  r3 = p3:0
  memd(r29 + #OFF(REG_USR)) = r3:2
  r2 = ugp
  r3 = gp
  memd(r29 + #OFF(REG_UGP)) = r3:2
  r2 = cs0
  r3 = cs1
  memd(r29 + #OFF(REG_CS0)) = r3:2
  r2 = gelr
  r3 = gsr
  memd(r29 + #OFF(REG_PC)) = r3:2
  r2 = g3
  memw(r29 + #OFF(REG_BADVA)) = r2
  .endm

/* Guest event entry: push a frame on the current stack, save r0:r1 and
 * continue in the common code with the event number in r1.
 */

  .macro EVENT_ENTRY name, event
  .p2align 4
\name:
  r29 = add(r29, #-XCPTCONTEXT_SIZE)
  memd(r29 + #OFF(REG_R0)) = r1:0
  {
    r1 = #\event
    jump hexagon_event_common
  }
  .endm

/****************************************************************************
 * Guest event vector table
 *
 * H2 enters the guest at the ELF entry point, the reset slot of the table,
 * with an initial linear mapping and the guest interrupts disabled.  The
 * table is installed with vmsetvec, each entry is a single jump.
 ****************************************************************************/

  .section .vectors, "ax"
  .p2align 8
  .type __start, @function

__start:
  jump hexagon_reset              /* 0: Reset */
  jump hexagon_event_machchk      /* 1: Machine check */
  jump hexagon_event_general      /* 2: General exception */
  jump hexagon_event_debug        /* 3: Debug */
  jump hexagon_event_unhandled    /* 4: Reserved */
  jump hexagon_event_trap0        /* 5: Trap0 */
  jump hexagon_event_unhandled    /* 6: Reserved */
  jump hexagon_event_interrupt    /* 7: Interrupt */

  .size __start, . - __start

/****************************************************************************
 * Reset handler
 ****************************************************************************/

  .text
  .p2align 4
  .type hexagon_reset, @function

hexagon_reset:
  r0 = ##__start
  trap1(#HEXAGON_VM_SETVEC)

  /* The idle thread stack, no frame pointer, no FRAMELIMIT */

  r29 = ##g_idle_topstack
  r30 = #0
  r31 = #0
  r0 = #0
  c16 = r0

  /* Clear .bss (word aligned in the linker script) */

  r0 = ##_sbss
  r1 = ##_ebss
  r2 = #0
  r3 = sub(r1, r0)
  r3 = lsr(r3, #2)
  p0 = cmp.gt(r3, #0)
  if (!p0) jump .Lbss_done
  loop0(.Lbss_loop, r3)
.Lbss_loop:
  {
    memw(r0++#4) = r2
  }:endloop0
.Lbss_done:

  call hexagon_start

.Lhang:
  jump .Lhang

  .size hexagon_reset, . - hexagon_reset

/****************************************************************************
 * Event handlers
 ****************************************************************************/

  EVENT_ENTRY hexagon_event_machchk,   HEXAGON_EVENT_MACHCHK
  EVENT_ENTRY hexagon_event_general,   HEXAGON_EVENT_GENERAL
  EVENT_ENTRY hexagon_event_debug,     HEXAGON_EVENT_DEBUG
  EVENT_ENTRY hexagon_event_trap0,     HEXAGON_EVENT_TRAP0
  EVENT_ENTRY hexagon_event_interrupt, HEXAGON_EVENT_INTERRUPT
  EVENT_ENTRY hexagon_event_unhandled, 4

  .p2align 4
  .type hexagon_event_common, @function

hexagon_event_common:
  SAVE_CONTEXT

  /* hexagon_doevent(regs, event) returns the frame to restore */

  {
    r0 = r29
    call hexagon_doevent
  }
  jump hexagon_restore

  .size hexagon_event_common, . - hexagon_event_common

/****************************************************************************
 * Name: hexagon_switchcontext
 *
 * Description:
 *   Save the context of the caller in a frame on its stack, as if it were
 *   interrupted at the return address, let hexagon_doswitch() select the
 *   next task and restore its frame.
 *
 ****************************************************************************/

  .p2align 4
  .type hexagon_switchcontext, @function

hexagon_switchcontext:
  r29 = add(r29, #-XCPTCONTEXT_SIZE)
  memd(r29 + #OFF(REG_R0)) = r1:0
  SAVE_CONTEXT

  /* Resume at the return address with the current interrupt state */

  memw(r29 + #OFF(REG_PC)) = r31
  trap1(#HEXAGON_VM_GETIE)
  r0 = asl(r0, #30)
  memw(r29 + #OFF(REG_GSR)) = r0

  {
    r0 = r29
    call hexagon_doswitch
  }
  jump hexagon_restore

  .size hexagon_switchcontext, . - hexagon_switchcontext

/****************************************************************************
 * Name: hexagon_fullcontextrestore / hexagon_restore
 *
 * Description:
 *   Restore the frame in r0 and return to it through vmrte.  The guest
 *   interrupts are disabled here; vmrte enables them again if GSR.IE is set
 *   in the frame.
 *
 ****************************************************************************/

  .p2align 4
  .type hexagon_fullcontextrestore, @function

hexagon_fullcontextrestore:
hexagon_restore:
  r29 = r0

  r3:2 = memd(r29 + #OFF(REG_SA0))
  sa0 = r2
  lc0 = r3
  r3:2 = memd(r29 + #OFF(REG_SA1))
  sa1 = r2
  lc1 = r3
  r3:2 = memd(r29 + #OFF(REG_M0))
  m0 = r2
  m1 = r3
  r3:2 = memd(r29 + #OFF(REG_UGP))
  ugp = r2
  gp = r3
  r3:2 = memd(r29 + #OFF(REG_CS0))
  cs0 = r2
  cs1 = r3
  r3:2 = memd(r29 + #OFF(REG_PC))
  gelr = r2
  gsr = r3
  r3:2 = memd(r29 + #OFF(REG_USR))
  usr = r2
  p3:0 = r3

  {
    r1:0 = memd(r29 + #OFF(REG_R0))
    r3:2 = memd(r29 + #OFF(REG_R2))
  }
  {
    r5:4 = memd(r29 + #OFF(REG_R4))
    r7:6 = memd(r29 + #OFF(REG_R6))
  }
  {
    r9:8 = memd(r29 + #OFF(REG_R8))
    r11:10 = memd(r29 + #OFF(REG_R10))
  }
  {
    r13:12 = memd(r29 + #OFF(REG_R12))
    r15:14 = memd(r29 + #OFF(REG_R14))
  }
  {
    r17:16 = memd(r29 + #OFF(REG_R16))
    r19:18 = memd(r29 + #OFF(REG_R18))
  }
  {
    r21:20 = memd(r29 + #OFF(REG_R20))
    r23:22 = memd(r29 + #OFF(REG_R22))
  }
  {
    r25:24 = memd(r29 + #OFF(REG_R24))
    r27:26 = memd(r29 + #OFF(REG_R26))
  }
  {
    r31:30 = memd(r29 + #OFF(REG_R30))
    r28 = memw(r29 + #OFF(REG_R28))
  }
  r29 = memw(r29 + #OFF(REG_R29))
  trap1(#HEXAGON_VM_RTE)

  .size hexagon_fullcontextrestore, . - hexagon_fullcontextrestore

/****************************************************************************
 * Name: up_saveusercontext
 *
 * Description:
 *   Save the context of the caller in the frame at r0, as if it were
 *   interrupted at the return address.  Used for the register dumps.
 *
 ****************************************************************************/

  .global up_saveusercontext
  .p2align 4
  .type up_saveusercontext, @function

up_saveusercontext:
  {
    memd(r0 + #OFF(REG_R0)) = r1:0
    memd(r0 + #OFF(REG_R2)) = r3:2
  }
  {
    memd(r0 + #OFF(REG_R4)) = r5:4
    memd(r0 + #OFF(REG_R6)) = r7:6
  }
  {
    memd(r0 + #OFF(REG_R8)) = r9:8
    memd(r0 + #OFF(REG_R10)) = r11:10
  }
  {
    memd(r0 + #OFF(REG_R12)) = r13:12
    memd(r0 + #OFF(REG_R14)) = r15:14
  }
  {
    memd(r0 + #OFF(REG_R16)) = r17:16
    memd(r0 + #OFF(REG_R18)) = r19:18
  }
  {
    memd(r0 + #OFF(REG_R20)) = r21:20
    memd(r0 + #OFF(REG_R22)) = r23:22
  }
  {
    memd(r0 + #OFF(REG_R24)) = r25:24
    memd(r0 + #OFF(REG_R26)) = r27:26
  }
  {
    memd(r0 + #OFF(REG_R28)) = r29:28
    memd(r0 + #OFF(REG_R30)) = r31:30
  }
  r2 = sa0
  r3 = lc0
  memd(r0 + #OFF(REG_SA0)) = r3:2
  r2 = sa1
  r3 = lc1
  memd(r0 + #OFF(REG_SA1)) = r3:2
  r2 = m0
  r3 = m1
  memd(r0 + #OFF(REG_M0)) = r3:2
  r2 = usr
  r3 = p3:0
  memd(r0 + #OFF(REG_USR)) = r3:2
  r2 = ugp
  r3 = gp
  memd(r0 + #OFF(REG_UGP)) = r3:2
  {
    r2 = r31
    r3 = #0
  }
  memd(r0 + #OFF(REG_PC)) = r3:2
  memw(r0 + #OFF(REG_BADVA)) = r3
  {
    r0 = #0
    jumpr r31
  }

  .size up_saveusercontext, . - up_saveusercontext
