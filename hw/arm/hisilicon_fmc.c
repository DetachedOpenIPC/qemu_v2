// #include "hw/sysbus.h"
// #include "hw/loader.h"
// #include "qemu/log.h"
// #include "qemu/module.h"
// #include "qemu/error-report.h"
// #include "qemu/option.h"
// #include "qemu/gendrv.h"

#include "qemu/osdep.h"
#include "qapi/error.h"
#include "cpu.h"
#include "hw/sysbus.h"
#include "migration/vmstate.h"
#include "hw/arm/boot.h"
#include "hw/net/smc91c111.h"
#include "net/net.h"
#include "sysemu/sysemu.h"
#include "hw/pci/pci.h"
#include "hw/i2c/i2c.h"
#include "hw/i2c/arm_sbcon_i2c.h"
#include "hw/irq.h"
#include "hw/boards.h"
#include "hw/block/flash.h"
#include "qemu/error-report.h"
#include "hw/char/pl011.h"
#include "hw/sd/sd.h"
#include "qom/object.h"
#include "qemu/units.h"
#include "qemu/log.h"
#include <stdint.h>

#include "hw/sysbus.h"
#include "qemu/module.h"
#include "qemu/log.h"
#include "qemu/option.h"
#include "qemu/osdep.h"
#include "hw/ssi/ssi.h"
#include "sysemu/block-backend.h"
#include "hw/register.h"

// #define MYFMC_TYPE "myfmc"

#define TYPE_HI3516_FMC "hi3516-fmc"
#define HI3516_FMC(obj) OBJECT_CHECK(MyFMCState, (obj), TYPE_HI3516_FMC)
// #define TYPE_HISI_FMC "hisi_fmc"
// OBJECT_DECLARE_SIMPLE_TYPE(MyFMCState, HISI_FMC)

REG32(FMC_CFG, 0x0000)              // Component configuration
REG32(GLOBAL_CFG, 0x0004)           // Global configuration
REG32(TIMING_SPI_CFG, 0x0008)       // SPI timing configuration
REG32(FMC_INT, 0x0018)              // Interrupt status
REG32(FMC_INT_EN, 0x001C)           // Interrupt enable
REG32(FMC_INT_CLR, 0x0020)          // Interrupt clear
REG32(FMC_CMD, 0x0024)              // Command word configuration
REG32(FMC_ADDRH, 0x0028)            // Upper-byte component address configuration
REG32(FMC_ADDRL, 0x002C)            // Lower-byte component address configuration
REG32(FMC_OP_CFG, 0x0030)           // Operation configuration
REG32(FMC_DATA_NUM, 0x0038)         // Data length
REG32(FMC_OP, 0x003C)               // Operation
REG32(FMC_DMA_LEN, 0x0040)          // DMA operation length
REG32(FMC_DMA_AHB_CTRL, 0x0048)     // DMA AHB bus control
REG32(FMC_DMA_SADDR_D0, 0x004C)     // DDR start address register 0 for DMA o
REG32(FMC_DMA_SADDR_OOB, 0x005C)    // DDR OOB information storage startaddress register for DMA o
REG32(FMC_OP_CTRL, 0x0068)          // DMA operation control
REG32(FMC_TIMEOUT_WR, 0x006C)       // Write operation timeout
REG32(FMC_OP_PARA, 0x0070)          // Data segment ID register for reading/writing to the SPI NAND flash in
REG32(FMC_BOOT_SET, 0x0074)         // Boot setting
REG32(FMC_LP_CTRL, 0x0078)          // Low-power control
REG32(FMC_ERR_THD, 0x00A8)          // ECC alarm threshold
REG32(FMC_STATUS, 0x00AC)           // Component operating status
REG32(FMC_MEM_CTRL, 0x00B4)         // SRAM pin configuration
REG32(VERSION, 0x00BC)              // Version
REG32(FMC_ERR_NUM0_BUF0, 0x00C0)    // SPI NAND flash error correction information 0 statistics register for the first buffer
REG32(FMC_ERR_ALARM_ADDRH, 0x00D0)  // Upper-byte ECC alarm flash address
REG32(FMC_ERR_ALARM_ADDRL, 0x00D4)  // Lower-byte ECC alarm flash address
REG32(FMC_ECC_INVALID_ADDRH, 0x00D8) // Upper-byte ECC uncorrectable address
REG32(FMC_ECC_INVALID_ADDRL, 0x00DC) // Lower-byte ECC uncorrectable address

#define HI_FMC_ERR_DEBUG      1
#define R_HI_FMC_MAX (R_FMC_ECC_INVALID_ADDRL + 1)


typedef struct MyFMCState {
    SysBusDevice parent_obj;
    MemoryRegion iomem;
    // uint8_t *flash_image;    // Буфер для образа флеш
    // size_t flash_size;       // Размер образа
    // bool loaded;             // Загружен ли образ
    // char *flash_filename;    // Имя файла образа
    // uint32_t registers[16]; // Простая модель регистров
    // bool busy;
    uint32_t regs[R_HI_FMC_MAX];
    RegisterInfo regs_info[R_HI_FMC_MAX];

    BlockBackend *blk;

    SSIBus *spi_bus;           // SPI шина
    qemu_irq cs_line;           // Сигнал Chip Select

    qemu_irq irq;

    uint32_t reg_cr;    // Control Register
    uint32_t reg_sr;    // Status Register
    uint32_t reg_tx;    // Transmit Data
    uint32_t reg_rx;    // Receive Data

    uint8_t rx_buf[4];
    uint8_t rx_pos;
    bool command_mode;


        /* depends on the controller type */
    uint8_t r_conf;
    uint8_t r_ce_ctrl;
    uint8_t r_ctrl0;
    uint8_t r_timings;
    uint8_t conf_enable_w0;


    qemu_irq *cs_lines;
    uint8_t cs_num_max;

    bool unselect;
} MyFMCState;

// static uint64_t fmc_cmd_pre_write(RegisterInfo *opaque, uint64_t val)
// {
//     MyFMCState *s = (MyFMCState *)opaque;

//     /*// Пример обработки Control Register
//     if (val & CR_ENABLE) {
//         start_flash_transfer(s);
//     }*/
//     (void)s;
//     qemu_log_mask(LOG_GUEST_ERROR, "fmc_cmd_pre_write: 0x%08lx\n", val);
//     qemu_irq_pulse(s->irq);
//     return 0xDEEDBEED;
// }

// static void fmc_cmd_post_write(RegisterInfo *opaque, uint64_t val)
// // static void fmc_cr_post_write(void *opaque, uint64_t val)
// // static void fmc_cr_post_write(void *opaque, hwaddr addr, uint64_t val)
// {
//     MyFMCState *s = (MyFMCState *)opaque;

//     /*// Пример обработки Control Register
//     if (val & CR_ENABLE) {
//         start_flash_transfer(s);
//     }*/
//     (void)s;
//     qemu_log_mask(LOG_GUEST_ERROR, "fmc_cr_post_write: 0x%08lx\n", val);
//     qemu_irq_pulse(s->irq);
// }

// static uint64_t fmc_cmd_post_read(RegisterInfo *opaque, hwaddr addr)
// {
//     MyFMCState *s = (MyFMCState *)opaque;
//     (void)s;
//     qemu_log_mask(LOG_GUEST_ERROR, "fmc_cmd_post_read: 0x%08lx\n", addr);

//     // // Обновление Status Register перед чтением
//     // s->reg_sr = get_current_status(s);
//     // return s->reg_sr;
//     return 0x00000000;

// }

static RegisterAccessInfo hi_fmc_regs_access_info[] = {
    { .name = "FMC_CFG", .addr = A_FMC_CFG, .reset = 0x00001820, },
    { .name = "GLOBAL_CFG", .addr = A_GLOBAL_CFG, .reset = 0x00000040, },
    { .name = "TIMING_SPI_CFG", .addr = A_TIMING_SPI_CFG, .reset = 0x0000066F, },
    { .name = "FMC_INT", .addr = A_FMC_INT, .reset = 0x00000000, },
    { .name = "FMC_INT_EN", .addr = A_FMC_INT_EN, .reset = 0x00000000, },
    { .name = "FMC_INT_CLR", .addr = A_FMC_INT_CLR, .reset = 0x00000000, },
    { .name = "FMC_CMD", .addr = A_FMC_CMD, .reset = 0x00000000,
        // .post_write = fmc_cmd_post_write,
        // .pre_write = fmc_cmd_pre_write,
        // .post_read = fmc_cmd_post_read
    },
    { .name = "FMC_ADDRH", .addr = A_FMC_ADDRH, .reset = 0x00000000, },
    { .name = "FMC_ADDRL", .addr = A_FMC_ADDRL, .reset = 0x00000000, },
    { .name = "FMC_OP_CFG", .addr = A_FMC_OP_CFG, .reset = 0x00000000, },
    { .name = "FMC_DATA_NUM", .addr = A_FMC_DATA_NUM, .reset = 0x00000000, },
    { .name = "FMC_OP", .addr = A_FMC_OP, .reset = 0x00000000, },
    { .name = "FMC_DMA_LEN", .addr = A_FMC_DMA_LEN, .reset = 0x00000000, },
    { .name = "FMC_DMA_AHB_CTRL", .addr = A_FMC_DMA_AHB_CTRL, .reset = 0x00000007, },
    { .name = "FMC_DMA_SADDR_D0", .addr = A_FMC_DMA_SADDR_D0, .reset = 0x00000000, },
    { .name = "FMC_DMA_SADDR_OOB", .addr = A_FMC_DMA_SADDR_OOB, .reset = 0x00000000, },
    { .name = "FMC_OP_CTRL", .addr = A_FMC_OP_CTRL, .reset = 0x00030200, },
    { .name = "FMC_TIMEOUT_WR", .addr = A_FMC_TIMEOUT_WR, .reset = 0x00FFFFFF, },
    { .name = "FMC_OP_PARA", .addr = A_FMC_OP_PARA, .reset = 0x00000000, },
    { .name = "FMC_BOOT_SET", .addr = A_FMC_BOOT_SET, .reset = 0x00000001, },
    { .name = "FMC_LP_CTRL", .addr = A_FMC_LP_CTRL, .reset = 0x00000000, },
    { .name = "FMC_ERR_THD", .addr = A_FMC_ERR_THD, .reset = 0x000000FF, },
    { .name = "FMC_STATUS", .addr = A_FMC_STATUS, .reset = 0x00000000, },
    { .name = "FMC_MEM_CTRL", .addr = A_FMC_MEM_CTRL, .reset = 0x00005222, },
    { .name = "VERSION", .addr = A_VERSION, .reset = 0x00000100, },
    { .name = "FMC_ERR_NUM0_BUF0", .addr = A_FMC_ERR_NUM0_BUF0, .reset = 0x00000000, },
    { .name = "FMC_ERR_ALARM_ADDRH", .addr = A_FMC_ERR_ALARM_ADDRH, .reset = 0x00000000, },
    { .name = "FMC_ERR_ALARM_ADDRL", .addr = A_FMC_ERR_ALARM_ADDRL, .reset = 0x00000000, },
    { .name = "FMC_ECC_INVALID_ADDRH", .addr = A_FMC_ECC_INVALID_ADDRH, .reset = 0x00000000, },
    { .name = "FMC_ECC_INVALID_ADDRL", .addr = A_FMC_ECC_INVALID_ADDRL, .reset = 0x00000000, },
    // { .name = "DDR_TEST_UNKNOWN1", .addr = A_DDR_TEST_UNKNOWN1, .reset = 0x00000000, },
};

#define VERBOSE 1

#define     CTRL_READMODE          0x0
#define     CTRL_FREADMODE         0x1
#define     CTRL_WRITEMODE         0x2
#define     CTRL_USERMODE          0x3

/* Flash opcodes. */
#define SPI_OP_READ       0x03    /* Read data bytes (low frequency) */

static inline int fmc_flash_mode(const MyFMCState *s)
{
    // const HisiliconSMCState *s = fl->controller;


    // qemu_log_mask(LOG_GUEST_ERROR, "hisilicon_smc_flash_mode %d\n", s->regs[s->r_ctrl0 + fl->cs] & CTRL_CMD_MODE_MASK);

    // qemu_log_mask(LOG_GUEST_ERROR, "[hisilicon_smc_flash_mode] s->regs[R_FMC_OP] = 0x%08x, %d\n", 0x00000070, (0x00000050 & (1 << 5)));
    // qemu_log_mask(LOG_GUEST_ERROR, "[hisilicon_smc_flash_mode] s->regs[R_FMC_OP] = 0x%08x, %d\n", s->regs[R_FMC_OP], s->regs[R_FMC_OP] & 0x20);
    // qemu_log_mask(LOG_GUEST_ERROR, "[hisilicon_smc_flash_mode] s->r_ctrl0 + fl->cs = %d\n", s->r_ctrl0 + fl->cs);
    // qemu_log_mask(LOG_GUEST_ERROR, "[hisilicon_smc_flash_mode] s->regs[s->r_ctrl0 + fl->cs] = 0x%08x\n", s->regs[s->r_ctrl0 + fl->cs]);

    // return s->regs[R_FMC_OP] & 20;

    bool write_data_en = (s->regs[R_FMC_OP] & (1 << 5)); // write_data_en = 5
    bool  read_data_en = (s->regs[R_FMC_OP] & (1 << 2)); // read_data_en  = 2
    // qemu_log_mask(LOG_GUEST_ERROR, "fmc_flash_mode write_data_en: %d, read_data_en: %d\n", write_data_en, read_data_en);
// #define     CTRL_READMODE          0x0
// #define     CTRL_FREADMODE         0x1
// #define     CTRL_WRITEMODE         0x2
// #define     CTRL_USERMODE          0x3

    // if (s->regs[R_FMC_OP] == 0x00000000) return CTRL_READMODE;
    if (write_data_en) return CTRL_WRITEMODE;
    if (read_data_en) return CTRL_READMODE;
    // return CTRL_FREADMODE;
    return CTRL_USERMODE;
    // return CTRL_READMODE;
    // return s->regs[s->r_ctrl0 + fl->cs] & CTRL_CMD_MODE_MASK;
}

static inline int fmc_flash_cmd(const MyFMCState *s)
{
    // const HisiliconSMCState *s = fl->controller;

    // qemu_log_mask(LOG_GUEST_ERROR, "\n[hisilicon_smc_flash_cmd] s->regs[R_FMC_CMD] = 0x%08x\n", s->regs[R_FMC_CMD]);
    int cmd = s->regs[R_FMC_CMD] & 0xFF; // 8 bit mask: 0b00000000000000000000000011111111

    // int cmd = (s->regs[s->r_ctrl0 + fl->cs] >> CTRL_CMD_SHIFT) & CTRL_CMD_MASK;
    // int cmd = (s->regs[s->r_ctrl0 + fl->cs] >> CTRL_CMD_SHIFT) & CTRL_CMD_MASK;
    // qemu_log_mask(LOG_GUEST_ERROR, "\n[hisilicon_smc_flash_cmd] cmd = 0x%02x\n", cmd);
    // qemu_log_mask(LOG_GUEST_ERROR, "[hisilicon_smc_flash_cmd] s->regs[s->r_ctrl0 + fl->cs] = 0x%08x\n", s->regs[s->r_ctrl0 + fl->cs]);
    // qemu_log_mask(LOG_GUEST_ERROR, "[hisilicon_smc_flash_cmd] cmd = %d\n", cmd);
    /*
     * In read mode, the default SPI command is READ (0x3). In other
     * modes, the command should necessarily be defined
     *
     * TODO: add support for READ4 (0x13) on AST2600
     */
    if (fmc_flash_mode(s) == CTRL_READMODE) {
        cmd = SPI_OP_READ;
        // qemu_log_mask(LOG_GUEST_ERROR, "[hisilicon_smc_flash_cmd] cmd = SPI_OP_READ\n\n");
    }

    if (!cmd) {
        qemu_log_mask(LOG_GUEST_ERROR, "no command defined for mode %d\n", fmc_flash_mode(s));
    }

    return cmd;
}

// static int fmc_flash_dummies(const MyFMCState *s)
// {
//     // const HisiliconSMCState *s = fl->controller;
//     uint32_t r_ctrl0 = s->regs[s->r_ctrl0 + fl->cs];
//     uint32_t dummy_high = (r_ctrl0 >> CTRL_DUMMY_HIGH_SHIFT) & 0x1;
//     uint32_t dummy_low = (r_ctrl0 >> CTRL_DUMMY_LOW_SHIFT) & 0x3;
//     uint32_t dummies = ((dummy_high << 2) | dummy_low) * 8;

//     if (r_ctrl0 & CTRL_IO_DUAL_ADDR_DATA) {
//         dummies /= 2;
//     }

//     return dummies;
// }

#define fmc_addr_byte_enabled(s, i)                               \
    (!((s)->regs[R_CE_CMD_CTRL] & (1 << (CTRL_ADDR_BYTE0_DISABLE_SHIFT + (i)))))

static void fmc_flash_setup(MyFMCState *s, uint32_t addr)
{
    // const HisiliconSMCState *s = fl->controller;
    uint8_t cmd = fmc_flash_cmd(s);
    // qemu_log_mask(LOG_GUEST_ERROR, "[fmc_flash_setup] cmd  = %d\n", cmd);
    int i = (s->regs[R_FMC_CFG] & (1 << 10)) ? 4 : 3; // spi_nor_addr_mode = 10 // hisilicon_smc_flash_addr_width(s);
    qemu_log_mask(LOG_GUEST_ERROR, "[fmc_flash_setup] addr = 0x%08x, i = %d, cmd = 0x%02x\n", addr, i, cmd);

    /* Flash access can not exceed CS segment */
    // uint32_t old_addr = addr;
    // addr = hisilicon_smc_check_segment_addr(s, addr);
    // qemu_log_mask(LOG_GUEST_ERROR, "[hisilicon_smc_flash_setup] addr = 0x%08x (0x%08x)\n", addr, old_addr);

    // ssi_transfer(s->spi_bus, cmd);
    while (i--) {
        // if (fmc_addr_byte_enabled(s, i)) {
            // qemu_log_mask(LOG_GUEST_ERROR, "[hisilicon_smc_flash_setup] hisilicon_smc_addr_byte_enabled i: %d\n", i);
            // ssi_transfer(s->spi_bus, (addr >> (i * 8)) & 0xff);
        // }
    }

    /*
     * Use fake transfers to model dummy bytes. The value should
     * be configured to some non-zero value in fast read mode and
     * zero in read mode. But, as the HW allows inconsistent
     * settings, let's check for fast read mode.
     */
    // (void)fmc_flash_dummies;
    /*if (fmc_flash_mode(s) == CTRL_FREADMODE) {
        for (i = 0; i < fmc_flash_dummies(fl); i++) {
            ssi_transfer(s->spi_bus, s->regs[R_DUMMY_DATA] & 0xff);
        }
    }*/
}

static void fmc_flash_do_select(MyFMCState *s, bool unselect)
{
    // HisiliconSMCState *s = fl->controller;

    // trace_hisilicon_smc_flash_select(fl->cs, unselect ? "un" : "");
    s->unselect = unselect;
    qemu_set_irq(s->cs_lines[0], unselect);
    // qemu_set_irq(s->cs_lines[fl->cs], unselect);
}

static void fmc_flash_select(MyFMCState *s)
{
    fmc_flash_do_select(s, false);
}

static void fmc_flash_unselect(MyFMCState *s)
{
    fmc_flash_do_select(s, true);
}

static void sfmode(int fmode) {
    switch (fmode) {
    case CTRL_WRITEMODE:
        qemu_log_mask(LOG_GUEST_ERROR, "CTRL_WRITEMODE\n");
        break;
    case CTRL_USERMODE:
        qemu_log_mask(LOG_GUEST_ERROR, "CTRL_USERMODE\n");
        break;
    case CTRL_READMODE:
        qemu_log_mask(LOG_GUEST_ERROR, "CTRL_READMODE\n");
        break;
    case CTRL_FREADMODE:
        qemu_log_mask(LOG_GUEST_ERROR, "CTRL_FREADMODE\n");
        break;
    default:
        qemu_log_mask(LOG_GUEST_ERROR, "UNKNOWN\n");
    }
}

static uint64_t case_fmc_reg_read(RegisterInfo *reg, uint64_t re, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, unsigned size)
{

    MyFMCState *s = (MyFMCState *)reg;

    uint64_t read_val;

    uint64_t ret = 0;
    int fmode;

    switch (addr) {
    case 0x0000: /* FMC_CFG */
        // return 0x00001C20;
        // unsigned int reg, flash_type;
//         unsigned int flash_type;

// #define FLASH_SEL_SHIFT             1
// #define FLASH_SEL_MASK              (0x3 << FLASH_SEL_SHIFT)

//         flash_type = (0x00001820 & FLASH_SEL_MASK);
//         qemu_log_mask(LOG_GUEST_ERROR, "FLASH_SEL_MASK: 0x%x\n", FLASH_SEL_MASK);
//         qemu_log_mask(LOG_GUEST_ERROR, "flash_type: 0x%x\n", flash_type);

//         flash_type = (0x00001820 & FLASH_SEL_MASK) >> FLASH_SEL_SHIFT;
//         qemu_log_mask(LOG_GUEST_ERROR, "flash_type: 0x%x\n", flash_type);
//         (void)flash_type;
        // return 0x00001820;
        read_val = register_read(reg, re, reg_array->prefix, /* debug */ VERBOSE);
        return extract64(read_val, 0, size * 8);
    case 0x003C: /* FMC_OP */

        // int i;

        fmode = fmc_flash_mode(s);
        // int fmode = fmc_flash_mode(s);

        sfmode(fmode);
        int cmd = s->regs[R_FMC_CMD] & 0xFF; // 8 bit mask: 0b00000000000000000000000011111111

        switch (fmode) {
        case CTRL_USERMODE:
            fmc_flash_select(s);
            // ret = (uint64_t) ssi_transfer(s->spi, 0x9f); // << (8 * i);
            // qemu_log_mask(LOG_GUEST_ERROR, "hisilicon_smc_flash_read size: %d, ret: 0x%08lx\n", size, ret);
            // for (i = 0; i < size; i++) {
            //     // ret |= (uint64_t) ssi_transfer(s->spi, 0x9f); // << (8 * i);
            //     ret |= (uint64_t) ssi_transfer(s->spi, 0x9f) << (8 * i);

            // }
            if (cmd == 0x9f) size = 4;
            // for (i = size; i > 0; i--) {
            //     // ret |= (uint64_t) ssi_transfer(s->spi, 0x9f); // << (8 * i);
            //     ret |= (uint64_t) ssi_transfer(s->spi, cmd) << (8 * i);
            //     // ret |= (uint64_t) ssi_transfer(s->spi, 0x9f) << (8 * i);
            //     // qemu_log_mask(LOG_GUEST_ERROR, "hisilicon_smc_flash_read size: %d, ret: 0x%08lx\n", size, ret);
            // }
            for (int i = 0; i < size; i++) {
                // ret |= (uint64_t) ssi_transfer(s->spi_bus, cmd) << (8 * i);
            }
            if (cmd == 0x9f) ret = ret >> 8;
            // qemu_log_mask(LOG_GUEST_ERROR, "hisilicon_smc_flash_read size: %d, ret: 0x%08lx\n", size, ret);
            fmc_flash_unselect(s);
            break;
        case CTRL_READMODE:
        case CTRL_FREADMODE:
            qemu_log_mask(LOG_GUEST_ERROR, "============ 0\n");
            fmc_flash_select(s);
            qemu_log_mask(LOG_GUEST_ERROR, "============ 1\n");
            // hisilicon_smc_flash_select(fl);
            fmc_flash_setup(s, addr);
            qemu_log_mask(LOG_GUEST_ERROR, "============ 2\n");

            for (int i = 0; i < size; i++) {
                qemu_log_mask(LOG_GUEST_ERROR, "============ 3\n");
                ret |= (uint64_t) ssi_transfer(s->spi_bus, 0x0) << (8 * i);
            }
        //     // ret = (uint64_t) ssi_transfer(s->spi, 0x9f); // << (8 * i);
        //     // qemu_log_mask(LOG_GUEST_ERROR, "hisilicon_smc_flash_read size: %d, ret: 0x%08lx\n", size, ret);

        //     // hisilicon_smc_flash_unselect(fl);
            qemu_log_mask(LOG_GUEST_ERROR, "============ 4\n");
            fmc_flash_unselect(s);
            break;
        default:
            // hisilicon_smc_error("invalid flash mode %d", hisilicon_smc_flash_mode(fl));
            qemu_log_mask(LOG_GUEST_ERROR, "invalid flash mode %d\n", fmc_flash_mode(s));
        }
        return ret;

    //     return 0x00000004;
    case 0x00BC: /* VERSION */
        return 0x00000100;
    default:
        read_val = register_read(reg, re, reg_array->prefix, reg_array->debug);
        return extract64(read_val, 0, size * 8);
    }


//     uint64_t ret = 0;
//     int i;

//     int fmode = fmc_flash_mode(s);
//     // #define     CTRL_READMODE          0x0
// // #define     CTRL_FREADMODE         0x1
// // #define     CTRL_WRITEMODE         0x2
// // #define     CTRL_USERMODE          0x3

//     sfmode(fmode);

//     // (void)fmode;
//     (void)ret;
//     // (void)i;

//     int cmd = s->regs[R_FMC_CMD] & 0xFF; // 8 bit mask: 0b00000000000000000000000011111111

//     // (void)cmd;

//     switch (fmode) {
//     case CTRL_USERMODE:
//         fmc_flash_select(s);
//         // ret = (uint64_t) ssi_transfer(s->spi, 0x9f); // << (8 * i);
//         // qemu_log_mask(LOG_GUEST_ERROR, "hisilicon_smc_flash_read size: %d, ret: 0x%08lx\n", size, ret);
//         // for (i = 0; i < size; i++) {
//         //     // ret |= (uint64_t) ssi_transfer(s->spi, 0x9f); // << (8 * i);
//         //     ret |= (uint64_t) ssi_transfer(s->spi, 0x9f) << (8 * i);

//         // }
//         if (cmd == 0x9f) size = 4;
//         // for (i = size; i > 0; i--) {
//         //     // ret |= (uint64_t) ssi_transfer(s->spi, 0x9f); // << (8 * i);
//         //     ret |= (uint64_t) ssi_transfer(s->spi, cmd) << (8 * i);
//         //     // ret |= (uint64_t) ssi_transfer(s->spi, 0x9f) << (8 * i);
//         //     // qemu_log_mask(LOG_GUEST_ERROR, "hisilicon_smc_flash_read size: %d, ret: 0x%08lx\n", size, ret);
//         // }
//         for (int i = 0; i < size; i++) {
//             // ret |= (uint64_t) ssi_transfer(s->spi_bus, cmd) << (8 * i);
//         }
//         if (cmd == 0x9f) ret = ret >> 8;
//         // qemu_log_mask(LOG_GUEST_ERROR, "hisilicon_smc_flash_read size: %d, ret: 0x%08lx\n", size, ret);
//         fmc_flash_unselect(s);
//         break;
//     case CTRL_READMODE:
//     case CTRL_FREADMODE:
//         // hisilicon_smc_flash_select(fl);
//         fmc_flash_setup(s, addr);

//         for (i = 0; i < size; i++) {
//             // ret |= (uint64_t) ssi_transfer(s->spi_bus, 0x0) << (8 * i);
//         }
//     //     // ret = (uint64_t) ssi_transfer(s->spi, 0x9f); // << (8 * i);
//     //     // qemu_log_mask(LOG_GUEST_ERROR, "hisilicon_smc_flash_read size: %d, ret: 0x%08lx\n", size, ret);

//     //     // hisilicon_smc_flash_unselect(fl);
//         break;
//     default:
//         // hisilicon_smc_error("invalid flash mode %d", hisilicon_smc_flash_mode(fl));
//         qemu_log_mask(LOG_GUEST_ERROR, "invalid flash mode %d\n", fmc_flash_mode(s));
//     }
//     return ret;
    // qemu_log_mask(LOG_GUEST_ERROR, "[hisilicon_smc_flash_read] addr: 0x%04lx, size: %u, ret: 0x%08lx, mode: %d\n",
    //     addr, size, ret, fmode);

    // // qemu_log_mask(LOG_GUEST_ERROR, "[hisilicon_smc_flash_read] fl->cs: %d, addr: 0x%04lx, size: %u, ret: 0x%08lx, mode: %d\n",
    // //     fl->cs, addr, size, ret, fmode);
    // // trace_hisilicon_smc_flash_read(fl->cs, addr, size, ret,
    // //                             hisilicon_smc_flash_mode(fl));

    // // return 0x00c22618;
    // s->regs[R_FMC_CMD] = 0x00000000;

    // // s->regs[R_FMC_OP] &= ~(1 << 2); // read_data_en  = 2
    // return ret;




}

static void case_fmc_reg_write(RegisterInfo *reg, uint64_t we, hwaddr /* offset */ addr,
                          RegisterInfoArray *reg_array, uint64_t value)
{
    MyFMCState *s = (MyFMCState *)reg;


    switch (addr) {
    case 0x0000: /* FMC_CFG */
        register_write(reg, value, we, reg_array->prefix, /* debug */ VERBOSE);
        return;
    case 0x0008: /* TIMING_SPI_CFG */
        register_write(reg, value, we, reg_array->prefix, /* debug */ VERBOSE);
        return;
    case 0x0024: /* FMC_CMD */
        qemu_log_mask(LOG_GUEST_ERROR, "WR addr[0x%04lx][%12s] <= 0x%08lx (CMD READ FLASH ID - 0x9f)\n", addr, "FMC_CMD", value);
            // s->regs[addr] = value & 0xff;
        register_write(reg, value, we, reg_array->prefix, /* debug */ 0);
        return;
    case 0x003C: /* FMC_OP */
        // if (value == 0x85)
        // return 0x00000004;
        // register_write(reg, value, we, reg_array->prefix, /* debug */ VERBOSE);
        s->regs[R_FMC_STATUS] = 0x003C;
        s->regs[R_FMC_OP] = 0x00000004;
        // s->regs[0x00AC] = 0x003C;
        // s->regs[0x003C] = 0x00000004;
        // register_write(reg, 0x00000004, we, reg_array->prefix, /* debug */ VERBOSE);
        // reg_array[0x00AC] = 0x003C;
        // reg_array[0x003C] = 0x00000004;
        // register_write_val(reg, new_val);
        // qemu_irq_pulse(s->irq);
        // qemu_irq_lower(s->irq);
        (void)s;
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

static void hi_fmc_reg_write(void *opaque, hwaddr /* offset */ addr,
                              uint64_t value, unsigned size)
{
    // MyFMCState *s = HI3516_FMC((MyFMCState *)opaque);

    // RegisterInfoArray *reg_array = s->regs;
    RegisterInfoArray *reg_array = opaque;
    RegisterInfo *reg = NULL;

    // XlnxZDMA *s = XLNX_ZDMA(opaque);

    // MyFMCState *s = HI3516_FMC(opaque);

    for (int i = 0; i < reg_array->num_elements; i++) {
        if (reg_array->r[i]->access->addr == addr) {
            reg = reg_array->r[i];
            break;
        }
    }

    if (!reg) {
        if (HI_FMC_ERR_DEBUG == 1)
            qemu_log_mask(LOG_GUEST_ERROR,
                "%s: write to unimplemented register at address: 0x%" PRIx64 "\n",
                reg_array->prefix, addr);
        return;
    }

    /* Generate appropriate write enable mask */
    uint64_t we = register_enabled_mask(reg->data_size, size);

    case_fmc_reg_write(reg, we, addr, reg_array, value);
    // qemu_irq_lower(s->irq);
}

static uint64_t hi_fmc_reg_read(void *opaque, hwaddr /* offset */ addr,
                             unsigned size)
{
    // RegisterInfoArray *reg_array = s->regs;
    RegisterInfoArray *reg_array = opaque;
    RegisterInfo *reg = NULL;

    for (int i = 0; i < reg_array->num_elements; i++) {
        if (reg_array->r[i]->access->addr == addr) {
            reg = reg_array->r[i];
            break;
        }
    }

    if (!reg) {
        if (HI_FMC_ERR_DEBUG == 1)
            qemu_log_mask(LOG_GUEST_ERROR,
                "%s:  read to unimplemented register at address: 0x%" PRIx64 "\n",
                reg_array->prefix, addr);
        return 0;
    }

    // (void)case_fmc_reg_read;



    /* Generate appropriate read enable mask */
    uint64_t re = register_enabled_mask(reg->data_size, size);
    return case_fmc_reg_read(reg, re, addr, reg_array, size);



    // // RegisterInfoArray *reg_array = s->regs;
    // RegisterInfoArray *reg_array = opaque;
    // RegisterInfo *reg = NULL;

    // for (int i = 0; i < reg_array->num_elements; i++) {
    //     if (reg_array->r[i]->access->addr == addr) {
    //         reg = reg_array->r[i];
    //         break;
    //     }
    // }

    // if (!reg) {
    //     if (HI_FMC_ERR_DEBUG == 1)
    //         qemu_log_mask(LOG_GUEST_ERROR,
    //             "%s:  read to unimplemented register at address: 0x%" PRIx64 "\n",
    //             reg_array->prefix, addr);
    //     return 0;
    // }

    // /* Generate appropriate read enable mask */
    // uint64_t re = register_enabled_mask(reg->data_size, size);
    // return case_fmc_reg_read(reg, re, addr, reg_array, size);
}

static const MemoryRegionOps hi_fmc_ops = {
    .read = hi_fmc_reg_read,
    .write = hi_fmc_reg_write,
    .endianness = DEVICE_LITTLE_ENDIAN,
    // .opaque = s,
};

static void hi_fmc_reset(DeviceState *dev) {
    MyFMCState *s = HI3516_FMC(dev);


    // MyFMCState *s = HI3516_FMC(obj);

    unsigned int i;

    for (i = 0; i < ARRAY_SIZE(s->regs_info); ++i) {
        /**/register_reset(&s->regs_info[i]);
    }
    // qemu_set_irq(s->cs_lines[0], true);
    for (i = 0; i < s->cs_num_max; i++) {
        DeviceState *dev = ssi_get_cs(s->spi_bus, i);
        if (dev) {
            Object *o = OBJECT(dev);

            if (!object_dynamic_cast(o, TYPE_M25P80)) {
                warn_report("Aspeed SMC %s.%d : Invalid %s device type",
                            BUS(s->spi_bus)->name, i, object_get_typename(o));
                continue;
            }

            qemu_irq cs_line = qdev_get_gpio_in_named(dev, SSI_GPIO_CS, 0);
            qdev_connect_gpio_out_named(DEVICE(s), "cs", i, cs_line);
        }
    }/**/
    qemu_irq_lower(s->irq);
}

// /* Чтение регистров */
// static uint64_t fmc_read(void *opaque, hwaddr addr, unsigned size) {
//     MyFMCState *s = opaque;
//     uint32_t val = 0;
//     if (addr / 4 < ARRAY_SIZE(s->registers)) {
//         val = s->registers[addr / 4];
//         qemu_log_mask(LOG_GUEST_ERROR, "FMC Read: addr=0x%"PRIx64", val=0x%08x\n", addr, val);
//     }
//     return val;
// }

/* Чтение из памяти */
// static uint64_t myfmc_read(void *opaque, hwaddr addr, unsigned size) {
//     MyFMCState *s = (MyFMCState *)opaque;
//     uint32_t val = 0;

//     if (s->flash_image && addr + size <= s->flash_size) {
//         memcpy(&val, s->flash_image + addr, size);
//     }
//     return val;
// }

// /* Запись регистров */
// static void fmc_write(void *opaque, hwaddr addr, uint64_t data, unsigned size) {
//     MyFMCState *s = opaque;
//     if (addr / 4 < ARRAY_SIZE(s->registers)) {
//         s->registers[addr / 4] = data;
//         qemu_log_mask(LOG_GUEST_ERROR, "FMC Write: addr=0x%"PRIx64", data=0x%08"PRIx64"\n", addr, data);
//         // Обработка команд
//         if (addr == 0xC) { // Предположим, команда в регистре 0xC
//             // Обработка команд
//             if (data == 1) { // например, команда чтения
//                 s->registers[0] = 0xAABBCCDD; // возвращаемое значение
//                 s->busy = false;
//             }
//         }
//     }
// }

/* Запись в память */
// static void myfmc_write(void *opaque, hwaddr addr, uint64_t data, unsigned size) {
//     // Для простоты — ничего не делаем или логируем
//     qemu_log_mask(LOG_GUEST_ERROR, "myfmc_write: addr=0x%"PRIx64", data=0x%"PRIx64"\n", addr, data);
// }
// static uint64_t case_hisilicon_fmc_reg_read(RegisterInfo *reg, uint64_t re, hwaddr /* offset */ addr,
//                           RegisterInfoArray *reg_array, unsigned size)
// {
//     uint64_t read_val;
//     switch (addr) {
//     case 0x0000: /* FMC_CFG */
//         // return 0x00001C20;
//         // unsigned int reg, flash_type;
// //         unsigned int flash_type;

// // #define FLASH_SEL_SHIFT             1
// // #define FLASH_SEL_MASK              (0x3 << FLASH_SEL_SHIFT)

// //         flash_type = (0x00001820 & FLASH_SEL_MASK);
// //         qemu_log_mask(LOG_GUEST_ERROR, "FLASH_SEL_MASK: 0x%x\n", FLASH_SEL_MASK);
// //         qemu_log_mask(LOG_GUEST_ERROR, "flash_type: 0x%x\n", flash_type);

// //         flash_type = (0x00001820 & FLASH_SEL_MASK) >> FLASH_SEL_SHIFT;
// //         qemu_log_mask(LOG_GUEST_ERROR, "flash_type: 0x%x\n", flash_type);
// //         (void)flash_type;
//         // return 0x00001820;
//         read_val = register_read(reg, re, reg_array->prefix, /* debug */ VERBOSE);
//         return extract64(read_val, 0, size * 8);
//     case 0x003C: /* FMC_OP */
//         return 0x00000004;
//     case 0x00BC: /* VERSION */
//         return 0x00000100;
//     default:
//         read_val = register_read(reg, re, reg_array->prefix, reg_array->debug);
//         return extract64(read_val, 0, size * 8);
//     }
// }

// static uint64_t hi3516_fmc_read(void *opaque, hwaddr addr, unsigned size)
// {
//     MyFMCState *s = HI3516_FMC(opaque);
//     switch (addr) {
//     case 0x0000: /* FMC_CFG */
//         // qemu_log_mask(LOG_GUEST_ERROR, "[FMC_CFG]: read from register at address: 0x%" PRIx64 "\n", addr);
//         return 0x00001820;
//         // return 0x00001C20;
//     case 0x00BC: /* VERSION */
//         // qemu_log_mask(LOG_GUEST_ERROR, "[VERSION]: read from register at address: 0x%" PRIx64 "\n", addr);
//         return 0x00000100;
//     case 0x0030: /* FMC_OP_CFG */
//         qemu_log_mask(LOG_GUEST_ERROR, "[FMC_OP_CFG] - read: 0x%" PRIx64 "\n", addr);
//         return 0x00000000;
//     case 0x0038: /* FMC_DATA_NUM */
//         qemu_log_mask(LOG_GUEST_ERROR, "[FMC_DATA_NUM] - read: 0x%" PRIx64 "\n", addr);
//         return 0x00000000;
//     case 0x003C: /* FMC_OP */
//         qemu_log_mask(LOG_GUEST_ERROR, "[FMC_OP] - read: 0x%" PRIx64 "\n", addr);
//         return 0x00000004;
//     case 0x0024: /* FMC_CMD */
//         qemu_log_mask(LOG_GUEST_ERROR, "[FMC_CMD] - read: 0x%" PRIx64 "\n", addr);
//         if (s->rx_pos > 0) {
//             uint32_t val = s->rx_buf[--s->rx_pos];
//             s->reg_sr = (s->rx_pos << 8) | 0x1;
//             return val;
//         }
//         return 0;
//     // case 0x10: return s->reg_baud;
//     default:
//         qemu_log_mask(LOG_GUEST_ERROR, "hi3516_fmc_read: read from unimplemented register at address: 0x%" PRIx64 "\n", addr);
//         return 0x00000000;
//     }
// }

// static void hi3516_fmc_write(void *opaque, hwaddr addr,
//                              uint64_t val, unsigned size)
// {
//     MyFMCState *s = HI3516_FMC(opaque);
//     switch (addr) {
//     case 0x0000: /* FMC_CFG */
//         qemu_log_mask(LOG_GUEST_ERROR, "[FMC_CFG] - write: 0x%" PRIx64 "\n", val);
//         if (val & 0x1) { // Start transfer
//             if (s->command_mode) {
//                 // Продолжение выполнения команды
//                 s->rx_buf[s->rx_pos++] = ssi_transfer(s->spi_bus, val & 0xFF);
//                 if (s->rx_pos >= sizeof(s->rx_buf)) {
//                     s->command_mode = false;
//                     qemu_irq_raise(s->irq);
//                 }
//             } else if ((val & 0xFF) == 0x9F) { // READ_ID command
//                 // Начало команды чтения ID
//                 s->command_mode = true;
//                 s->rx_pos = 0;
//                 s->rx_buf[s->rx_pos++] = ssi_transfer(s->spi_bus, 0x9F);
//             }
//             s->reg_sr = (s->rx_pos << 8) | 0x1; // Статус + позиция
//         }
//         break;
//     // case 0x08: s->reg_tx = val; break;
//     case 0x0024: /* FMC_CMD */
//         qemu_log_mask(LOG_GUEST_ERROR, "[FMC_CMD] - write: 0x%" PRIx64 "\n", val);
//         if ((val & 0xFF) == 0x9F) { // READ_ID command
//             // Начало команды чтения ID
//             s->command_mode = true;
//             s->rx_pos = 0;
//             s->rx_buf[s->rx_pos++] = ssi_transfer(s->spi_bus, 0x9F);
//         }
//         break;
//     // case 0x10: s->reg_baud = val; break;
//     case 0x0008: /* FMC_TIMING_SPI_CFG */
//         qemu_log_mask(LOG_GUEST_ERROR, "[FMC_TIMING_SPI_CFG] - write: 0x%" PRIx64 "\n", val);
//         break;
//     case 0x0030: /* FMC_OP_CFG */
//         qemu_log_mask(LOG_GUEST_ERROR, "[FMC_OP_CFG] - write: 0x%" PRIx64 "\n", val);
//         break;
//     case 0x0038: /* FMC_DATA_NUM */
//         qemu_log_mask(LOG_GUEST_ERROR, "[FMC_DATA_NUM] - write: 0x%" PRIx64 "\n", val);
//         break;
//     case 0x003C: /* FMC_OP */
//         qemu_log_mask(LOG_GUEST_ERROR, "[FMC_OP] - write: 0x%" PRIx64 "\n", val);
//         break;
//     default:
//         qemu_log_mask(LOG_GUEST_ERROR, "[E] hi3516_fmc_write: write to unimplemented register at address: 0x%" PRIx64 ", val: 0x%" PRIx64 "\n", addr, val);
//         return;
//     }

// }

// static const MemoryRegionOps hi3516_fmc_ops = {
//     .read = hi3516_fmc_read,
//     .write = hi3516_fmc_write,
//     .endianness = DEVICE_NATIVE_ENDIAN,
// };

// /* Функция загрузки образа */
// static void myfmc_load_flash(MyFMCState *s, const char *filename) {
//     FILE *f = fopen(filename, "rb");
//     if (!f) {
//         qemu_log_mask(LOG_GUEST_ERROR, "FMC: Не удалось открыть файл %s\n", filename);
//         return;
//     }
//     fseek(f, 0, SEEK_END);
//     s->flash_size = ftell(f);
//     fseek(f, 0, SEEK_SET);

//     s->flash_image = g_malloc(s->flash_size);
//     if (fread(s->flash_image, 1, s->flash_size, f) != s->flash_size) {
//         qemu_log_mask(LOG_GUEST_ERROR, "FMC: Ошибка чтения файла %s\n", filename);
//         g_free(s->flash_image);
//         s->flash_image = NULL;
//         s->loaded = false;
//         fclose(f);
//         return;
//     }
//     s->loaded = true;
//     fclose(f);
//     qemu_log_mask(LOG_GUEST_ERROR, "FMC: Образ флеш-загружен: %s, размер %zu байт\n", filename, s->flash_size);
// }

/* Инициализация */
// static void myfmc_init(Object *obj) {

//     MyFMCState *s = OBJECT_CHECK(MyFMCState, obj, MYFMC_TYPE);
//     // MyFMCState *s = OBJECT_GET_INSTANCE(MyFMCState, obj);
//     // DeviceState *dev = DEVICE(obj);
//     // MyFMCState *s = SYS_BUS_DEVICE(obj);
//     // SysBusDevice *sd = SYS_BUS_DEVICE(obj);
//     // MyFMCState *s = HISI_FMC(obj);

//     // memory_region_init_io(&s->iomem, OBJECT(dev), &arm_fmc_ops, s,
//     //                       "arm-fmc", 0x1000);
//     // memory_region_init_io(&s->iomem, obj, &(MemoryRegionOps) {
//     // memory_region_init_io(&s->iomem, OBJECT(dev), &(MemoryRegionOps) {
//     memory_region_init_io(&s->iomem, obj, &(MemoryRegionOps) {
//         .read = myfmc_read,
//         .write = myfmc_write,
//         .endianness = DEVICE_NATIVE_ENDIAN,
//     }, s, MYFMC_TYPE, 0x1000);
//     // sysbus_init_mmio(sd, &s->iomem);
//     sysbus_init_mmio(SYS_BUS_DEVICE(s), &s->iomem);

//     s->flash_image = NULL;
//     s->flash_size = 0;
//     s->loaded = false;
//     s->busy = false;

//     /* Если указано имя файла, загружаем образ */
//     // if (s->flash_filename) {
//     //     myfmc_load_flash(s, s->flash_filename);
//     // }
//     if (s->flash_filename && !s->loaded) {
//         myfmc_load_flash(s, s->flash_filename);
//     }
// }
static void myfmc_init(Object *obj) {
    MyFMCState *s = HI3516_FMC(obj);
    SysBusDevice *sbd = SYS_BUS_DEVICE(obj);

    RegisterInfoArray *reg_array;

    memory_region_init(&s->iomem, obj, TYPE_HI3516_FMC,
                        R_HI_FMC_MAX * 4);
    reg_array = register_init_block32(DEVICE(obj),
                               hi_fmc_regs_access_info,
                               ARRAY_SIZE(hi_fmc_regs_access_info),
                               s->regs_info, s->regs,
                               &hi_fmc_ops,
                               HI_FMC_ERR_DEBUG,
                               R_HI_FMC_MAX * 4);

    memory_region_add_subregion(&s->iomem, 0x00, &reg_array->mem);
    sysbus_init_mmio(sbd, &s->iomem);
    sysbus_init_irq(SYS_BUS_DEVICE(obj), &s->irq); // --> in realize
}

// static Property myfmc_properties[] = {
//     DEFINE_PROP_STRING("flashfile", MyFMCState, flash_filename),
//     DEFINE_PROP_END_OF_LIST(),
//     // PROPERTY_END(),
// };

static Property hi3516_fmc_properties[] = {
    DEFINE_PROP_DRIVE("drive", MyFMCState, blk),
    DEFINE_PROP_END_OF_LIST(),
};

// static void attach_flash(Hi3516FMCState *s)
// {
//     DeviceState *flash = qdev_new("m25p80");

//     // Установка параметров флешки
//     qdev_prop_set_string(flash, "model", "w25q128jv");

//     // Подключение к SPI шине
//     if (!qdev_realize_and_unref(flash, BUS(s->spi_bus), errp)) {
//         error_setg(errp, "Failed to attach SPI flash");
//         return;
//     }

//     // Подключение CS линии
//     qdev_connect_gpio_out(flash, 0, s->cs_line);
// }

static void hi3516_fmc_realize(DeviceState *dev, Error **errp)
{
    MyFMCState *s = HI3516_FMC(dev);

    // (void)hi3516_fmc_ops;

    // memory_region_init_io(&s->iomem, OBJECT(s), &hi3516_fmc_ops, s,
    //                       TYPE_HI3516_FMC, 0x1000);
    sysbus_init_mmio(SYS_BUS_DEVICE(dev), &s->iomem); // --> in myfmc_init

    s->spi_bus = ssi_create_bus(dev, "spi");
    // s->spi_bus = ssi_create_bus(dev, NULL);

    // Проверка создания
    if (!s->spi_bus) {
        error_setg(errp, "Failed to create SPI bus");
        return;
    }

    // Инициализация GPIO для CS
    s->cs_lines = g_new0(qemu_irq, s->cs_num_max);
    // s->cs_lines = g_new0(qemu_irq, hsc->cs_num_max);
    qdev_init_gpio_out_named(DEVICE(s), s->cs_lines, "cs", s->cs_num_max);
    // qdev_init_gpio_out_named(DEVICE(s), s->cs_lines, "cs", hsc->cs_num_max);
    qdev_init_gpio_out(dev, &s->cs_line, 1);

    sysbus_init_irq(SYS_BUS_DEVICE(dev), &s->irq);

    qemu_log_mask(LOG_GUEST_ERROR, "=============================================>hi3516_fmc_realize\n");

#if 1
    DeviceState *flash = qdev_new("m25p80");
    // qdev_prop_set_string(flash, "model", "w25q128jv");

    // Подключение к SPI шине
    if (!qdev_realize_and_unref(flash, BUS(s->spi_bus), errp)) {
        error_setg(errp, "Failed to attach SPI flash");
        qemu_log_mask(LOG_GUEST_ERROR, "Failed to attach SPI flash\n");
        return;
    }

    // // Проверка через QOM (новый способ)
    // Object *periph = OBJECT(flash);
    // SSIBus *bus = SSI_BUS(qdev_get_parent_bus(DEVICE(periph)));

    // if (bus != s->spi_bus) {
    //     error_setg(errp, "Flash connected to wrong SPI bus");
    // }

    /*// Проверка подключения
    SSIPeripheral *spi_periph = SSI_PERIPHERAL(flash);
    if (spi_periph->bus != s->spi_bus) {
        error_setg(errp, "Flash not connected to correct SPI bus");
    }*/

    // qdev_connect_gpio_out(flash, 0, s->cs_line);
#else
    /* Flash image setup */
    DriveInfo *dinfo = drive_get(IF_MTD, 0, 0);
    if (dinfo) {
        qemu_log_mask(LOG_GUEST_ERROR, "=============================================>dinfo\n");
        // BlockBackend *blk = blk_by_legacy_dinfo(dinfo);
        // int64_t size = blk_getlength(blk);

        DeviceState *flash = qdev_new("m25p80");

        // Настройка свойств флешки
        // qdev_prop_set_uint8(flash, "spi-nor", 0xEF4016); // Winbond ID
        qdev_prop_set_string(flash, "model", "w25q128jv");
        // qdev_prop_set_drive(flash, "drive", blk_by_legacy_dinfo(dinfo));

        // qdev_prop_set_uint8(flash, "manufacturer", 0xEF);
        // qdev_prop_set_uint8(flash, "device", 0x4016);

        // Подключение к шине SPI
        // ssi_realize_and_unref(flash, s->spi_bus, errp);
        // Подключение к SPI шине
        if (qdev_realize_and_unref(flash, BUS(s->spi_bus), errp)) {
            error_setg(errp, "Failed to attach SPI flash");
            qemu_log_mask(LOG_GUEST_ERROR, "Failed to attach SPI flash\n");
            return;
        }

        // qdev_prop_set_drive(flash, "drive", blk);
        // object_property_set_bool(OBJECT(flash), "realized", true, &error_fatal);

        // SSISlave *ss = SSI_SLAVE(flash);
        // ssi_slave_connect(ss, s->spi_bus, CS_LINE);

        // Подключение CS линии
        qdev_connect_gpio_out(flash, 0, s->cs_line);
    }
#endif



    // // Создаем SPI шину
    // s->spi = ssi_create_bus(dev, "spi");

    // // Подключаем флешку (пример для Winbond W25Q32)
    // DeviceState *flash = qdev_new("m25p80");
    // qdev_prop_set_uint8(flash, "spi-nor", 0xEF4016); // Winbond ID
    // ssi_realize_and_unref(flash, s->spi, &error_fatal);
}

// static void myfmc_realize(DeviceState *dev, Error **errp)
// {
//     // PL011State *s = PL011(dev);
//     Object *obj = OBJECT(dev);
//     // MyFMCState *s = HISI_FMC(obj);
//     MyFMCState *s = OBJECT_CHECK(MyFMCState, obj, MYFMC_TYPE);



//     // if (!object_dynamic_cast(obj, TYPE_SYS_BUS_DEVICE)) {
//     //     qemu_log_mask(LOG_GUEST_ERROR, "!object_dynamic_cast(obj, TYPE_SYS_BUS_DEVICE)\n");
//     // }

//     // qemu_chr_fe_set_handlers(&s->chr, pl011_can_receive, pl011_receive,
//     //                          pl011_event, NULL, s, NULL, true);
//     if (s->flash_filename && !s->loaded) {
//         myfmc_load_flash(s, s->flash_filename);
//     }
// }

static void myfmc_class_init(ObjectClass *klass, void *data) {
    DeviceClass *dc = DEVICE_CLASS(klass);
    dc->realize = hi3516_fmc_realize;
    // dc->user_creatable = true;
    dc->reset = hi_fmc_reset;
    device_class_set_props(dc, hi3516_fmc_properties);
}

/* Обработка свойств устройства (например, при использовании -device my-fmc,flashfile=... ) */
// static void myfmc_post_load(DeviceState *dev) {
//     // MyFMCState *s = SYS_BUS_DEVICE(dev);
//     Object *obj = OBJECT(dev);
//     MyFMCState *s = HISI_FMC(obj);
//     if (s->flash_filename && !s->loaded) {
//         myfmc_load_flash(s, s->flash_filename);
//     }
// }

static const TypeInfo myfmc_info = {
    .name = TYPE_HI3516_FMC,
    .parent = TYPE_SYS_BUS_DEVICE,
    .instance_size = sizeof(MyFMCState),
    .instance_init = myfmc_init,
    .class_init = myfmc_class_init,
};

static void myfmc_register_types(void) {
    type_register_static(&myfmc_info);
}
// /* Объявление типа */
// static void myfmc_register_types(void) {
//     static TypeInfo tinfo = {
//         .name = "my-fmc",
//         .parent = TYPE_SYS_BUS_DEVICE,
//         .instance_size = sizeof(MyFMCState),
//         .instance_init = myfmc_init,
//         // .post_load = myfmc_post_load,
//         // .props = myfmc_properties,
//     };
//     type_register_static(&tinfo);
// }
type_init(myfmc_register_types);




