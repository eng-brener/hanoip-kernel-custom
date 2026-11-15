



#ifndef _QVM_GUEST_SHM_H
#define _QVM_GUEST_SHM_H

#ifdef __linux__
#include <linux/types.h>
#else
#include <stdint.h>
#endif


#define PCI_VID_BlackBerry_QNX	0x1C05

#define PCI_DID_QNX_GUEST_SHM	0x0001


enum guest_shm_status {
	GSS_OK,					
	GSS_UNKNOWN_FAILURE,	
	GSS_NOMEM,				
	GSS_CLIENT_MAX,			
	GSS_ILLEGAL_NAME,		
	GSS_NO_PERMISSION,		
	GSS_DOES_NOT_EXIST,		
};


#define GUEST_SHM_MAX_CLIENTS	16


#define GUEST_SHM_MAX_NAME	32


#define GUEST_SHM_SIGNATURE 0x4d534732474d5651



struct guest_shm_factory {
	uint64_t		signature; 
	uint64_t		shmem;	
	uint32_t		vector;	
	uint32_t		status; 
	uint32_t		size;	
	char			name[GUEST_SHM_MAX_NAME];	
	uint32_t		find;	
};


struct guest_shm_control {
	uint32_t		status;	
	uint32_t		idx;	
	uint32_t		notify;	
	uint32_t		detach; 
};


static inline void
guest_shm_create(volatile struct guest_shm_factory *const __factory, unsigned const __size) {
	
	asm volatile( "" ::: "memory");
	__factory->size = __size;
	asm volatile( "" ::: "memory");
}


static inline void
guest_shm_find(volatile struct guest_shm_factory *const __factory, unsigned const __find_num) {
	
	asm volatile( "" ::: "memory");
	__factory->find = __find_num;
	asm volatile( "" ::: "memory");
}

#endif

#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION("$URL$ $Rev$")
#endif
