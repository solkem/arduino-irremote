#!/usr/bin/env sh
set -eu
cd "$(dirname "$0")"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
g++ -std=c++11 -Wall -Wextra -Werror tests/test_decoder.cpp -o "$TMP/decoder"
"$TMP/decoder"
g++ -std=c++11 -Wall -Wextra -Werror -Itests/mock tests/test_receiver.cpp -o "$TMP/receiver"
"$TMP/receiver"
