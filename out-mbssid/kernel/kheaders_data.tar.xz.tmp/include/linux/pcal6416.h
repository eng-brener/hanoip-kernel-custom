#ifndef __PCAL6416_H__
#define __PCAL6416_H__


#include <linux/regmap.h>
#include <linux/cdev.h>
#include <linux/i2c.h>
#include <linux/gpio.h>

#define PCAL_DEVICE_NAME "pcal6416"

#define	PCAL6416_REG_ID					0x00

#define	PCAL6416_REG_INPUT_VAL			0x00
#define	PCAL6416_REG_OUTPUT_VAL			0x02
#define	PCAL6416_REG_CONFIG				0x06
#define	PCAL6416_REG_OUTPUT_DRV			0x40
#define	PCAL6416_REG_INPUT_LATCH			0x44
#define	PCAL6416_REG_PULL_EN				0x46
#define	PCAL6416_REG_PULL_SEL				0x48
#define	PCAL6416_REG_INT_MASK			0x4A
#define	PCAL6416_REG_INT_STATUS			0x4C
#define	PCAL6416_REG_OUTPUT_CONTROL	0x4F



#define REGISTER_BIT_NUM		8
#define FIND_IO_GROUP(pin)		((pin) / REGISTER_BIT_NUM)
#define FIND_IO_BIT(pin)			((pin) % REGISTER_BIT_NUM)
#define IO_REGISTER(reg, pin)		((reg) + FIND_IO_GROUP(pin))

struct pcal6416_data {
	struct i2c_client *i2c_client;
	struct device *dev;
	struct regmap *mpRegmap;
	struct gpio_chip	gpio_chip;
	unsigned char *all_gpio_config;
	unsigned char chip_registered;
	int gpio_num;
	int reset_gpio;
};

enum GPIO_DIRECTION {
	GPIO_OUT = 0,
	GPIO_IN
};

#endif
