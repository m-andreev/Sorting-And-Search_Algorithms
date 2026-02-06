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

static int binary_search_iter(const std::vector<int>& v, int target) {
    // Time Complexity: O(log n)
    // Space Complexity: O(1)
    // How it works: Repeatedly halve the search interval in a sorted array to locate the target.
    // Details: Requires ascending order and uses a half-open range [left, right) for clean bounds.
    // Edge cases: Returns -1 when the vector is empty or the target is not present.
    size_t left = 0;
    size_t right = v.size();

    while (left < right) {
        size_t mid = left + (right - left) / 2;
        if (v[mid] == target) {
            return static_cast<int>(mid);
        }
        if (v[mid] < target) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return -1;
}

static void run_case(const std::string& label, const std::vector<int>& v, int target) {
    std::cout << label << " data:   ";
    print_vector(v);
    std::cout << " target=" << target << "\n";

    int idx = binary_search_iter(v, target);
    if (idx >= 0) {
        std::cout << "result: found at index " << idx << ", value=" << v[static_cast<size_t>(idx)] << "\n\n";
    } else {
        std::cout << "result: not found\n\n";
    }
}

int main() {
    run_case("case1", {1, 3, 5, 7, 9, 11}, 7);
    run_case("not_found", {1, 3, 5, 7, 9, 11}, 4);
    run_case("first", {1, 3, 5, 7, 9, 11}, 1);
    run_case("empty", {}, 1);
    return 0;
}
