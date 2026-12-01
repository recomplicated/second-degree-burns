#!/bin/sh
# A windowed session someone plays with their own pad, which another process can watch and steer:
#   runs/<name>/pad.txt      append a line (RECOMP_PAD_LIVE syntax: a, left, start:400, ...) -> pressed
#                            on top of the real pad
#   runs/<name>/stderr.log   the run's log (PAD lines)
# Usage (from the project root): tools/live-run.sh <run name> [VAR=value...]
# Frames to replay: pass RECOMP_FRAME_CAPTURE=runs/<name>/cap, then create runs/<name>/cap.go.
set -e
name=$1; shift || true
[ -n "$name" ] || { echo "usage: $0 <run name> [VAR=value...]"; exit 1; }
[ -e "runs/$name" ] && { echo "runs/$name exists"; exit 1; }
mkdir -p "runs/$name"
: > "runs/$name/pad.txt"
env RECOMP_PAD_LIVE="runs/$name/pad.txt" "$@" ./bin/bo2.exe \
    > "runs/$name/stdout.log" 2> "runs/$name/stderr.log"
# A title that relaunches itself (Splinter Cell, at each level) runs on in a new process: wait for it too.
while tasklist //FI "IMAGENAME eq bo2.exe" 2>/dev/null | grep -qi bo2.exe; do sleep 2; done
echo "runs/$name: session over"
