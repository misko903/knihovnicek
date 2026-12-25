#!/bin/sh
# Folder with the finished application for every reader, to be copied to its storage:
# tools/package.sh <build for Allwinner> <build for RK3566> <target>
set -eu
cd "$(dirname "$0")/.."
own="$3/applications/knihovnicek"
mkdir -p "$own"
# knihovnicek.app is the launcher script: it starts the program for the processor (see src/core/update.h)
cp assets/knihovnicek.app "$3/applications/"
cp "$1/knihovnicek.app" "$own/knihovnicek"
cp "$2/knihovnicek.app" "$own/knihovnicek-rk3566"
chmod 755 "$3/applications/knihovnicek.app" "$own/knihovnicek" "$own/knihovnicek-rk3566"
cp assets/cacert.pem assets/icon.bmp assets/icon_f.bmp "$own/"
cp LICENSE README.md README.cs.md README.en.md third_party/MDI-LICENSE "$own/"
