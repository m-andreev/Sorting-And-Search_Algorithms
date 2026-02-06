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

static void heapify(std::vector<int>& v, size_t n, size_t i) {
    // Helper: Ensure the subtree rooted at `i` is a max-heap within the first `n` elements.
    size_t largest = i;
    size_t left = 2 * i + 1;
    size_t right = 2 * i + 2;

    if (left < n && v[left] > v[largest]) {
        largest = left;
    }
    if (right < n && v[right] > v[largest]) {
        largest = right;
    }

    if (largest != i) {
        std::swap(v[i], v[largest]);
        heapify(v, n, largest);
    }
}

static void heap_sort(std::vector<int>& v) {
    // Time Complexity: O(n log n)
    // Space Complexity: O(1)
    // How it works: Build a max-heap, then repeatedly swap the root with the last element and heapify.
    // Details: The heap is built bottom-up in O(n) using `heapify` on internal nodes.
    // Edge cases: Vectors with fewer than two elements return immediately.
    size_t n = v.size();
    if (n < 2) {
        return;
    }

    for (size_t i = n / 2; i-- > 0;) {
        heapify(v, n, i);
    }

    for (size_t i = n; i-- > 1;) {
        std::swap(v[0], v[i]);
        heapify(v, i, 0);
    }
}

static void run_case(const std::string& label, std::vector<int> v) {
    std::cout << label << " input:  ";
    print_vector(v);
    std::cout << "\n";

    heap_sort(v);

    std::cout << label << " output: ";
    print_vector(v);
    std::cout << "\n\n";
}

int main() {
    run_case("case1", {12, 11, 13, 5, 6, 7});
    run_case("empty", {});
    run_case("single", {1});
    run_case("sorted", {1, 2, 3, 4});
    run_case("dups", {3, 1, 2, 3, 1});
    run_case("negatives", {-2, 5, -1, 0, 3});
    return 0;
}
