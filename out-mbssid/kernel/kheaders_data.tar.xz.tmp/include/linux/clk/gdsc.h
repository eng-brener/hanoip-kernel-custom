

#ifndef __GDSC_H
#define __GDSC_H

#include <linux/regulator/consumer.h>


void gdsc_allow_clear_retention(struct regulator *regulator);

#endif
