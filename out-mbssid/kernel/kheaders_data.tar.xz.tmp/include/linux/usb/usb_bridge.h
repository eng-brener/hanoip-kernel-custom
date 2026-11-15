


#ifndef __LINUX_USB_BRIDGE_H__
#define __LINUX_USB_BRIDGE_H__

#include <linux/netdevice.h>
#include <linux/usb.h>

#define MAX_INST_NAME_LEN 40

enum bridge_id {
	USB_BRIDGE_QDSS,
	USB_BRIDGE_DPL,
	USB_BRIDGE_EDL,
	USB_BRIDGE_DIAG,
	MAX_BRIDGE_DEVICES,
};

static int bridge_name_to_id(const char *name)
{
	if (!name)
		goto fail;

	if (!strncasecmp(name, "qdss", MAX_INST_NAME_LEN))
		return USB_BRIDGE_QDSS;
	if (!strncasecmp(name, "dpl", MAX_INST_NAME_LEN))
		return USB_BRIDGE_DPL;
	if (!strncasecmp(name, "edl", MAX_INST_NAME_LEN))
		return USB_BRIDGE_EDL;
	if (!strncasecmp(name, "diag", MAX_INST_NAME_LEN))
		return USB_BRIDGE_DIAG;

fail:
	return -EINVAL;
}

static int bridge_id_to_protocol(enum bridge_id id)
{
	switch (id) {
	case USB_BRIDGE_QDSS:
		return 0x70;
	case USB_BRIDGE_DPL:
		return 0x80;
	case USB_BRIDGE_EDL:
		return 0x10;
	case USB_BRIDGE_DIAG:
		return 0x30;
	default:
		return -EINVAL;
	}
}

struct bridge_ops {
	int (*send_pkt)(void *, void *, size_t actual);

	
	void (*unthrottle_tx)(void *);
};

#define TX_THROTTLED BIT(0)
#define RX_THROTTLED BIT(1)

struct bridge {
	
	void *ctx;

	
	unsigned int ch_id;

	
	char *name;

	
	unsigned long flags;

	
	struct bridge_ops ops;
};


struct timestamp_info {
	struct data_bridge	*dev;

	unsigned int		created;
	unsigned int		rx_queued;
	unsigned int		rx_done;
	unsigned int		rx_done_sent;
	unsigned int		tx_queued;
};


#define DBG_DATA_MSG	128UL


#define DBG_DATA_MAX	32UL


struct timestamp_buf {
	char		(buf[DBG_DATA_MAX])[DBG_DATA_MSG];   
	unsigned int	idx;   
	rwlock_t	lck;   
};

#if defined(CONFIG_USB_QTI_MDM_DATA_BRIDGE) ||	\
	defined(CONFIG_USB_QTI_MDM_DATA_BRIDGE_MODULE)


int data_bridge_open(struct bridge *brdg);
void data_bridge_close(unsigned int id);
int data_bridge_write(unsigned int id, struct sk_buff *skb);
int data_bridge_unthrottle_rx(unsigned int id);

#else

static inline int __maybe_unused data_bridge_open(struct bridge *brdg)
{
	return -ENODEV;
}

static inline void __maybe_unused data_bridge_close(unsigned int id) { }

static inline int __maybe_unused data_bridge_write(unsigned int id,
					    struct sk_buff *skb)
{
	return -ENODEV;
}

static inline int __maybe_unused data_bridge_unthrottle_rx(unsigned int id)
{
	return -ENODEV;
}

#endif

#endif
