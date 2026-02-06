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

static void bubble_sort(std::vector<int>& v) {
    // Time Complexity: O(n^2) average/worst, O(n) best (already sorted input)
    // Space Complexity: O(1)
    // How it works: Repeatedly compare adjacent elements and swap them if they are out of order.
    // Details: Each pass moves the largest remaining element to the end; `swapped` lets us stop early.
    // Edge cases: Vectors with fewer than two elements return immediately.
    if (v.size() < 2) {
        return;
    }

    for (size_t i = 0; i + 1 < v.size(); ++i) {
        bool swapped = false;
        for (size_t j = 0; j + 1 < v.size() - i; ++j) {
            if (v[j] > v[j + 1]) {
                std::swap(v[j], v[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

static void run_case(const std::string& label, std::vector<int> v) {
    std::cout << label << " input:  ";
    print_vector(v);
    std::cout << "\n";

    bubble_sort(v);

    std::cout << label << " output: ";
    print_vector(v);
    std::cout << "\n\n";
}

int main() {
    run_case("case1", {5, 1, 4, 2, 8});
    run_case("empty", {});
    run_case("single", {42});
    run_case("sorted", {1, 2, 3, 4});
    run_case("dups", {3, 1, 2, 3, 1});
    run_case("negatives", {-2, 5, -1, 0, 3});
    return 0;
}
