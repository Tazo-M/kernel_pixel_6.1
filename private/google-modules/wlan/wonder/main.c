/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Google Wonder WiFi Virtual Soft-MAC Driver
 *
 * Main entry point for the Wonder driver module. This file handles the
 * initialization and cleanup of the driver, locating the physical
 * network device and kicking off the mac80211 registration process.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/netdevice.h>

#include "core.h"
#include "mac80211.h"
#include "wonder_log.h"

/* Module parameter for setting the physical device name */
module_param(physical_name, charp, 0444);
MODULE_PARM_DESC(physical_name, "Interface name to use (e.g., wlan0, radiotap0, ...)");

static int __init wonder_init_module(void)
{
	struct wonder_data *wonder;

	wonder_info("Bind physical device %s\n", physical_name);
	wonder = wonder_mac80211_init();
	if (!wonder)
		return -ENODEV;
	return wonder_debugfs_init(wonder);
}

static void __exit wonder_exit_module(void)
{
	wonder_debugfs_exit();
	wonder_mac80211_exit();
	wonder_info("Wonder Virtual Soft-MAC Driver unloaded.\n");
}

module_init(wonder_init_module);
module_exit(wonder_exit_module);

MODULE_DESCRIPTION("Google Wonder Virtual mac80211 Driver");
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Google Pixel WiFi Team");