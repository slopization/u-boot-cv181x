// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (c) 2024, Kongyang Liu <seashell11234455@gmail.com>
 */

#include <linux/io.h>
#include <linux/mii.h>

#define REG_EPHY_TOP_WRAP_ADDR	0x03009800
#define REG_EPHY_BASE_ADDR	0x03009000

#define REG_EPHY_LED_PAD_MUX0	((u32 *)0x0300109c)
#define REG_EPHY_LED_PAD_MUX1	((u32 *)0x030010a0)
#define REG_EPHY_LED_PAD_SEL0	((u32 *)0x050270b0)
#define REG_EPHY_LED_PAD_SEL1	((u32 *)0x050270b4)

#define REG_EPHY_CTL		((u32 *)REG_EPHY_TOP_WRAP_ADDR)
#define REG_EPHY_APB_RW_SEL	((u32 *)(REG_EPHY_TOP_WRAP_ADDR + 0x4))
#define REG_PHY_ID1		((u32 *)(REG_EPHY_BASE_ADDR + 0x08))
#define REG_PHY_ID2		((u32 *)(REG_EPHY_BASE_ADDR + 0x0c))
#define REG_PHY_PAGE_SEL	((u32 *)(REG_EPHY_BASE_ADDR + 0x7c))
#define REG_PD_EN_CTL		((u32 *)(REG_EPHY_BASE_ADDR + 0x40))

static u32 *cv1800b_ephy_reg(u32 offset)
{
	return (u32 *)(REG_EPHY_BASE_ADDR + offset);
}

static void cv1800b_ephy_select_page(u16 page)
{
	writel(page << 8, REG_PHY_PAGE_SEL);
}

static void cv1800b_ephy_write_page18_filter(void)
{
	/*
	 * SG2002 shares the CV181x tuning values in the downstream driver:
	 * LPF(8, 8, 8, 8), HPF(-8, 50, -36, -8).
	 */
	writel(0x0808, cv1800b_ephy_reg(0x48));
	writel(0x0808, cv1800b_ephy_reg(0x4c));
	writel(0x32f8, cv1800b_ephy_reg(0x50));
	writel(0xf8dc, cv1800b_ephy_reg(0x54));
}

void cv1800b_ephy_init(void)
{
	/* enable direct memory access for phy register */
	writel(1, REG_EPHY_APB_RW_SEL);

	/* Match the downstream CV18xx U-Boot internal EPHY bring-up order. */
	writel(0x0900, REG_EPHY_CTL);
	writel(0x0904, REG_EPHY_CTL);

	/* switch to page 5 */
	cv1800b_ephy_select_page(5);
	writel(0x0c00, REG_PD_EN_CTL);
	writel(0x0c7e, REG_PD_EN_CTL);

	writel(0x0906, REG_EPHY_CTL);
	cv1800b_ephy_select_page(5);

	/* Seed the vendor PHY ID before Linux switches back to MDIO probing. */
	writel(0x0043, REG_PHY_ID1);
	writel(0x5649, REG_PHY_ID2);

	/*
	 * Mirror the downstream kernel driver's default analog tuning so the
	 * generic PHY path sees a fully initialized internal RMII PHY.
	 */
	writel(0x5a5a, cv1800b_ephy_reg(0x64));
	writel(0x0000, cv1800b_ephy_reg(0x54));
	writel(0x0bb0, cv1800b_ephy_reg(0x58));

	writel(0x0c10, cv1800b_ephy_reg(0x5c));
	writel(0x0003, cv1800b_ephy_reg(0x68));
	writel(0x0000, cv1800b_ephy_reg(0x54));

	cv1800b_ephy_select_page(16);
	writel(0x1000, cv1800b_ephy_reg(0x68));
	writel(0x3020, cv1800b_ephy_reg(0x6c));
	writel(0x5040, cv1800b_ephy_reg(0x70));
	writel(0x7060, cv1800b_ephy_reg(0x74));
	writel(0x1708, cv1800b_ephy_reg(0x58));
	writel(0x3827, cv1800b_ephy_reg(0x5c));
	writel(0x5748, cv1800b_ephy_reg(0x60));
	writel(0x7867, cv1800b_ephy_reg(0x64));

	cv1800b_ephy_select_page(17);
	writel(0x9080, cv1800b_ephy_reg(0x40));
	writel(0xb0a0, cv1800b_ephy_reg(0x44));
	writel(0xd0c0, cv1800b_ephy_reg(0x48));
	writel(0xf0e0, cv1800b_ephy_reg(0x4c));
	writel(0x9788, cv1800b_ephy_reg(0x50));
	writel(0xb8a7, cv1800b_ephy_reg(0x54));
	writel(0xd7c8, cv1800b_ephy_reg(0x58));
	writel(0xf8e7, cv1800b_ephy_reg(0x5c));

	cv1800b_ephy_select_page(5);
	writel(readl(cv1800b_ephy_reg(0x40)) | 0x0001, cv1800b_ephy_reg(0x40));
	writel(readl(cv1800b_ephy_reg(0x4c)) | 0x0820, cv1800b_ephy_reg(0x4c));

	cv1800b_ephy_select_page(10);
	writel(0x3e00, cv1800b_ephy_reg(0x40));
	writel(0x7864, cv1800b_ephy_reg(0x44));
	writel(0x6470, cv1800b_ephy_reg(0x48));
	writel(0x5f62, cv1800b_ephy_reg(0x4c));
	writel(0x5a5a, cv1800b_ephy_reg(0x50));
	writel(0x5458, cv1800b_ephy_reg(0x54));
	writel(0xb23a, cv1800b_ephy_reg(0x58));
	writel(0x94a0, cv1800b_ephy_reg(0x5c));
	writel(0x9092, cv1800b_ephy_reg(0x60));
	writel(0x8a8e, cv1800b_ephy_reg(0x64));
	writel(0x8688, cv1800b_ephy_reg(0x68));
	writel(0x8484, cv1800b_ephy_reg(0x6c));
	writel(0x0082, cv1800b_ephy_reg(0x70));

	cv1800b_ephy_select_page(11);
	writel(0x5252, cv1800b_ephy_reg(0x40));
	writel(0x5252, cv1800b_ephy_reg(0x44));
	writel(0x4b52, cv1800b_ephy_reg(0x48));
	writel(0x3d47, cv1800b_ephy_reg(0x4c));
	writel(0xaa99, cv1800b_ephy_reg(0x50));
	writel(0x989e, cv1800b_ephy_reg(0x54));
	writel(0x9395, cv1800b_ephy_reg(0x58));
	writel(0x9091, cv1800b_ephy_reg(0x5c));
	writel(0x8e8f, cv1800b_ephy_reg(0x60));
	writel(0x8d8e, cv1800b_ephy_reg(0x64));
	writel(0x8c8c, cv1800b_ephy_reg(0x68));
	writel(0x8b8b, cv1800b_ephy_reg(0x6c));
	writel(0x008a, cv1800b_ephy_reg(0x70));

	cv1800b_ephy_select_page(13);
	writel(0x1e0a, cv1800b_ephy_reg(0x40));
	writel(0x3862, cv1800b_ephy_reg(0x44));
	writel(0x1e62, cv1800b_ephy_reg(0x48));
	writel(0x2a08, cv1800b_ephy_reg(0x4c));
	writel(0x244c, cv1800b_ephy_reg(0x50));
	writel(0x1a44, cv1800b_ephy_reg(0x54));
	writel(0x061c, cv1800b_ephy_reg(0x58));

	cv1800b_ephy_select_page(14);
	writel(0x2d30, cv1800b_ephy_reg(0x40));
	writel(0x3470, cv1800b_ephy_reg(0x44));
	writel(0x0648, cv1800b_ephy_reg(0x48));
	writel(0x261c, cv1800b_ephy_reg(0x4c));
	writel(0x3160, cv1800b_ephy_reg(0x50));
	writel(0x2d5e, cv1800b_ephy_reg(0x54));

	cv1800b_ephy_select_page(15);
	writel(0x2922, cv1800b_ephy_reg(0x40));
	writel(0x366e, cv1800b_ephy_reg(0x44));
	writel(0x0752, cv1800b_ephy_reg(0x48));
	writel(0x2556, cv1800b_ephy_reg(0x4c));
	writel(0x2348, cv1800b_ephy_reg(0x50));
	writel(0x0c30, cv1800b_ephy_reg(0x54));

	cv1800b_ephy_select_page(16);
	writel(0x1e08, cv1800b_ephy_reg(0x40));
	writel(0x3868, cv1800b_ephy_reg(0x44));
	writel(0x1462, cv1800b_ephy_reg(0x48));
	writel(0x1a0e, cv1800b_ephy_reg(0x4c));
	writel(0x305e, cv1800b_ephy_reg(0x50));
	writel(0x2f62, cv1800b_ephy_reg(0x54));

	cv1800b_ephy_select_page(1);
	writel(readl(cv1800b_ephy_reg(0x68)) & ~0x0f00, cv1800b_ephy_reg(0x68));

	cv1800b_ephy_select_page(19);
	writel(0x0012, cv1800b_ephy_reg(0x58));
	writel(0x6848, cv1800b_ephy_reg(0x5c));

	cv1800b_ephy_select_page(18);
	cv1800b_ephy_write_page18_filter();

	cv1800b_ephy_select_page(0);
	writel(0x090e, REG_EPHY_CTL);
	writel(readl(cv1800b_ephy_reg(0x00)) | 0x0100, cv1800b_ephy_reg(0x00));

	/* switch to MDIO control */
	writel(0, REG_EPHY_APB_RW_SEL);

	/* Route the internal PHY LED outputs to the board pads. */
	writel(0x05, REG_EPHY_LED_PAD_MUX0);
	writel(0x05, REG_EPHY_LED_PAD_MUX1);
	writel(0x11111111, REG_EPHY_LED_PAD_SEL0);
	writel(0x11111111, REG_EPHY_LED_PAD_SEL1);
}
