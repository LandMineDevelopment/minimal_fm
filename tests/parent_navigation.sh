#!/bin/sh
set -eu
cd "$(dirname "$0")/.."

exec docker run --rm --platform linux/amd64 --network none --read-only \
    --user 65534:65534 --cap-drop ALL --security-opt no-new-privileges \
    --cpus 1 --memory 256m --pids-limit 64 --ulimit core=0 \
    --mount "type=bind,src=$PWD,dst=/src,readonly" \
    --tmpfs /tmp:exec,size=64m --tmpfs /fixture:size=1m \
    buildpack-deps:bookworm sh -ec '
        mkdir /tmp/build /fixture/child
        cd /tmp/build
        cp /src/Makefile /src/*.c /src/*.h .
        make filemanager
        gcc -iquote . -o test_parent_navigation /src/tests/parent_navigation.c \
            dir.c string.c screen.c ansi.c syscall.c
        cd /fixture
        timeout 5 /tmp/build/test_parent_navigation >/dev/null
        echo "Parent navigation passed"
    '
