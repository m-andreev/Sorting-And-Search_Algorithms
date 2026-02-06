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

static void selection_sort(std::vector<int>& v) {
    // Time Complexity: O(n^2)
    // Space Complexity: O(1)
    // How it works: For each position, find the smallest element in the remaining unsorted range and place it there.
    // Details: Only one swap per outer iteration; we track the index of the current minimum.
    // Edge cases: Empty or single-element vectors are handled naturally by the loops.
    for (size_t i = 0; i + 1 < v.size(); ++i) {
        size_t min_idx = i;
        for (size_t j = i + 1; j < v.size(); ++j) {
            if (v[j] < v[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            std::swap(v[i], v[min_idx]);
        }
    }
}

static void run_case(const std::string& label, std::vector<int> v) {
    std::cout << label << " input:  ";
    print_vector(v);
    std::cout << "\n";

    selection_sort(v);

    std::cout << label << " output: ";
    print_vector(v);
    std::cout << "\n\n";
}

int main() {
    run_case("case1", {64, 25, 12, 22, 11});
    run_case("empty", {});
    run_case("single", {7});
    run_case("sorted", {1, 2, 3, 4});
    run_case("dups", {3, 1, 2, 3, 1});
    run_case("negatives", {-3, 0, 2, -5, 4});
    return 0;
}
