#pragma once
#include "Algorithm.h"

class SelectionSort : public Algorithm {
public:
    std::string name() const override { return "Selection Sort"; }

    std::string description() const override {
        return "Finds the minimum element in the unsorted region\n"
               "and places it at the beginning, repeatedly.";
    }

    std::string timeComplexity()  const override { return "O(n²)"; }
    std::string spaceComplexity() const override { return "O(1)"; }

    std::vector<Step> generateSteps(std::vector<int> arr) const override {
        std::vector<Step> steps;
        int n = static_cast<int>(arr.size());
        std::set<int> sorted;
        int comps = 0, swps = 0;

        auto snap = [&](int ca, int cb, int sa, int sb, int piv, const std::string& msg) {
            Step s;
            s.array       = arr;
            s.compareA    = ca;
            s.compareB    = cb;
            s.swapA       = sa;
            s.swapB       = sb;
            s.pivot       = piv;   // we reuse pivot colour to highlight current min
            s.sorted      = sorted;
            s.message     = msg;
            s.comparisons = comps;
            s.swaps       = swps;
            steps.push_back(s);
        };

        for (int i = 0; i < n - 1; i++) {
            int minIdx = i;
            snap(-1, -1, -1, -1, minIdx, "Looking for minimum in range [" +
                 std::to_string(i) + ", " + std::to_string(n - 1) + "]");

            for (int j = i + 1; j < n; j++) {
                comps++;
                snap(minIdx, j, -1, -1, minIdx,
                     "Comparing current min " + std::to_string(arr[minIdx]) +
                     " at [" + std::to_string(minIdx) + "] with " +
                     std::to_string(arr[j]) + " at [" + std::to_string(j) + "]");

                if (arr[j] < arr[minIdx]) {
                    minIdx = j;
                    snap(-1, -1, -1, -1, minIdx,
                         "New minimum found: " + std::to_string(arr[minIdx]) +
                         " at index " + std::to_string(minIdx));
                }
            }

            if (minIdx != i) {
                std::swap(arr[i], arr[minIdx]);
                swps++;
                snap(-1, -1, i, minIdx, -1,
                     "Placing minimum " + std::to_string(arr[i]) +
                     " at index " + std::to_string(i));
            }

            sorted.insert(i);
            snap(-1, -1, -1, -1, -1,
                 "Index " + std::to_string(i) + " is now in its final position.");
        }

        sorted.insert(n - 1);
        snap(-1, -1, -1, -1, -1, "Array fully sorted!");
        return steps;
    }
};
