#pragma once
#include <functional>
#include <vector>
#include <string>
#include "Step.h"

// ─────────────────────────────────────────────────────────────────────────────
// Algorithm — abstract base class for every algorithm in the visualizer.
//
// To add a new algorithm:
//   1. Create a class that inherits Algorithm
//   2. Implement name() and generateSteps()
//   3. Register it in main.cpp's algorithm list
//
// That's it — the Visualizer and Renderer work automatically.
// ─────────────────────────────────────────────────────────────────────────────

class Algorithm {
public:
    virtual ~Algorithm() = default;

    // Display name shown in the ImGui dropdown
    virtual std::string name() const = 0;

    // Run the algorithm on a COPY of arr and record every step.
    // Do NOT modify any member state here — just fill and return the vector.
    virtual std::vector<Step> generateSteps(std::vector<int> arr) const = 0;

    // Optional: short description shown in the info panel
    virtual std::string description() const { return ""; }

    // Optional: time complexity string e.g. "O(n²)"
    virtual std::string timeComplexity()  const { return ""; }
    virtual std::string spaceComplexity() const { return "O(1)"; }
};
