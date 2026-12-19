#!/bin/sh
# Starts assets/knihovnicek.app in a temporary folder; the "programs" only print their name.
T=$(mktemp -d) || exit 1
trap 'rm -rf "$T"' EXIT
sed "s#/mnt/ext1/applications/knihovnicek#$T#g" assets/knihovnicek.app > "$T/launcher"
fail=0
program() { printf '#!/bin/sh\necho %s "$@"\n' "$2" > "$T/$1"; chmod 755 "$T/$1"; }
reset() { rm -f "$T"/knihovnicek* "$T"/update.*; }
# expect <what> <program that runs> <files left besides the launcher>
expect() {
  got=$(sh "$T/launcher" arg)
  files=$(cd "$T" && echo $(ls | grep -v '^launcher$'))
  [ "$got" = "$2 arg" ] && [ "$files" = "$3" ] || { echo "launcher: $1: ran [$got], files [$files]" >&2; fail=1; }
}

reset; program knihovnicek new
expect "no update" new "knihovnicek"

program knihovnicek.old old; echo v2 > "$T/update.pending"
expect "first start" new "knihovnicek knihovnicek.old update.pending update.tried"
expect "second start without a confirmation" old "knihovnicek update.failed"
[ "$(cat "$T/update.failed")" = v2 ] || { echo "launcher: wrong failed version" >&2; fail=1; }
expect "start after the rollback" old "knihovnicek update.failed"

reset; program knihovnicek new; program knihovnicek.old old
expect "confirmed, the backup was not deleted" new "knihovnicek knihovnicek.old"

reset; program knihovnicek.old old; echo v2 > "$T/update.pending"
expect "switched off between the renames" old "knihovnicek update.pending"
exit $fail
