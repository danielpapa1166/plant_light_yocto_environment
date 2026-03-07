SUMMARY = "BCM2711 SPI Device Tree Overlay"
LICENSE = "CLOSED"

DEPENDS = "dtc-native"
RDEPENDS:${PN} = "dtc"

SRC_URI = "file://bcm2711-spi-overlay.dts \
           file://bcm2711-spi-overlay.service"

S = "${WORKDIR}"

inherit systemd

SYSTEMD_AUTO_ENABLE = "enable"
SYSTEMD_SERVICE:${PN} = "bcm2711-spi-overlay.service"

do_compile() {
    dtc -@ -I dts -O dtb -o bcm2711-spi-overlay.dtbo bcm2711-spi-overlay.dts
}

do_install() {
    # Install overlay to /etc/overlays/
    mkdir -p ${D}/etc/overlays
    install -m 0644 ${B}/bcm2711-spi-overlay.dtbo ${D}/etc/overlays/
    
    # Install systemd service
    mkdir -p ${D}${systemd_system_unitdir}
    install -m 0644 ${S}/bcm2711-spi-overlay.service ${D}${systemd_system_unitdir}/
}

FILES:${PN} = "/etc/overlays/* ${systemd_system_unitdir}/*"
