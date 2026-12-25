#!/bin/sh
# Starts assets/knihovnicek.app in a temporary folder; the "programs" only print their name.
T=$(mktemp -d) || exit 1
trap 'rm -rf "$T"' EXIT
D="$T/app"
LOADER="$T/ld-linux-armhf.so.3"
mkdir "$D"
sed "s#/mnt/ext1/applications/knihovnicek#$D#g; s#/lib/ld-linux-armhf.so.3#$LOADER#g" assets/knihovnicek.app > "$T/launcher"
fail=0
# program <file> <what it prints>: answers --check only with the tunable that firmware 6.11 needs
program() {
  printf '#!/bin/sh\nif [ "$1" = --check ]; then case "$GLIBC_TUNABLES" in *glibc.rtld.execstack=2) exit 0;; esac; exit 127; fi\necho %s "$@"\n' "$2" > "$D/$1"
  chmod 755 "$D/$1"
}
# broken <file>: a program whose libraries do not load
broken() { printf '#!/bin/sh\necho "cannot load libraries" >&2\nexit 127\n' > "$D/$1"; chmod 755 "$D/$1"; }
reset() { rm -f "$D"/*; }
# expect <what> <program that runs> <files left>
expect() {
  got=$(sh "$T/launcher" arg 2>/dev/null)
  files=$(cd "$D" && echo $(ls))
  [ "$got" = "$2 arg" ] && [ "$files" = "$3" ] || { echo "launcher: $1: ran [$got], files [$files]" >&2; fail=1; }
}
# updates <program>: the same story of an update for the program of each platform
updates() {
  reset; program "$1" new
  expect "$1: no update" new "$1"

  program "$1.old" old; echo v2 > "$D/update.pending"
  expect "$1: first start" new "$1 $1.old update.pending update.tried"
  expect "$1: second start without a confirmation" old "$1 update.failed"
  [ "$(cat "$D/update.failed")" = v2 ] || { echo "launcher: $1: wrong failed version" >&2; fail=1; }
  expect "$1: start after the rollback" old "$1 update.failed"

  reset; program "$1" new; program "$1.old" old
  expect "$1: confirmed, the backup was not deleted" new "$1 $1.old"

  reset; program "$1.old" old; echo v2 > "$D/update.pending"
  expect "$1: switched off between the renames" old "$1 update.pending"
}

# a reader with Allwinner: no hard-float loader
updates knihovnicek
reset; program knihovnicek allwinner; program knihovnicek-rk3566 rk3566
expect "both programs, Allwinner" allwinner "knihovnicek knihovnicek-rk3566"

# a reader with RK3566
: > "$LOADER"
updates knihovnicek-rk3566
reset; program knihovnicek allwinner; program knihovnicek-rk3566 rk3566
expect "both programs, RK3566" rk3566 "knihovnicek knihovnicek-rk3566"

# an update whose libraries do not load on RK3566 is taken back like any other
broken knihovnicek-rk3566; program knihovnicek-rk3566.old old; echo v2 > "$D/update.pending"
sh "$T/launcher" arg >/dev/null 2>&1
expect "RK3566, the new program does not load" old "knihovnicek knihovnicek-rk3566 update.failed"

# the loader alone does not make it a reader with RK3566
reset; program knihovnicek allwinner; broken knihovnicek-rk3566
expect "the libraries are not hard-float" allwinner "knihovnicek knihovnicek-rk3566"
exit $fail
