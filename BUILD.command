#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
if ! command -v docker >/dev/null; then echo 'Instala Docker Desktop y ejecútalo antes de compilar.'; exit 1; fi
docker build --platform linux/amd64 -t firstperson-ps5-sdk:0.50 build
docker run --platform linux/amd64 --rm -v "$PWD:/src" -w /src/src firstperson-ps5-sdk:0.50 make clean all
ls -l src/ForFes-firstperson_14.40_PPSA01547_01.003.001_v2.1.elf
