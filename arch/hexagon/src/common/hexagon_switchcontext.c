/****************************************************************************
 * arch/hexagon/src/common/hexagon_switchcontext.c
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <nuttx/arch.h>
#include <nuttx/sched.h>

#include "sched/sched.h"
#include "hexagon_internal.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: hexagon_doswitch
 *
 * Description:
 *   Called by hexagon_switchcontext() with the frame of the running task.
 *   Returns the frame of the task to run.
 *
 ****************************************************************************/

uintptr_t *hexagon_doswitch(uintptr_t *regs)
{
  struct tcb_s **running_task = &g_running_tasks[this_cpu()];
  struct tcb_s *tcb;

  (*running_task)->xcp.regs = regs;

  up_set_interrupt_context(true);
  tcb = this_task();
  restore_critical_section(tcb, this_cpu());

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
 * Name: hexagon_restore_task
 *
 * Description:
 *   Restore the frame of this_task() without saving the running context:
 *   used when the running task exits or returns from signal delivery.
 *
 ****************************************************************************/

void hexagon_restore_task(void)
{
  struct tcb_s **running_task = &g_running_tasks[this_cpu()];
  struct tcb_s *tcb = this_task();
  uintptr_t *regs;

  up_irq_save();
  up_set_interrupt_context(true);
  restore_critical_section(tcb, this_cpu());

  nxsched_switch_context(*running_task, tcb);
  *running_task = tcb;

  up_set_interrupt_context(false);

  regs = tcb->xcp.regs;
  tcb->xcp.regs = NULL;
  hexagon_fullcontextrestore(regs);
}

/****************************************************************************
 * Name: up_switch_context
 *
 * Description:
 *   In interrupt context the event exit path restores the frame of
 *   this_task().
 *
 ****************************************************************************/

void up_switch_context(FAR struct tcb_s *tcb, FAR struct tcb_s *rtcb)
{
  if (!up_interrupt_context())
    {
      hexagon_switchcontext();
    }
}
