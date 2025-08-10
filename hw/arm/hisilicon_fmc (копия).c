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

#define MYFMC_TYPE "myfmc"
// #define TYPE_HISI_FMC "hisi_fmc"
// OBJECT_DECLARE_SIMPLE_TYPE(MyFMCState, HISI_FMC)

typedef struct MyFMCState {
    SysBusDevice parent_obj;
    MemoryRegion iomem;
    uint8_t *flash_image;    // Буфер для образа флеш
    size_t flash_size;       // Размер образа
    bool loaded;             // Загружен ли образ
    char *flash_filename;    // Имя файла образа
    uint32_t registers[16]; // Простая модель регистров
    bool busy;
} MyFMCState;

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
static uint64_t myfmc_read(void *opaque, hwaddr addr, unsigned size) {
    MyFMCState *s = (MyFMCState *)opaque;
    uint32_t val = 0;

    if (s->flash_image && addr + size <= s->flash_size) {
        memcpy(&val, s->flash_image + addr, size);
    }
    return val;
}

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
static void myfmc_write(void *opaque, hwaddr addr, uint64_t data, unsigned size) {
    // Для простоты — ничего не делаем или логируем
    qemu_log_mask(LOG_GUEST_ERROR, "myfmc_write: addr=0x%"PRIx64", data=0x%"PRIx64"\n", addr, data);
}

/* Функция загрузки образа */
static void myfmc_load_flash(MyFMCState *s, const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        qemu_log_mask(LOG_GUEST_ERROR, "FMC: Не удалось открыть файл %s\n", filename);
        return;
    }
    fseek(f, 0, SEEK_END);
    s->flash_size = ftell(f);
    fseek(f, 0, SEEK_SET);

    s->flash_image = g_malloc(s->flash_size);
    if (fread(s->flash_image, 1, s->flash_size, f) != s->flash_size) {
        qemu_log_mask(LOG_GUEST_ERROR, "FMC: Ошибка чтения файла %s\n", filename);
        g_free(s->flash_image);
        s->flash_image = NULL;
        s->loaded = false;
        fclose(f);
        return;
    }
    s->loaded = true;
    fclose(f);
    qemu_log_mask(LOG_GUEST_ERROR, "FMC: Образ флеш-загружен: %s, размер %zu байт\n", filename, s->flash_size);
}

/* Инициализация */
static void myfmc_init(Object *obj) {

    MyFMCState *s = OBJECT_CHECK(MyFMCState, obj, MYFMC_TYPE);
    // MyFMCState *s = OBJECT_GET_INSTANCE(MyFMCState, obj);
    // DeviceState *dev = DEVICE(obj);
    // MyFMCState *s = SYS_BUS_DEVICE(obj);
    // SysBusDevice *sd = SYS_BUS_DEVICE(obj);
    // MyFMCState *s = HISI_FMC(obj);

    // memory_region_init_io(&s->iomem, OBJECT(dev), &arm_fmc_ops, s,
    //                       "arm-fmc", 0x1000);
    // memory_region_init_io(&s->iomem, obj, &(MemoryRegionOps) {
    // memory_region_init_io(&s->iomem, OBJECT(dev), &(MemoryRegionOps) {
    memory_region_init_io(&s->iomem, obj, &(MemoryRegionOps) {
        .read = myfmc_read,
        .write = myfmc_write,
        .endianness = DEVICE_NATIVE_ENDIAN,
    }, s, MYFMC_TYPE, 0x1000);
    // sysbus_init_mmio(sd, &s->iomem);
    sysbus_init_mmio(SYS_BUS_DEVICE(s), &s->iomem);

    s->flash_image = NULL;
    s->flash_size = 0;
    s->loaded = false;
    s->busy = false;

    /* Если указано имя файла, загружаем образ */
    // if (s->flash_filename) {
    //     myfmc_load_flash(s, s->flash_filename);
    // }
    if (s->flash_filename && !s->loaded) {
        myfmc_load_flash(s, s->flash_filename);
    }
}

static Property myfmc_properties[] = {
    DEFINE_PROP_STRING("flashfile", MyFMCState, flash_filename),
    DEFINE_PROP_END_OF_LIST(),
    // PROPERTY_END(),
};

static void myfmc_realize(DeviceState *dev, Error **errp)
{
    // PL011State *s = PL011(dev);
    Object *obj = OBJECT(dev);
    // MyFMCState *s = HISI_FMC(obj);
    MyFMCState *s = OBJECT_CHECK(MyFMCState, obj, MYFMC_TYPE);



    // if (!object_dynamic_cast(obj, TYPE_SYS_BUS_DEVICE)) {
    //     qemu_log_mask(LOG_GUEST_ERROR, "!object_dynamic_cast(obj, TYPE_SYS_BUS_DEVICE)\n");
    // }

    // qemu_chr_fe_set_handlers(&s->chr, pl011_can_receive, pl011_receive,
    //                          pl011_event, NULL, s, NULL, true);
    if (s->flash_filename && !s->loaded) {
        myfmc_load_flash(s, s->flash_filename);
    }
}

static void myfmc_class_init(ObjectClass *klass, void *data) {
    DeviceClass *dc = DEVICE_CLASS(klass);
    dc->realize = myfmc_realize;
    dc->user_creatable = true;
    device_class_set_props(dc, myfmc_properties);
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
    .name = MYFMC_TYPE,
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




