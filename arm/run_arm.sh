#!/usr/bin/env bash
set -u
mkdir -p results

exec > >(tee results/arm_results.txt) 2>&1

echo "=== system ==="
uname -m
lscpu | sed -n '1,18p'
g++ --version | head -1
echo

run() {
    local name="$1"
    shift
    echo "--- $name ---"
    timeout 300 "$@"
    local rc=$?
    echo "[exit $rc]"
    echo
}

run_timeout() {
    local t="$1"
    local name="$2"
    shift 2
    echo "--- $name ---"
    timeout "$t" "$@"
    local rc=$?
    echo "[exit $rc]"
    echo
}

echo "=== part 1 implicit return ==="
g++ -O0 -Wall -Wextra -o p1_O0 p1_implicit.cpp
g++ -O2 -Wall -Wextra -o p1_O2 p1_implicit.cpp
run "p1 -O0" ./p1_O0
run "p1 -O2" ./p1_O2
g++ -O2 -Wall -Wextra -o p1_fixed p1_fixed.cpp
run "p1 fixed" ./p1_fixed

echo "=== part 2 char ==="
g++ -O2 -Wall -Wextra -o p2_char p2_char.cpp
run "p2 char" ./p2_char
g++ -O2 -Wall -Wextra -o p2_count p2_count.cpp
run "p2 count" ./p2_count

echo "=== part 3 alignment ==="
g++ -O2 -Wall -Wextra -o p3_align p3_align.cpp
run "p3 align" ./p3_align
g++ -O2 -Wall -Wextra -o p3_struct p3_struct.cpp
run "p3 struct" ./p3_struct

echo "=== part 4 memory model ==="
g++ -O0 -pthread -o p4_race_O0 p4_race.cpp
run_timeout 10 "p4 race -O0" ./p4_race_O0
g++ -O2 -pthread -o p4_race_O2 p4_race.cpp
run_timeout 10 "p4 race -O2" ./p4_race_O2
g++ -O2 -pthread -o p4_atomic p4_atomic.cpp
run "p4 atomic" ./p4_atomic

echo "=== part 5 neon ==="
g++ -O2 -o p5_neon p5_neon.cpp
run "p5 neon normal -O2" ./p5_neon
g++ -O2 -fno-tree-vectorize -o p5_neon_novec p5_neon.cpp
run "p5 neon scalar -O2 -fno-tree-vectorize" ./p5_neon_novec
g++ -O2 -S -o p5_neon.s p5_neon.cpp
echo "--- add_cpp assembly normal -O2 ---"
sed -n '/^_Z7add_cppPKfS0_Pf:/,/\.size.*_Z7add_cppPKfS0_Pf/p' p5_neon.s
echo

echo "=== advanced 1.1 race ==="
g++ -O3 -pthread -o adv1_race adv1_race.cpp
run "adv1 race" ./adv1_race
g++ -O3 -pthread -o adv1_race_fixed adv1_race_fixed.cpp
run "adv1 race fixed" ./adv1_race_fixed

echo "=== advanced 1.2 fences ==="
g++ -O2 -pthread -o adv1_fence adv1_fence.cpp
run "adv1 fence" ./adv1_fence
g++ -O2 -S -o adv1_fence.s adv1_fence.cpp
echo "--- writer_fence assembly ---"
sed -n '/^writer_fence:/,/\.size.*writer_fence/p' adv1_fence.s
echo "--- reader_fence assembly ---"
sed -n '/^reader_fence:/,/\.size.*reader_fence/p' adv1_fence.s
echo "--- writer_ra assembly ---"
sed -n '/^writer_ra:/,/\.size.*writer_ra/p' adv1_fence.s
echo "--- reader_ra assembly ---"
sed -n '/^reader_ra:/,/\.size.*reader_ra/p' adv1_fence.s
echo

echo "=== advanced 1.3 volatile vs atomic ==="
g++ -O2 -pthread -o adv1_volatile adv1_volatile.cpp
run "adv1 volatile" ./adv1_volatile
g++ -O2 -S -o adv1_volatile.s adv1_volatile.cpp
echo "--- spin_volatile assembly ---"
sed -n '/^spin_volatile:/,/\.size.*spin_volatile/p' adv1_volatile.s
echo "--- spin_atomic assembly ---"
sed -n '/^spin_atomic:/,/\.size.*spin_atomic/p' adv1_volatile.s
echo

echo "=== advanced 2.1 unaligned ==="
g++ -O2 -o adv2_align adv2_align.cpp
run "adv2 align normal" ./adv2_align
g++ -O2 -g -fsanitize=undefined -fno-omit-frame-pointer -o adv2_align_ubsan adv2_align.cpp
run "adv2 align ubsan" ./adv2_align_ubsan

echo "=== advanced 2.2 float traps ==="
g++ -O2 -o adv2_float adv2_float.cpp
run "adv2 float" ./adv2_float

echo "=== done ==="
