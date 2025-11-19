AC_PREREQ(2.59)
AC_INIT(hda-emu.c)
AM_INIT_AUTOMAKE(hda-emu, 0.2.6)

m4_ifdef([AM_SILENT_RULES], [AM_SILENT_RULES([yes])])

AC_PROG_CC
AC_PROG_CPP
AC_PROG_INSTALL
AC_DISABLE_SHARED
AM_PROG_LIBTOOL
AC_HEADER_STDC

WFLAGS="-Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security"
WFLAGS="$WFLAGS -fno-delete-null-pointer-checks"
WFLAGS="$WFLAGS -Wdeclaration-after-statement"
WFLAGS="$WFLAGS -Wno-pointer-sign"
WFLAGS="$WFLAGS -fwrapv"
WFLAGS="$WFLAGS -Wno-declaration-after-statement"
WFLAGS="$WFLAGS -fno-asynchronous-unwind-tables"
WFLAGS="$WFLAGS -std=gnu99"
OPTFLAGS="-O -g"
CFLAGS="$CFLAGS $OPTFLAGS $WFLAGS"

AC_ARG_ENABLE([readline],
  AS_HELP_STRING([--enable-readline], [turn on readline support]),
  readline="$enableval", readline="yes")
if test "$readline" = "yes"; then
  AC_CHECK_LIB([readline], [main], [HAVE_LIBREADLINE="yes"])
  if test "$HAVE_LIBREADLINE" = "yes"; then
    LIBREADLINE="-lreadline -lncurses"
    AC_DEFINE([HAVE_LIBREADLINE], [1], [Define if you have libreadline])
  fi
fi
AC_SUBST(LIBREADLINE)

AC_ARG_WITH(kerneldir,
  AS_HELP_STRING([--with-kerneldir=dir],
    [path where Linux kernel tree is stored]),
  kerneldir="$withval", kerneldir="")

kerneldir="$( cd "$kerneldir" && pwd )"

test -n "$kerneldir" ||
  AC_ERROR([No kernel directory is specified])
test -d "$kerneldir" || \
  AC_ERROR([Invalid kernel directory: $kerneldir])
test -f "$kerneldir/sound/hda/common/codec.c" || \
  AC_ERROR([Invalid kernel directory: $kerneldir])

rm -f dist
ln -s $kerneldir dist
rm -f hda
ln -s dist/sound/hda hda

echo "Generating kernel/init_hooks.h..."
rm -f kernel/init_hooks.h

cat dist/sound/hda/core/*.c | grep '^subsys_initcall(' | \
    sed -e's/^subsys_initcall(\(.*\))/void call_init_\1(void);/g' >> kernel/init_hooks.h
cat dist/sound/hda/core/*.c | grep '^module_init(' | \
    sed -e's/^module_init(\(.*\))/void call_init_\1(void);/g' >> kernel/init_hooks.h
cat dist/sound/hda/common/*.c | grep '^module_init(' | \
    sed -e's/^module_init(\(.*\))/void call_init_\1(void);/g' >> kernel/init_hooks.h
cat dist/sound/hda/codecs/*.c | grep '^module_init(' | \
    sed -e's/^module_init(\(.*\))/void call_init_\1(void);/g' >> kernel/init_hooks.h
cat dist/sound/hda/codecs/*/*.c | grep '^module_init(' | \
    sed -e's/^module_init(\(.*\))/void call_init_\1(void);/g' >> kernel/init_hooks.h
cat dist/sound/hda/codecs/*.c | grep '^module_hda_codec_driver(' | \
    sed -e's/^module_hda_codec_driver(\(.*\))/void call_init_\1_init(void);/g' >> kernel/init_hooks.h
cat dist/sound/hda/codecs/*/*.c | grep '^module_hda_codec_driver(' | \
    sed -e's/^module_hda_codec_driver(\(.*\))/void call_init_\1_init(void);/g' >> kernel/init_hooks.h

echo 'static void gather_codec_hooks(void) {' >> kernel/init_hooks.h

cat dist/sound/hda/core/*.c | grep '^subsys_initcall(' | \
    sed -e's/^subsys_initcall(\(.*\))/call_init_\1();/g' >> kernel/init_hooks.h
cat dist/sound/hda/core/*.c | grep '^module_init(' | \
    sed -e's/^module_init(\(.*\))/call_init_\1();/g' >> kernel/init_hooks.h

cat dist/sound/hda/codecs/*.c | grep '^module_init(' | \
    sed -e's/^module_init(\(.*\))/call_init_\1();/g' >> kernel/init_hooks.h
cat dist/sound/hda/codecs/*/*.c | grep '^module_init(' | \
    sed -e's/^module_init(\(.*\))/call_init_\1();/g' >> kernel/init_hooks.h
cat dist/sound/hda/codecs/*.c | grep '^module_hda_codec_driver(' | \
    sed -e's/^module_hda_codec_driver(\(.*\))/call_init_\1_init();/g' >> kernel/init_hooks.h
cat dist/sound/hda/codecs/*/*.c | grep '^module_hda_codec_driver(' | \
    sed -e's/^module_hda_codec_driver(\(.*\))/call_init_\1_init();/g' >> kernel/init_hooks.h

echo '}' >> kernel/init_hooks.h

rm -f include/sound/hda_codec.h
ln -s ../../dist/include/sound/hda_codec.h include/sound/hda_codec.h

AC_DEFINE(HAVE_POWER_SAVE)
AC_DEFINE(CONFIG_SND_HDA_POWER_SAVE)
AC_DEFINE(NEW_HDA_INFRA)
AC_DEFINE(CONFIG_SND_HDA_RECONFIG)
AC_DEFINE(HAVE_HDA_PATCH_LOADER)
AC_DEFINE(HAVE_USER_PINCFGS)
AC_DEFINE(NEW_QUIRK_LIST)
AC_DEFINE(HDA_CODEC_PIN_AMP_WORKAROUND)
AC_DEFINE(HDA_CODEC_FUNCTION_ID)
AC_DEFINE(HAVE_SND_HDA_JACK)
AC_DEFINE(INDIVIDUAL_SPDIF_CTLS)
AC_DEFINE(HAVE_COMMON_PREPARE)
AC_DEFINE(HAVE_SND_HDA_CODEC_GET_PINCFG)
AC_DEFINE(HAVE_CODEC_USER_MUTEX)
AC_DEFINE(NEW_JACK_API)
AC_DEFINE(HAVE_HDMI_CHMAP)

AC_OUTPUT(Makefile lib/Makefile kernel/Makefile include/Makefile)
