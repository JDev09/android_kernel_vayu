// SPDX-License-Identifier: GPL-2.0
/*
 * Author: Chad Froebel <chadfroebel@gmail.com>
 * Port to cheeseburger: engstk <eng.stk@sapo.pt>
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 */

/*
 * Possible values for "force_fast_charge" are:
 *
 *   0 - Disabled
 *   1 - Force faster charge (up to 900mA in USB 2.0 mode)
 *
 * Enable:  echo 1 > /sys/kernel/fast_charge/force_fast_charge
 * Disable: echo 0 > /sys/kernel/fast_charge/force_fast_charge
 */

#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/fastchg.h>
#include <linux/string.h>
#include <linux/module.h>
#include <linux/kernel.h>

int force_fast_charge = 1;

static int __init get_fastcharge_opt(char *ffc)
{
	if (!strcmp(ffc, "0"))
		force_fast_charge = 0;
	else if (!strcmp(ffc, "1"))
		force_fast_charge = 1;
	else
		force_fast_charge = 0;

	return 1;
}
__setup("ffc=", get_fastcharge_opt);

static ssize_t force_fast_charge_show(struct kobject *kobj,
				      struct kobj_attribute *attr, char *buf)
{
	return sprintf(buf, "%d\n", force_fast_charge);
}

static ssize_t force_fast_charge_store(struct kobject *kobj,
				       struct kobj_attribute *attr,
				       const char *buf, size_t count)
{
	int val;

	if (kstrtoint(buf, 0, &val) < 0)
		return -EINVAL;

	force_fast_charge = !!val;

	return count;
}

static struct kobj_attribute force_fast_charge_attribute =
	__ATTR(force_fast_charge, 0664, force_fast_charge_show,
	       force_fast_charge_store);

static struct attribute *force_fast_charge_attrs[] = {
	&force_fast_charge_attribute.attr,
	NULL,
};

static struct attribute_group force_fast_charge_attr_group = {
	.attrs = force_fast_charge_attrs,
};

static struct kobject *force_fast_charge_kobj;

static int __init force_fast_charge_init(void)
{
	int ret;

	force_fast_charge_kobj = kobject_create_and_add("fast_charge",
							kernel_kobj);
	if (!force_fast_charge_kobj)
		return -ENOMEM;

	ret = sysfs_create_group(force_fast_charge_kobj,
				 &force_fast_charge_attr_group);
	if (ret)
		kobject_put(force_fast_charge_kobj);

	return ret;
}
module_init(force_fast_charge_init);

static void __exit force_fast_charge_exit(void)
{
	kobject_put(force_fast_charge_kobj);
}
module_exit(force_fast_charge_exit);
