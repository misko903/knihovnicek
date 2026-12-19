#!/bin/sh
# Knihovníček. Firmware 6.11 and newer refuses system libraries that ask for an executable stack
# (libinkview.so) in other than PocketBook's own applications; allow them, then start the program.
D=/mnt/ext1/applications/knihovnicek
# After an update knihovnicek.old is the previous program. It comes back when the new one is missing
# or did not confirm its first start (it then deletes update.pending, see src/core/update.h).
if [ -f "$D/knihovnicek.old" ]; then
  if [ ! -f "$D/knihovnicek" ]; then
    mv "$D/knihovnicek.old" "$D/knihovnicek"
  elif [ -f "$D/update.pending" ]; then
    if [ -f "$D/update.tried" ]; then
      mv -f "$D/knihovnicek.old" "$D/knihovnicek" && mv -f "$D/update.pending" "$D/update.failed"
      rm -f "$D/update.tried"
    else
      : > "$D/update.tried"
    fi
  fi
fi
export GLIBC_TUNABLES="${GLIBC_TUNABLES}${GLIBC_TUNABLES:+:}glibc.rtld.execstack=2"
exec /mnt/ext1/applications/knihovnicek/knihovnicek "$@"
