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

static void merge_ranges(std::vector<int>& v, std::vector<int>& temp,
                         size_t left, size_t mid, size_t right) {
    // Helper: Merge two sorted ranges [left, mid) and [mid, right) into `temp`, then copy back.
    size_t i = left;
    size_t j = mid;
    size_t k = left;

    while (i < mid && j < right) {
        if (v[i] <= v[j]) {
            temp[k++] = v[i++];
        } else {
            temp[k++] = v[j++];
        }
    }
    while (i < mid) {
        temp[k++] = v[i++];
    }
    while (j < right) {
        temp[k++] = v[j++];
    }
    for (size_t t = left; t < right; ++t) {
        v[t] = temp[t];
    }
}

static void merge_sort_impl(std::vector<int>& v, std::vector<int>& temp,
                            size_t left, size_t right) {
    // Helper: Recursively sort the range [left, right) using merge sort.
    if (right - left < 2) {
        return;
    }
    size_t mid = left + (right - left) / 2;
    merge_sort_impl(v, temp, left, mid);
    merge_sort_impl(v, temp, mid, right);
    merge_ranges(v, temp, left, mid, right);
}

static void merge_sort(std::vector<int>& v) {
    // Time Complexity: O(n log n)
    // Space Complexity: O(n)
    // How it works: Recursively divide the array into halves, sort each half, then merge them.
    // Details: Uses a temporary buffer to perform linear-time merges.
    // Edge cases: Returns immediately for ranges smaller than two elements.
    if (v.size() < 2) {
        return;
    }
    std::vector<int> temp(v.size());
    merge_sort_impl(v, temp, 0, v.size());
}

static void run_case(const std::string& label, std::vector<int> v) {
    std::cout << label << " input:  ";
    print_vector(v);
    std::cout << "\n";

    merge_sort(v);

    std::cout << label << " output: ";
    print_vector(v);
    std::cout << "\n\n";
}

int main() {
    run_case("case1", {38, 27, 43, 3, 9, 82, 10});
    run_case("empty", {});
    run_case("single", {5});
    run_case("sorted", {1, 2, 3, 4});
    run_case("dups", {5, 1, 5, 2, 1});
    run_case("negatives", {-4, 2, -1, 0, 3});
    return 0;
}
