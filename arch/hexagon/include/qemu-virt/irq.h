/****************************************************************************
 * arch/hexagon/include/qemu-virt/irq.h
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 ****************************************************************************/

/* This file should never be included directly but, rather, only indirectly
 * through nuttx/irq.h
 */

#ifndef __ARCH_HEXAGON_INCLUDE_QEMU_VIRT_IRQ_H
#define __ARCH_HEXAGON_INCLUDE_QEMU_VIRT_IRQ_H

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* H2 guest virtual interrupts: 0-15 are per-CPU interrupts, 16 and up are
 * shared.  The QEMU virt L2VIC lines appear as guest IRQ line + 32.
 */

#define HEXAGON_IRQ_TIMER       12          /* H2 virtual timer */
#define HEXAGON_IRQ_L2VIC(n)    ((n) + 32)
#define HEXAGON_IRQ_UART0       HEXAGON_IRQ_L2VIC(15)

#define NR_IRQS                 64

#endif /* __ARCH_HEXAGON_INCLUDE_QEMU_VIRT_IRQ_H */
