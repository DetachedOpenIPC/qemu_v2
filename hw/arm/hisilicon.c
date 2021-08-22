/* vim:set shiftwidth=4 ts=4 et: */
/*
 * ARM HiSilicon Platform System emulation.
 *
 * Copyright (c) 2020-2021 OpenIPC.
 * Written by Dmitry Ilyin
 *
 * This code is licensed under the GPL.
 */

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

#define BOARD_ID_HI3516EV100 0x3516E100
#define BOARD_ID_HI3516CV300 0x3516C300
#define BOARD_ID_HI3516EV300 0x3516E300

static unsigned board_gen(unsigned board_id)
{
    switch (board_id) {
        case BOARD_ID_HI3516EV300:
            return 4;
        default:
            return 3;
    }
}

/* Sysctl */

#define TYPE_HISI_SYSCTL "hisi_sysctl"
OBJECT_DECLARE_SIMPLE_TYPE(arm_sysctl_state, HISI_SYSCTL)

struct arm_sysctl_state {
    SysBusDevice parent_obj;

    MemoryRegion iomem;
    qemu_irq pl110_mux_ctrl;

    uint32_t sys_id;
    uint32_t leds;
    uint16_t lockval;
    uint32_t cfgdata1;
    uint32_t cfgdata2;
    uint32_t flags;
    uint32_t nvflags;
    uint32_t resetlevel;
    uint32_t sys_mci;
    uint32_t sys_cfgdata;
    uint32_t sys_cfgctrl;
    uint32_t sys_cfgstat;
    uint32_t sys_clcd;
    uint32_t mb_clock[6];
    uint32_t *db_clock;
    uint32_t db_num_vsensors;
    uint32_t *db_voltage;
    uint32_t db_num_clocks;
    uint32_t *db_clock_reset;
};

static uint64_t arm_sysctl_read(void *opaque, hwaddr offset,
                                unsigned size)
{
    arm_sysctl_state *s = (arm_sysctl_state *)opaque;

    switch (offset) {
    case 0x00: /* ID */
        return s->sys_id;
	/*
    case 0x0EE0:
	return 0;
    case 0x0EE4:
	return 0xC3;
    case 0x0EE8:
	return 0x16;
    case 0x0EEC:
	return 0x35;*/
    default:
        qemu_log_mask(LOG_GUEST_ERROR,
                      "arm_sysctl_read: Bad register offset 0x%x\n",
                      (int)offset);
        return 0;
    }
}

static void arm_sysctl_write(void *opaque, hwaddr offset,
                             uint64_t val, unsigned size)
{
    //arm_sysctl_state *s = (arm_sysctl_state *)opaque;
}


static const MemoryRegionOps arm_sysctl_ops = {
    .read = arm_sysctl_read,
    .write = arm_sysctl_write,
    .endianness = DEVICE_NATIVE_ENDIAN,
};

static void arm_sysctl_gpio_set(void *opaque, int line, int level)
{
}

static void arm_sysctl_init(Object *obj)
{
    DeviceState *dev = DEVICE(obj);
    SysBusDevice *sd = SYS_BUS_DEVICE(obj);
    arm_sysctl_state *s = HISI_SYSCTL(obj);

    memory_region_init_io(&s->iomem, OBJECT(dev), &arm_sysctl_ops, s,
                          "arm-sysctl", 0x1000);
    sysbus_init_mmio(sd, &s->iomem);
    qdev_init_gpio_in(dev, arm_sysctl_gpio_set, 2);
    qdev_init_gpio_out(dev, &s->pl110_mux_ctrl, 1);
}

static void arm_sysctl_finalize(Object *obj)
{
    arm_sysctl_state *s = HISI_SYSCTL(obj);

    g_free(s->db_voltage);
    g_free(s->db_clock);
    g_free(s->db_clock_reset);
}

static void arm_sysctl_realize(DeviceState *d, Error **errp)
{
    arm_sysctl_state *s = HISI_SYSCTL(d);

    s->db_clock = g_new0(uint32_t, s->db_num_clocks);
}

static void arm_sysctl_reset(DeviceState *d)
{
    arm_sysctl_state *s = HISI_SYSCTL(d);
    int i;

    s->leds = 0;
    s->lockval = 0;
    s->cfgdata1 = 0;
    s->cfgdata2 = 0;
    s->flags = 0;
    s->resetlevel = 0;
    /* Motherboard oscillators (in Hz) */
    s->mb_clock[0] = 50000000; /* Static memory clock: 50MHz */
    s->mb_clock[1] = 23750000; /* motherboard CLCD clock: 23.75MHz */
    s->mb_clock[2] = 24000000; /* IO FPGA peripheral clock: 24MHz */
    s->mb_clock[3] = 24000000; /* IO FPGA reserved clock: 24MHz */
    s->mb_clock[4] = 24000000; /* System bus global clock: 24MHz */
    s->mb_clock[5] = 24000000; /* IO FPGA reserved clock: 24MHz */
    /* Daughterboard oscillators: reset from property values */
    for (i = 0; i < s->db_num_clocks; i++) {
        s->db_clock[i] = s->db_clock_reset[i];
    }
}

static const VMStateDescription vmstate_arm_sysctl = {
    .name = TYPE_HISI_SYSCTL,
    .version_id = 4,
    .minimum_version_id = 1,
    .fields = (VMStateField[]) {
        VMSTATE_UINT32(leds, arm_sysctl_state),
        VMSTATE_UINT16(lockval, arm_sysctl_state),
        VMSTATE_UINT32(cfgdata1, arm_sysctl_state),
        VMSTATE_UINT32(cfgdata2, arm_sysctl_state),
        VMSTATE_UINT32(flags, arm_sysctl_state),
        VMSTATE_UINT32(nvflags, arm_sysctl_state),
        VMSTATE_UINT32(resetlevel, arm_sysctl_state),
        VMSTATE_UINT32_V(sys_mci, arm_sysctl_state, 2),
        VMSTATE_UINT32_V(sys_cfgdata, arm_sysctl_state, 2),
        VMSTATE_UINT32_V(sys_cfgctrl, arm_sysctl_state, 2),
        VMSTATE_UINT32_V(sys_cfgstat, arm_sysctl_state, 2),
        VMSTATE_UINT32_V(sys_clcd, arm_sysctl_state, 3),
        VMSTATE_UINT32_ARRAY_V(mb_clock, arm_sysctl_state, 6, 4),
        VMSTATE_VARRAY_UINT32(db_clock, arm_sysctl_state, db_num_clocks,
                              4, vmstate_info_uint32, uint32_t),
        VMSTATE_END_OF_LIST()
    }
};

static Property arm_sysctl_properties[] = {
    DEFINE_PROP_UINT32("sys_id", arm_sysctl_state, sys_id, 0),
    /* Daughterboard power supply voltages (as reported via SYS_CFG) */
    DEFINE_PROP_ARRAY("db-voltage", arm_sysctl_state, db_num_vsensors,
                      db_voltage, qdev_prop_uint32, uint32_t),
    /* Daughterboard clock reset values (as reported via SYS_CFG) */
    DEFINE_PROP_ARRAY("db-clock", arm_sysctl_state, db_num_clocks,
                      db_clock_reset, qdev_prop_uint32, uint32_t),
    DEFINE_PROP_END_OF_LIST(),
};


static void arm_sysctl_class_init(ObjectClass *klass, void *data)
{
    DeviceClass *dc = DEVICE_CLASS(klass);

    dc->realize = arm_sysctl_realize;
    dc->reset = arm_sysctl_reset;
    dc->vmsd = &vmstate_arm_sysctl;
    device_class_set_props(dc, arm_sysctl_properties);
}


static const TypeInfo arm_sysctl_info = {
    .name          = TYPE_HISI_SYSCTL,
    .parent        = TYPE_SYS_BUS_DEVICE,
    .instance_size = sizeof(arm_sysctl_state),
    .instance_init = arm_sysctl_init,
    .instance_finalize = arm_sysctl_finalize,
    .class_init    = arm_sysctl_class_init,
};

static void arm_sysctl_register_types(void)
{
    type_register_static(&arm_sysctl_info);
}

type_init(arm_sysctl_register_types)

/* Board init.  */

static struct arm_boot_info hisilicon_binfo;

static void hisilicon_init(MachineState *machine, int board_id)
{
    Object *cpuobj;
    ARMCPU *cpu;
    MemoryRegion *sysmem = get_system_memory();
    qemu_irq pic[32];
    DeviceState *dev, *sysctl;
    SysBusDevice *busdev;
    int n, gen;
    uint32_t ram_base;

    gen = board_gen(board_id);
    if (gen == 4)
        ram_base = 0x40000000;
    else
        ram_base = 0x80000000;

    /* RAM is from 0x40000000/0x80000000 upwards; there is no low-memory alias for it. */
    memory_region_add_subregion(sysmem, ram_base, machine->ram);

    cpuobj = object_new(machine->cpu_type);
    qdev_realize(DEVICE(cpuobj), NULL, &error_fatal);
    cpu = ARM_CPU(cpuobj);

    sysctl = qdev_new(TYPE_HISI_SYSCTL);
    qdev_prop_set_uint32(sysctl, "sys_id", board_id);
    sysbus_realize_and_unref(SYS_BUS_DEVICE(sysctl), &error_fatal);
    sysbus_mmio_map(SYS_BUS_DEVICE(sysctl), 0, 0x12020000);

    if (gen == 3) {
        dev = sysbus_create_varargs("pl190", 0x10040000,
                qdev_get_gpio_in(DEVICE(cpu), ARM_CPU_IRQ),
                qdev_get_gpio_in(DEVICE(cpu), ARM_CPU_FIQ),
                NULL);

    } else {
        /*
           dev = sysbus_create_varargs("arm-gicv3", 0x10300000,
           qdev_get_gpio_in(DEVICE(cpu), ARM_CPU_IRQ),
           qdev_get_gpio_in(DEVICE(cpu), ARM_CPU_FIQ),
           NULL);
           qdev_prop_set_uint32(dev, "redist-region-count", 1);*/

        dev = qdev_new("a15mpcore_priv");
        qdev_prop_set_uint32(dev, "num-cpu", 1);
        busdev = SYS_BUS_DEVICE(dev);
        sysbus_realize_and_unref(busdev, &error_fatal);
        sysbus_mmio_map(busdev, 0, 0x10300000);
    }

    for (n = 0; n < 32; n++) {
        pic[n] = qdev_get_gpio_in(dev, n);
    }

    if (gen == 3) {
        dev = sysbus_create_simple("pl022", 0x12120000, pic[6]);
        dev = sysbus_create_simple("pl022", 0x12121000, pic[7]);

        sysbus_create_simple("platform-ehci-usb", 0x10120000, pic[15]);
        sysbus_create_simple("sysbus-ohci", 0x10110000, pic[16]);
    }

    if (gen == 3) {
        pl011_create(0x12100000, pic[5], serial_hd(0));
        pl011_create(0x12101000, pic[30], serial_hd(1));
        pl011_create(0x12102000, pic[25], serial_hd(2));
    } else {
        pl011_create(0x12040000, pic[7], serial_hd(0));
        pl011_create(0x12041000, pic[8], serial_hd(1));
        pl011_create(0x12042000, pic[9], serial_hd(2));
    }

    if (gen == 3) {
        dev = qdev_new("pl080");
        object_property_set_link(OBJECT(dev), "downstream", OBJECT(sysmem),
                &error_fatal);
        busdev = SYS_BUS_DEVICE(dev);
        sysbus_realize_and_unref(busdev, &error_fatal);
        sysbus_mmio_map(busdev, 0, 0x10030000);
        sysbus_connect_irq(busdev, 0, pic[14]);
    }

    if (gen == 3) {
        sysbus_create_simple("sp804", 0x12000000, pic[3]);
        sysbus_create_simple("sp804", 0x12001000, pic[4]);
    } else {
        sysbus_create_simple("sp804", 0x12000000, pic[5]);
        sysbus_create_simple("sp804", 0x12001000, pic[6]);
    }

    if (gen == 3) {
        sysbus_create_simple("pl061", 0x12140000, pic[31]);
        sysbus_create_simple("pl061", 0x12141000, pic[31]);
        sysbus_create_simple("pl061", 0x12142000, pic[31]);
        sysbus_create_simple("pl061", 0x12143000, pic[31]);
        sysbus_create_simple("pl061", 0x12144000, pic[31]);
        sysbus_create_simple("pl061", 0x12145000, pic[31]);
        sysbus_create_simple("pl061", 0x12146000, pic[31]);
        sysbus_create_simple("pl061", 0x12147000, pic[31]);
        sysbus_create_simple("pl061", 0x12148000, pic[31]);
    }

    /* Memory map for Versatile/PB:  */
    /* 0x10000000 System registers.  */
    /* 0x10001000 PCI controller config registers.  */
    /*  0x10003000 Secondary interrupt controller.  */
    /*  0x10006000 KMI0 (keyboard).  */
    /*  0x10007000 KMI1 (mouse).  */
    /* 0x10008000 Character LCD Interface.  */
    /* 0x1000a000 Smart card 1.  */
    /*  0x10010000 Ethernet.  */
    /* 0x10020000 USB.  */
    /* 0x10100000 SSMC.  */
    /* 0x10110000 MPMC.  */
    /*  0x10030000 DMA Controller.  */
    /*  0x10040000 Vectored interrupt controller.  */
    /* 0x101d0000 AHB Monitor Interface.  */
    /* 0x101e0000 System Controller.  */
    /* 0x101e1000 Watchdog Interface.  */
    /* 0x12000000 Timer 0/1.  */
    /* 0x12001000 Timer 2/3.  */
    /* 0x12140000 GPIO port 0.  */
    /* 0x12141000 GPIO port 1.  */
    /* 0x12142000 GPIO port 2.  */
    /* 0x12143000 GPIO port 3.  */
    /* 0x12144000 GPIO port 4.  */
    /* 0x12145000 GPIO port 5.  */
    /* 0x12146000 GPIO port 6.  */
    /* 0x12147000 GPIO port 7.  */
    /* 0x12148000 GPIO port 8.  */
    // 12100000-12100fff : /soc/uart@12100000
    //   12100000-12100fff : uart-pl011
    // 12101000-12101fff : /soc/uart@12101000
    //   12101000-12101fff : uart-pl011
    // 12102000-12102fff : /soc/uart@12102000
    //   12102000-12102fff : uart-pl011
    /* 0x101f4000 SSPI.  */
    /* 0x34000000 NOR Flash */

    hisilicon_binfo.ram_size = machine->ram_size;
    hisilicon_binfo.board_id = board_id;
    hisilicon_binfo.loader_start = ram_base + 0x8000;
    arm_load_kernel(cpu, machine, &hisilicon_binfo);
}

static void hi3516ev100_init(MachineState *machine)
{
    hisilicon_init(machine, BOARD_ID_HI3516EV100);
}

static void hi3516cv300_init(MachineState *machine)
{
    hisilicon_init(machine, BOARD_ID_HI3516CV300);
}

static void hi3516ev300_init(MachineState *machine)
{
    hisilicon_init(machine, BOARD_ID_HI3516EV300);
}

static void init_defaults(MachineClass *mc) {
    mc->block_default_type = IF_MTD;
    mc->ignore_memory_transaction_failures = true;
    mc->default_ram_id = "hisilicon.ram";
    mc->default_ram_size = 64 * MiB;
    mc->default_cpu_type = ARM_CPU_TYPE_NAME("arm926");
}

static void hi3516ev100_class_init(ObjectClass *oc, void *data)
{
    MachineClass *mc = MACHINE_CLASS(oc);

    init_defaults(mc);
    mc->desc = "ARM HiSilicon 3516EV100 SoC (ARM926EJ-S)";
    mc->init = hi3516ev100_init;
}

static const TypeInfo hi3516ev100_type = {
    .name = MACHINE_TYPE_NAME("hi3516ev100"),
    .parent = TYPE_MACHINE,
    .class_init = hi3516ev100_class_init,
};

static void hi3516cv300_class_init(ObjectClass *oc, void *data)
{
    MachineClass *mc = MACHINE_CLASS(oc);

    init_defaults(mc);
    mc->desc = "ARM HiSilicon 3516CV300 SoC (ARM926EJ-S)";
    mc->init = hi3516cv300_init;
    mc->default_ram_size = 128 * MiB;
}

static const TypeInfo hi3516cv300_type = {
    .name = MACHINE_TYPE_NAME("hi3516cv300"),
    .parent = TYPE_MACHINE,
    .class_init = hi3516cv300_class_init,
};

static void hi3516ev300_class_init(ObjectClass *oc, void *data)
{
    MachineClass *mc = MACHINE_CLASS(oc);

    init_defaults(mc);
    mc->desc = "ARM HiSilicon 3516EV300 SoC (Cortex-A7)";
    mc->init = hi3516ev300_init;
    mc->default_cpu_type = ARM_CPU_TYPE_NAME("cortex-a7");
    mc->default_ram_size = 128 * MiB;
}

static const TypeInfo hi3516ev300_type = {
    .name = MACHINE_TYPE_NAME("hi3516ev300"),
    .parent = TYPE_MACHINE,
    .class_init = hi3516ev300_class_init,
};

static void hisilicon_machine_init(void)
{
    type_register_static(&hi3516ev100_type);
    type_register_static(&hi3516cv300_type);
    type_register_static(&hi3516ev300_type);
}

type_init(hisilicon_machine_init)
