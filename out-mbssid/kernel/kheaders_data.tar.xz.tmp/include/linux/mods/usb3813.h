

#ifndef USB3813_H__
#define USB3813_H__

#include <linux/mods/usb_ext_bridge.h>
#include <linux/i2c.h>

#ifdef CONFIG_USB3813
extern int usb3813_enable_hub(struct i2c_client *client,
			bool enable,
			enum usb_ext_path path);
#else
static inline int usb3813_enable_hub(struct i2c_client *client,
			bool enable,
			enum usb_ext_path path)
{ return 0; }
#endif

#endif
