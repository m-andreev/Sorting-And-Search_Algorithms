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

static int interpolation_search(const std::vector<int>& v, int target) {
    // Time Complexity: O(log log n) average, O(n) worst
    // Space Complexity: O(1)
    // How it works: Estimate the target position based on its value relative to the low/high values, then narrow.
    // Details: Works best on uniformly distributed, sorted data; guards against division by zero and underflow.
    // Edge cases: Returns -1 for empty input or when the target falls outside current bounds.
    if (v.empty()) {
        return -1;
    }

    size_t low = 0;
    size_t high = v.size() - 1;

    while (low <= high && target >= v[low] && target <= v[high]) {
        if (v[high] == v[low]) {
            return (v[low] == target) ? static_cast<int>(low) : -1;
        }

        long long numerator = static_cast<long long>(target - v[low]) *
                              static_cast<long long>(high - low);
        size_t pos = low + static_cast<size_t>(numerator / (v[high] - v[low]));

        if (v[pos] == target) {
            return static_cast<int>(pos);
        }
        if (v[pos] < target) {
            low = pos + 1;
        } else {
            if (pos == 0) {
                break;
            }
            high = pos - 1;
        }
    }

    return -1;
}

static void run_case(const std::string& label, const std::vector<int>& v, int target) {
    std::cout << label << " data:   ";
    print_vector(v);
    std::cout << " target=" << target << "\n";

    int idx = interpolation_search(v, target);
    if (idx >= 0) {
        std::cout << "result: found at index " << idx << ", value=" << v[static_cast<size_t>(idx)] << "\n\n";
    } else {
        std::cout << "result: not found\n\n";
    }
}

int main() {
    run_case("case1", {10, 20, 30, 40, 50, 60, 70, 80, 90}, 70);
    run_case("not_found", {10, 20, 30, 40, 50, 60, 70, 80, 90}, 25);
    run_case("first", {10, 20, 30, 40, 50}, 10);
    run_case("empty", {}, 1);
    return 0;
}
