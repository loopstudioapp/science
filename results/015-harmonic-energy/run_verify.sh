#!/bin/sh
# needs python3 + mpmath. Each line: file, table value (cohn.mit.edu/harmonic-energy, read 2026-11-28 14:39 UTC)
cd "$(dirname "$0")"
python3 verify_harmonic.py coords/53-19.txt 5.8053952700
python3 verify_harmonic.py coords/54-19.txt 6.1236109997
python3 verify_harmonic.py coords/47-13.txt 36.8682642634
python3 verify_harmonic.py coords/48-13.txt 38.7317020993
