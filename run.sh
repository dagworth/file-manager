#!/usr/bin/env bash

dir="$(cd -- "$(dirname -- "$0")" && pwd)"
cmake --build ${dir}/build
${dir}/build/file-manager ~