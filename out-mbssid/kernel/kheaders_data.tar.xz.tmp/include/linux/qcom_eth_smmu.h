

#ifndef _QCOM_ETH_SMMU_H_
#define _QCOM_ETH_SMMU_H_

#include <linux/pci.h>


int qcom_smmu_register(struct pci_driver *pdrv);
void qcom_smmu_unregister(struct pci_driver *pdrv);


#endif // _QCOM_ETH_SMMU_H_

