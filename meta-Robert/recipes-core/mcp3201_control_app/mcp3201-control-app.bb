SUMMARY = "MCP3201 Control Application"
LICENSE = "CLOSED"

SRC_URI = "file://mcp3201_control_app.c"

S = "${WORKDIR}"

DEPENDS = "mcp3201-control-lib"
RDEPENDS:${PN} = "mcp3201-control-lib"

INSANE_SKIP:${PN} = "file-rdeps"

do_compile() {
    ${CC} ${CFLAGS} -I${STAGING_INCDIR} -L${STAGING_LIBDIR} \
        -o mcp3201-control-app mcp3201_control_app.c -L${libdir} \
        -lmcp3201_control ${LDFLAGS}
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 mcp3201-control-app ${D}${bindir}/
}

FILES:${PN} = "${bindir}/*"

