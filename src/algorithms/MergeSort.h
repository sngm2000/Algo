#pragma once
#include "Algorithm.h"

class MergeSort : public Algorithm {
public:
    std::string name() const override { return "Merge Sort"; }

    std::string description() const override {
        return "Divides the array in half, recursively sorts each half,\n"
               "then merges them back together. Much faster than O(n²) sorts.";
    }

    std::string timeComplexity()  const override { return "O(n log n)"; }
    std::string spaceComplexity() const override { return "O(n)"; }

    std::vector<Step> generateSteps(std::vector<int> arr) const override {
        std::vector<Step> steps;
        std::set<int> sorted;
        int comps = 0, swps = 0;

        auto snap = [&](std::vector<int>& a, int ca, int cb, int sa, int sb,
                        const std::string& msg) {
            Step s;
            s.array       = a;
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

        std::function<void(std::vector<int>&, int, int)> mergeSort =
            [&](std::vector<int>& a, int l, int r) {
                if (l >= r) return;
                int m = (l + r) / 2;
                mergeSort(a, l, m);
                mergeSort(a, m + 1, r);

                // merge
                std::vector<int> left(a.begin() + l, a.begin() + m + 1);
                std::vector<int> right(a.begin() + m + 1, a.begin() + r + 1);
                int i = 0, j = 0, k = l;

                snap(a, l, r, -1, -1,
                     "Merging range [" + std::to_string(l) + ", " + std::to_string(r) + "]");

                while (i < (int)left.size() && j < (int)right.size()) {
                    comps++;
                    snap(a, l + i, m + 1 + j, -1, -1,
                         "Comparing " + std::to_string(left[i]) +
                         " and " + std::to_string(right[j]));

                    if (left[i] <= right[j]) {
                        a[k++] = left[i++];
                    } else {
                        a[k++] = right[j++];
                        swps++;
                    }
                    snap(a, -1, -1, k - 1, -1, "Placing element into merged region.");
                }

                while (i < (int)left.size())  { a[k++] = left[i++];  }
                while (j < (int)right.size())  { a[k++] = right[j++]; }

                for (int x = l; x <= r; x++) sorted.insert(x);
                snap(a, -1, -1, -1, -1,
                     "Range [" + std::to_string(l) + ", " + std::to_string(r) + "] merged.");
            };

        mergeSort(arr, 0, static_cast<int>(arr.size()) - 1);

        Step s;
        s.array = arr; s.sorted = sorted;
        s.message = "Array fully sorted!";
        s.comparisons = comps; s.swaps = swps;
        steps.push_back(s);

        return steps;
    }
};
