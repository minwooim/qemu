#include "qemu/osdep.h"
#include "hw/hw.h"
#include "hw/sysbus.h"
#include "hw/qdev-properties.h"
#include "exec/address-spaces.h"

#define TYPE_PLTFRM            "pltfrm"
#define PLTFRM(obj)            OBJECT_CHECK(PltfrmState, (obj), TYPE_PLTFRM)

typedef struct {
    SysBusDevice parent_obj;
    MemoryRegion iomem;

    char *name;
    uint64_t base;
    uint32_t size;
} PltfrmState;

static uint64_t pltfrm_read(void *opaque, hwaddr offset, unsigned size)
{
    PltfrmState *s = (PltfrmState *)opaque;
    printf("%s: %p\n", __func__, s);
    return 0;
}

static void pltfrm_write(void *opaque, hwaddr offset, uint64_t value,
                          unsigned size)
{
    PltfrmState *s = (PltfrmState *)opaque;
    printf("%s: %p\n", __func__, s);
}

static const MemoryRegionOps pltfrm_ops = {
    .read = pltfrm_read,
    .write = pltfrm_write,
    .endianness = DEVICE_NATIVE_ENDIAN,
};

static void pltfrm_init(Object *obj)
{
    return;
}

static void pltfrm_realize(DeviceState *d, Error **errp)
{
    PltfrmState *s = PLTFRM(d);
    SysBusDevice *sbd = SYS_BUS_DEVICE(d);

    memory_region_init_io(&s->iomem, OBJECT(s), &pltfrm_ops, s,
                          TYPE_PLTFRM, s->size);
    memory_region_add_subregion(get_system_memory(), s->base, &s->iomem);
    sysbus_init_mmio(sbd, &s->iomem);
}

static Property pltfrm_device_properties[] = {
    DEFINE_PROP_STRING("name", PltfrmState, name),
    DEFINE_PROP_UINT64("base", PltfrmState, base, 0),
    DEFINE_PROP_UINT32("size", PltfrmState, size, 0),
    DEFINE_PROP_END_OF_LIST(),
};

static void pltfrm_class_init(ObjectClass *klass, void *data)
{
    DeviceClass *dc = DEVICE_CLASS(klass);

    dc->realize = pltfrm_realize;
    dc->user_creatable = true;
    device_class_set_props(dc, pltfrm_device_properties);
}

static const TypeInfo pltfrm_info = {
    .name          = TYPE_PLTFRM,
    .parent        = TYPE_SYS_BUS_DEVICE,
    .instance_size = sizeof(PltfrmState),
    .instance_init = pltfrm_init,
    .class_init    = pltfrm_class_init,
};

static void pltfrm_register_types(void)
{
    type_register_static(&pltfrm_info);
}

type_init(pltfrm_register_types)
