/****************************************************************************
 * arch/hexagon/src/common/hexagon_doirq.c
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <assert.h>
#include <stdint.h>

#include <nuttx/arch.h>
#include <nuttx/irq.h>

#include "irq/irq.h"
#include "sched/sched.h"
#include "hexagon_internal.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: hexagon_doirq
 *
 * Description:
 *   Dispatch a guest interrupt.  H2 disables the guest interrupts and the
 *   delivered interrupt itself, the interrupts do not nest.
 *
 ****************************************************************************/

uintptr_t *hexagon_doirq(int irq, uintptr_t *regs)
{
  struct tcb_s **running_task = &g_running_tasks[this_cpu()];
  struct tcb_s *tcb;

  (*running_task)->xcp.regs = regs;
  up_set_interrupt_context(true);

  irq_dispatch(irq, regs);
  hexagon_irq_ack(irq);

  tcb = this_task();
  if (*running_task != tcb)
    {
      nxsched_switch_context(*running_task, tcb);
      *running_task = tcb;
    }

  up_set_interrupt_context(false);

  regs = tcb->xcp.regs;
  tcb->xcp.regs = NULL;
  return regs;
}

/****************************************************************************
 * Name: hexagon_doevent
 *
 * Description:
 *   C part of the guest event entry.  Returns the frame to restore.
 *
 ****************************************************************************/

uintptr_t *hexagon_doevent(uintptr_t *regs, uint32_t event)
{
  if (event == HEXAGON_EVENT_INTERRUPT)
    {
      int irq = regs[REG_GSR] & HEXAGON_GSR_CAUSE;

      if (irq < NR_IRQS)
        {
          return hexagon_doirq(irq, regs);
        }

      return regs;
    }

  hexagon_exception(event, regs);
  return regs;
}
