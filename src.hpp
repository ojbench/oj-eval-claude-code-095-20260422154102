#ifndef SRC_HPP
#define SRC_HPP

#include <iostream>
#include <vector>
#include <algorithm>

class Permutation;
class Cycle;
class Transposition;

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
            delete[] mapping;
            n = other.n;
            mapping = new int[n];
            for (int i = 0; i < n; ++i) mapping[i] = other.mapping[i];
        }
        return *this;
    }

    Permutation operator*(const Permutation& other) const {
        // Assuming this is applied FIRST then other?
        // Wait, the README says: "注意到两个置换的叠加的作用效果也是一次置换，所以置换是可以作乘法的。"
        // Usually (f * g)(i) = f(g(i)) or g(f(i)).
        // "本质上就是将下标为 i 的元素替换为原来数组中下标为 a(i) 的元素。"
        // If we have array X, apply A: X'[i] = X[A[i]]
        // Then apply B to X': X''[i] = X'[B[i]] = X[A[B[i]]]
        // So (A * B)[i] = A[B[i]]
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

    Permutation toPermutation(int n) const {
        Permutation res(n);
        if (k > 0) {
            for (int j = 0; j < k; ++j) {
                res.mapping[elements[j]] = elements[(j + 1) % k];
            }
        }
        return res;
    }

    void apply(int* arr, int n) const {
        if (k <= 1) return;
        int first_val = arr[elements[0]];
        for (int j = 0; j < k - 1; ++j) {
            arr[elements[j]] = arr[elements[j+1]];
        }
        arr[elements[k-1]] = first_val;
        // Wait, the README says: "若 \exists j, b_j = i 则 a(i) = b_{(j+1) \mod k}，若 \forall j, b_j \neq i 则 a(i) = i"
        // This means index i is replaced by index b_{(j+1) \mod k}.
        // So arr_new[i] = arr_old[a(i)].
        // If i = b_j, then arr_new[b_j] = arr_old[b_{(j+1) \mod k}].
        // This is exactly what I wrote above.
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
