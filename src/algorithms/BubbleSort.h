#pragma once
#include "Algorithm.h"

class BubbleSort : public Algorithm {
public:
    std::string name() const override 
    { 
        return "Bubble Sort";
    }

    std::string description() const override {
        return "Repeatedly steps through the list, compares adjacent elements\n"
               "and swaps them if they are in the wrong order.";
    }

    std::string timeComplexity()  const override { return "O(n²)"; }
    std::string spaceComplexity() const override { return "O(1)"; }

    std::vector<Step> generateSteps(std::vector<int> arr) const override {
        std::vector<Step> steps;
        int n = static_cast<int>(arr.size());
        std::set<int> sorted;
        int comps = 0, swps = 0;

        auto snap = [&](int ca, int cb, int sa, int sb, const std::string& msg) {
            Step s;
            s.array       = arr;
            s.compareA    = ca;
            s.compareB    = cb;
            s.swapA       = sa;
            s.swapB       = sb;
            s.sorted      = sorted;
            s.message     = msg;
            s.comparisons = comps;
            s.swaps       = swps;
            steps.push_back(s);
        };

        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                comps++;
                snap(j, j + 1, -1, -1,
                     "Comparing index " + std::to_string(j) +
                     " (" + std::to_string(arr[j]) + ") and " +
                     std::to_string(j + 1) +
                     " (" + std::to_string(arr[j + 1]) + ")");

                if (arr[j] > arr[j + 1]) {
                    std::swap(arr[j], arr[j + 1]);
                    swps++;
                    snap(-1, -1, j, j + 1,
                         "Swapping " + std::to_string(arr[j + 1]) +
                         " and " + std::to_string(arr[j]));
                }
            }
            sorted.insert(n - i - 1);
            snap(-1, -1, -1, -1, "Index " + std::to_string(n - i - 1) + " is in its final position.");
        }

        sorted.insert(0);
        snap(-1, -1, -1, -1, "Array fully sorted!");
        return steps;
    }
};
