#include <linux/module.h>
#define INCLUDE_VERMAGIC
#include <linux/build-salt.h>
#include <linux/vermagic.h>
#include <linux/compiler.h>

BUILD_SALT;

MODULE_INFO(vermagic, VERMAGIC_STRING);
MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};

#ifdef CONFIG_RETPOLINE
MODULE_INFO(retpoline, "Y");
#endif

static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0xdf1722b8, "module_layout" },
	{ 0x1c703f30, "i2c_put_adapter" },
	{ 0x6091b333, "unregister_chrdev_region" },
	{ 0x4a20bba5, "class_destroy" },
	{ 0x95f31904, "device_destroy" },
	{ 0xe1c51470, "cdev_del" },
	{ 0xc9c8df61, "cdev_add" },
	{ 0xbea7405f, "cdev_init" },
	{ 0xc3cd2760, "device_create" },
	{ 0x4ed00cdb, "__class_create" },
	{ 0xe3ec2f2b, "alloc_chrdev_region" },
	{ 0xc5850110, "printk" },
	{ 0xb5f654dc, "i2c_get_adapter" },
	{ 0xf9a482f9, "msleep" },
	{ 0x8f678b07, "__stack_chk_guard" },
	{ 0x86332725, "__stack_chk_fail" },
	{ 0x51a910c0, "arm_copy_to_user" },
	{ 0xdb5bb11a, "i2c_transfer" },
	{ 0xefd6cf06, "__aeabi_unwind_cpp_pr0" },
};

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "A27E5047A2CAE60EDDC2C61");
