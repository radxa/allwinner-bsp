// SPDX-License-Identifier: GPL-2.0-only
/* WFI idle support for Allwinner A527. */

#include <linux/cpuidle.h>
#include <linux/init.h>
#include <linux/of.h>

#include <asm/cpuidle.h>

static __cpuidle int a527_enter_wfi(struct cpuidle_device *dev,
			  struct cpuidle_driver *drv, int index)
{
	cpu_do_idle();
	return index;
}

static struct cpuidle_driver a527_idle_driver = {
	.name = "a527_wfi",
	.states = {
		{
			.enter = a527_enter_wfi,
			.exit_latency = 1,
			.target_residency = 1,
			.name = "WFI",
			.desc = "ARM WFI",
		},
		/* The s2idle core searches for states starting at index 1. */
		{
			.enter = a527_enter_wfi,
			.enter_s2idle = a527_enter_wfi,
			.exit_latency = 1,
			.target_residency = 1,
			.name = "WFI-S2IDLE",
			.desc = "WFI with timekeeping suspended",
		},
	},
	.safe_state_index = 0,
	.state_count = 2,
};

static int __init a527_cpuidle_init(void)
{
	if (!of_machine_is_compatible("allwinner,sun55i-a527"))
		return -ENODEV;

	return cpuidle_register(&a527_idle_driver, NULL);
}
device_initcall(a527_cpuidle_init);
