.section .rodata.switch_ha_native_nsp, "a", %progbits
.balign 16
.global switch_ha_native_nsp_start
.global switch_ha_native_nsp_end
switch_ha_native_nsp_start:
.incbin "../romfs/switch-ha-native.nsp"
switch_ha_native_nsp_end:
.balign 16

