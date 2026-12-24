#!/bin/sh
# Checks that the library catalogues offered in Settings (assets/kniznice.json)
# still answer with a Tritius (or DaWinci, ARL, VuFind) page, the portal Knihovny.cz with results. One plain request per catalogue, repeated only after a failure.
# The anti-bot page counts as an answer: the address works, and this check does not go around it.
# Some catalogues accept connections only from a few countries and GitHub's servers are elsewhere: those are listed
# as not checked, which is not a failure.
# Usage: sh tools/check_catalogs.sh [file with the list]
list=${1:-assets/kniznice.json}
pause=${PAUSE:-15}
page=$(mktemp) || exit 1
trap 'rm -f "$page"' EXIT

urls=$(grep -o '"url": *"https://[^"]*' "$list" | grep -o 'https://.*')
if [ -z "$urls" ]; then
    echo "no catalogues found in $list"
    exit 1
fi

bad=0
unchecked=0
for url in $urls; do
    result=
    ask=$url
    # the web pages of the portal are behind a robot check, the app uses its public API
    [ "$url" != "https://www.knihovny.cz" ] || ask="$url/api/v1/search?lookfor=palmknihy&limit=1"
    for try in 1 2 3; do
        [ "$try" = 1 ] || sleep "$pause"
        # %{url_effective}: where the redirects ended
        answer=$(curl -sL -m 30 -A "Knihovnicek-PocketBook (+https://github.com/misko903/knihovnicek)" \
            -o "$page" -w '%{http_code} %{url_effective}' "$ask")
        case "$answer" in
            *i-am-not-a-robot* | *i-am-a-robot*) result="ok (robot check)" ;;
            *error=library_not_found*) ;;  # a shared catalogue without this library
            "403 "*) ! grep -q "Access from your country is blocked" "$page" || result="not checked (blocked by country)" ;;
            "200 "*) grep -qiE "tritius|dwform_searchform|IPAC|VuFind|\"resultCount\":[1-9]" "$page" && result=ok ;;
        esac
        [ -z "$result" ] || break
    done
    case "$result" in
        "not checked"*) unchecked=$((unchecked + 1)) ;;
    esac
    if [ -z "$result" ]; then
        result="FAILED (HTTP ${answer%% *})"
        bad=$((bad + 1))
    fi
    echo "$url: $result"
done
echo "$bad failed, $unchecked not checked"
[ "$bad" = 0 ]
