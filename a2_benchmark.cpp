#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <chrono>
#include <string>

class ArrayGenerator {
public:
    ArrayGenerator(int maxSize, int maxValue, int swapCount, unsigned int seed = 12345) : maxSize(maxSize), maxValue(maxValue), swapCount(swapCount) {
        std::mt19937 rng(seed);
        std::uniform_int_distribution<int> dist(0, maxValue);
        randomBase.resize(maxSize);
        for (int i = 0; i < maxSize; i++) randomBase[i] = dist(rng);
        std::vector<int> sorted = randomBase;
        std::sort(sorted.begin(), sorted.end());
        reversedBase = sorted;
        std::reverse(reversedBase.begin(), reversedBase.end());
        nearlyBase = sorted;
        std::uniform_int_distribution<int> posDist(0, maxSize - 1);
        for (int k = 0; k < swapCount; k++) {
            int i = posDist(rng);
            int j = posDist(rng);
            if (i != j) std::swap(nearlyBase[i], nearlyBase[j]);
        }
    }

    std::vector<int> getRandom(int n) const {
        return std::vector<int>(randomBase.begin(), randomBase.begin() + n);
    }

    std::vector<int> getReversed(int n) const {
        return std::vector<int>(reversedBase.begin(), reversedBase.begin() + n);
    }

    std::vector<int> getNearlySorted(int n) const {
        return std::vector<int>(nearlyBase.begin(), nearlyBase.begin() + n);
    }

private:
    int maxSize;
    int maxValue;
    int swapCount;
    std::vector<int> randomBase;
    std::vector<int> reversedBase;
    std::vector<int> nearlyBase;
};

class SortTester {
public:
    SortTester(int repeats) : repeats(repeats) {}

    long long measureMerge(const std::vector<int> &src) {
        long long total = 0;
        for (int i = 0; i < repeats; i++) {
            std::vector<int> a = src;
            std::vector<int> tmp(a.size());
            auto start = std::chrono::high_resolution_clock::now();
            if (!a.empty()) mergeSort(a, tmp, 0, (int)a.size() - 1);
            auto elapsed = std::chrono::high_resolution_clock::now() - start;
            long long usec = std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
            total += usec;
        }
        return total / repeats;
    }

    long long measureHybrid(const std::vector<int> &src, int limit) {
        long long total = 0;
        for (int i = 0; i < repeats; i++) {
            std::vector<int> a = src;
            std::vector<int> tmp(a.size());
            auto start = std::chrono::high_resolution_clock::now();
            if (!a.empty()) mergeSortHybrid(a, tmp, 0, (int)a.size() - 1, limit);
            auto elapsed = std::chrono::high_resolution_clock::now() - start;
            long long usec = std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
            total += usec;
        }
        return total / repeats;
    }

private:
    int repeats;

    static void insertionSort(std::vector<int> &a, int l, int r) {
        for (int i = l + 1; i <= r; i++) {
            int x = a[i];
            int j = i - 1;
            while (j >= l && a[j] > x) {
                a[j + 1] = a[j];
                j--;
            }
            a[j + 1] = x;
        }
    }

    static void mergeArrays(std::vector<int> &a, std::vector<int> &tmp, int l, int m, int r) {
        int i = l;
        int j = m + 1;
        int k = l;
        while (i <= m && j <= r) {
            if (a[i] <= a[j]) tmp[k++] = a[i++];
            else tmp[k++] = a[j++];
        }
        while (i <= m) tmp[k++] = a[i++];
        while (j <= r) tmp[k++] = a[j++];
        for (int t = l; t <= r; t++) a[t] = tmp[t];
    }

    static void mergeSort(std::vector<int> &a, std::vector<int> &tmp, int l, int r) {
        if (l >= r) return;
        int m = l + (r - l) / 2;
        mergeSort(a, tmp, l, m);
        mergeSort(a, tmp, m + 1, r);
        mergeArrays(a, tmp, l, m, r);
    }

    static void mergeSortHybrid(std::vector<int> &a, std::vector<int> &tmp, int l, int r, int limit) {
        int len = r - l + 1;
        if (len <= limit) {
            if (l < r) insertionSort(a, l, r);
            return;
        }
        int m = l + (r - l) / 2;
        mergeSortHybrid(a, tmp, l, m, limit);
        mergeSortHybrid(a, tmp, m + 1, r, limit);
        mergeArrays(a, tmp, l, m, r);
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    const int maxSize = 100000;
    const int minSize = 500;
    const int step = 100;
    const int maxValue = 6000;
    const int swapCount = 1000;
    const int repeats = 5;
    ArrayGenerator gen(maxSize, maxValue, swapCount);
    SortTester tester(repeats);
    std::vector<int> limits = {5, 10, 15, 20, 30, 50};
    std::cout << "тип,размер,алгоритм,лимит,время_мкс\n";
    for (int n = minSize; n <= maxSize; n += step) {
        std::vector<int> arrRandom = gen.getRandom(n);
        std::vector<int> arrReversed = gen.getReversed(n);
        std::vector<int> arrNearly = gen.getNearlySorted(n);
        long long tMergeRandom = tester.measureMerge(arrRandom);
        std::cout << "случайный," << n << ",merge,0," << tMergeRandom << "\n";
        long long tMergeReversed = tester.measureMerge(arrReversed);
        std::cout << "обратный," << n << ",merge,0," << tMergeReversed << "\n";
        long long tMergeNearly = tester.measureMerge(arrNearly);
        std::cout << "почти," << n << ",merge,0," << tMergeNearly << "\n";
        for (int limit : limits) {
            long long tHybridRandom = tester.measureHybrid(arrRandom, limit);
            std::cout << "случайный," << n << ",hybrid," << limit << "," << tHybridRandom << "\n";
            long long tHybridReversed = tester.measureHybrid(arrReversed, limit);
            std::cout << "обратный," << n << ",hybrid," << limit << "," << tHybridReversed << "\n";
            long long tHybridNearly = tester.measureHybrid(arrNearly, limit);
            std::cout << "почти," << n << ",hybrid," << limit << "," << tHybridNearly << "\n";
        }
    }
    return 0;
}
