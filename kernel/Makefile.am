PATCHES =
HELPERS =

PATCHES += analog.c
PATCHES += ca0110.c
PATCHES += ca0132.c
PATCHES += cs420x.c
PATCHES += cs421x.c
PATCHES += cs8409.c cs8409-tables.c
PATCHES += cm9825.c
PATCHES += cmedia.c
PATCHES += conexant.c
PATCHES += alc260.c
PATCHES += alc262.c
PATCHES += alc268.c
PATCHES += alc269.c
PATCHES += alc662.c
PATCHES += alc680.c
PATCHES += alc861.c
PATCHES += alc861vd.c
PATCHES += alc880.c
PATCHES += alc882.c
HELPERS += realtek.c
PATCHES += senarytech.c
PATCHES += si3054.c
PATCHES += sigmatel.c
PATCHES += via.c
PATCHES += hdmi.c
PATCHES += simplehdmi.c
PATCHES += intelhdmi.c
PATCHES += atihdmi.c
PATCHES += nvhdmi.c
PATCHES += nvhdmi-mcp.c
PATCHES += tegrahdmi.c

PATCHES += generic.c hda_component.c

HELPERS += proc.c
HELPERS += eld.c
HELPERS += auto_parser.c
HELPERS += jack.c
HELPERS += beep.c
HELPERS += bind.c
HELPERS += codec.c 

noinst_LIBRARIES = libhda.a
libhda_a_SOURCES = misc_wrapper.c \
	 $(PATCHES) $(HELPERS)
noinst_HEADERS = init_hooks.h

INCLUDES = -I$(top_srcdir)/include -I$(top_srcdir)/dist/include -I$(top_srcdir)/hda/common

misc_wrapper.c: ../misc_wrapper.c
	ln -s ../misc_wrapper.c
