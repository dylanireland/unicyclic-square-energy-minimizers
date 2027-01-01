#!/bin/sh
# Runs the four programs. Needs python3 and a C++17 compiler (set CXX to change it).
set -e
cd "$(dirname "$0")"
T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT
python3 certificate.py
for p in test_formula test_extremal test_sign; do
  "${CXX:-c++}" -O2 -std=c++17 "$p.cpp" -o "$T/$p"
done
"$T/test_formula" 300
"$T/test_extremal" 400
"$T/test_sign" 400000
