

#ifndef __LLCC_QCOM__
#define __LLCC_QCOM__


struct llcc_slice_desc {
	int llcc_slice_id;
	size_t llcc_slice_size;
	struct device *dev;
};


struct llcc_slice_config {
	const char *name;
	int usecase_id;
	int slice_id;
	u32 max_cap;
	u32 priority;
	bool fixed_size;
	u32 bonus_ways;
	u32 res_ways;
	u32 cache_mode;
	u32 probe_target_ways;
	bool dis_cap_alloc;
	bool retain_on_pc;
	u32 activate_on_init;
};

#ifdef CONFIG_QCOM_LLCC

struct llcc_slice_desc *llcc_slice_getd(struct device *dev, const char *name);


void llcc_slice_putd(struct llcc_slice_desc *desc);


int llcc_get_slice_id(struct llcc_slice_desc *desc);


size_t llcc_get_slice_size(struct llcc_slice_desc *desc);


int llcc_slice_activate(struct llcc_slice_desc *desc);


int llcc_slice_deactivate(struct llcc_slice_desc *desc);


int qcom_llcc_probe(struct platform_device *pdev,
		      const struct llcc_slice_config *table, u32 sz);

int qcom_llcc_remove(struct platform_device *pdev);
#else
static inline struct llcc_slice_desc *llcc_slice_getd(struct device *dev,
			const char *name)
{
	return NULL;
}

static inline void llcc_slice_putd(struct llcc_slice_desc *desc)
{

};

static inline int llcc_get_slice_id(struct llcc_slice_desc *desc)
{
	return -EINVAL;
}

static inline size_t llcc_get_slice_size(struct llcc_slice_desc *desc)
{
	return 0;
}
static inline int llcc_slice_activate(struct llcc_slice_desc *desc)
{
	return -EINVAL;
}

static inline int llcc_slice_deactivate(struct llcc_slice_desc *desc)
{
	return -EINVAL;
}
static inline int qcom_llcc_probe(struct platform_device *pdev,
		      const struct llcc_slice_config *table, u32 sz)
{
	return -ENODEV;
}

static inline int qcom_llcc_remove(struct platform_device *pdev)
{
	return -ENODEV;
}
#endif

#endif
