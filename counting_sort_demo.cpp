// Structure type: algorithm (sorting)
#include <algorithm>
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

static void counting_sort(std::vector<int>& v) {
    // Time Complexity: O(n + k), k = max - min + 1
    // Space Complexity: O(k)
    // How it works: Count occurrences for each value in the range [min, max], then rewrite the array in order.
    // Details: Offsets counts by `min_val` so negative values are supported.
    // Edge cases: For size < 2, returns without allocating the count array.
    if (v.size() < 2) {
        return;
    }

    auto minmax = std::minmax_element(v.begin(), v.end());
    int min_val = *minmax.first;
    int max_val = *minmax.second;

    size_t range = static_cast<size_t>(max_val - min_val + 1);
    std::vector<int> counts(range, 0);

    for (int x : v) {
        counts[static_cast<size_t>(x - min_val)]++;
    }

    size_t idx = 0;
    for (size_t i = 0; i < range; ++i) {
        for (int c = 0; c < counts[i]; ++c) {
            v[idx++] = static_cast<int>(i) + min_val;
        }
    }
}

static void run_case(const std::string& label, std::vector<int> v) {
    std::cout << label << " input:  ";
    print_vector(v);
    std::cout << "\n";

    counting_sort(v);

    std::cout << label << " output: ";
    print_vector(v);
    std::cout << "\n\n";
}

int main() {
    run_case("case1", {4, 2, 2, 8, 3, 3, 1});
    run_case("empty", {});
    run_case("single", {0});
    run_case("sorted", {1, 2, 3, 4});
    run_case("dups", {5, 1, 5, 2, 1});
    run_case("negatives", {-3, 0, 2, -5, 4, -1});
    return 0;
}
