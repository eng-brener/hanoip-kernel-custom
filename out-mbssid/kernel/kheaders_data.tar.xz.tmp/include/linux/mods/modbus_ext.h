

#ifndef MODBUS_EXT_H__
#define MODBUS_EXT_H__

enum modbus_ext_protocol {
	MODBUS_PROTO_USB_SS,
	MODBUS_PROTO_MPHY,
	MODBUS_PROTO_I2S,
	MODBUS_PROTO_INVALID,
};

struct modbus_ext_status {
	bool active;
	enum modbus_ext_protocol proto;
};

#if defined(CONFIG_MODS_MODBUS_EXT) || defined(CONFIG_MODS_MODBUS_SWITCH)
extern void modbus_ext_set_state(const struct modbus_ext_status *status);
#else
static inline void modbus_ext_set_state(const struct modbus_ext_status *status)
{}
#endif

#endif
