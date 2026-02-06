// Structure type: algorithm (searching)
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

static int binary_search_range(const std::vector<int>& v, int target, size_t left, size_t right) {
    // Helper: Standard binary search on the inclusive range [left, right] in a sorted vector.
    int l = static_cast<int>(left);
    int r = static_cast<int>(right);

    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (v[static_cast<size_t>(mid)] == target) {
            return mid;
        }
        if (v[static_cast<size_t>(mid)] < target) {
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    return -1;
}

static int exponential_search(const std::vector<int>& v, int target) {
    // Time Complexity: O(log n)
    // Space Complexity: O(1)
    // How it works: Find a search range by doubling the bound until it exceeds the target, then binary-search it.
    // Details: Requires ascending order and checks the first element early.
    // Edge cases: Empty input returns -1; the search range is clamped to the vector bounds.
    if (v.empty()) {
        return -1;
    }
    if (v[0] == target) {
        return 0;
    }

    size_t bound = 1;
    while (bound < v.size() && v[bound] < target) {
        bound *= 2;
    }

    size_t left = bound / 2;
    size_t right = std::min(bound, v.size() - 1);
    return binary_search_range(v, target, left, right);
}

static void run_case(const std::string& label, const std::vector<int>& v, int target) {
    std::cout << label << " data:   ";
    print_vector(v);
    std::cout << " target=" << target << "\n";

    int idx = exponential_search(v, target);
    if (idx >= 0) {
        std::cout << "result: found at index " << idx << ", value=" << v[static_cast<size_t>(idx)] << "\n\n";
    } else {
        std::cout << "result: not found\n\n";
    }
}

int main() {
    run_case("case1", {2, 3, 4, 10, 40, 55, 70, 88}, 10);
    run_case("not_found", {2, 3, 4, 10, 40, 55, 70, 88}, 5);
    run_case("first", {2, 3, 4, 10, 40}, 2);
    run_case("empty", {}, 1);
    return 0;
}
