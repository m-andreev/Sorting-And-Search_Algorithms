// Structure type: algorithm (searching)
#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

static void print_vector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < v.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

static int jump_search(const std::vector<int>& v, int target) {
    // Time Complexity: O(sqrt(n))
    // Space Complexity: O(1)
    // How it works: Jump ahead in blocks to find a candidate range, then linearly scan that block.
    // Details: Uses a step of sqrt(n) and assumes the data is sorted in ascending order.
    // Edge cases: Handles empty input and ensures the step is at least 1.
    size_t n = v.size();
    if (n == 0) {
        return -1;
    }

    size_t step = static_cast<size_t>(std::sqrt(n));
    if (step == 0) {
        step = 1;
    }

    size_t prev = 0;
    size_t curr = step;

    while (prev < n && v[std::min(curr, n) - 1] < target) {
        prev = curr;
        curr += step;
        if (prev >= n) {
            return -1;
        }
    }

    for (size_t i = prev; i < std::min(curr, n); ++i) {
        if (v[i] == target) {
            return static_cast<int>(i);
        }
    }

    return -1;
}

static void run_case(const std::string& label, const std::vector<int>& v, int target) {
    std::cout << label << " data:   ";
    print_vector(v);
    std::cout << " target=" << target << "\n";

    int idx = jump_search(v, target);
    if (idx >= 0) {
        std::cout << "result: found at index " << idx << ", value=" << v[static_cast<size_t>(idx)] << "\n\n";
    } else {
        std::cout << "result: not found\n\n";
    }
}

int main() {
    run_case("case1", {1, 3, 5, 7, 9, 11, 13, 15, 17}, 11);
    run_case("not_found", {1, 3, 5, 7, 9, 11, 13, 15, 17}, 4);
    run_case("first", {1, 3, 5, 7, 9}, 1);
    run_case("empty", {}, 1);
    return 0;
}
