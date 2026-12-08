/*
 * Copyright (C) Devin Huang, 2026. ALL RIGHTS RESERVED.
 * See file LICENSE for terms.
 */

#if defined(__linux__)
#  include <sys/syscall.h>

/* Simulate older headers before the UCX header selects the syscall numbers. */
#  undef SYS_pidfd_open
#  undef SYS_pidfd_getfd
#  undef __NR_pidfd_open
#  undef __NR_pidfd_getfd
#endif

#include <ucs/sys/pidfd_def.h>

#if defined(__linux__) && defined(__LP64__) && \
    (defined(__x86_64__) || defined(__aarch64__))
static_assert(UCS_SYS_HAVE_PIDFD, "pidfd fallback must be enabled");
static_assert(UCS_SYS_PIDFD_OPEN == 434, "incorrect pidfd_open number");
static_assert(UCS_SYS_PIDFD_GETFD == 438, "incorrect pidfd_getfd number");
#else
static_assert(!UCS_SYS_HAVE_PIDFD, "pidfd fallback must be disabled");
#endif
