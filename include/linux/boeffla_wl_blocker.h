#ifndef _LINUX_BOEFFLA_WL_BLOCKER_H
#define _LINUX_BOEFFLA_WL_BLOCKER_H

#define BOEFFLA_WL_BLOCKER_VERSION	"1.1.0"

#define LIST_WL_DEFAULT		"qcom_rx_wakelock;wlan;wlan_wow_wl;wlan_extscan_wl;NETLINK"

#define LENGTH_LIST_WL		255
#define LENGTH_LIST_WL_DEFAULT	100
#define LENGTH_LIST_WL_SEARCH	(LENGTH_LIST_WL + LENGTH_LIST_WL_DEFAULT + 5)

/* Globals defined in kernel/power/wakelock.c */
extern char list_wl_search[LENGTH_LIST_WL_SEARCH];
extern bool wl_blocker_active;
extern bool wl_blocker_debug;

#endif /* _LINUX_BOEFFLA_WL_BLOCKER_H */