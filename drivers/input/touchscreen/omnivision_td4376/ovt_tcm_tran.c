// SPDX-License-Identifier: GPL-2.0
/*
 * Transsion tran_touch integration layer for OmniVision TD4376 (TCM SPI).
 */

#include <linux/fs.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/string.h>

#include "tran_touch_core.h"
#include "ovt_tcm_core.h"

static bool ovt_tcm_started;

static int ovt_ts_init(void)
{
	int ret;

	pr_info("omnivision_td4376: %s start\n", __func__);
	if (ovt_tcm_started)
		return 0;

	ret = zeroflash_module_init();
	if (ret < 0) {
		pr_err("omnivision_td4376: zeroflash_module_init failed: %d\n", ret);
		return ret;
	}

	ret = syna_tcm_core_init();
	if (ret < 0) {
		pr_err("omnivision_td4376: syna_tcm_core_init failed: %d\n", ret);
		zeroflash_module_exit();
		return ret;
	}

	ovt_tcm_started = true;
	pr_info("omnivision_td4376: %s done\n", __func__);
	return 0;
}

static void ovt_ts_suspend(struct device *dev)
{
	syna_tcm_tran_suspend();
}

static void ovt_ts_resume(struct device *dev)
{
	syna_tcm_tran_resume();
}

static void ovt_set_ts_mode(unsigned int mode, unsigned int val)
{
	pr_debug("omnivision_td4376: set_ts_mode mode=0x%x val=%u\n", mode, val);
}

static u8 ovt_get_firmware_version(void)
{
	struct syna_tcm_hcd *tcm_hcd = syna_tcm_get_hcd();

	if (!tcm_hcd)
		return 0;
	return (u8)(tcm_hcd->packrat_number & 0xff);
}

static u8 ovt_get_base_version(void)
{
	return ovt_get_firmware_version();
}

static int ovt_tp_selftest(void)
{
	return 0;
}

static int ovt_get_selftest_data(char *buf)
{
	return 0;
}

static int ovt_selftest_open(struct inode *inode, struct file *file)
{
	return 0;
}

static void ovt_tp_reset_level(int level)
{
	pr_info("omnivision_td4376: tp_reset_level=%d\n", level);
}

static const struct tran_gesture_chip_map ovt_gesture_maps[] = {
	{ 0x00, 0x00 },
};

static const char *ovt_support_list[] = {
	"td4376",
	NULL,
};

static struct tran_ts_controller_ops ovt_controller_ops = {
	.init = ovt_ts_init,
	.suspend = ovt_ts_suspend,
	.resume = ovt_ts_resume,
	.set_ts_mode = ovt_set_ts_mode,
	.get_firmware_version = ovt_get_firmware_version,
	.get_base_version = ovt_get_base_version,
	.get_cfg_version = NULL,
	.tp_selftest = ovt_tp_selftest,
	.get_selftest_data = ovt_get_selftest_data,
	.tran_selftest_open = ovt_selftest_open,
	.reserved = NULL,
};

static struct tran_ts_controller_ext_ops ovt_controller_ext_ops = {
	.tp_reset_level = ovt_tp_reset_level,
	.resume_by_ddi = NULL,
};

static struct tran_ts_controller ovt_td4376_controller = {
	.ic_name = NULL,
	.vendor = "omnivision",
	.gesture_maps = ovt_gesture_maps,
	.selftest_data = NULL,
	.support_list = ovt_support_list,
	.input_dev = NULL,
	.ops = &ovt_controller_ops,
	.ext_ops = &ovt_controller_ext_ops,
	.ts = NULL,
};

const char *ovt_tcm_get_fw_name(char *buf, size_t len)
{
	int id = 1;

	if (ovt_td4376_controller.ts && ovt_td4376_controller.ts->supplier)
		id = ovt_td4376_controller.ts->supplier->id;

	snprintf(buf, len, "hdl_firmware_%02d.img", id);
	return buf;
}

void ovt_tcm_notify_init_finish(void)
{
	if (ovt_td4376_controller.ts &&
	    ovt_td4376_controller.ts->tpd_ops &&
	    ovt_td4376_controller.ts->tpd_ops->controller_init_finish)
		ovt_td4376_controller.ts->tpd_ops->controller_init_finish();
}

static int __init ovt_td4376_driver_init(void)
{
	pr_info("omnivision_td4376: register tran_touch controller\n");
	register_ts_controller(&ovt_td4376_controller);
	return 0;
}

static void __exit ovt_td4376_driver_exit(void)
{
	unregister_ts_controller(&ovt_td4376_controller);
	if (ovt_tcm_started) {
		syna_tcm_core_exit();
		zeroflash_module_exit();
		ovt_tcm_started = false;
	}
}

module_init(ovt_td4376_driver_init);
module_exit(ovt_td4376_driver_exit);

MODULE_AUTHOR("OmniVision / Transsion X6882 6.12 Port");
MODULE_DESCRIPTION("OmniVision TD4376 TCM SPI Touchscreen Driver (X6882)");
MODULE_LICENSE("GPL v2");
