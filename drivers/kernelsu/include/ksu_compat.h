/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef __KSU_H_KSU_COMPAT
#define __KSU_H_KSU_COMPAT

#include <linux/version.h>
#include <linux/uaccess.h>
#include <linux/task_work.h>

#ifndef TWA_RESUME
#define TWA_RESUME true
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 8, 0)
#ifndef copy_from_kernel_nofault
static inline long copy_from_kernel_nofault(void *dst, const void *src, size_t size)
{
    return probe_kernel_read(dst, src, size);
}
#endif

#ifndef copy_to_kernel_nofault
static inline long copy_to_kernel_nofault(void *dst, const void *src, size_t size)
{
    return probe_kernel_write(dst, src, size);
}
#endif

#ifndef copy_from_user_nofault
static inline long copy_from_user_nofault(void *dst, const void __user *src, size_t size)
{
    return probe_user_read(dst, src, size);
}
#endif

#ifndef copy_to_user_nofault
static inline long copy_to_user_nofault(void __user *dst, const void *src, size_t size)
{
    return probe_user_write(dst, src, size);
}
#endif
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 9, 0)
#ifndef symtab_search
#define symtab_search(s, name) hashtab_search((s)->table, name)
#endif
#ifndef symtab_insert
#define symtab_insert(s, name, datum) hashtab_insert((s)->table, name, datum)
#endif
#endif

#endif
