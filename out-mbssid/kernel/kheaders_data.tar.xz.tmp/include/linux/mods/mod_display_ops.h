
#ifndef _MOD_DISPLAY_OPS_H_
#define _MOD_DISPLAY_OPS_H_

#ifdef __KERNEL__

struct mod_display_ops {
	int (*handle_available)(void *data);
	int (*handle_unavailable)(void *data);
	int (*handle_connect)(void *data);
	int (*handle_disconnect)(void *data);
	void *data; 
};

struct mod_display_impl_data {
	int mod_display_type;
	struct mod_display_ops *ops;
	struct list_head list;
};

#ifdef CONFIG_MOD_DISPLAY

int mod_display_register_impl(struct mod_display_impl_data *impl);

#else

static inline int mod_display_register_impl(struct mod_display_impl_data *impl)
	{ return 0; };

#endif 

#endif 

#endif 
