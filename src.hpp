#ifndef SRC_HPP
#define SRC_HPP

#include <iostream>
#include <algorithm>
#include <utility>

class Permutation {
public:
    int n;
    int* mapping;

    Permutation(int _n) : n(_n) {
        mapping = new int[n];
        for (int i = 0; i < n; ++i) mapping[i] = i;
    }

    Permutation(int _n, int* _mapping) : n(_n) {
        mapping = new int[n];
        for (int i = 0; i < n; ++i) mapping[i] = _mapping[i];
    }

    Permutation(const Permutation& other) : n(other.n) {
        mapping = new int[n];
        for (int i = 0; i < n; ++i) mapping[i] = other.mapping[i];
    }

    ~Permutation() {
        delete[] mapping;
    }

    Permutation& operator=(const Permutation& other) {
        if (this != &other) {
            int* new_mapping = new int[other.n];
            for (int i = 0; i < other.n; ++i) new_mapping[i] = other.mapping[i];
            delete[] mapping;
            n = other.n;
            mapping = new_mapping;
        }
        return *this;
    }

    Permutation operator*(const Permutation& other) const {
        Permutation res(n);
        for (int i = 0; i < n; ++i) {
            res.mapping[i] = mapping[other.mapping[i]];
        }
        return res;
    }

    Permutation inverse() const {
        Permutation res(n);
        for (int i = 0; i < n; ++i) {
            // mapping[j] = i <=> res[i] = j
            res.mapping[mapping[i]] = i;
        }
        return res;
    }

    void apply(int* arr) const {
        int* temp = new int[n];
        for (int i = 0; i < n; ++i) {
            temp[i] = arr[mapping[i]];
        }
        for (int i = 0; i < n; ++i) {
            arr[i] = temp[i];
        }
        delete[] temp;
    }

    void print() const {
        std::cout << "[";
        for (int i = 0; i < n; ++i) {
            std::cout << mapping[i] << (i == n - 1 ? "" : " ");
        }
        std::cout << "]" << std::endl;
    }
};

class Cycle {
public:
    int k;
    int* elements;

    Cycle(int _k, int* _elements) : k(_k) {
        elements = new int[k];
        for (int i = 0; i < k; ++i) elements[i] = _elements[i];
    }

    Cycle(const Cycle& other) : k(other.k) {
        elements = new int[k];
        for (int i = 0; i < k; ++i) elements[i] = other.elements[i];
    }

    ~Cycle() {
        delete[] elements;
    }

    Cycle& operator=(const Cycle& other) {
        if (this != &other) {
            int* new_elements = new int[other.k];
            for (int i = 0; i < other.k; ++i) new_elements[i] = other.elements[i];
            delete[] elements;
            k = other.k;
            elements = new_elements;
        }
        return *this;
    }

    Permutation toPermutation(int n) const {
        Permutation res(n);
        for (int j = 0; j < k; ++j) {
            res.mapping[elements[j]] = elements[(j + 1) % k];
        }
        return res;
    }

    void apply(int* arr, int n) const {
        if (k <= 1) return;
        int* temp_vals = new int[k];
        for (int i = 0; i < k; ++i) temp_vals[i] = arr[elements[i]];
        for (int i = 0; i < k; ++i) {
            arr[elements[i]] = temp_vals[(i + 1) % k];
        }
        delete[] temp_vals;
    }

    void print() const {
        std::cout << "{";
        for (int i = 0; i < k; ++i) {
            std::cout << elements[i] << (i == k - 1 ? "" : " ");
        }
        std::cout << "}" << std::endl;
    }
};

class Transposition {
public:
    int a, b;

    Transposition(int _a, int _b) : a(_a), b(_b) {}

    Permutation toPermutation(int n) const {
        Permutation res(n);
        std::swap(res.mapping[a], res.mapping[b]);
        return res;
    }

    void apply(int* arr) const {
        std::swap(arr[a], arr[b]);
    }

    void print() const {
        std::cout << "{" << a << " " << b << "}" << std::endl;
    }
};

#endif
