/****************************************************************************
 * arch/hexagon/include/syscall.h
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 ****************************************************************************/

/* This file should never be included directly but, rather, only indirectly
 * through include/syscall.h or include/sys/sycall.h
 */

#ifndef __ARCH_HEXAGON_INCLUDE_SYSCALL_H
#define __ARCH_HEXAGON_INCLUDE_SYSCALL_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#ifndef __ASSEMBLY__
#  include <stdint.h>
#endif

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* Only the flat build is supported and the context switch does not go
 * through a system call, so there are no reserved system call numbers.
 */

#endif /* __ARCH_HEXAGON_INCLUDE_SYSCALL_H */
