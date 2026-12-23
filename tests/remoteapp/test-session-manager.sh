#!/usr/bin/env bash
# Packaged client only. Observe COM activation without accepting any prompts.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
mstsc=${1:-$root/artifacts/MSTSC-Wine.AppDir/usr/bin/mstsc}
[[ ${DISPLAY:-} == :5 ]] || { echo "Run under Xephyr :5" >&2; exit 2; }
tmp=$(mktemp -d)
export MSTSC_WINE_HOME=$tmp/home MSTSC_WINE_PREFIX=$tmp/prefix MSTSC_WINE_STATE=$tmp/state
export XDG_CONFIG_HOME=$tmp/config MSTSC_WINE_BACKEND=x11
unset MSTSC_WINE_TRACE
stop_client() {
    "$mstsc" --wine-tool wineserver -k 2>/dev/null || true
    wait "$pid" 2>/dev/null || true
}
cleanup() {
    if [[ -n ${pid:-} ]]; then stop_client; fi
    rm -rf -- "$tmp"
}
trap cleanup EXIT
printf '%s\r\n' 'full address:s:127.0.0.1:1' 'alternate shell:s:rdpinit.exe' \
    'remoteapplicationmode:i:1' 'remoteapplicationname:s:Notepad' \
    'remoteapplicationprogram:s:||Notepad' 'disableremoteappcapscheck:i:1' >"$tmp/test.rdp"

# Optional previous package to exercise migration from an unregistered prefix.
if [[ -n ${2:-} ]]; then
    "$2" init
    grep -q '^format=2 ' "$tmp/prefix/.mstsc-wine-state"
fi

# Pass the file directly, including on first use. Allow time for wineboot.
MSTSC_WINE_TRACE=+ole timeout 120 "$mstsc" "$tmp/test.rdp" &
pid=$!
for _ in {1..110}; do
    sleep 1
    # Two replies on the session manager IID (GetProcessId and StartRemoteApplication).
    if grep -ahi 'ServerRpcChannelBuffer_GetBuffer.*a0b2dd9a-7f53-4e65-8547-851952ec8c96' \
        "$tmp"/state/logs/*-mstsc.log 2>/dev/null | awk 'END {exit NR < 2}'; then
        grep -q '^format=3 ' "$tmp/prefix/.mstsc-wine-state" || exit 1
        echo 'PASS RemoteApp session manager exchanged two RPCs (pre-connection only)'
        exit 0
    fi
done
echo 'FAIL missing RemoteApp session manager RPCs' >&2
exit 1
