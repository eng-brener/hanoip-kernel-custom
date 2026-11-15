#ifndef _UAPI_MSM_ETH_H_
#define _UAPI_MSM_ETH_H_

#include <linux/types.h>


#define ETH_EVT_START 0
#define ETH_EVT_CV2X_PIPE_CONNECTED (ETH_EVT_START + 1)
#define ETH_EVT_CV2X_PIPE_DISCONNECTED (ETH_EVT_CV2X_PIPE_CONNECTED + 1)
#define ETH_EVT_CV2X_MODE_NOT_ENABLED (ETH_EVT_CV2X_PIPE_DISCONNECTED + 1)


struct eth_msg_meta {
	__u8  msg_type;
	__u8  rsvd;
	__u16 msg_len;
};

#endif 
