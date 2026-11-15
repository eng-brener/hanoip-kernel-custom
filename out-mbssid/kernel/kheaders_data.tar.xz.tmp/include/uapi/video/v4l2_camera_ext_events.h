

#ifndef __V4L2_CAMERA_EXT_EVENTS_H
#define __V4L2_CAMERA_EXT_EVENTS_H

#include <linux/videodev2.h>
#include "v4l2_camera_ext_defs.h"

#define V4L2_CAMERA_EXT_EVENT_TYPE (V4L2_EVENT_PRIVATE_START + 0x00001000)



struct v4l2_camera_ext_event {
	int type; 
	union {
		uint32_t error_code;
	};
};

#endif 
