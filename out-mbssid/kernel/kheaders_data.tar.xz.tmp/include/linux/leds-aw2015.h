

#ifndef __LINUX_AW2015_LED_H__
#define __LINUX_AW2015_LED_H__



struct aw2015_platform_data {
	int imax;
	int led_current;
	int rise_time_ms;
	int hold_time_ms;
	int fall_time_ms;
	int off_time_ms;
	struct aw2015_led *led;
};

#endif
