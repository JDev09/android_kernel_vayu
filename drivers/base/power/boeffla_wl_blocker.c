/* Boeffla wakelock blocker v1.1.0 */
#include <linux/module.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/device.h>
#include <linux/miscdevice.h>
#include <linux/printk.h>
#include <linux/boeffla_wl_blocker.h>
#include <linux/string.h>

char list_wl[LENGTH_LIST_WL] = {0};
char list_wl_default[LENGTH_LIST_WL_DEFAULT] = {0};

static void build_search_string(char *list1, char *list2)
{
	sprintf(list_wl_search, ";%s;%s;", list1, list2);
	if (strlen(list_wl_search) > 5)
		wl_blocker_active = true;
	else
		wl_blocker_active = false;
}

static ssize_t wakelock_blocker_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	return sprintf(buf, "%s\n", list_wl);
}

static ssize_t wakelock_blocker_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t n)
{
	if (n >= LENGTH_LIST_WL)
		return -EINVAL;
	sscanf(buf, "%s", list_wl);
	build_search_string(list_wl_default, list_wl);
	return n;
}

static ssize_t wakelock_blocker_default_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	return sprintf(buf, "%s\n", list_wl_default);
}

static ssize_t wakelock_blocker_default_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t n)
{
	if (n >= LENGTH_LIST_WL_DEFAULT)
		return -EINVAL;
	sscanf(buf, "%s", list_wl_default);
	build_search_string(list_wl_default, list_wl);
	return n;
}

static ssize_t debug_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	return sprintf(buf, "Debug: %d\nUser: %s\nDefault: %s\nSearch: %s\nActive: %d\n",
		wl_blocker_debug, list_wl, list_wl_default, list_wl_search, wl_blocker_active);
}

static ssize_t debug_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	unsigned int val;
	if (sscanf(buf, "%u", &val) != 1)
		return -EINVAL;
	wl_blocker_debug = (val == 1);
	return count;
}

static ssize_t version_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	return sprintf(buf, "%s\n", BOEFFLA_WL_BLOCKER_VERSION);
}

static DEVICE_ATTR(wakelock_blocker, 0644, wakelock_blocker_show, wakelock_blocker_store);
static DEVICE_ATTR(wakelock_blocker_default, 0644, wakelock_blocker_default_show, wakelock_blocker_default_store);
static DEVICE_ATTR(debug, 0664, debug_show, debug_store);
static DEVICE_ATTR(version, 0664, version_show, NULL);

static struct attribute *boeffla_attrs[] = {
	&dev_attr_wakelock_blocker.attr,
	&dev_attr_wakelock_blocker_default.attr,
	&dev_attr_debug.attr,
	&dev_attr_version.attr,
	NULL
};

static struct attribute_group boeffla_group = {
	.attrs = boeffla_attrs,
};

static struct miscdevice boeffla_dev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "boeffla_wakelock_blocker",
};

static int __init boeffla_init(void)
{
	if (misc_register(&boeffla_dev))
		return 0;
	if (sysfs_create_group(&boeffla_dev.this_device->kobj, &boeffla_group) < 0) {
		printk("Boeffla WL blocker: failed sysfs\n");
		return 0;
	}
	sprintf(list_wl_default, "%s", LIST_WL_DEFAULT);
	build_search_string(list_wl_default, list_wl);
	printk("Boeffla WL blocker: %s started\n", BOEFFLA_WL_BLOCKER_VERSION);
	return 0;
}

static void __exit boeffla_exit(void)
{
	sysfs_remove_group(&boeffla_dev.this_device->kobj, &boeffla_group);
}

module_init(boeffla_init);
module_exit(boeffla_exit);