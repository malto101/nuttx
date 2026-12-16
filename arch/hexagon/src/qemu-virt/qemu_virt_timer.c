/****************************************************************************
 * arch/hexagon/src/qemu-virt/qemu_virt_timer.c
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <stdbool.h>
#include <stdint.h>

#include <nuttx/arch.h>
#include <nuttx/irq.h>
#include <nuttx/timers/arch_alarm.h>
#include <nuttx/timers/oneshot.h>

#include "hexagon_internal.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Keep the deadline in ns (ticks * resolution) far from overflowing */

#define VIRT_TIMER_MAX_DELAY  UINT32_MAX

/****************************************************************************
 * Private Types
 ****************************************************************************/

struct virt_timer_s
{
  struct oneshot_lowerhalf_s lower;
  uint64_t res;       /* Timeout units (ns) per UTIMER tick */
  bool     armed;     /* A timeout interrupt is expected */
};

/****************************************************************************
 * Private Function Prototypes
 ****************************************************************************/

static clkcnt_t virt_timer_current(FAR struct oneshot_lowerhalf_s *lower);
static void virt_timer_start(FAR struct oneshot_lowerhalf_s *lower,
                             clkcnt_t delay);
static void virt_timer_start_absolute(FAR struct oneshot_lowerhalf_s *lower,
                                      clkcnt_t cnt);
static void virt_timer_cancel(FAR struct oneshot_lowerhalf_s *lower);
static clkcnt_t virt_timer_max_delay(FAR struct oneshot_lowerhalf_s *lower);

/****************************************************************************
 * Private Data
 ****************************************************************************/

static const struct oneshot_operations_s g_virt_timer_ops =
{
  .current        = virt_timer_current,
  .start          = virt_timer_start,
  .start_absolute = virt_timer_start_absolute,
  .cancel         = virt_timer_cancel,
  .max_delay      = virt_timer_max_delay,
};

static struct virt_timer_s g_virt_timer =
{
  .lower.ops = &g_virt_timer_ops,
};

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static clkcnt_t virt_timer_current(FAR struct oneshot_lowerhalf_s *lower)
{
  return hexagon_utimer();
}

/* H2 drops a deadline that already passed, so the interrupt is posted by
 * hand then.  A deadline passing just after the check may raise it twice;
 * the armed flag absorbs the second one.
 */

static void virt_timer_start_absolute(FAR struct oneshot_lowerhalf_s *lower,
                                      clkcnt_t expected)
{
  FAR struct virt_timer_s *priv = (FAR struct virt_timer_s *)lower;
  irqstate_t flags;
  uint64_t now;

  flags = up_irq_save();

  now = hexagon_utimer();
  if (expected > now + VIRT_TIMER_MAX_DELAY)
    {
      expected = now + VIRT_TIMER_MAX_DELAY;
    }

  priv->armed = true;
  hexagon_vm_timerop(HEXAGON_VM_TIMER_SETTIMEOUT, expected * priv->res);

  if (hexagon_utimer() >= expected)
    {
      hexagon_vm_intop(HEXAGON_VM_INT_POST, HEXAGON_IRQ_TIMER);
    }

  up_irq_restore(flags);
}

static void virt_timer_start(FAR struct oneshot_lowerhalf_s *lower,
                             clkcnt_t delay)
{
  virt_timer_start_absolute(lower, hexagon_utimer() + delay);
}

static void virt_timer_cancel(FAR struct oneshot_lowerhalf_s *lower)
{
  FAR struct virt_timer_s *priv = (FAR struct virt_timer_s *)lower;

  priv->armed = false;
}

static clkcnt_t virt_timer_max_delay(FAR struct oneshot_lowerhalf_s *lower)
{
  return VIRT_TIMER_MAX_DELAY;
}

static int virt_timer_interrupt(int irq, FAR void *context, FAR void *arg)
{
  FAR struct virt_timer_s *priv = arg;

  if (priv->armed)
    {
      priv->armed = false;
      oneshot_process_callback(&priv->lower);
    }

  return OK;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: up_timer_initialize
 *
 * Description:
 *   The H2 virtual timer as the oneshot timer of arch_alarm.  The counter
 *   is UTIMER; timeouts are absolute, in units of the timer resolution.
 *
 ****************************************************************************/

void up_timer_initialize(void)
{
  FAR struct virt_timer_s *priv = &g_virt_timer;
  uint64_t freq;

  freq      = hexagon_vm_timerop(HEXAGON_VM_TIMER_GETFREQ, 0);
  priv->res = hexagon_vm_timerop(HEXAGON_VM_TIMER_GETRES, 0);
  DEBUGASSERT(freq != 0 && priv->res != 0);

  oneshot_count_init(&priv->lower, (uint32_t)(freq / priv->res));

  irq_attach(HEXAGON_IRQ_TIMER, virt_timer_interrupt, priv);
  up_enable_irq(HEXAGON_IRQ_TIMER);

  up_alarm_set_lowerhalf(&priv->lower);
}
