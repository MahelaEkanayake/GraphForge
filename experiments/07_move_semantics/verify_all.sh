#!/usr/bin/env bash

set -euo pipefail

stage_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cxx="${CXX:-g++}"

lessons=(
    01_value_categories
    02_move_constructor
    03_move_assignment
    04_rule_of_zero_three_five
    05_noexcept_move_semantics
    06_moved_from_objects
    07_move_only_types
    08_copy_elision
    09_move_iterators
    10_perfect_forwarding_revisited
    11_resource_management
    12_graphforge_integration
)

flags=(
    -std=c++20
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)

printf 'GraphForge Stage 07 verification\n'
printf 'Compiler: %s\n' "$cxx"
printf 'Flags: %s\n\n' "${flags[*]}"

for lesson in "${lessons[@]}"; do
    lesson_dir="$stage_dir/$lesson"
    source="$lesson_dir/main.cpp"
    build_dir="$lesson_dir/build"
    executable="$build_dir/$lesson"

    if [[ ! -f "$source" ]]; then
        printf 'ERROR: Missing source file: %s\n' "$source" >&2
        exit 1
    fi

    mkdir -p "$build_dir"

    printf '[BUILD] %s\n' "$lesson"
    "$cxx" "${flags[@]}" "$source" -o "$executable"

    printf '[RUN]   %s\n' "$lesson"
    (
        cd "$lesson_dir"
        "$executable"
    )

    printf '[PASS]  %s\n\n' "$lesson"
done

printf 'All %d Stage 07 experiments compiled with -Werror and executed successfully.\n' "${#lessons[@]}"
