# SPDX-License-Identifier: GPL-2.0
# One MACH symbol per product variant. Each fragment enables exactly one,
# so a dtbo image does not stack carrier overlays that share a board-id.
# Global (PN553) and JP (Carillon) NFC both live in the Image; SKU dtbo
# selects which chip node is present.

ifeq ($(CONFIG_BUILD_ARM64_DT_OVERLAY),y)
dtbo-$(CONFIG_MACH_SONY_AKARI) += \
	sdm845-tama-akari_generic-overlay.dtbo \
	sdm845-v2-tama-akari_generic-overlay.dtbo \
	sdm845-v2.1-tama-akari_generic-overlay.dtbo
dtbo-$(CONFIG_MACH_SONY_AKARI_DCM) += \
	sdm845-tama-akari_dcm-overlay.dtbo \
	sdm845-v2-tama-akari_dcm-overlay.dtbo \
	sdm845-v2.1-tama-akari_dcm-overlay.dtbo
dtbo-$(CONFIG_MACH_SONY_AKARI_KDDI) += \
	sdm845-tama-akari_kddi-overlay.dtbo \
	sdm845-v2-tama-akari_kddi-overlay.dtbo \
	sdm845-v2.1-tama-akari_kddi-overlay.dtbo
dtbo-$(CONFIG_MACH_SONY_AKARI_SBM) += \
	sdm845-tama-akari_sbm-overlay.dtbo \
	sdm845-v2-tama-akari_sbm-overlay.dtbo \
	sdm845-v2.1-tama-akari_sbm-overlay.dtbo
dtbo-$(CONFIG_MACH_SONY_AKATSUKI) += \
	sdm845-tama-akatsuki_generic-overlay.dtbo \
	sdm845-v2-tama-akatsuki_generic-overlay.dtbo \
	sdm845-v2.1-tama-akatsuki_generic-overlay.dtbo
dtbo-$(CONFIG_MACH_SONY_AKATSUKI_DCM) += \
	sdm845-tama-akatsuki_dcm-overlay.dtbo \
	sdm845-v2-tama-akatsuki_dcm-overlay.dtbo \
	sdm845-v2.1-tama-akatsuki_dcm-overlay.dtbo
dtbo-$(CONFIG_MACH_SONY_AKATSUKI_KDDI) += \
	sdm845-tama-akatsuki_kddi-overlay.dtbo \
	sdm845-v2-tama-akatsuki_kddi-overlay.dtbo \
	sdm845-v2.1-tama-akatsuki_kddi-overlay.dtbo
dtbo-$(CONFIG_MACH_SONY_AKATSUKI_SBM) += \
	sdm845-tama-akatsuki_sbm-overlay.dtbo \
	sdm845-v2-tama-akatsuki_sbm-overlay.dtbo \
	sdm845-v2.1-tama-akatsuki_sbm-overlay.dtbo
dtbo-$(CONFIG_MACH_SONY_APOLLO) += \
	sdm845-tama-apollo_generic-overlay.dtbo \
	sdm845-v2-tama-apollo_generic-overlay.dtbo \
	sdm845-v2.1-tama-apollo_generic-overlay.dtbo
dtbo-$(CONFIG_MACH_SONY_APOLLO_DCM) += \
	sdm845-tama-apollo_dcm-overlay.dtbo \
	sdm845-v2-tama-apollo_dcm-overlay.dtbo \
	sdm845-v2.1-tama-apollo_dcm-overlay.dtbo

ifeq ($(CONFIG_MACH_SONY_AKARI),y)
sdm845-tama-akari_generic-overlay.dtbo-base := ../qcom/sdm845.dtb
sdm845-v2-tama-akari_generic-overlay.dtbo-base := ../qcom/sdm845-v2.dtb
sdm845-v2.1-tama-akari_generic-overlay.dtbo-base := ../qcom/sdm845-v2.1.dtb
endif
ifeq ($(CONFIG_MACH_SONY_AKARI_DCM),y)
sdm845-tama-akari_dcm-overlay.dtbo-base := ../qcom/sdm845.dtb
sdm845-v2-tama-akari_dcm-overlay.dtbo-base := ../qcom/sdm845-v2.dtb
sdm845-v2.1-tama-akari_dcm-overlay.dtbo-base := ../qcom/sdm845-v2.1.dtb
endif
ifeq ($(CONFIG_MACH_SONY_AKARI_KDDI),y)
sdm845-tama-akari_kddi-overlay.dtbo-base := ../qcom/sdm845.dtb
sdm845-v2-tama-akari_kddi-overlay.dtbo-base := ../qcom/sdm845-v2.dtb
sdm845-v2.1-tama-akari_kddi-overlay.dtbo-base := ../qcom/sdm845-v2.1.dtb
endif
ifeq ($(CONFIG_MACH_SONY_AKARI_SBM),y)
sdm845-tama-akari_sbm-overlay.dtbo-base := ../qcom/sdm845.dtb
sdm845-v2-tama-akari_sbm-overlay.dtbo-base := ../qcom/sdm845-v2.dtb
sdm845-v2.1-tama-akari_sbm-overlay.dtbo-base := ../qcom/sdm845-v2.1.dtb
endif
ifeq ($(CONFIG_MACH_SONY_AKATSUKI),y)
sdm845-tama-akatsuki_generic-overlay.dtbo-base := ../qcom/sdm845.dtb
sdm845-v2-tama-akatsuki_generic-overlay.dtbo-base := ../qcom/sdm845-v2.dtb
sdm845-v2.1-tama-akatsuki_generic-overlay.dtbo-base := ../qcom/sdm845-v2.1.dtb
endif
ifeq ($(CONFIG_MACH_SONY_AKATSUKI_DCM),y)
sdm845-tama-akatsuki_dcm-overlay.dtbo-base := ../qcom/sdm845.dtb
sdm845-v2-tama-akatsuki_dcm-overlay.dtbo-base := ../qcom/sdm845-v2.dtb
sdm845-v2.1-tama-akatsuki_dcm-overlay.dtbo-base := ../qcom/sdm845-v2.1.dtb
endif
ifeq ($(CONFIG_MACH_SONY_AKATSUKI_KDDI),y)
sdm845-tama-akatsuki_kddi-overlay.dtbo-base := ../qcom/sdm845.dtb
sdm845-v2-tama-akatsuki_kddi-overlay.dtbo-base := ../qcom/sdm845-v2.dtb
sdm845-v2.1-tama-akatsuki_kddi-overlay.dtbo-base := ../qcom/sdm845-v2.1.dtb
endif
ifeq ($(CONFIG_MACH_SONY_AKATSUKI_SBM),y)
sdm845-tama-akatsuki_sbm-overlay.dtbo-base := ../qcom/sdm845.dtb
sdm845-v2-tama-akatsuki_sbm-overlay.dtbo-base := ../qcom/sdm845-v2.dtb
sdm845-v2.1-tama-akatsuki_sbm-overlay.dtbo-base := ../qcom/sdm845-v2.1.dtb
endif
ifeq ($(CONFIG_MACH_SONY_APOLLO),y)
sdm845-tama-apollo_generic-overlay.dtbo-base := ../qcom/sdm845.dtb
sdm845-v2-tama-apollo_generic-overlay.dtbo-base := ../qcom/sdm845-v2.dtb
sdm845-v2.1-tama-apollo_generic-overlay.dtbo-base := ../qcom/sdm845-v2.1.dtb
endif
ifeq ($(CONFIG_MACH_SONY_APOLLO_DCM),y)
sdm845-tama-apollo_dcm-overlay.dtbo-base := ../qcom/sdm845.dtb
sdm845-v2-tama-apollo_dcm-overlay.dtbo-base := ../qcom/sdm845-v2.dtb
sdm845-v2.1-tama-apollo_dcm-overlay.dtbo-base := ../qcom/sdm845-v2.1.dtb
endif

endif

always		:= $(dtb-y)
subdir-y	:= $(dts-dirs)
clean-files	:= *.dtb *.dtbo
