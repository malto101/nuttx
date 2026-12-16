/****************************************************************************
 * arch/hexagon/src/qemu-virt/qemu_virt_irq.c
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

#include <nuttx/arch.h>
#include <nuttx/irq.h>

#include "hexagon_internal.h"

/****************************************************************************
 * Private Data
 ****************************************************************************/

/* H2 disables an interrupt when delivering it; the enabled ones are
 * enabled again after their handler ran.
 */

static uint32_t g_irq_enabled[(NR_IRQS + 31) / 32];

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: up_irqinitialize
 ****************************************************************************/

void up_irqinitialize(void)
{
  int irq;

  for (irq = 0; irq < NR_IRQS; irq++)
    {
      hexagon_vm_intop(HEXAGON_VM_INT_GLOBDIS, irq);
    }

#ifndef CONFIG_SUPPRESS_INTERRUPTS
  up_irq_enable();
#endif
}

/****************************************************************************
 * Name: up_enable_irq
 *
 * Description:
 *   The shared interrupts need the per-CPU enable too; locen fails
 *   harmlessly for the CPU interrupts.
 *
 ****************************************************************************/

void up_enable_irq(int irq)
{
  irqstate_t flags;

  if (irq < 0 || irq >= NR_IRQS)
    {
      return;
    }

  flags = up_irq_save();
  g_irq_enabled[irq >> 5] |= UINT32_C(1) << (irq & 31);
  hexagon_vm_intop(HEXAGON_VM_INT_LOCEN, irq);
  hexagon_vm_intop(HEXAGON_VM_INT_GLOBEN, irq);
  up_irq_restore(flags);
}

/****************************************************************************
 * Name: up_disable_irq
 ****************************************************************************/

void up_disable_irq(int irq)
{
  irqstate_t flags;

  if (irq < 0 || irq >= NR_IRQS)
    {
      return;
    }

  flags = up_irq_save();
  g_irq_enabled[irq >> 5] &= ~(UINT32_C(1) << (irq & 31));
  hexagon_vm_intop(HEXAGON_VM_INT_GLOBDIS, irq);
  up_irq_restore(flags);
}

/****************************************************************************
 * Name: hexagon_irq_ack
 *
 * Description:
 *   Called with the interrupts disabled after the handler of irq ran.
 *
 ****************************************************************************/

void hexagon_irq_ack(int irq)
{
  if (g_irq_enabled[irq >> 5] & (UINT32_C(1) << (irq & 31)))
    {
      hexagon_vm_intop(HEXAGON_VM_INT_GLOBEN, irq);
    }
}

/****************************************************************************
 * Name: up_trigger_irq
 ****************************************************************************/

void up_trigger_irq(int irq, cpu_set_t cpuset)
{
  hexagon_vm_intop(HEXAGON_VM_INT_POST, irq);
}
