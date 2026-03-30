#pragma once
#include "Algorithm.h"

class InsertionSort : public Algorithm {
public:
    std::string name() const override { return "Insertion Sort"; }

    std::string description() const override {
        return "Builds the sorted array one element at a time by inserting\n"
               "each new element into its correct position. Fast on nearly-sorted data.";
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

        sorted.insert(0);

        for (int i = 1; i < n; i++) {
            int j = i;
            snap(-1, -1, -1, -1,
                 "Inserting element " + std::to_string(arr[j]) +
                 " (index " + std::to_string(j) + ") into the sorted region.");

            while (j > 0) {
                comps++;
                snap(j - 1, j, -1, -1,
                     "Comparing " + std::to_string(arr[j]) +
                     " with " + std::to_string(arr[j - 1]));

                if (arr[j] < arr[j - 1]) {
                    std::swap(arr[j], arr[j - 1]);
                    swps++;
                    snap(-1, -1, j, j - 1,
                         "Shifting " + std::to_string(arr[j]) + " left.");
                    j--;
                } else {
                    snap(-1, -1, -1, -1,
                         std::to_string(arr[j]) + " is in the right place.");
                    break;
                }
            }

            sorted.insert(i);
        }

        snap(-1, -1, -1, -1, "Array fully sorted!");
        return steps;
    }
};
