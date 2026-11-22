// SPDX-License-Identifier: GPL-2.0-only
/*
 * Boot stall deadman for bring-up.
 *
 * Panics a fixed time after boot unless cancelled, so a silent stall ends
 * in a watchdog warm reset with the log kept in ramoops. A forced key
 * reset is a cold PMIC reset and loses it. Platform devices still waiting
 * in deferred probe are listed first.
 *
 * deadman.secs=<n> on the command line arms it; writing 0 to
 * /sys/module/deadman/parameters/secs cancels it.
 *
 * deadman.powerkey=<n> panics the same way once KEY_POWER has been held
 * for n seconds, to end a hang by hand without the cold key reset.
 *
 * While armed, a restart request panics as well, so a reboot issued by
 * userspace during boot keeps its log.
 */

#include <linux/init.h>
#include <linux/input.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>
#include <linux/platform_device.h>
#include <linux/rcupdate.h>
#include <linux/reboot.h>
#include <linux/sched.h>
#include <linux/sched/debug.h>
#include <linux/slab.h>
#include <linux/workqueue.h>

#include "../base/base.h"

static unsigned int secs;
static bool armed;

static unsigned int powerkey;
module_param(powerkey, uint, 0644);

static int deadman_show_deferred(struct device *dev, void *data)
{
	/* Unlocked peek; the system is about to panic anyway */
	if (dev->p && !list_empty(&dev->p->deferred_probe))
		pr_emerg("deadman: deferred: %s\n", dev_name(dev));

	return 0;
}

static void deadman_dump(void)
{
	struct task_struct *init;

	bus_for_each_dev(&platform_bus_type, NULL, NULL, deadman_show_deferred);

	rcu_read_lock();
	init = find_task_by_vpid(1);
	if (init)
		sched_show_task(init);
	rcu_read_unlock();

	show_state_filter(TASK_UNINTERRUPTIBLE);
}

static void deadman_fire(struct work_struct *work)
{
	pr_emerg("deadman: boot did not finish within %u s\n", secs);
	deadman_dump();
	panic("deadman: boot stall");
}

static DECLARE_DELAYED_WORK(deadman_work, deadman_fire);

static void deadman_powerkey_fire(struct work_struct *work)
{
	pr_emerg("deadman: power key held for %u s\n", powerkey);
	deadman_dump();
	panic("deadman: power key");
}

static DECLARE_DELAYED_WORK(powerkey_work, deadman_powerkey_fire);

/*
 * The bootloader keeps ramoops only across a crash, so a restart requested
 * while the boot is still armed is turned into a panic.
 */
static int deadman_reboot(struct notifier_block *nb, unsigned long action,
			  void *data)
{
	if (action != SYS_RESTART || !secs)
		return NOTIFY_DONE;

	pr_emerg("deadman: restart '%s' during boot\n",
		 data ? (char *)data : "");
	deadman_dump();
	panic("deadman: restart during boot");
}

static struct notifier_block deadman_reboot_nb = {
	.notifier_call = deadman_reboot,
};

static void deadman_input_event(struct input_handle *handle,
				unsigned int type, unsigned int code, int value)
{
	if (type != EV_KEY || code != KEY_POWER || !powerkey)
		return;

	if (value == 1)
		schedule_delayed_work(&powerkey_work, powerkey * HZ);
	else if (value == 0)
		cancel_delayed_work(&powerkey_work);
}

static int deadman_input_connect(struct input_handler *handler,
				 struct input_dev *dev,
				 const struct input_device_id *id)
{
	struct input_handle *handle;
	int ret;

	handle = kzalloc(sizeof(*handle), GFP_KERNEL);
	if (!handle)
		return -ENOMEM;

	handle->dev = dev;
	handle->handler = handler;
	handle->name = "deadman";

	ret = input_register_handle(handle);
	if (ret)
		goto err_free;

	ret = input_open_device(handle);
	if (ret)
		goto err_unregister;

	return 0;

err_unregister:
	input_unregister_handle(handle);
err_free:
	kfree(handle);
	return ret;
}

static void deadman_input_disconnect(struct input_handle *handle)
{
	input_close_device(handle);
	input_unregister_handle(handle);
	kfree(handle);
}

static const struct input_device_id deadman_input_ids[] = {
	{
		.flags = INPUT_DEVICE_ID_MATCH_EVBIT |
			 INPUT_DEVICE_ID_MATCH_KEYBIT,
		.evbit = { BIT_MASK(EV_KEY) },
		.keybit = { [BIT_WORD(KEY_POWER)] = BIT_MASK(KEY_POWER) },
	},
	{ },
};

static struct input_handler deadman_input_handler = {
	.event = deadman_input_event,
	.connect = deadman_input_connect,
	.disconnect = deadman_input_disconnect,
	.name = "deadman",
	.id_table = deadman_input_ids,
};

static int deadman_set(const char *val, const struct kernel_param *kp)
{
	int ret = param_set_uint(val, kp);

	if (ret || !armed)
		return ret;

	cancel_delayed_work_sync(&deadman_work);
	if (secs)
		schedule_delayed_work(&deadman_work, secs * HZ);
	else
		pr_info("deadman: cancelled\n");

	return 0;
}

static const struct kernel_param_ops deadman_ops = {
	.set = deadman_set,
	.get = param_get_uint,
};
module_param_cb(secs, &deadman_ops, &secs, 0644);

static int __init deadman_init(void)
{
	armed = true;
	if (secs) {
		pr_info("deadman: armed for %u s\n", secs);
		schedule_delayed_work(&deadman_work, secs * HZ);
		register_reboot_notifier(&deadman_reboot_nb);
	}

	return 0;
}
core_initcall(deadman_init);

static int __init deadman_input_init(void)
{
	if (!powerkey)
		return 0;

	pr_info("deadman: power key panic after %u s\n", powerkey);
	return input_register_handler(&deadman_input_handler);
}
subsys_initcall_sync(deadman_input_init);
