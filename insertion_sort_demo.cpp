// Structure type: algorithm (sorting)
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

static void insertion_sort(std::vector<int>& v) {
    // Time Complexity: O(n^2) worst, O(n) best (already sorted input)
    // Space Complexity: O(1)
    // How it works: Build a sorted prefix by inserting each new element into its correct spot.
    // Details: Elements larger than `key` are shifted right to make space, preserving stability.
    // Edge cases: Already-sorted input performs no inner shifts.
    for (size_t i = 1; i < v.size(); ++i) {
        int key = v[i];
        size_t j = i;
        while (j > 0 && v[j - 1] > key) {
            v[j] = v[j - 1];
            --j;
        }
        v[j] = key;
    }
}

static void run_case(const std::string& label, std::vector<int> v) {
    std::cout << label << " input:  ";
    print_vector(v);
    std::cout << "\n";

    insertion_sort(v);

    std::cout << label << " output: ";
    print_vector(v);
    std::cout << "\n\n";
}

int main() {
    run_case("case1", {12, 11, 13, 5, 6});
    run_case("empty", {});
    run_case("single", {9});
    run_case("sorted", {1, 2, 3, 4});
    run_case("dups", {4, 2, 2, 3, 1});
    run_case("negatives", {-2, 4, -1, 0, 3});
    return 0;
}
