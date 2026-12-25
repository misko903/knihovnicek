#!/bin/sh
# Knihovníček. Firmware 6.11 and newer refuses system libraries that ask for an executable stack
# (libinkview.so) in other than PocketBook's own applications; allow them, then start the program.
export GLIBC_TUNABLES="${GLIBC_TUNABLES}${GLIBC_TUNABLES:+:}glibc.rtld.execstack=2"
D=/mnt/ext1/applications/knihovnicek
# Readers with RK3566 have hard-float libraries and their own program, the others soft-float ones. A program
# whose libraries do not load cannot even answer --check; after a bad update the previous one answers.
P=knihovnicek
if [ -e /lib/ld-linux-armhf.so.3 ]; then
  for f in knihovnicek-rk3566 knihovnicek-rk3566.old; do
    if "$D/$f" --check >/dev/null 2>&1; then
      P=knihovnicek-rk3566
      break
    fi
  done
fi
# After an update $P.old is the previous program. It comes back when the new one is missing
# or did not confirm its first start (it then deletes update.pending, see src/core/update.h).
if [ -f "$D/$P.old" ]; then
  if [ ! -f "$D/$P" ]; then
    mv "$D/$P.old" "$D/$P"
  elif [ -f "$D/update.pending" ]; then
    if [ -f "$D/update.tried" ]; then
      mv -f "$D/$P.old" "$D/$P" && mv -f "$D/update.pending" "$D/update.failed"
      rm -f "$D/update.tried"
    else
      : > "$D/update.tried"
    fi
  fi
fi
exec "$D/$P" "$@"
