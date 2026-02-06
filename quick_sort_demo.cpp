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

static size_t partition(std::vector<int>& v, size_t low, size_t high) {
    // Helper: Lomuto partitioning with the last element as the pivot; returns the pivot index.
    int pivot = v[high];
    size_t i = low;
    for (size_t j = low; j < high; ++j) {
        if (v[j] < pivot) {
            std::swap(v[i], v[j]);
            ++i;
        }
    }
    std::swap(v[i], v[high]);
    return i;
}

static void quick_sort_impl(std::vector<int>& v, size_t low, size_t high) {
    // Helper: Recursively apply quick sort to the subranges around the pivot.
    if (low >= high) {
        return;
    }
    size_t p = partition(v, low, high);
    if (p > 0) {
        quick_sort_impl(v, low, p - 1);
    }
    quick_sort_impl(v, p + 1, high);
}

static void quick_sort(std::vector<int>& v) {
    // Time Complexity: O(n log n) average, O(n^2) worst
    // Space Complexity: O(log n) (recursion stack)
    // How it works: Partition around a pivot so smaller values go left and larger go right, then recurse.
    // Details: Uses the last element as the pivot; recursion skips empty ranges to avoid underflow.
    // Edge cases: Empty input returns immediately.
    if (v.empty()) {
        return;
    }
    quick_sort_impl(v, 0, v.size() - 1);
}

static void run_case(const std::string& label, std::vector<int> v) {
    std::cout << label << " input:  ";
    print_vector(v);
    std::cout << "\n";

    quick_sort(v);

    std::cout << label << " output: ";
    print_vector(v);
    std::cout << "\n\n";
}

int main() {
    run_case("case1", {10, 7, 8, 9, 1, 5});
    run_case("empty", {});
    run_case("single", {3});
    run_case("sorted", {1, 2, 3, 4});
    run_case("dups", {4, 2, 2, 3, 1});
    run_case("negatives", {-3, 0, 2, -5, 4});
    return 0;
}
