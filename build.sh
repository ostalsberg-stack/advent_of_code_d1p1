#!/usr/bin/env bash
set -euo pipefail

SRCS=("day_one.c" "hash.c")
HDRS=("hash.h")
BIN="day_one"
INPUT="input.txt"

for f in "${SRCS[@]}" "${HDRS[@]}" "$INPUT"; do
  if [[ ! -f "$f" ]]; then
    echo "Error: $f not found." >&2
    exit 1
  fi
done

gcc -std=c17 -O2 -Wall -Wextra -Wpedantic -I. "${SRCS[@]}" -o "$BIN"

./"$BIN" <"$INPUT"
