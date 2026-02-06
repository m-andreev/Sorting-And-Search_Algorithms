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

static void counting_sort_by_digit(std::vector<int>& v, int exp) {
    // Helper: Stable counting sort on a single decimal digit defined by `exp`.
    std::vector<int> output(v.size());
    int count[10] = {0};

    for (int x : v) {
        int digit = (x / exp) % 10;
        count[digit]++;
    }

    for (int i = 1; i < 10; ++i) {
        count[i] += count[i - 1];
    }

    for (size_t i = v.size(); i-- > 0;) {
        int digit = (v[i] / exp) % 10;
        output[--count[digit]] = v[i];
    }

    v = std::move(output);
}

static void radix_sort_non_negative(std::vector<int>& v) {
    // Helper: Sort non-negative integers by processing digits from least to most significant.
    if (v.size() < 2) {
        return;
    }
    int max_val = *std::max_element(v.begin(), v.end());
    for (int exp = 1; max_val / exp > 0; exp *= 10) {
        counting_sort_by_digit(v, exp);
    }
}

static void radix_sort(std::vector<int>& v) {
    // Time Complexity: O(d * (n + b)), b = 10
    // Space Complexity: O(n + b)
    // How it works: LSD radix sort using base 10, applying a stable digit sort for each exponent.
    // Details: Splits negatives and positives; sorts absolute values separately and merges with negatives reversed.
    // Edge cases: Handles empty or single-element vectors and mixed sign inputs.
    if (v.size() < 2) {
        return;
    }

    std::vector<int> negatives;
    std::vector<int> positives;
    negatives.reserve(v.size());
    positives.reserve(v.size());

    for (int x : v) {
        if (x < 0) {
            negatives.push_back(-x);
        } else {
            positives.push_back(x);
        }
    }

    radix_sort_non_negative(positives);
    radix_sort_non_negative(negatives);

    v.clear();
    for (size_t i = negatives.size(); i-- > 0;) {
        v.push_back(-negatives[i]);
    }
    for (int x : positives) {
        v.push_back(x);
    }
}

static void run_case(const std::string& label, std::vector<int> v) {
    std::cout << label << " input:  ";
    print_vector(v);
    std::cout << "\n";

    radix_sort(v);

    std::cout << label << " output: ";
    print_vector(v);
    std::cout << "\n\n";
}

int main() {
    run_case("case1", {170, 45, 75, 90, 802, 24, 2, 66});
    run_case("empty", {});
    run_case("single", {7});
    run_case("sorted", {1, 2, 3, 4});
    run_case("dups", {5, 1, 5, 2, 1});
    run_case("negatives", {-10, 3, -1, 0, 25, -7});
    return 0;
}
