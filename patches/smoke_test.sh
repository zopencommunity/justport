#!/bin/sh
# Smoke test for the just port: --version + run a real justfile recipe.
BIN="${1:-./just}"
[ -x "${BIN}" ] || { echo "SMOKE_TOTAL=2 SMOKE_PASS=0"; exit 1; }
case "${BIN}" in
  /*) ;; # absolute already
  *) BIN="${PWD}/${BIN}" ;;
esac
PASS=0; TOTAL=2

V="$("${BIN}" --version 2>&1 | head -1)"
case "${V}" in just*) PASS=$((PASS+1));; esac

TMP=$(mktemp -d /tmp/just_smoke.XXXXXX 2>/dev/null || echo /tmp/just_smoke_$$)
mkdir -p "${TMP}"
printf 'default:\n    @echo just-ran-ok\n' > "${TMP}/justfile"
OUT="$(cd "${TMP}" && PATH=/bin:$PATH "${BIN}" --justfile justfile --working-directory . 2>&1)"
rm -rf "${TMP}"
case "${OUT}" in *just-ran-ok*) PASS=$((PASS+1));; esac

echo "SMOKE_TOTAL=${TOTAL} SMOKE_PASS=${PASS}"
[ "${PASS}" -eq "${TOTAL}" ]
