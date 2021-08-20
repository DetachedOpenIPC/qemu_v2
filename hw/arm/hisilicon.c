/*
 * ARM Versatile Platform/Application Baseboard System emulation.
 *
 * Copyright (c) 2005-2007 CodeSourcery.
 * Written by Paul Brook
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

/* Board init.  */

/* The AB and PB boards both use the same core, just with different
   peripherals and expansion busses.  For now we emulate a subset of the
   PB peripherals and just change the board ID.  */

static struct arm_boot_info versatile_binfo;

static void hisilicon_init(MachineState *machine, int board_id)
{
    Object *cpuobj;
    ARMCPU *cpu;
    MemoryRegion *sysmem = get_system_memory();
    qemu_irq pic[32];
    DeviceState *dev, *sysctl;
    SysBusDevice *busdev;
    int n;

    MemoryRegion *lowram = g_new(MemoryRegion, 1);
    memory_region_init_alias(lowram, NULL, "lowmem", machine->ram,
                             0, 128 * GiB);
    memory_region_add_subregion(sysmem, 0x0, lowram);
    memory_region_add_subregion(sysmem, 0x80000000, machine->ram);

    cpuobj = object_new(machine->cpu_type);
    qdev_realize(DEVICE(cpuobj), NULL, &error_fatal);
    cpu = ARM_CPU(cpuobj);

    sysctl = qdev_new("realview_sysctl");
    qdev_prop_set_uint32(sysctl, "sys_id", 0x41007004);
    qdev_prop_set_uint32(sysctl, "proc_id", 0x02000000);
    sysbus_realize_and_unref(SYS_BUS_DEVICE(sysctl), &error_fatal);
    sysbus_mmio_map(SYS_BUS_DEVICE(sysctl), 0, 0x10000000);

#if 1
    // CV300
    dev = sysbus_create_varargs("pl190", 0x10040000,
                                qdev_get_gpio_in(DEVICE(cpu), ARM_CPU_IRQ),
                                qdev_get_gpio_in(DEVICE(cpu), ARM_CPU_FIQ),
                                NULL);
#else
    //EV300
    dev = sysbus_create_varargs("arm-gicv3", 0x10300000,
                                qdev_get_gpio_in(DEVICE(cpu), ARM_CPU_IRQ),
                                qdev_get_gpio_in(DEVICE(cpu), ARM_CPU_FIQ),
                                NULL);
    qdev_prop_set_uint32(dev, "redist-region-count", 1);
#endif
    for (n = 0; n < 32; n++) {
        pic[n] = qdev_get_gpio_in(dev, n);
    }

    dev = sysbus_create_simple("pl022", 0x12120000, pic[6]);
    dev = sysbus_create_simple("pl022", 0x12121000, pic[7]);

    sysbus_create_simple("platform-ehci-usb", 0x10120000, pic[15]);
    sysbus_create_simple("sysbus-ohci", 0x10110000, pic[16]);

#if 1
    // CV300
    pl011_create(0x12100000, pic[5], serial_hd(0));
    pl011_create(0x12101000, pic[30], serial_hd(1));
    pl011_create(0x12102000, pic[25], serial_hd(2));
#else
    // EV300
    pl011_create(0x12040000, pic[7], serial_hd(0));
    pl011_create(0x12041000, pic[8], serial_hd(1));
    pl011_create(0x12042000, pic[9], serial_hd(2));
#endif

    dev = qdev_new("pl080");
    object_property_set_link(OBJECT(dev), "downstream", OBJECT(sysmem),
                             &error_fatal);
    busdev = SYS_BUS_DEVICE(dev);
    sysbus_realize_and_unref(busdev, &error_fatal);
    sysbus_mmio_map(busdev, 0, 0x10030000);
    sysbus_connect_irq(busdev, 0, pic[14]);

#if 1
    //CV300
    sysbus_create_simple("sp804", 0x12000000, pic[3]);
    sysbus_create_simple("sp804", 0x12001000, pic[4]);
#else
    //EV300
    sysbus_create_simple("sp804", 0x12000000, pic[5]);
    sysbus_create_simple("sp804", 0x12001000, pic[6]);
#endif

#if 1
    sysbus_create_simple("pl061", 0x12140000, pic[31]);
    sysbus_create_simple("pl061", 0x12141000, pic[31]);
    sysbus_create_simple("pl061", 0x12142000, pic[31]);
    sysbus_create_simple("pl061", 0x12143000, pic[31]);
    sysbus_create_simple("pl061", 0x12144000, pic[31]);
    sysbus_create_simple("pl061", 0x12145000, pic[31]);
    sysbus_create_simple("pl061", 0x12146000, pic[31]);
    sysbus_create_simple("pl061", 0x12147000, pic[31]);
    sysbus_create_simple("pl061", 0x12148000, pic[31]);
#endif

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

    versatile_binfo.ram_size = machine->ram_size;
    versatile_binfo.board_id = board_id;
    versatile_binfo.loader_start = 0x80000000;
    arm_load_kernel(cpu, machine, &versatile_binfo);
}

static void hi3516ev100_init(MachineState *machine)
{
    hisilicon_init(machine, 0x3516e100);
}

static void hi3516cv300_init(MachineState *machine)
{
    hisilicon_init(machine, 0x3516c300);
}

static void hi3516ev300_init(MachineState *machine)
{
    hisilicon_init(machine, 0x3516e300);
}

static void hi3516ev100_class_init(ObjectClass *oc, void *data)
{
    MachineClass *mc = MACHINE_CLASS(oc);

    mc->desc = "ARM HiSilicon 3516EV100 SoC (ARM926EJ-S)";
    mc->init = hi3516ev100_init;
    mc->block_default_type = IF_MTD;
    mc->ignore_memory_transaction_failures = true;
    mc->default_cpu_type = ARM_CPU_TYPE_NAME("arm926");
    mc->default_ram_size = 64 * MiB;
    mc->default_ram_id = "hisilicon.ram";
}

static const TypeInfo hi3516ev100_type = {
    .name = MACHINE_TYPE_NAME("hi3516ev100"),
    .parent = TYPE_MACHINE,
    .class_init = hi3516ev100_class_init,
};

static void hi3516cv300_class_init(ObjectClass *oc, void *data)
{
    MachineClass *mc = MACHINE_CLASS(oc);

    mc->desc = "ARM HiSilicon 3516CV300 SoC (ARM926EJ-S)";
    mc->init = hi3516cv300_init;
    mc->block_default_type = IF_MTD;
    mc->ignore_memory_transaction_failures = true;
    mc->default_cpu_type = ARM_CPU_TYPE_NAME("arm926");
    mc->default_ram_size = 128 * MiB;
    mc->default_ram_id = "hisilicon.ram";
}

static const TypeInfo hi3516cv300_type = {
    .name = MACHINE_TYPE_NAME("hi3516cv300"),
    .parent = TYPE_MACHINE,
    .class_init = hi3516cv300_class_init,
};

static void hi3516ev300_class_init(ObjectClass *oc, void *data)
{
    MachineClass *mc = MACHINE_CLASS(oc);

    mc->desc = "ARM HiSilicon 3516EV300 SoC (Cortex-A7)";
    mc->init = hi3516ev300_init;
    mc->block_default_type = IF_MTD;
    mc->ignore_memory_transaction_failures = true;
    mc->default_cpu_type = ARM_CPU_TYPE_NAME("cortex-a7");
    mc->default_ram_size = 128 * MiB;
    mc->default_ram_id = "hisilicon.ram";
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
