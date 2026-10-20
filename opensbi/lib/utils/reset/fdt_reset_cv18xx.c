/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2026 OBS Packaging Maintainer
 */

#include <libfdt.h>
#include <sbi/riscv_io.h>
#include <sbi/sbi_bitops.h>
#include <sbi/sbi_ecall_interface.h>
#include <sbi/sbi_error.h>
#include <sbi/sbi_hart.h>
#include <sbi/sbi_system.h>
#include <sbi_utils/fdt/fdt_driver.h>
#include <sbi_utils/fdt/fdt_helper.h>

#define RTC_CTRL_UNLOCKKEY	0x04
#define RTC_CTRL0		0x08
#define REQ_PWR_CYC		BIT(3)

#define RTC_EN_PWR_CYC_REQ	0xC8

static unsigned long rtcsys_ctrl_addr;
static unsigned long rtcsys_core_addr;

static int cv18xx_reset_check(u32 type, u32 reason)
{
	switch (type) {
	case SBI_SRST_RESET_TYPE_COLD_REBOOT:
	case SBI_SRST_RESET_TYPE_WARM_REBOOT:
		return 255;
	}

	return 0;
}

static void cv18xx_reset(u32 type, u32 reason)
{
	(void)type;
	(void)reason;

	/*
	 * SG2002 reboot is only verified on the power-cycle request path,
	 * so map every SBI reboot request to that sequence.
	 */
	writel(1, (void *)(rtcsys_core_addr + RTC_EN_PWR_CYC_REQ));
	writel(0xAB18, (void *)(rtcsys_ctrl_addr + RTC_CTRL_UNLOCKKEY));
	writel(0xFFFF0800 | REQ_PWR_CYC,
	       (void *)(rtcsys_ctrl_addr + RTC_CTRL0));

	/* Flush the posted write before parking the hart. */
	readl((void *)(rtcsys_ctrl_addr + RTC_CTRL0));

	sbi_hart_hang();
}

static struct sbi_system_reset_device cv18xx_reset_device = {
	.name = "cv18xx-reset",
	.system_reset_check = cv18xx_reset_check,
	.system_reset = cv18xx_reset,
};

static int cv18xx_get_addr(const void *fdt, int nodeoff,
			   const char *prop, unsigned long *out_addr)
{
	int len, rc, target;
	uint64_t addr;
	const fdt32_t *val;

	val = fdt_getprop(fdt, nodeoff, prop, &len);
	if (!val || len < 4)
		return SBI_EINVAL;

	target = fdt_node_offset_by_phandle(fdt, fdt32_to_cpu(*val));
	if (target < 0)
		return SBI_EINVAL;

	rc = fdt_get_node_addr_size(fdt, target, 0, &addr, NULL);
	if (rc)
		return rc;

	*out_addr = addr;
	return 0;
}

static int cv18xx_reset_init(const void *fdt, int nodeoff,
			     const struct fdt_match *match)
{
	int rc;

	rc = cv18xx_get_addr(fdt, nodeoff, "sophgo,rtcsys-ctrl",
			     &rtcsys_ctrl_addr);
	if (rc)
		return rc;

	rc = cv18xx_get_addr(fdt, nodeoff, "sophgo,rtcsys-core",
			     &rtcsys_core_addr);
	if (rc)
		return rc;

	sbi_system_reset_add_device(&cv18xx_reset_device);
	return 0;
}

static const struct fdt_match cv18xx_reset_match[] = {
	{ .compatible = "sophgo,cv1800-reset" },
	{ },
};

const struct fdt_driver fdt_reset_cv18xx = {
	.match_table = cv18xx_reset_match,
	.init = cv18xx_reset_init,
};
