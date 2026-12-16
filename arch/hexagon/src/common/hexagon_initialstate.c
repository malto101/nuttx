/****************************************************************************
 * arch/hexagon/src/common/hexagon_initialstate.c
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <stdint.h>
#include <string.h>

#include <nuttx/arch.h>
#include <nuttx/sched.h>

#include "hexagon_internal.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: up_initial_state
 *
 * Description:
 *   The first frame of a new task sits at the top of its stack; vmrte
 *   enters tcb->start with the interrupts enabled.  The idle task already
 *   runs on the idle stack.
 *
 ****************************************************************************/

void up_initial_state(FAR struct tcb_s *tcb)
{
  struct xcptcontext *xcp = &tcb->xcp;
  uintptr_t topstack;

  memset(xcp, 0, sizeof(struct xcptcontext));

  if (tcb->pid == IDLE_PROCESS_ID)
    {
      tcb->stack_alloc_ptr = (FAR void *)((uintptr_t)g_idle_topstack -
                                          CONFIG_IDLETHREAD_STACKSIZE);
      tcb->stack_base_ptr  = tcb->stack_alloc_ptr;
      tcb->adj_stack_size  = CONFIG_IDLETHREAD_STACKSIZE;

#ifdef CONFIG_STACK_COLORATION
      hexagon_stack_color(tcb->stack_alloc_ptr, 0);
#endif
      return;
    }

  topstack  = STACKFRAME_ALIGN_DOWN((uintptr_t)tcb->stack_base_ptr +
                                    tcb->adj_stack_size);
  xcp->regs = (uintptr_t *)(topstack - XCPTCONTEXT_SIZE);
  memset(xcp->regs, 0, XCPTCONTEXT_SIZE);

  xcp->regs[REG_SP]  = topstack;
  xcp->regs[REG_PC]  = (uintptr_t)tcb->start;
  xcp->regs[REG_GSR] = HEXAGON_GSR_IE;
}
