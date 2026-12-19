#!/usr/bin/env sh
set -eu
HERE="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
PROJECT="$(CDPATH= cd -- "${1:-$HERE/..}" && pwd)"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
"$PROJECT/run_tests.sh"
g++ -std=c++11 -O3 -Wall -Wextra -Werror -I"$PROJECT/src" "$HERE/tests/exhaustive.cpp" -o "$TMP/exhaustive"
"$TMP/exhaustive"
python3 "$HERE/tests/test_block_templates.py" "$PROJECT"
