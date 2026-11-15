
#ifndef _MSM_DRM_NOTIFY_H_
#define _MSM_DRM_NOTIFY_H_

#include <linux/notifier.h>


#define MSM_DRM_EVENT_BLANK			0x01

#define MSM_DRM_EARLY_EVENT_BLANK		0x02

enum {
	
	MSM_DRM_BLANK_UNBLANK,
	
	MSM_DRM_BLANK_POWERDOWN,
};

enum msm_drm_display_id {
	
	MSM_DRM_PRIMARY_DISPLAY,
	
	MSM_DRM_EXTERNAL_DISPLAY,
	MSM_DRM_DISPLAY_MAX
};

struct msm_drm_notifier {
	enum msm_drm_display_id id;
	void *data;
};

int msm_drm_register_client(struct notifier_block *nb);
int msm_drm_unregister_client(struct notifier_block *nb);
#endif
