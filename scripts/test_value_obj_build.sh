#!/bin/bash
set -e
scripts/module_build.sh
filename=$(basename "$0" _build.sh)
scripts/build.sh ${filename}