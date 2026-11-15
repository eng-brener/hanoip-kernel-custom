

#ifndef __LINUX_BLUETOOTH_POWER_H
#define __LINUX_BLUETOOTH_POWER_H


struct bt_power_vreg_data {
	
	struct regulator *reg;
	
	const char *name;
	
	unsigned int low_vol_level;
	unsigned int high_vol_level;
	
	unsigned int load_uA;
	
	bool set_voltage_sup;
	
	bool is_enabled;
};

struct bt_power_clk_data {
	
	struct clk *clk;
	
	const char *name;
	
	bool is_enabled;
};


struct bluetooth_power_platform_data {
	
	int bt_gpio_sys_rst;
	
	int bt_gpio_3p3_en;
	
	int bt_gpio_1p3_en;
	struct device *slim_dev;
	
	struct bt_power_vreg_data *vreg_info;
	
	struct bt_power_clk_data *bt_chip_clk;
	
	int (*bt_power_setup)(int);
};

int bt_register_slimdev(struct device *dev);
int get_chipset_version(void);

#define BT_CMD_SLIM_TEST		0xbfac
#define BT_CMD_PWR_CTRL			0xbfad
#define BT_CMD_CHIPSET_VERS		0xbfae
#endif 
