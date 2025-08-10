#include "hw/misc/hisilicon_regs.h"

REG32(PERI_CRG0, 0x0000) // APLL configuration register 0 3-11
REG32(PERI_CRG1, 0x0004) // APLL configuration register 1 3-11
REG32(PERI_CRG4, 0x0010) // VPLL configuration register 0 3-13
REG32(PERI_CRG5, 0x0014) // VPLL configuration register 1 3-13
REG32(PERI_CRG8, 0x0020) // EPLL configuration register 0 3-15
REG32(PERI_CRG9, 0x0024) // EPLL configuration register 1 3-15
REG32(PERI_CRG10, 0x0028) // ARM9 frequency mode and reset configuration register 3-17
REG32(PERI_CRG11, 0x002C) // VICAP&MIPI CTRL and sensor clock and reset configuration register 3-17
REG32(PERI_CRG12, 0x0030) // System-on-chip (SoC) clock selection register 3-19
REG32(PERI_CRG13, 0x0034) // VOU clock and reset control register 3-20
REG32(PERI_CRG14, 0x0038) // PWM clock and reset control register 3-22
REG32(PERI_CRG16, 0x0040) // AVC clock and soft reset control register 3-23
REG32(PERI_CRG18, 0x0048) // VPSS clock and reset control register 3-24
REG32(PERI_CRG22, 0x0058) // TDE clock and soft reset control register 3-25
REG32(PERI_CRG23, 0x005C) // VGS clock and soft reset control register 3-26
REG32(PERI_CRG24, 0x0060) // JPGE clock and soft reset control register 3-27
REG32(PERI_CRG26, 0x0068) // LCD clock control register 3-28
REG32(PERI_CRG27, 0x006C) // IVE&HASH clock and soft reset control register 3-29
REG32(PERI_CRG31, 0x007C) // SAR_ADC&cipher clock and soft rese control register 3-29
REG32(PERI_CRG35, 0x008C) // AIAO clock and soft reset control register 3-30
REG32(PERI_CRG46, 0x00B8) // USB clock and soft reset control register 3-31
REG32(PERI_CRG48, 0x00C0) // FMC clock and soft reset control register 3-32
REG32(PERI_CRG49, 0x00C4) // SDIO0/1 clock and soft reset control register 3-32
REG32(PERI_CRG53, 0x00D4) // GZIP clock and soft reset control register 3-34
REG32(PERI_CRG54, 0x00D8) // DMA/DDRTEST clock and soft reset control register 3-35
REG32(PERI_CRG55, 0x00DC) // SoC SW feedback indicator register 3-36
REG32(PERI_CRG56, 0x00E0) // GZIP reset status register 3-36
REG32(PERI_CRG57, 0x00E4) // Soft reset control register for other CRG interface modules 3-37
REG32(PERI_CRG58, 0x00E8) // CRG status register 3-39
REG32(PERI_CRG59, 0x00EC) // ETH clock and soft reset control register 3-39
REG32(PERI_CRG64, 0x0100) // RSA clock and soft reset control register 3-40
REG32(PERI_CRG65, 0x0104) // Register reserved for debugging 3-41
REG32(PERI_CRG66, 0x0108) // APLL spread spectrum configuration register 3-42
REG32(PERI_CRG68, 0x0110) // VPLL spread spectrum configuration register 3-43
REG32(PERI_CRG70, 0x0118) // EPLL spread spectrum configuration register 3-44

#define R_HI_CRG_MAX (R_PERI_CRG70 + 1)

REG32(SC_CTRL,   0x0000) // System control register
REG32(SC_SYSRES, 0x0004) // System soft reset register
REG32(SOLFINT,   0x001C) // Software interrupt register
REG32(SC_LOCKEN, 0x0044) // Key register lock register
REG32(SYSSTAT,   0x008C) // System status register (PLL_LOCK)

REG32(REG_SC_SNAPSHOT_IMAGE_MAGIC, 0x00a4) // REG_SNAPSHOT_IMAGE_MAGIC
REG32(REG_SC_SNAPSHOT_IMAGE_START, 0x00a8) // REG_SNAPSHOT_IMAGE_START
REG32(REG_SC_SNAPSHOT_IMAGE_SIZE,  0x00ac) // REG_SNAPSHOT_IMAGE_SIZE

REG32(REG_SC_UNKNOWN0, 0x0090) // 0x20050090  SYSCTRL_DDR_TRAINING_CFG
REG32(REG_SC_UNKNOWN1, 0x0094) // 0x20050094  SYSCTRL_DDRT_PATTERN
REG32(REG_SC_UNKNOWN2, 0x0098) // 0x20050098  SYSCTRL_DDR_TRAINING_STAT

REG32(REG_SC_GEN0, 0x0138)
REG32(REG_SC_GEN1, 0x013c)
REG32(REG_SC_GEN2, 0x0140)
REG32(REG_SC_GEN3, 0x0144)
REG32(REG_SC_GEN4, 0x0148)
REG32(REG_SC_SVB1, 0x014c)
REG32(REG_SC_SVB2, 0x0150)
REG32(REG_SC_SVB3, 0x0154)

REG32(SCSYSID0,  0x0EE0) // Chip ID register 0 3-58
REG8(SCSYSID1,  0x0EE4) // Chip ID register 1 3-58
REG8(SCSYSID2,  0x0EE8) // Chip ID register 2 3-59
REG8(SCSYSID3,  0x0EEC) // Chip ID register 3 3-59

#define R_HI_SYS_MAX (R_SCSYSID3 + 1)
// #define R_HI_SYS_MAX (R_REG_SC_SVB3 + 1)

REG32(PERI_PMC0, 0x0000)    // PMC register 0
REG32(PERI_PMC4, 0x0010)    // PMC register 4
REG32(PERI_PMC5, 0x0014)    // PMC register 5
REG32(PERI_PMC10, 0x0028)   // Core HPM control register 1
REG32(PERI_PMC11, 0x002C)   // Core HPM status register 1
REG32(PERI_PMC12, 0x0030)   // Core HPM status register 2
REG32(PERI_PMC13, 0x0034)   // Core HPM control register 2
REG32(PERI_PMC31, 0x007C)   // HPM control register (fine 2)
REG32(PERI_PMC68, 0x0110)   // PMC register 68
REG32(PERI_PMC69, 0x0114)   // PMC register 69
REG32(PERI_PMC70, 0x0118)   // PMC register 70
REG32(PERI_PMC71, 0x011C)   // PMC register 71

#define R_HI_PMC_MAX (R_PERI_PMC71 + 1)

REG32(AXI_CONFIG,  0x0000)
REG32(AXI_CKGCFG,  0x0004)
REG32(AXI_STATUS,  0x001C)
REG32(AXI_CHCFG0,  0x0020)
REG32(AXI_CHCFG1,  0x0024)
REG32(AXI_CHCFG2,  0x0028)
REG32(AXI_CHCFG3,  0x002C)
REG32(AXI_CHCFG4,  0x0030)
REG32(AXI_CHCFG5,  0x0034)
REG32(AXI_LPCFG,   0x0038)
REG32(AXI_QOSCFG0, 0x0040)
REG32(AXI_QOSCFG1, 0x0080)
REG32(AXI_WRPRI,   0x00C0)

REG32(AXI_RDPRI,   0x0100)
REG32(AXI_WRTOUT,  0x0140)
REG32(AXI_RDTOUT,  0x0180)
REG32(AXI_OSTDCFG0, 0x0200)
REG32(AXI_OSTDCFG1, 0x0240)
REG32(AXI_OSTDCFG2, 0x0244)
REG32(AXI_OSTDSTATUS, 0x0248)
REG32(AXI_FLUX0,   0x0280)


// #define R_HI_DDRC_MAX (R_AXI_FLUX0 + 1)
#define R_HI_DDRC_MAX (0x4000)

REG32(DDR_TEST_UNKNOWN0,   0x0000)
REG32(DDR_TEST_UNKNOWN1,   0x0004)
REG32(DDR_TEST_UNKNOWN2,   0x0008)
REG32(DDR_TEST_UNKNOWN3,   0x000C)
REG32(DDR_TEST_UNKNOWN4,   0x0010)
REG32(DDR_TEST_UNKNOWN5,   0x0014)
REG32(DDR_TEST_UNKNOWN6,   0x0018)
REG32(DDR_TEST_UNKNOWN7,   0x001C)
REG32(DDR_TEST_UNKNOWN8,   0x0020)
REG32(DDR_TEST_UNKNOWN9,   0x0030)
REG32(DDR_TEST_UNKNOWN10,  0x0038)

#define R_HI_DDR_TEST_MAX (R_DDR_TEST_UNKNOWN10 + 1)

static RegisterAccessInfo hi_DDR_TEST_regs_access_info[] = {
    { .name = "DDR_TEST_UNKNOWN0", .addr = A_DDR_TEST_UNKNOWN0, .reset = 0x00000000, },
    { .name = "DDR_TEST_UNKNOWN1", .addr = A_DDR_TEST_UNKNOWN1, .reset = 0x00000000, },
    { .name = "DDR_TEST_UNKNOWN2", .addr = A_DDR_TEST_UNKNOWN2, .reset = 0x00000000, },
    { .name = "DDR_TEST_UNKNOWN3", .addr = A_DDR_TEST_UNKNOWN3, .reset = 0x00000000, },
    { .name = "DDR_TEST_UNKNOWN4", .addr = A_DDR_TEST_UNKNOWN4, .reset = 0x00000000, },
    { .name = "DDR_TEST_UNKNOWN5", .addr = A_DDR_TEST_UNKNOWN5, .reset = 0x00000000, },
    { .name = "DDR_TEST_UNKNOWN6", .addr = A_DDR_TEST_UNKNOWN6, .reset = 0x00000000, },
    { .name = "DDR_TEST_UNKNOWN7", .addr = A_DDR_TEST_UNKNOWN7, .reset = 0x00000000, },
    { .name = "DDR_TEST_UNKNOWN8", .addr = A_DDR_TEST_UNKNOWN8, .reset = 0x00000000, },
    { .name = "DDR_TEST_UNKNOWN9", .addr = A_DDR_TEST_UNKNOWN9, .reset = 0x00000000, },
    { .name = "DDR_TEST_UNKNOWN10", .addr = A_DDR_TEST_UNKNOWN10, .reset = 0x00000000, },
};

REG32(USB_OHCI_UNKNOWN0,   0x0004)
REG32(USB_OHCI_UNKNOWN1,   0x0008)
REG32(USB_OHCI_UNKNOWN2,   0x000C)
REG32(USB_OHCI_UNKNOWN3,   0x0010)
REG32(USB_OHCI_UNKNOWN4,   0x0014)
REG32(USB_OHCI_UNKNOWN5,   0x0018)
REG32(USB_OHCI_UNKNOWN6,   0x0020)
REG32(USB_OHCI_UNKNOWN7,   0x0028)
REG32(USB_OHCI_UNKNOWN8,   0x0034)
REG32(USB_OHCI_UNKNOWN9,   0x0040)
REG32(USB_OHCI_UNKNOWN10,  0x0044)
REG32(USB_OHCI_UNKNOWN11,  0x0048)
REG32(USB_OHCI_UNKNOWN12,  0x004C)
REG32(USB_OHCI_UNKNOWN13,  0x0050)

#define R_HI_USB_OHCI_MAX (R_USB_OHCI_UNKNOWN13 + 1)

static RegisterAccessInfo hi_USB_OHCI_regs_access_info[] = {
    { .name = "USB_OHCI_UNKNOWN0", .addr = A_USB_OHCI_UNKNOWN0, .reset = 0x00000000, },
    { .name = "USB_OHCI_UNKNOWN1", .addr = A_USB_OHCI_UNKNOWN1, .reset = 0x00000000, },
    { .name = "USB_OHCI_UNKNOWN2", .addr = A_USB_OHCI_UNKNOWN2, .reset = 0x00000000, },
    { .name = "USB_OHCI_UNKNOWN3", .addr = A_USB_OHCI_UNKNOWN3, .reset = 0x00000000, },
    { .name = "USB_OHCI_UNKNOWN4", .addr = A_USB_OHCI_UNKNOWN4, .reset = 0x00000000, },
    { .name = "USB_OHCI_UNKNOWN5", .addr = A_USB_OHCI_UNKNOWN5, .reset = 0x00000000, },
    { .name = "USB_OHCI_UNKNOWN6", .addr = A_USB_OHCI_UNKNOWN6, .reset = 0x00000000, },
    { .name = "USB_OHCI_UNKNOWN7", .addr = A_USB_OHCI_UNKNOWN7, .reset = 0x00000000, },
    { .name = "USB_OHCI_UNKNOWN8", .addr = A_USB_OHCI_UNKNOWN8, .reset = 0x00000000, },
    { .name = "USB_OHCI_UNKNOWN9", .addr = A_USB_OHCI_UNKNOWN9, .reset = 0x00000000, },
    { .name = "USB_OHCI_UNKNOWN10", .addr = A_USB_OHCI_UNKNOWN10, .reset = 0x00000000, },
    { .name = "USB_OHCI_UNKNOWN11", .addr = A_USB_OHCI_UNKNOWN11, .reset = 0x00000000, },
    { .name = "USB_OHCI_UNKNOWN12", .addr = A_USB_OHCI_UNKNOWN12, .reset = 0x00000000, },
    { .name = "USB_OHCI_UNKNOWN13", .addr = A_USB_OHCI_UNKNOWN13, .reset = 0x00000000, },
};

REG32(MUXCTRL_REG0,  0x0000)   // Multiplexing control register for the SENSOR_CLK pin
REG32(MUXCTRL_REG1,  0x0004)   // Multiplexing control register for the SENSOR_RSTN pin
REG32(MUXCTRL_REG2,  0x0008)   // Multiplexing control register for the FLASH_TRIG pin
REG32(MUXCTRL_REG3,  0x000C)   // Multiplexing control register for the SHUTTER_TRIG pin
REG32(MUXCTRL_REG4,  0x0010)   // Multiplexing control register for the RMII_CLK pin
REG32(MUXCTRL_REG5,  0x0014)   // Multiplexing control register for the RMII_TX_EN pin
REG32(MUXCTRL_REG6,  0x0018)   // Multiplexing control register for the RMII_TXD0 pin
REG32(MUXCTRL_REG7,  0x001C)   // Multiplexing control register for the RMII_TXD1 pin
REG32(MUXCTRL_REG8,  0x0020)   // Multiplexing control register for the RMII_RX_DV pin
REG32(MUXCTRL_REG9,  0x0024)   // Multiplexing control register for the RMII_RXD0 pin
REG32(MUXCTRL_REG10, 0x0028)   // Multiplexing control register for the RMII_RXD1 pin
REG32(MUXCTRL_REG11, 0x002C)   // Multiplexing control register for the EPHY_RST pin
REG32(MUXCTRL_REG12, 0x0030)   // Multiplexing control register for the SPI1_CSN1 pin
REG32(MUXCTRL_REG13, 0x0034)   // Multiplexing control register for the EPHY_CLK pin
REG32(MUXCTRL_REG14, 0x0038)   // Multiplexing control register for the MDCK pin
REG32(MUXCTRL_REG15, 0x003C)   // Multiplexing control register for the MDIO pin
REG32(MUXCTRL_REG16, 0x0040)   // Multiplexing control register for the SPI0_SCLK pin
REG32(MUXCTRL_REG17, 0x0044)   // Multiplexing control register for the SPI0_SDO pin
REG32(MUXCTRL_REG18, 0x0048)   // Multiplexing control register for the SPI0_SDI pin
REG32(MUXCTRL_REG19, 0x004C)   // Multiplexing control register for the SPI0_CSN pin
REG32(MUXCTRL_REG20, 0x0050)   // Multiplexing control register for the SPI1_SCLK pin
REG32(MUXCTRL_REG21, 0x0054)   // Multiplexing control register for the SPI1_SDO pin
REG32(MUXCTRL_REG22, 0x0058)   // Multiplexing control register for the SPI1_SDI pin
REG32(MUXCTRL_REG23, 0x005C)   // Multiplexing control register for the SPI1_CSN0 pin
REG32(MUXCTRL_REG24, 0x0060)   // Multiplexing control register for the I2C2_SDA pin
REG32(MUXCTRL_REG25, 0x0064)   // Multiplexing control register for the I2C2_SCL pin
REG32(MUXCTRL_REG26, 0x0068)   // Multiplexing control register for the USB_OVRCUR pin
REG32(MUXCTRL_REG27, 0x006C)   // Multiplexing control register for the USB_PWREN pin
REG32(MUXCTRL_REG28, 0x0070)   // Multiplexing control register for the GPIO0_0 pin
REG32(MUXCTRL_REG29, 0x0074)   // Multiplexing control register for the GPIO0_1 pin
REG32(MUXCTRL_REG30, 0x0078)   // Multiplexing control register for the GPIO0_2 pin
REG32(MUXCTRL_REG31, 0x007C)   // Multiplexing control register for the GPIO1_0 pin
REG32(MUXCTRL_REG32, 0x0080)   // Multiplexing control register for the GPIO1_1 pin
REG32(MUXCTRL_REG33, 0x0084)   // Multiplexing control register for the GPIO1_2 pin
REG32(MUXCTRL_REG34, 0x0088)   // Multiplexing control register for the GPIO1_3 pin
REG32(MUXCTRL_REG35, 0x008C)   // Multiplexing control register for the GPIO1_4 pin
REG32(MUXCTRL_REG36, 0x0090)   // Multiplexing control register for the GPIO1_5 pin
REG32(MUXCTRL_REG37, 0x0094)   // Multiplexing control register for the GPIO1_6 pin
REG32(MUXCTRL_REG38, 0x0098)   // Multiplexing control register for the SDIO0_CARD_POWER_EN pin
REG32(MUXCTRL_REG39, 0x009C)   // Multiplexing control register for the SDIO0_CARD_DETECT pin
REG32(MUXCTRL_REG40, 0x00A0)   // Multiplexing control register for the SDIO0_CWPR pin
REG32(MUXCTRL_REG41, 0x00A4)   // Multiplexing control register for the SDIO0_CCLK_OUT pin
REG32(MUXCTRL_REG42, 0x00A8)   // Multiplexing control register for the SDIO0_CCMD pin
REG32(MUXCTRL_REG43, 0x00AC)   // Multiplexing control register for the SDIO0_CDATA0 pin
REG32(MUXCTRL_REG44, 0x00B0)   // Multiplexing control register for the SDIO0_CDATA1 pin
REG32(MUXCTRL_REG45, 0x00B4)   // Multiplexing control register for the SDIO0_CDATA2 pin
REG32(MUXCTRL_REG46, 0x00B8)   // Multiplexing control register for the SDIO0_CDATA3 pin
REG32(MUXCTRL_REG47, 0x00BC)   // Multiplexing control register for the UART1_RTSN pin
REG32(MUXCTRL_REG48, 0x00C0)   // Multiplexing control register for the UART1_RXD pin
REG32(MUXCTRL_REG49, 0x00C4)   // Multiplexing control register for the UART1_CTSN pin
REG32(MUXCTRL_REG50, 0x00C8)   // Multiplexing control register for the UART1_TXD pin
REG32(MUXCTRL_REG51, 0x00CC)   // Multiplexing control register for the UART2_RXD pin
REG32(MUXCTRL_REG52, 0x00D0)   // Multiplexing control register for the UART2_TXD pin
REG32(MUXCTRL_REG53, 0x00D4)   // Multiplexing control register for the JTAG_TRSTN pin
REG32(MUXCTRL_REG54, 0x00D8)   // Multiplexing control register for the JTAG_TCK pin
REG32(MUXCTRL_REG55, 0x00DC)   // Multiplexing control register for the JTAG_TMS pin
REG32(MUXCTRL_REG56, 0x00E0)   // Multiplexing control register for the JTAG_TDO pin
REG32(MUXCTRL_REG57, 0x00E4)   // Multiplexing control register for the JTAG_TDI pin
REG32(MUXCTRL_REG58, 0x00E8)   // Multiplexing control register for the PWM0 pin
REG32(MUXCTRL_REG59, 0x00EC)   // Multiplexing control register for the PWM1 pin
REG32(MUXCTRL_REG60, 0x00F0)   // Multiplexing control register for the PWM2 pin
REG32(MUXCTRL_REG61, 0x00F4)   // Multiplexing control register for the PWM3 pin
REG32(MUXCTRL_REG62, 0x00F8)   // Multiplexing control register for the SAR_ADC_CH0 pin
REG32(MUXCTRL_REG63, 0x00FC)   // Multiplexing control register for the SAR_ADC_CH1 pin
REG32(MUXCTRL_REG64, 0x0100)   // Multiplexing control register for the SAR_ADC_CH2 pin
REG32(MUXCTRL_REG65, 0x0104)   // Multiplexing control register for the SAR_ADC_CH3 pin


#define R_HI_IO_MUX_MAX (R_MUXCTRL_REG65 + 1)

static RegisterAccessInfo hi_IO_MUX_regs_access_info[] = {
    { .name = "MUXCTRL_REG0",  .addr = A_MUXCTRL_REG0, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG1",  .addr = A_MUXCTRL_REG1, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG2",  .addr = A_MUXCTRL_REG2, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG3",  .addr = A_MUXCTRL_REG3, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG4",  .addr = A_MUXCTRL_REG4, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG5",  .addr = A_MUXCTRL_REG5, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG6",  .addr = A_MUXCTRL_REG6, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG7",  .addr = A_MUXCTRL_REG7, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG8",  .addr = A_MUXCTRL_REG8, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG9",  .addr = A_MUXCTRL_REG9, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG10", .addr = A_MUXCTRL_REG10, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG11", .addr = A_MUXCTRL_REG11, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG12", .addr = A_MUXCTRL_REG12, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG13", .addr = A_MUXCTRL_REG13, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG14", .addr = A_MUXCTRL_REG14, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG15", .addr = A_MUXCTRL_REG15, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG16", .addr = A_MUXCTRL_REG16, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG17", .addr = A_MUXCTRL_REG17, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG18", .addr = A_MUXCTRL_REG18, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG19", .addr = A_MUXCTRL_REG19, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG20", .addr = A_MUXCTRL_REG20, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG21", .addr = A_MUXCTRL_REG21, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG22", .addr = A_MUXCTRL_REG22, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG23", .addr = A_MUXCTRL_REG23, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG24", .addr = A_MUXCTRL_REG24, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG25", .addr = A_MUXCTRL_REG25, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG26", .addr = A_MUXCTRL_REG26, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG27", .addr = A_MUXCTRL_REG27, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG28", .addr = A_MUXCTRL_REG28, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG29", .addr = A_MUXCTRL_REG29, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG30", .addr = A_MUXCTRL_REG30, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG31", .addr = A_MUXCTRL_REG31, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG32", .addr = A_MUXCTRL_REG32, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG33", .addr = A_MUXCTRL_REG33, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG34", .addr = A_MUXCTRL_REG34, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG35", .addr = A_MUXCTRL_REG35, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG36", .addr = A_MUXCTRL_REG36, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG37", .addr = A_MUXCTRL_REG37, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG38", .addr = A_MUXCTRL_REG38, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG39", .addr = A_MUXCTRL_REG39, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG40", .addr = A_MUXCTRL_REG40, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG41", .addr = A_MUXCTRL_REG41, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG42", .addr = A_MUXCTRL_REG42, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG43", .addr = A_MUXCTRL_REG43, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG44", .addr = A_MUXCTRL_REG44, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG45", .addr = A_MUXCTRL_REG45, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG46", .addr = A_MUXCTRL_REG46, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG47", .addr = A_MUXCTRL_REG47, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG48", .addr = A_MUXCTRL_REG48, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG49", .addr = A_MUXCTRL_REG49, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG50", .addr = A_MUXCTRL_REG50, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG51", .addr = A_MUXCTRL_REG51, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG52", .addr = A_MUXCTRL_REG52, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG53", .addr = A_MUXCTRL_REG53, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG54", .addr = A_MUXCTRL_REG54, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG55", .addr = A_MUXCTRL_REG55, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG56", .addr = A_MUXCTRL_REG56, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG57", .addr = A_MUXCTRL_REG57, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG58", .addr = A_MUXCTRL_REG58, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG59", .addr = A_MUXCTRL_REG59, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG60", .addr = A_MUXCTRL_REG60, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG61", .addr = A_MUXCTRL_REG61, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG62", .addr = A_MUXCTRL_REG62, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG63", .addr = A_MUXCTRL_REG63, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG64", .addr = A_MUXCTRL_REG64, .reset = 0x00000000, },
    { .name = "MUXCTRL_REG65", .addr = A_MUXCTRL_REG65, .reset = 0x00000000, },
};

// REG32(MUXCTRL_UNKNOWN0,  0x08CC)
// REG32(MUXCTRL_UNKNOWN1,  0x0810)
// REG32(MUXCTRL_UNKNOWN2,  0x0814)
// REG32(MUXCTRL_UNKNOWN3,  0x0818)
// REG32(MUXCTRL_UNKNOWN4,  0x081C)
// REG32(MUXCTRL_UNKNOWN5,  0x0820)
// REG32(MUXCTRL_UNKNOWN6,  0x0824)
// REG32(MUXCTRL_UNKNOWN7,  0x0828)
// REG32(MUXCTRL_UNKNOWN8,  0x082C)
// REG32(MUXCTRL_UNKNOWN9,  0x0834)
// REG32(MUXCTRL_UNKNOWN10, 0x0838)
// REG32(MUXCTRL_UNKNOWN11, 0x083C)

REG32(PADCTRL_REG0, 0x0000)    // Control register for the SENSOR_CLK functional pin 2-98
REG32(PADCTRL_REG1, 0x0004)    // Control register for the SENSOR_RSTN functional pin 2-99
REG32(PADCTRL_REG2, 0x0008)    // Control register for the FLASH_TRIG functional pin 2-100
REG32(PADCTRL_REG3, 0x000C)    // Control register for the SHUTTER_TRIG functional pin 2-101
REG32(PADCTRL_REG4, 0x0010)    // Control register for the RMII_CLK functional pin 2-102
REG32(PADCTRL_REG5, 0x0014)    // Control register for the RMII_TX_EN functional pin 2-103
REG32(PADCTRL_REG6, 0x0018)    // Control register for the RMII_TXD0 functional pin 2-103
REG32(PADCTRL_REG7, 0x001C)    // Control register for the RMII_TXD1 functional pin 2-104
REG32(PADCTRL_REG8, 0x0020)    // Control register for the RMII_RX_DV functional pin 2-105
REG32(PADCTRL_REG9, 0x0024)    // Control register for the RMII_RXD0 functional pin 2-106
REG32(PADCTRL_REG10, 0x0028)   // Control register for the RMII_RXD1 functional pin 2-106
REG32(PADCTRL_REG11, 0x002C)   // Control register for the EPHY_RST functional pin 2-107
REG32(PADCTRL_REG12, 0x0030)   // Control register for the SPI1_CSN1 functional pin 2-108
REG32(PADCTRL_REG13, 0x0034)   // Control register for the EPHY_CLK functional pin 2-109
REG32(PADCTRL_REG14, 0x0038)   // Control register for the MDCK functional pin 2-110
REG32(PADCTRL_REG15, 0x003C)   // Control register for the MDIO functional pin 2-110
REG32(PADCTRL_REG16, 0x0040)   // Control register for the SPI0_SCLK functional pin 2-111
REG32(PADCTRL_REG17, 0x0044)   // Control register for the SPI0_SDO functional pin 2-112
REG32(PADCTRL_REG18, 0x0048)   // Control register for the SPI0_SDI functional pin 2-113
REG32(PADCTRL_REG19, 0x004C)   // Control register for the SPI0_CSN functional pin 2-113
REG32(PADCTRL_REG20, 0x0050)   // Control register for the SPI1_SCLK functional pin 2-114
REG32(PADCTRL_REG21, 0x0054)   // Control register for the SPI1_SDO functional pin 2-115
REG32(PADCTRL_REG22, 0x0058)   // Control register for the SPI1_SDI functional pin 2-115
REG32(PADCTRL_REG23, 0x005C)   // Control register for the SPI1_CSN0 functional pin 2-116
REG32(PADCTRL_REG24, 0x0060)   // Control register for the I2C2_SDA functional pin 2-117
REG32(PADCTRL_REG25, 0x0064)   // Control register for the I2C2_SCL functional pin 2-118
REG32(PADCTRL_REG26, 0x0068)   // Control register for the UART0_RXD functional pin 2-118
REG32(PADCTRL_REG27, 0x006C)   // Control register for the UART0_TXD functional pin 2-119
REG32(PADCTRL_REG30, 0x0078)   // Control register for the USB_OVRCUR functional pin 2-120
REG32(PADCTRL_REG31, 0x007C)   // Control register for the USB_PWREN functional pin 2-121
REG32(PADCTRL_REG32, 0x0080)   // Control register for the GPIO0_0 functional pin 2-121
REG32(PADCTRL_REG33, 0x0084)   // Control register for the GPIO0_1 functional pin 2-122
REG32(PADCTRL_REG34, 0x0088)   // Control register for the GPIO0_2 functional pin 2-123
REG32(PADCTRL_REG35, 0x008C)   // Control register for the GPIO1_0 functional pin 2-124
REG32(PADCTRL_REG36, 0x0090)   // Control register for the GPIO1_1 functional pin 2-124
REG32(PADCTRL_REG37, 0x0094)   // Control register for the GPIO1_2 functional pin 2-125
REG32(PADCTRL_REG38, 0x0098)   // Control register for the GPIO1_3 functional pin 2-126
REG32(PADCTRL_REG39, 0x009C)   // Control register for the GPIO1_4 functional pin 2-127
REG32(PADCTRL_REG40, 0x00A0)   // Control register for the GPIO1_5 functional pin 2-127
REG32(PADCTRL_REG41, 0x00A4)   // Control register for the GPIO1_6 functional pin 2-128
REG32(PADCTRL_REG42, 0x00A8)   // Control register for the SDIO0_CARD_POWER_EN functional pin 2-129
REG32(PADCTRL_REG43, 0x00AC)   // Control register for the SDIO0_CARD_DETECT functional pin 2-130
REG32(PADCTRL_REG44, 0x00B0)   // Control register for the SDIO0_CWPR functional pin 2-130
REG32(PADCTRL_REG45, 0x00B4)   // Control register for the SDIO0_CCLK_OUT functional pin 2-131
REG32(PADCTRL_REG46, 0x00B8)   // Control register for the SDIO0_CCMD functional pin 2-132
REG32(PADCTRL_REG47, 0x00BC)   // Control register for the SDIO0_CDATA0 functional pin 2-133
REG32(PADCTRL_REG48, 0x00C0)   // Control register for the SDIO0_CDATA1 functional pin 2-134
REG32(PADCTRL_REG49, 0x00C4)   // Control register for the SDIO0_CDATA2 functional pin 2-135
REG32(PADCTRL_REG50, 0x00C8)   // Control register for the SDIO0_CDATA3 functional pin 2-136
REG32(PADCTRL_REG51, 0x00CC)   // Control register for the SFC_CLK functional pin 2-137
REG32(PADCTRL_REG52, 0x00D0)   // Control register for the SFC_SIO_IO0 functional pin 2-138
REG32(PADCTRL_REG53, 0x00D4)   // Control register for the SFC_SOI_IO1 functional pin 2-139
REG32(PADCTRL_REG54, 0x00D8)   // Control register for the SFC_WP_IO2 functional pin 2-140
REG32(PADCTRL_REG55, 0x00DC)   // Control register for the SFC_HOLD_IO3 functional pin 2-141
REG32(PADCTRL_REG56, 0x00E0)   // Control register for the SFC_CSN0 functional pin 2-142
REG32(PADCTRL_REG57, 0x00E4)   // Control register for the SFC_CSN1 functional pin 2-143
REG32(PADCTRL_REG58, 0x00E8)   // Control register for the UART1_RTSN functional pin 2-143
REG32(PADCTRL_REG59, 0x00EC)   // Control register for the UART1_RXD functional pin 2-144
REG32(PADCTRL_REG60, 0x00F0)   // Control register for the UART1_CTSN functional pin 2-145
REG32(PADCTRL_REG61, 0x00F4)   // Control register for the UART1_TXD functional pin 2-146
REG32(PADCTRL_REG62, 0x00F8)   // Control register for the UART2_RXD functional pin 2-147
REG32(PADCTRL_REG63, 0x00FC)   // Control register for the UART2_TXD functional pin 2-148
REG32(PADCTRL_REG64, 0x0100)   // Control register for the JTAG_TRSTN functional pin 2-149
REG32(PADCTRL_REG65, 0x0104)   // Control register for the JTAG_TCK functional pin 2-150
REG32(PADCTRL_REG66, 0x0108)   // Control register for the JTAG_TMS functional pin 2-151
REG32(PADCTRL_REG67, 0x010C)   // Control register for the JTAG_TDO functional pin 2-152
REG32(PADCTRL_REG68, 0x0110)   // Control register for the JTAG_TDI functional pin 2-152
REG32(PADCTRL_REG70, 0x0118)   // Control register for the PWM0 functional pin 2-153
REG32(PADCTRL_REG71, 0x011C)   // Control register for the PWM1 functional pin 2-154
REG32(PADCTRL_REG72, 0x0120)   // Control register for the PWM2 functional pin 2-155
REG32(PADCTRL_REG73, 0x0124)   // Control register for the PWM3 functional pin 2-155
REG32(PADCTRL_REG74, 0x0128)   // Control register for the SAR_ADC_CH0 functional pin 2-156
REG32(PADCTRL_REG75, 0x012C)   // Control register for the SAR_ADC_CH1 functional pin 2-157
REG32(PADCTRL_REG76, 0x0130)   // Control register for the SAR_ADC_CH2 functional pin 2-158
REG32(PADCTRL_REG77, 0x0134)   // Control register for the SAR_ADC_CH3 functional pin


#define R_HI_IO_CTR_MAX (R_PADCTRL_REG77 + 1)

static RegisterAccessInfo hi_IO_CTR_regs_access_info[] = {
    { .name = "PADCTRL_REG0", .addr = A_PADCTRL_REG0, .reset = 0x00000000, },
    { .name = "PADCTRL_REG1", .addr = A_PADCTRL_REG1, .reset = 0x00000000, },
    { .name = "PADCTRL_REG2", .addr = A_PADCTRL_REG2, .reset = 0x00000000, },
    { .name = "PADCTRL_REG3", .addr = A_PADCTRL_REG3, .reset = 0x00000000, },
    { .name = "PADCTRL_REG4", .addr = A_PADCTRL_REG4, .reset = 0x00000000, },
    { .name = "PADCTRL_REG5", .addr = A_PADCTRL_REG5, .reset = 0x00000000, },
    { .name = "PADCTRL_REG6", .addr = A_PADCTRL_REG6, .reset = 0x00000000, },
    { .name = "PADCTRL_REG7", .addr = A_PADCTRL_REG7, .reset = 0x00000000, },
    { .name = "PADCTRL_REG8", .addr = A_PADCTRL_REG8, .reset = 0x00000000, },
    { .name = "PADCTRL_REG9", .addr = A_PADCTRL_REG9, .reset = 0x00000000, },
    { .name = "PADCTRL_REG10", .addr = A_PADCTRL_REG10, .reset = 0x00000000, },
    { .name = "PADCTRL_REG11", .addr = A_PADCTRL_REG11, .reset = 0x00000000, },
    { .name = "PADCTRL_REG12", .addr = A_PADCTRL_REG12, .reset = 0x00000000, },
    { .name = "PADCTRL_REG13", .addr = A_PADCTRL_REG13, .reset = 0x00000000, },
    { .name = "PADCTRL_REG14", .addr = A_PADCTRL_REG14, .reset = 0x00000000, },
    { .name = "PADCTRL_REG15", .addr = A_PADCTRL_REG15, .reset = 0x00000000, },
    { .name = "PADCTRL_REG16", .addr = A_PADCTRL_REG16, .reset = 0x00000000, },
    { .name = "PADCTRL_REG17", .addr = A_PADCTRL_REG17, .reset = 0x00000000, },
    { .name = "PADCTRL_REG18", .addr = A_PADCTRL_REG18, .reset = 0x00000000, },
    { .name = "PADCTRL_REG19", .addr = A_PADCTRL_REG19, .reset = 0x00000000, },
    { .name = "PADCTRL_REG20", .addr = A_PADCTRL_REG20, .reset = 0x00000000, },
    { .name = "PADCTRL_REG21", .addr = A_PADCTRL_REG21, .reset = 0x00000000, },
    { .name = "PADCTRL_REG22", .addr = A_PADCTRL_REG22, .reset = 0x00000000, },
    { .name = "PADCTRL_REG23", .addr = A_PADCTRL_REG23, .reset = 0x00000000, },
    { .name = "PADCTRL_REG24", .addr = A_PADCTRL_REG24, .reset = 0x00000000, },
    { .name = "PADCTRL_REG25", .addr = A_PADCTRL_REG25, .reset = 0x00000000, },
    { .name = "PADCTRL_REG26", .addr = A_PADCTRL_REG26, .reset = 0x00000000, },
    { .name = "PADCTRL_REG27", .addr = A_PADCTRL_REG27, .reset = 0x00000000, },
    { .name = "PADCTRL_REG30", .addr = A_PADCTRL_REG30, .reset = 0x00000000, },
    { .name = "PADCTRL_REG31", .addr = A_PADCTRL_REG31, .reset = 0x00000000, },
    { .name = "PADCTRL_REG32", .addr = A_PADCTRL_REG32, .reset = 0x00000000, },
    { .name = "PADCTRL_REG33", .addr = A_PADCTRL_REG33, .reset = 0x00000000, },
    { .name = "PADCTRL_REG34", .addr = A_PADCTRL_REG34, .reset = 0x00000000, },
    { .name = "PADCTRL_REG35", .addr = A_PADCTRL_REG35, .reset = 0x00000000, },
    { .name = "PADCTRL_REG36", .addr = A_PADCTRL_REG36, .reset = 0x00000000, },
    { .name = "PADCTRL_REG37", .addr = A_PADCTRL_REG37, .reset = 0x00000000, },
    { .name = "PADCTRL_REG38", .addr = A_PADCTRL_REG38, .reset = 0x00000000, },
    { .name = "PADCTRL_REG39", .addr = A_PADCTRL_REG39, .reset = 0x00000000, },
    { .name = "PADCTRL_REG40", .addr = A_PADCTRL_REG40, .reset = 0x00000000, },
    { .name = "PADCTRL_REG41", .addr = A_PADCTRL_REG41, .reset = 0x00000000, },
    { .name = "PADCTRL_REG42", .addr = A_PADCTRL_REG42, .reset = 0x00000000, },
    { .name = "PADCTRL_REG43", .addr = A_PADCTRL_REG43, .reset = 0x00000000, },
    { .name = "PADCTRL_REG44", .addr = A_PADCTRL_REG44, .reset = 0x00000000, },
    { .name = "PADCTRL_REG45", .addr = A_PADCTRL_REG45, .reset = 0x00000000, },
    { .name = "PADCTRL_REG46", .addr = A_PADCTRL_REG46, .reset = 0x00000000, },
    { .name = "PADCTRL_REG47", .addr = A_PADCTRL_REG47, .reset = 0x00000000, },
    { .name = "PADCTRL_REG48", .addr = A_PADCTRL_REG48, .reset = 0x00000000, },
    { .name = "PADCTRL_REG49", .addr = A_PADCTRL_REG49, .reset = 0x00000000, },
    { .name = "PADCTRL_REG50", .addr = A_PADCTRL_REG50, .reset = 0x00000000, },
    { .name = "PADCTRL_REG51", .addr = A_PADCTRL_REG51, .reset = 0x00000000, },
    { .name = "PADCTRL_REG52", .addr = A_PADCTRL_REG52, .reset = 0x00000000, },
    { .name = "PADCTRL_REG53", .addr = A_PADCTRL_REG53, .reset = 0x00000000, },
    { .name = "PADCTRL_REG54", .addr = A_PADCTRL_REG54, .reset = 0x00000000, },
    { .name = "PADCTRL_REG55", .addr = A_PADCTRL_REG55, .reset = 0x00000000, },
    { .name = "PADCTRL_REG56", .addr = A_PADCTRL_REG56, .reset = 0x00000000, },
    { .name = "PADCTRL_REG57", .addr = A_PADCTRL_REG57, .reset = 0x00000000, },
    { .name = "PADCTRL_REG58", .addr = A_PADCTRL_REG58, .reset = 0x00000000, },
    { .name = "PADCTRL_REG59", .addr = A_PADCTRL_REG59, .reset = 0x00000000, },
    { .name = "PADCTRL_REG60", .addr = A_PADCTRL_REG60, .reset = 0x00000000, },
    { .name = "PADCTRL_REG61", .addr = A_PADCTRL_REG61, .reset = 0x00000000, },
    { .name = "PADCTRL_REG62", .addr = A_PADCTRL_REG62, .reset = 0x00000000, },
    { .name = "PADCTRL_REG63", .addr = A_PADCTRL_REG63, .reset = 0x00000000, },
    { .name = "PADCTRL_REG64", .addr = A_PADCTRL_REG64, .reset = 0x00000000, },
    { .name = "PADCTRL_REG65", .addr = A_PADCTRL_REG65, .reset = 0x00000000, },
    { .name = "PADCTRL_REG66", .addr = A_PADCTRL_REG66, .reset = 0x00000000, },
    { .name = "PADCTRL_REG67", .addr = A_PADCTRL_REG67, .reset = 0x00000000, },
    { .name = "PADCTRL_REG68", .addr = A_PADCTRL_REG68, .reset = 0x00000000, },
    { .name = "PADCTRL_REG70", .addr = A_PADCTRL_REG70, .reset = 0x00000000, },
    { .name = "PADCTRL_REG71", .addr = A_PADCTRL_REG71, .reset = 0x00000000, },
    { .name = "PADCTRL_REG72", .addr = A_PADCTRL_REG72, .reset = 0x00000000, },
    { .name = "PADCTRL_REG73", .addr = A_PADCTRL_REG73, .reset = 0x00000000, },
    { .name = "PADCTRL_REG74", .addr = A_PADCTRL_REG74, .reset = 0x00000000, },
    { .name = "PADCTRL_REG75", .addr = A_PADCTRL_REG75, .reset = 0x00000000, },
    { .name = "PADCTRL_REG76", .addr = A_PADCTRL_REG76, .reset = 0x00000000, },
    { .name = "PADCTRL_REG77", .addr = A_PADCTRL_REG77, .reset = 0x00000000, },
};


REG32(MISC_CTRL1, 0x0004)               // MISC_CTRL1 is MISC register 1. This register cannot be soft reset.
REG32(MISC_CTRL30, 0x0078)              // MISC_CTRL30 is MISC register 30.
REG32(MISC_CTRL_NOT_DOC, 0x0080)        // MISC_CTRL NOT DOCUMENTED

#define R_HI_MISC_MAX (R_MISC_CTRL_NOT_DOC + 1)

static RegisterAccessInfo hi_MISC_regs_access_info[] = {
    { .name = "MISC_CTRL1", .addr = A_MISC_CTRL1, .reset = 0x00100000, },
    { .name = "MISC_CTRL30", .addr = A_MISC_CTRL30, .reset = 0x00100000, },
    { .name = "MISC_CTRL_NOT_DOC", .addr = A_MISC_CTRL_NOT_DOC, .reset = 0x00100000, },
};


REG32(MMC_CTRL_NOT_DOC, 0x006C)        // MMC_CTRL NOT DOCUMENTED

#define R_HI_SDIO0_MAX (R_MMC_CTRL_NOT_DOC + 1)

static RegisterAccessInfo hi_SDIO0_regs_access_info[] = {
    { .name = "MMC_CTRL_NOT_DOC", .addr = A_MMC_CTRL_NOT_DOC, .reset = 0x00100000, },
};

static RegisterAccessInfo hi_CRG_regs_access_info[] = {
    { .name = "PERI_CRG0", .addr = A_PERI_CRG0,
        .reset = 0x12000000,
    },{ .name = "PERI_CRG1", .addr = A_PERI_CRG1,
        .reset = 0x01002064,
    },{ .name = "PERI_CRG4", .addr = A_PERI_CRG4,
        .reset = 0x12000000,
    },{ .name = "PERI_CRG5", .addr = A_PERI_CRG5,
        .reset = 0x01002063,
    },{ .name = "PERI_CRG8", .addr = A_PERI_CRG8,
        .reset = 0x12000000,
    },{ .name = "PERI_CRG9", .addr = A_PERI_CRG9,
        .reset = 0x0100307D,
    },{ .name = "PERI_CRG10", .addr = A_PERI_CRG10,
        .reset = 0x00000000,
    },{ .name = "PERI_CRG11", .addr = A_PERI_CRG11,
        .reset = 0x00000000,
    },{ .name = "PERI_CRG12", .addr = A_PERI_CRG12,
        .reset = 0x00000020,
    },{ .name = "PERI_CRG13", .addr = A_PERI_CRG13,
        .reset = 0x00000005,
    },{ .name = "PERI_CRG14", .addr = A_PERI_CRG14,
        .reset = 0x00000000,
    },{ .name = "PERI_CRG16", .addr = A_PERI_CRG16,
        .reset = 0x00003000,
    },{ .name = "PERI_CRG18", .addr = A_PERI_CRG18,
        .reset = 0x00000003,
    },{ .name = "PERI_CRG22", .addr = A_PERI_CRG22,
        .reset = 0x00000003,
    },{ .name = "PERI_CRG23", .addr = A_PERI_CRG23,
        .reset = 0x00000003,
    },{ .name = "PERI_CRG24", .addr = A_PERI_CRG24,
        .reset = 0x00000003,
    },{ .name = "PERI_CRG26", .addr = A_PERI_CRG26,
        .reset = 0x0015E4C3,
    },{ .name = "PERI_CRG27", .addr = A_PERI_CRG27,
        .reset = 0x0000000F,
    },{ .name = "PERI_CRG31", .addr = A_PERI_CRG31,
        .reset = 0x00000000,
    },{ .name = "PERI_CRG35", .addr = A_PERI_CRG35,
        .reset = 0x00000000,
    },{ .name = "PERI_CRG46", .addr = A_PERI_CRG46,
        .reset = 0x000000A7,
    },{ .name = "PERI_CRG48", .addr = A_PERI_CRG48,
        .reset = 0x00000002,
    },{ .name = "PERI_CRG49", .addr = A_PERI_CRG49,
        .reset = 0x00000202,
    },{ .name = "PERI_CRG53", .addr = A_PERI_CRG53,
        .reset = 0x00000007,
    },{ .name = "PERI_CRG54", .addr = A_PERI_CRG54,
        .reset = 0x00000002,
    },{ .name = "PERI_CRG55", .addr = A_PERI_CRG55,
        .reset = 0x00000000,
    },{ .name = "PERI_CRG56", .addr = A_PERI_CRG56,
        .reset = 0x00000000,
    },{ .name = "PERI_CRG57", .addr = A_PERI_CRG57,
        .reset = 0x040BF001,
    },{ .name = "PERI_CRG58", .addr = A_PERI_CRG58,
        .reset = 0x00000000,
    },{ .name = "PERI_CRG59", .addr = A_PERI_CRG59,
        .reset = 0x00000002,
    },{ .name = "PERI_CRG64", .addr = A_PERI_CRG64,
        .reset = 0x00000000,
    },{ .name = "PERI_CRG65", .addr = A_PERI_CRG65,
        .reset = 0x00000000,
    },{ .name = "PERI_CRG66", .addr = A_PERI_CRG66,
        .reset = 0x00000004,
    },{ .name = "PERI_CRG68", .addr = A_PERI_CRG68,
        .reset = 0x00000004,
    },{ .name = "PERI_CRG70", .addr = A_PERI_CRG70,
        .reset = 0x00000004,
    },
};

static RegisterAccessInfo hi_SYS_regs_access_info[] = {
    { .name = "SC_CTRL", .addr = A_SC_CTRL, .reset = 0x00000202, },
    { .name = "SC_SYSRES", .addr = A_SC_SYSRES, .reset = 0x00000002, },
    { .name = "SOLFINT", .addr = A_SOLFINT, .reset = 0x00000000, },
    { .name = "SC_LOCKEN", .addr = A_SC_LOCKEN, .reset = 0x00000000, },
    { .name = "SYSSTAT",  .addr = A_SYSSTAT,  .reset = 0x00000000, },

    { .name = "REG_SC_SNAPSHOT_IMAGE_MAGIC", .addr = A_REG_SC_SNAPSHOT_IMAGE_MAGIC, .reset = 0x00000000, }, // 0x53414E50 - hybernate
    { .name = "REG_SC_SNAPSHOT_IMAGE_START", .addr = A_REG_SC_SNAPSHOT_IMAGE_START, .reset = 0x00000000, },
    { .name = "REG_SC_SNAPSHOT_IMAGE_SIZE", .addr = A_REG_SC_SNAPSHOT_IMAGE_SIZE, .reset = 0x00000000, },

    { .name = "REG_SC_GEN0", .addr = A_REG_SC_GEN0, .reset = 0x7a696a75, },
    { .name = "REG_SC_GEN1", .addr = A_REG_SC_GEN1, .reset = 0x00000000, }, // 0x444f574e sd_update_flag - start download process
    { .name = "REG_SC_GEN2", .addr = A_REG_SC_GEN2, .reset = 0x00000000, }, // 0x7a696a75 check if "ziju" flag
    // { .name = "REG_SC_GEN2", .addr = A_REG_SC_GEN2, .reset = 0x7a696a75, },
    { .name = "REG_SC_GEN3", .addr = A_REG_SC_GEN3, .reset = 0x44000000, },
        // .reset = 0x04000000,
    { .name = "REG_SC_GEN4", .addr = A_REG_SC_GEN4, .reset = 0x444f574e, },

    { .name = "REG_SC_UNKNOWN0", .addr = A_REG_SC_UNKNOWN0, .reset = 0x00000000, },
    { .name = "REG_SC_UNKNOWN1", .addr = A_REG_SC_UNKNOWN1, .reset = 0x00000000, },
    { .name = "REG_SC_UNKNOWN2", .addr = A_REG_SC_UNKNOWN2, .reset = 0x00000000, },

    { .name = "REG_SC_SVB1", .addr = A_REG_SC_SVB1, .reset = 0x00000000, },
    { .name = "REG_SC_SVB2", .addr = A_REG_SC_SVB2, .reset = 0x00000000, },
    { .name = "REG_SC_SVB3", .addr = A_REG_SC_SVB3, .reset = 0x00000000, },

    { .name = "SCSYSID0", .addr = A_SCSYSID0, .reset = 0x02000000, },
    { .name = "SCSYSID1", .addr = A_SCSYSID1, .reset = 0xE2, },
    { .name = "SCSYSID2", .addr = A_SCSYSID2, .reset = 0x18, },
    { .name = "SCSYSID3", .addr = A_SCSYSID3, .reset = 0x35, },

};

static RegisterAccessInfo hi_PMC_regs_access_info[] = {
    { .name = "PERI_PMC0", .addr = A_PERI_PMC0,
        .reset = 0x00000000,
    },{ .name = "PERI_PMC4", .addr = A_PERI_PMC4,
        .reset = 0x00000000,
    },{ .name = "PERI_PMC5", .addr = A_PERI_PMC5,
        .reset = 0x00000000,
    },{ .name = "PERI_PMC10", .addr = A_PERI_PMC10,
        .reset = 0x0000000A,
    },{ .name = "PERI_PMC11", .addr = A_PERI_PMC11,
        .reset = 0x00000000,
    },{ .name = "PERI_PMC12", .addr = A_PERI_PMC12,
        .reset = 0x00000000,
    },{ .name = "PERI_PMC13", .addr = A_PERI_PMC13,
        .reset = 0x01000000,
    },{ .name = "PERI_PMC31", .addr = A_PERI_PMC31,
        .reset = 0x00000000,
    },{ .name = "PERI_PMC68", .addr = A_PERI_PMC68,
        .reset = 0x00000000,
    },{ .name = "PERI_PMC69", .addr = A_PERI_PMC69,
        .reset = 0x00000000,
    },{ .name = "PERI_PMC70", .addr = A_PERI_PMC70,
        .reset = 0x00000000,
    },{ .name = "PERI_PMC71", .addr = A_PERI_PMC71,
        .reset = 0x00000000,
    },
};

static RegisterAccessInfo hi_DDRC_regs_access_info[] = {
    { .name = "AXI_CONFIG", .addr = A_AXI_CONFIG,
        .reset = 0x0006000C,
    },{ .name = "AXI_CKGCFG", .addr = A_AXI_CKGCFG,
        .reset = 0xFFFFFFFF,
    },{ .name = "AXI_STATUS", .addr = A_AXI_STATUS,
        .reset = 0x00000000,
    },{ .name = "AXI_CHCFG0", .addr = A_AXI_CHCFG0,
        .reset = 0x00000000,
    },{ .name = "AXI_CHCFG1", .addr = A_AXI_CHCFG1,
        .reset = 0x00000000,
    },{ .name = "AXI_CHCFG2", .addr = A_AXI_CHCFG2,
        .reset = 0x00000000,
    },{ .name = "AXI_CHCFG3", .addr = A_AXI_CHCFG3,
        .reset = 0x00000000,
    },{ .name = "AXI_CHCFG4", .addr = A_AXI_CHCFG4,
        .reset = 0x76543210,
    },{ .name = "AXI_CHCFG5", .addr = A_AXI_CHCFG5,
        .reset = 0xFEDCBA98,
    },{ .name = "AXI_LPCFG",  .addr = A_AXI_LPCFG,
        .reset = 0x00000000,
    },{ .name = "AXI_QOSCFG0", .addr = A_AXI_QOSCFG0,
        .reset = 0x00000000,
    },{ .name = "AXI_QOSCFG1", .addr = A_AXI_QOSCFG1,
        .reset = 0x00000000,
    },{ .name = "AXI_WRPRI", .addr = A_AXI_WRPRI,
        .reset = 0x00000000,
    },{ .name = "AXI_RDPRI", .addr = A_AXI_RDPRI,
        .reset = 0x00000000,
    },{ .name = "AXI_WRTOUT", .addr = A_AXI_WRTOUT,
        .reset = 0x00000000,
    },{ .name = "AXI_RDTOUT", .addr = A_AXI_RDTOUT,
        .reset = 0x00000000,
    },{ .name = "AXI_OSTDCFG0", .addr = A_AXI_OSTDCFG0,
        .reset = 0x1F1F1F1F,
    },{ .name = "AXI_OSTDCFG1", .addr = A_AXI_OSTDCFG1,
        .reset = 0x1F1F1F1F,
    },{ .name = "AXI_OSTDCFG2", .addr = A_AXI_OSTDCFG2,
        .reset = 0x00000000,
    },{ .name = "AXI_OSTDSTATUS", .addr = A_AXI_OSTDSTATUS,
        .reset = 0x00000000,
    },{ .name = "AXI_FLUX0", .addr = A_AXI_FLUX0,
        .reset = 0x00000000,
    },
};


#define HI_DDR_TEST(obj) OBJECT_CHECK(HiDDR_TESTState, (obj), TYPE_HI_DDR_TEST)
#define HI_SYS(obj) OBJECT_CHECK(HiSYSState, (obj), TYPE_HI_SYS)
#define HI_CRG(obj) OBJECT_CHECK(HiCRGState, (obj), TYPE_HI_CRG)
#define HI_DDRC(obj) OBJECT_CHECK(HiDDRCState, (obj), TYPE_HI_DDRC)
#define HI_PMC(obj) OBJECT_CHECK(HiPMCState, (obj), TYPE_HI_PMC)
#define HI_MISC(obj) OBJECT_CHECK(HiMISCState, (obj), TYPE_HI_MISC)
#define HI_IO_MUX(obj) OBJECT_CHECK(HiIO_MUXState, (obj), TYPE_HI_IO_MUX)
#define HI_IO_CTR(obj) OBJECT_CHECK(HiIO_CTRState, (obj), TYPE_HI_IO_CTR)
#define HI_USB_OHCI(obj) OBJECT_CHECK(HiUSB_OHCIState, (obj), TYPE_HI_USB_OHCI)
#define HI_SDIO0(obj) OBJECT_CHECK(HiSDIO0State, (obj), TYPE_HI_SDIO0)

static uint64_t case_SDIO0_reg_read(RegisterInfo *reg, uint64_t re, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, unsigned size)
{
    uint64_t read_val;
    switch (addr) {
    case 0x006C: /* MMC_CTRL_NOT_DOC */
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ 1);
        return extract64(read_val, 0, size * 8);
    default:
        read_val = register_read(reg, re, reg_array->prefix, reg_array->debug);
        return extract64(read_val, 0, size * 8);
    }
}

static void case_SDIO0_reg_write(RegisterInfo *reg, uint64_t we, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, uint64_t value)
{
    switch (addr) {
    default:
        register_write(reg, value, we, reg_array->prefix, reg_array->debug);
    }
}

static uint64_t case_IO_MUX_reg_read(RegisterInfo *reg, uint64_t re, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, unsigned size)
{
    uint64_t read_val;
    switch (addr) {
    default:
        read_val = register_read(reg, re, reg_array->prefix, reg_array->debug);
        return extract64(read_val, 0, size * 8);
    }
}

static void case_IO_MUX_reg_write(RegisterInfo *reg, uint64_t we, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, uint64_t value)
{
    switch (addr) {
    default:
        register_write(reg, value, we, reg_array->prefix, reg_array->debug);
    }
}

static uint64_t case_IO_CTR_reg_read(RegisterInfo *reg, uint64_t re, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, unsigned size)
{
    uint64_t read_val;
    switch (addr) {
    default:
        read_val = register_read(reg, re, reg_array->prefix, reg_array->debug);
        return extract64(read_val, 0, size * 8);
    }
}

static void case_IO_CTR_reg_write(RegisterInfo *reg, uint64_t we, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, uint64_t value)
{
    switch (addr) {
    default:
        register_write(reg, value, we, reg_array->prefix, reg_array->debug);
    }
}

static uint64_t case_MISC_reg_read(RegisterInfo *reg, uint64_t re, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, unsigned size)
{
    uint64_t read_val;
    switch (addr) {
    default:
        read_val = register_read(reg, re, reg_array->prefix, reg_array->debug);
        return extract64(read_val, 0, size * 8);
    }
}

static void case_MISC_reg_write(RegisterInfo *reg, uint64_t we, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, uint64_t value)
{
    switch (addr) {
    default:
        register_write(reg, value, we, reg_array->prefix, reg_array->debug);
    }
}

static uint64_t case_USB_OHCI_reg_read(RegisterInfo *reg, uint64_t re, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, unsigned size)
{
    uint64_t read_val;
    switch (addr) {
    default:
        read_val = register_read(reg, re, reg_array->prefix, reg_array->debug);
        return extract64(read_val, 0, size * 8);
    }
}

static void case_USB_OHCI_reg_write(RegisterInfo *reg, uint64_t we, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, uint64_t value)
{
    switch (addr) {
    default:
        register_write(reg, value, we, reg_array->prefix, reg_array->debug);
    }
}

static uint64_t case_DDR_TEST_reg_read(RegisterInfo *reg, uint64_t re, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, unsigned size)
{
    uint64_t read_val;
    switch (addr) {
    default:
        read_val = register_read(reg, re, reg_array->prefix, reg_array->debug);
        return extract64(read_val, 0, size * 8);
    }
}

static void case_DDR_TEST_reg_write(RegisterInfo *reg, uint64_t we, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, uint64_t value)
{
    switch (addr) {
    default:
        register_write(reg, value, we, reg_array->prefix, reg_array->debug);
    }
}

static uint64_t case_DDRC_reg_read(RegisterInfo *reg, uint64_t re, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, unsigned size)
{
    uint64_t read_val;
    switch (addr) {
    default:
        read_val = register_read(reg, re, reg_array->prefix, reg_array->debug);
        return extract64(read_val, 0, size * 8);
    }
}

static void case_DDRC_reg_write(RegisterInfo *reg, uint64_t we, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, uint64_t value)
{
    switch (addr) {
    default:
        register_write(reg, value, we, reg_array->prefix, reg_array->debug);
    }
}

static uint64_t case_PMC_reg_read(RegisterInfo *reg, uint64_t re, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, unsigned size)
{
    uint64_t read_val;
    switch (addr) {
    case 0x0000: /* PERI_PMC0 */
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ 1);
        return extract64(read_val, 0, size * 8);
    case 0x0010: /* PERI_PMC4 */
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ 1);
        return extract64(read_val, 0, size * 8);
    case 0x0028: /* PERI_PMC10 */
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ 1);
        return extract64(read_val, 0, size * 8);
    default:
        read_val = register_read(reg, re, reg_array->prefix, reg_array->debug);
        return extract64(read_val, 0, size * 8);
    }
}

static void case_PMC_reg_write(RegisterInfo *reg, uint64_t we, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, uint64_t value)
{
    switch (addr) {
    case 0x0000: /* PERI_PMC0 */
        register_write(reg, value, we, reg_array->prefix, /* debug */ 1);
        return;
    case 0x0010: /* PERI_PMC4 */
        register_write(reg, value, we, reg_array->prefix, /* debug */ 1);
        return;
    case 0x0028: /* PERI_PMC10 */
        register_write(reg, value, we, reg_array->prefix, /* debug */ 1);
        return;
    default:
        register_write(reg, value, we, reg_array->prefix, reg_array->debug);
    }
}

static uint64_t case_SYS_reg_read(RegisterInfo *reg, uint64_t re, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, unsigned size)
{
    uint64_t read_val;
    switch (addr) {
    case 0x0000: /* SC_CTRL */
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ 1);
        return extract64(read_val, 0, size * 8);
    case 0x00a4: /* REG_SC_SNAPSHOT_IMAGE_MAGIC */
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ 1);
        return extract64(read_val, 0, size * 8);
    case 0x013c: /* REG_SC_GEN1 */
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ 1);
        return extract64(read_val, 0, size * 8);
    case 0x008C: /* SYSSTAT */
        return 0x00000080;
    case 0x0140: /* REG_SC_GEN2 */
        return 0x00000004;
    default:
        read_val = register_read(reg, re, reg_array->prefix, reg_array->debug);
        return extract64(read_val, 0, size * 8);
    }
}

static void case_SYS_reg_write(RegisterInfo *reg, uint64_t we, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, uint64_t value)
{
    switch (addr) {
    case 0x0000: /* SC_CTRL */
        register_write(reg, value, we, reg_array->prefix, /* debug */ 1);
        return;
    case 0x0004: /* SC_SYSRES */
        qemu_system_reset_request(SHUTDOWN_CAUSE_GUEST_RESET);
        qemu_log_mask(LOG_GUEST_ERROR, "RESET REQUESTED\n");
        register_write(reg, value, we, reg_array->prefix, /* debug */ 1);
        return;
    default:
        register_write(reg, value, we, reg_array->prefix, reg_array->debug);
    }
}

static uint64_t case_CRG_reg_read(RegisterInfo *reg, uint64_t re, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, unsigned size)
{
    uint64_t read_val;
    switch (addr) {
    case 0x0000: /* PERI_CRG0,  */
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ 1);
        return extract64(read_val, 0, size * 8);
    case 0x0004: /* PERI_CRG1,  */
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ 1);
        return extract64(read_val, 0, size * 8);
    case 0x0030: /* PERI_CRG12 */
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ 0);
        return extract64(read_val, 0, size * 8);
    case 0x00C4: /* PERI_CRG49 */
        // qemu_log_mask(LOG_GUEST_ERROR, "SDIO0 read operations\n");
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ 1);
        return extract64(read_val, 0, size * 8);
        // return 0x00008202;
    case 0x00E4: /* PERI_CRG57 */
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ 1);
        return extract64(read_val, 0, size * 8);
    case 0x0104: /* PERI_CRG65 */ // Debug
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ 1);
        return extract64(read_val, 0, size * 8);
    case 0x00C0: /* PERI_CRG48 */
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ 1);
        return extract64(read_val, 0, size * 8);
    case 0x00DC: /* PERI_CRG55 */
        return 0x00000012;
    case 0x00E8: /* PERI_CRG58 */
        return 0x00000007;
    // case 0x00BC: /* VERSION */
    //     return 0x00000100;
    default:
        read_val = register_read(reg, re, reg_array->prefix, reg_array->debug);
        return extract64(read_val, 0, size * 8);
    }
}

static void case_CRG_reg_write(RegisterInfo *reg, uint64_t we, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, uint64_t value)
{
    switch (addr) {
    case 0x0000: /* PERI_CRG0 */
        register_write(reg, value, we, reg_array->prefix, /* debug */ 1);
        return;
    case 0x0004: /* PERI_CRG1 */
        register_write(reg, value, we, reg_array->prefix, /* debug */ 1);
        return;
    case 0x0030: /* PERI_CRG12 */
        register_write(reg, value, we, reg_array->prefix, /* debug */ 1);
        return;
    case 0x00C4: /* PERI_CRG49 */
        // qemu_log_mask(LOG_GUEST_ERROR, "SDIO0 write operations\n");
        register_write(reg, value, we, reg_array->prefix, /* debug */ 1);
        return;
    case 0x00E4: /* PERI_CRG57 */
        register_write(reg, value, we, reg_array->prefix, /* debug */ 1);
        return;
    case 0x0104: /* PERI_CRG65 */ // Debug
        /* Bit [5]: clock select for the FMC MUX I0 end (0: 24 MHz 1: 99 MHz) */
        register_write(reg, value, we, reg_array->prefix, /* debug */ 1);
        return;
    default:
        register_write(reg, value, we, reg_array->prefix, reg_array->debug);
    }
}

static inline uint64_t register_enabled_mask(int data_size, unsigned size)
{
    if (data_size < size) {
        size = data_size;
    }

    return MAKE_64BIT_MASK(0, size * 8);
}

#define HISI_DEF_TYPE(type_name)                                                    \
                                                                                    \
    static void hi_##type_name##_reg_write(void *opaque, hwaddr /* offset */ addr,  \
                              uint64_t value, unsigned size)                        \
    {                                                                               \
        RegisterInfoArray *reg_array = opaque;                                      \
        RegisterInfo *reg = NULL;                                                   \
                                                                                    \
        for (int i = 0; i < reg_array->num_elements; i++) {                         \
            if (reg_array->r[i]->access->addr == addr) {                            \
                reg = reg_array->r[i];                                              \
                break;                                                              \
            }                                                                       \
        }                                                                           \
                                                                                    \
        if (!reg) {                                                                 \
            if (HI_##type_name##_ERR_DEBUG == 1)                                    \
                qemu_log_mask(LOG_GUEST_ERROR,                                      \
                    "%s: write to unimplemented register at address: 0x%" PRIx64 "\n",  \
                    reg_array->prefix, addr);                                       \
            return;                                                                 \
        }                                                                           \
                                                                                    \
        /* Generate appropriate write enable mask */                                \
        uint64_t we = register_enabled_mask(reg->data_size, size);                  \
                                                                                    \
        case_##type_name##_reg_write(reg, we, addr, reg_array, value);              \
    }                                                                               \
                                                                                    \
    static uint64_t hi_##type_name##_reg_read(void *opaque, hwaddr /* offset */ addr, \
                                 unsigned size)                                     \
    {                                                                               \
        RegisterInfoArray *reg_array = opaque;                                      \
        RegisterInfo *reg = NULL;                                                   \
                                                                                    \
        for (int i = 0; i < reg_array->num_elements; i++) {                         \
            if (reg_array->r[i]->access->addr == addr) {                            \
                reg = reg_array->r[i];                                              \
                break;                                                              \
            }                                                                       \
        }                                                                           \
                                                                                    \
        if (!reg) {                                                                 \
            if (HI_##type_name##_ERR_DEBUG == 1)                                    \
                qemu_log_mask(LOG_GUEST_ERROR,                                      \
                    "%s:  read to unimplemented register at address: 0x%" PRIx64 "\n",  \
                    reg_array->prefix, addr);                                       \
            return 0;                                                               \
        }                                                                           \
                                                                                    \
        /* Generate appropriate read enable mask */                                 \
        uint64_t re = register_enabled_mask(reg->data_size, size);                  \
        return case_##type_name##_reg_read(reg, re, addr, reg_array, size);         \
    }                                                                               \
                                                                                    \
    static const MemoryRegionOps hi_##type_name##_ops = {                           \
        .read = hi_##type_name##_reg_read,                                          \
        .write = hi_##type_name##_reg_write,                                        \
        .endianness = DEVICE_LITTLE_ENDIAN                                          \
    };                                                                              \
                                                                                    \
    typedef struct Hi##type_name##State {                                           \
        SysBusDevice parent_obj;                                                    \
        MemoryRegion iomem;                                                         \
        qemu_irq irq;                                                               \
        uint32_t regs[R_HI_##type_name##_MAX];                                      \
        RegisterInfo regs_info[R_HI_##type_name##_MAX];                             \
    } Hi##type_name##State;                                                         \
                                                                                    \
    static void hi_##type_name##_reset(DeviceState *dev) {                          \
        Hi##type_name##State *s = HI_##type_name(dev);                              \
        unsigned int i;                                                             \
                                                                                    \
        for (i = 0; i < ARRAY_SIZE(s->regs_info); ++i) {                            \
            /**/register_reset(&s->regs_info[i]);                                   \
        }                                                                           \
        qemu_irq_lower(s->irq);                                                     \
    }                                                                               \
                                                                                    \
    static void hi_##type_name##_init(Object *obj) {                                \
        Hi##type_name##State *s = HI_##type_name(obj);                              \
        SysBusDevice *sbd = SYS_BUS_DEVICE(obj);                                    \
                                                                                    \
        RegisterInfoArray *reg_array;                                               \
                                                                                    \
        memory_region_init(&s->iomem, obj, TYPE_HI_##type_name,                     \
                            R_HI_##type_name##_MAX * 4);                            \
        reg_array = register_init_block32(DEVICE(obj),                              \
                                   hi_##type_name##_regs_access_info,               \
                                   ARRAY_SIZE(hi_##type_name##_regs_access_info),   \
                                   s->regs_info, s->regs,                           \
                                   &hi_##type_name##_ops,                           \
                                   HI_##type_name##_ERR_DEBUG,                      \
                                   R_HI_##type_name##_MAX * 4);                     \
                                                                                    \
        memory_region_add_subregion(&s->iomem, 0x00, &reg_array->mem);              \
        sysbus_init_mmio(sbd, &s->iomem);                                           \
        sysbus_init_irq(SYS_BUS_DEVICE(obj), &s->irq);                              \
                                                                                    \
    }                                                                               \
                                                                                    \
    static void hi_##type_name##_class_init(ObjectClass *klass, void *data) {       \
        DeviceClass *dc = DEVICE_CLASS(klass);                                      \
        dc->desc = "Hisilicon ##type_name## registers";                             \
        dc->reset = hi_##type_name##_reset; \
        /*device_class_set_legacy_reset(dc, hi_##type_name##_reset);  */                \
    }                                                                               \
    static const TypeInfo hi_##type_name##_info = {                                 \
     .name = TYPE_HI_##type_name,                                                   \
     .parent = TYPE_SYS_BUS_DEVICE,                                                 \
     .instance_size = sizeof(Hi##type_name##State),                                 \
     .class_init = hi_##type_name##_class_init,                                     \
     .instance_init = hi_##type_name##_init,                                        \
    };                                                                              \
    static void hi_##type_name##_register_types(void) {                             \
        type_register_static(&hi_##type_name##_info);                               \
    }                                                                               \
    type_init(hi_##type_name##_register_types);

HISI_DEF_TYPE(DDR_TEST);
HISI_DEF_TYPE(DDRC);
HISI_DEF_TYPE(PMC);
HISI_DEF_TYPE(SYS);
HISI_DEF_TYPE(CRG);
// HISI_DEF_TYPE(FMC);
HISI_DEF_TYPE(MISC);
HISI_DEF_TYPE(IO_MUX);
HISI_DEF_TYPE(IO_CTR);
HISI_DEF_TYPE(USB_OHCI);
HISI_DEF_TYPE(SDIO0);
