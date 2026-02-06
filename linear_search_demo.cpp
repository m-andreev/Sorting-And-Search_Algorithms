// Structure type: algorithm (searching)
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

static int linear_search(const std::vector<int>& v, int target) {
    // Time Complexity: O(n)
    // Space Complexity: O(1)
    // How it works: Scan each element from left to right until the target is found.
    // Details: Returns the first matching index, so it works with duplicates and unsorted data.
    // Edge cases: Returns -1 for empty vectors or when the target is absent.
    for (size_t i = 0; i < v.size(); ++i) {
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

    int idx = linear_search(v, target);
    if (idx >= 0) {
        std::cout << "result: found at index " << idx << ", value=" << v[static_cast<size_t>(idx)] << "\n\n";
    } else {
        std::cout << "result: not found\n\n";
    }
}

int main() {
    run_case("case1", {5, 3, 7, 1, 9}, 7);
    run_case("not_found", {5, 3, 7, 1, 9}, 4);
    run_case("dups", {2, 4, 2, 4}, 4);
    run_case("empty", {}, 1);
    return 0;
}
