SUMMARY = "BCM2711 PWM Device Tree Overlay"
LICENSE = "CLOSED"

DEPENDS = "dtc-native"

inherit systemd

SRC_URI = "file://bcm2711-pwm-overlay.dts \
           file://load-pwm-overlay.service"

S = "${WORKDIR}"

# todo: check this file, debug during build with console log .. 
do_compile() {
    dtc -@ -I dts -O dtb -o bcm2711-pwm-overlay.dtbo \
        bcm2711-pwm-overlay.dts
}

do_install() {
    # Install the compiled device tree overlay
    mkdir -p ${D}/etc/overlays
    install -m 0644 bcm2711-pwm-overlay.dtbo \
        ${D}/etc/overlays/
    
    # Install systemd service to auto-load the overlay at boot
    mkdir -p ${D}${systemd_unitdir}/system
    install -m 0644 load-pwm-overlay.service \
        ${D}${systemd_unitdir}/system/
}

FILES:${PN} += "/etc/overlays/bcm2711-pwm-overlay.dtbo"
FILES:${PN} += "${systemd_unitdir}/system/load-pwm-overlay.service"

# Systemd service configuration
SYSTEMD_SERVICE:${PN} = "load-pwm-overlay.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"
