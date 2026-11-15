

#ifndef _UAPI_NTAGINFO_H_
#define _UAPI_NTAGINFO_H_

#include <linux/ioctl.h>

#define NTAG_FD_STATE           _IOW(0xE9, 0x01, unsigned int)
#define NTAG_SET_OFFSET         _IOW(0xE9, 0x02, unsigned int)

#endif
