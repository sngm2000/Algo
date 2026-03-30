#pragma once
#include <vector>
#include <set>
#include <string>

// ─────────────────────────────────────────────────────────────────────────────
// Step — a snapshot of the array at one moment during an algorithm.
//
// Algorithms never draw anything. They run to completion and fill a
// vector<Step>. The Renderer then replays those steps at whatever speed
// the user sets, with full pause / rewind support.
// ─────────────────────────────────────────────────────────────────────────────

struct Step {
    std::vector<int>  array;         // full array snapshot at this step
    int               compareA = -1; // index being compared  (yellow)
    int               compareB = -1; // index being compared  (yellow)
    int               swapA    = -1; // index being swapped   (orange)
    int               swapB    = -1; // index being swapped   (orange)
    int               pivot    = -1; // pivot element         (purple)  — for quicksort later
    int               target   = -1; // search target index   (blue)    — for search algos
    std::set<int>     sorted;        // indices confirmed sorted (green)
    std::string       message;       // human-readable description shown in UI
    int               comparisons = 0; // running total at this step
    int               swaps        = 0; // running total at this step
};
