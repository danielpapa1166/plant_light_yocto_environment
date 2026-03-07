SUMMARY = "MCP3201 Control Utility"
DESCRIPTION = "Command-line utility for MCP3201 device control"
LICENSE = "CLOSED"

SRC_URI = "file://mcp3201_control.c file://mcp3201_control.h"

S = "${WORKDIR}"

MCP3201_COMPILE_FLAGS = "-DMCP3201_DEBUG=0"

do_compile() {
    ${CC} ${CFLAGS} ${MCP3201_COMPILE_FLAGS} -fPIC -c \
        mcp3201_control.c -o mcp3201_control.o
    ${CC} -shared -o libmcp3201_control.so mcp3201_control.o ${LDFLAGS}
}

do_install() {
    install -d ${D}${libdir}
    install -m 0755 libmcp3201_control.so ${D}${libdir}/

    install -d ${D}${includedir}
    install -m 0644 mcp3201_control.h ${D}${includedir}/
}

FILES:${PN} = "${libdir}/libmcp3201_control.so*"
FILES:${PN}-dev = "${includedir}/*"
FILES:${PN}-dbg = "${libdir}/.debug/*"

# Skip QA checks
INSANE_SKIP:${PN} = "dev-so"
INSANE_SKIP:${PN}-dev = "dev-elf"
