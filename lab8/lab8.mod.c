#include <linux/module.h>
#include <linux/export-internal.h>
#include <linux/compiler.h>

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



static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0x058c185a, "jiffies" },
	{ 0x7dc46a11, "misc_deregister" },
	{ 0xe8213e80, "_printk" },
	{ 0x0094719e, "misc_register" },
	{ 0x5cb46e6d, "validate_usercopy_range" },
	{ 0xa61fd7aa, "__check_object_size" },
	{ 0xaa47b76e, "__arch_copy_to_user" },
	{ 0x40a621c5, "scnprintf" },
	{ 0x9c4ed43a, "alt_cb_patch_nops" },
	{ 0xf64ac983, "__copy_overflow" },
	{ 0xe4de56b4, "__ubsan_handle_load_invalid_value" },
	{ 0x28615977, "module_layout" },
};

static const u32 ____version_ext_crcs[]
__used __section("__version_ext_crcs") = {
	0x058c185a,
	0x7dc46a11,
	0xe8213e80,
	0x0094719e,
	0x5cb46e6d,
	0xa61fd7aa,
	0xaa47b76e,
	0x40a621c5,
	0x9c4ed43a,
	0xf64ac983,
	0xe4de56b4,
	0x28615977,
};
static const char ____version_ext_names[]
__used __section("__version_ext_names") =
	"jiffies\0"
	"misc_deregister\0"
	"_printk\0"
	"misc_register\0"
	"validate_usercopy_range\0"
	"__check_object_size\0"
	"__arch_copy_to_user\0"
	"scnprintf\0"
	"alt_cb_patch_nops\0"
	"__copy_overflow\0"
	"__ubsan_handle_load_invalid_value\0"
	"module_layout\0"
;

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "8932F014893738B04D6ACFC");
