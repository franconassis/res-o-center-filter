# Copyright (c) 2026 MOD Audio Limited
# SPDX-License-Identifier: MIT
#
# Buildroot recipe for Res-O Center Filter in project mode.
# Upload this file to builder.mod.audio/buildroot after pushing this
# repository to GitHub.

RES_O_CENTER_FILTER_VERSION = main
RES_O_CENTER_FILTER_SITE = https://github.com/franconassis/res-o-center-filter.git
RES_O_CENTER_FILTER_SITE_METHOD = git
RES_O_CENTER_FILTER_BUNDLES = res-o-center-filter.lv2

define RES_O_CENTER_FILTER_CONFIGURE_CMDS
	rm -rf $(@D)/plugin/dpf
	ln -s /root/dpf $(@D)/plugin/dpf
endef

define RES_O_CENTER_FILTER_BUILD_CMDS
	$(TARGET_MAKE_ENV) $(TARGET_CONFIGURE_OPTS) $(MAKE) NOOPT=true -C $(@D)/plugin lv2_dsp
endef

define RES_O_CENTER_FILTER_INSTALL_TARGET_CMDS
	mkdir -p $($(PKG)_PKGDIR)/res-o-center-filter.lv2
	cp $(@D)/plugin/bin/res-o-center-filter.lv2/res-o-center-filter_dsp.so $($(PKG)_PKGDIR)/res-o-center-filter.lv2/
	cp $(@D)/lv2/manifest.ttl $($(PKG)_PKGDIR)/res-o-center-filter.lv2/
	cp $(@D)/lv2/plugin.ttl $($(PKG)_PKGDIR)/res-o-center-filter.lv2/res-o-center-filter.ttl
endef

$(eval $(generic-package))
