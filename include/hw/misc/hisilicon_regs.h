#ifndef HISILICON_REGS_H
#define HISILICON_REGS_H

#include "qemu/osdep.h"
#include "hw/i2c/arm_sbcon_i2c.h"
#include "hw/register.h"
#include "hw/irq.h"
#include "qemu/log.h"
#include "sysemu/runstate.h"


#define TYPE_HI_CRG "hisilicon.crg"
#define TYPE_HI_SYS "hisilicon.sys"
#define TYPE_HI_PMC "hisilicon.pmc"
#define TYPE_HI_DDRC "hisilicon.ddrc"
#define TYPE_HI_DDR_TEST "hisilicon.ddrtest"
#define TYPE_HI_MISC "hisilicon.misc"
#define TYPE_HI_IO_MUX "hisilicon.io_mux"
#define TYPE_HI_IO_CTR "hisilicon.io_ctr"
#define TYPE_HI_USB_OHCI "hisilicon.usb_ohci"
#define TYPE_HI_SDIO0 "hisilicon.sdio0"

#define HI_DDR_TEST_ERR_DEBUG   1
#define HI_SYS_ERR_DEBUG        1
#define HI_CRG_ERR_DEBUG        1
#define HI_DDRC_ERR_DEBUG       1
#define HI_PMC_ERR_DEBUG        1
#define HI_MISC_ERR_DEBUG       1
#define HI_IO_MUX_ERR_DEBUG     1
#define HI_IO_CTR_ERR_DEBUG     1
#define HI_USB_OHCI_ERR_DEBUG   1
#define HI_SDIO0_ERR_DEBUG      1

#endif /* HISILICON_REGS_H */
