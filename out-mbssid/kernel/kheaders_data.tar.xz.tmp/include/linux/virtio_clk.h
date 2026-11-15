

#ifndef _LINUX_VIRTIO_CLK_H
#define _LINUX_VIRTIO_CLK_H

#include <linux/types.h>
#include <linux/virtio_ids.h>
#include <linux/virtio_config.h>
#include <linux/virtio_types.h>


#define VIRTIO_CLK_F_RESET	1	
#define VIRTIO_CLK_F_NAME	2	


struct virtio_clk_config {
	__u32 num_clks;
	__u32 num_resets;
	__u8 name[20];
} __packed;


struct virtio_clk_msg {
	u8 name[40];
	__virtio32 id;
	__virtio32 type;
	__virtio32 result;
	__virtio32 data[4];
};


#define VIRTIO_CLK_T_ENABLE	0
#define VIRTIO_CLK_T_DISABLE	1
#define VIRTIO_CLK_T_SET_RATE	2
#define VIRTIO_CLK_T_GET_RATE	3
#define VIRTIO_CLK_T_ROUND_RATE	4
#define VIRTIO_CLK_T_RESET	5
#define VIRTIO_CLK_T_SET_FLAGS	6

#endif 
