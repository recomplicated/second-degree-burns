#!/usr/bin/env bash
# Regenerate Burnout 2's C from your own default.xbe (unpacked to ../extracted/bo2).
# common/static-cling/tools/regen.sh does the work; its header lists the
# environment variables that move the folders.
#
# Usage: ./regen.sh [--disasm]
here="$(cd "$(dirname "$0")" && pwd)"
GAME_ID=bo2 exec "$here/common/static-cling/tools/regen.sh" "$here" "$@"
