#ifndef LR3_ADVANCED_TASKS_H
#define LR3_ADVANCED_TASKS_H

#include <functional>
#include <memory>
#include <vector>
#include <algorithm>

#include "Exceptions.h"
#include "MutableArraySequence.h"
#include "Sequence.h"
#include "Stack.h"

namespace AlgorithmTasks {

template <class T, class TLess>
int CountInversionsQuadratic(const Sequence<T>& sequence, TLess less) {
    int result = 0;
    for (int i = 0; i < sequence.GetLength(); ++i) {
        for (int j = i + 1; j < sequence.GetLength(); ++j) {
            if (less(sequence.Get(j), sequence.Get(i))) {
                ++result;
            }
        }
    }
    return result;
}

template <class T>
int CountInversionsQuadratic(const Sequence<T>& sequence) {
    return CountInversionsQuadratic(sequence, std::less<T>());
}

template <class T, class TLess>
int CountInversionsMapReduce(const Sequence<T>& sequence, TLess less) {
    MutableArraySequence<int> indexes;
    for (int i = 0; i < sequence.GetLength(); ++i) {
        indexes.Append(i);
    }

    std::unique_ptr<Sequence<int>> perIndex(indexes.template Map<int>([&](const int& i) {
        int local = 0;
        for (int j = i + 1; j < sequence.GetLength(); ++j) {
            if (less(sequence.Get(j), sequence.Get(i))) {
                ++local;
            }
        }
        return local;
    }));

    return perIndex->template Reduce<int>([](int acc, const int& value) { return acc + value; }, 0);
}

template <class T>
int CountInversionsMapReduce(const Sequence<T>& sequence) {
    return CountInversionsMapReduce(sequence, std::less<T>());
}

template <class T, class TLess>
int CountInversionsWithSortedHelper(const Sequence<T>& sequence, TLess less) {
    std::vector<T> sortedPrefix;
    int result = 0;
    for (int i = 0; i < sequence.GetLength(); ++i) {
        const T value = sequence.Get(i);
        auto greaterIt = std::upper_bound(sortedPrefix.begin(), sortedPrefix.end(), value, less);
        result += static_cast<int>(sortedPrefix.end() - greaterIt);
        sortedPrefix.insert(greaterIt, value);
    }
    return result;
}

template <class T>
int CountInversionsWithSortedHelper(const Sequence<T>& sequence) {
    return CountInversionsWithSortedHelper(sequence, std::less<T>());
}

inline long long Factorial(int n) {
    if (n < 0) {
        throw InvalidArgumentException("factorial is defined for non-negative values");
    }
    long long current = 1;
    for (int i = 2; i <= n; ++i) {
        current *= i;
    }
    return current;
}

inline long long Fibonacci(int n) {
    if (n < 0) {
        throw InvalidArgumentException("fibonacci index is non-negative");
    }
    if (n == 0) {
        return 0;
    }
    long long previous = 0;
    long long current = 1;
    for (int i = 2; i <= n; ++i) {
        long long next = previous + current;
        previous = current;
        current = next;
    }
    return current;
}

inline MutableArraySequence<long long> LinearRecurrence(const Sequence<long long>& coefficients,
                                                        const Sequence<long long>& initial,
                                                        int count) {
    if (count < 0) {
        throw InvalidArgumentException("recurrence length cannot be negative");
    }
    if (coefficients.GetLength() == 0 || initial.GetLength() != coefficients.GetLength()) {
        throw InvalidArgumentException("coefficients and initial values must have equal positive lengths");
    }

    MutableArraySequence<long long> result;
    const int order = coefficients.GetLength();
    for (int i = 0; i < count && i < order; ++i) {
        result.Append(initial.Get(i));
    }
    for (int i = order; i < count; ++i) {
        long long next = 0;
        for (int j = 0; j < order; ++j) {
            next += coefficients.Get(j) * result.Get(i - 1 - j);
        }
        result.Append(next);
    }
    return result;
}

inline MutableArraySequence<int> Range(int low, int high) {
    if (low > high) {
        throw InvalidArgumentException("range low bound cannot be greater than high bound");
    }
    MutableArraySequence<int> result;
    for (int value = low; value <= high; ++value) {
        result.Append(value);
    }
    return result;
}

inline bool IsPrime(int value) {
    if (value < 2) {
        return false;
    }
    for (int divisor = 2; divisor * divisor <= value; ++divisor) {
        if (value % divisor == 0) {
            return false;
        }
    }
    return true;
}

inline MutableArraySequence<int> PrimeNumbersInRange(int low, int high) {
    MutableArraySequence<int> values = Range(low, high);
    std::unique_ptr<Sequence<int>> filtered(values.Where([](const int& value) { return IsPrime(value); }));
    return MutableArraySequence<int>(*filtered);
}

inline MutableArraySequence<int> Factorize(int value) {
    if (value <= 0) {
        throw InvalidArgumentException("factorization is defined for positive integers");
    }
    MutableArraySequence<int> result;
    for (int divisor = 1; divisor <= value; ++divisor) {
        if (value % divisor == 0) {
            result.Append(divisor);
        }
    }
    return result;
}

inline MutableArraySequence<int> PrimeFactorize(int value) {
    if (value <= 1) {
        throw InvalidArgumentException("prime factorization is defined for integers greater than one");
    }
    MutableArraySequence<int> result;
    int current = value;
    for (int divisor = 2; divisor * divisor <= current; ++divisor) {
        while (current % divisor == 0) {
            result.Append(divisor);
            current /= divisor;
        }
    }
    if (current > 1) {
        result.Append(current);
    }
    return result;
}

inline MutableArraySequence<int> SieveOfEratosthenes(int high) {
    if (high < 2) {
        return MutableArraySequence<int>();
    }
    std::vector<bool> prime(static_cast<size_t>(high + 1), true);
    prime[0] = false;
    prime[1] = false;
    for (int p = 2; p * p <= high; ++p) {
        if (prime[p]) {
            for (int multiple = p * p; multiple <= high; multiple += p) {
                prime[multiple] = false;
            }
        }
    }
    MutableArraySequence<int> result;
    for (int value = 2; value <= high; ++value) {
        if (prime[value]) {
            result.Append(value);
        }
    }
    return result;
}

template <class T>
MutableArraySequence<MutableArraySequence<T>> PowerSet(const Sequence<T>& sequence) {
    const int n = sequence.GetLength();
    if (n >= static_cast<int>(sizeof(unsigned long long) * 8)) {
        throw InvalidArgumentException("sequence is too long for bit-mask powerset generation");
    }
    MutableArraySequence<MutableArraySequence<T>> result;
    const unsigned long long total = 1ULL << n;
    for (unsigned long long mask = 0; mask < total; ++mask) {
        MutableArraySequence<T> subset;
        for (int index = 0; index < n; ++index) {
            if ((mask & (1ULL << index)) != 0) {
                subset.Append(sequence.Get(index));
            }
        }
        result.Append(subset);
    }
    return result;
}

template <class T>
MutableArraySequence<MutableArraySequence<T>> AllContiguousSubsequences(const Sequence<T>& sequence) {
    MutableArraySequence<MutableArraySequence<T>> result;
    result.Append(MutableArraySequence<T>());
    for (int start = 0; start < sequence.GetLength(); ++start) {
        MutableArraySequence<T> current;
        for (int end = start; end < sequence.GetLength(); ++end) {
            current.Append(sequence.Get(end));
            result.Append(current);
        }
    }
    return result;
}

struct HanoiMove {
    int disk;
    int from;
    int to;

    bool operator==(const HanoiMove& other) const {
        return disk == other.disk && from == other.from && to == other.to;
    }
};

inline void SolveHanoiRecursive(int disks, int from, int to, int auxiliary, MutableArraySequence<HanoiMove>& moves) {
    if (disks == 0) {
        return;
    }
    SolveHanoiRecursive(disks - 1, from, auxiliary, to, moves);
    moves.Append(HanoiMove{disks, from, to});
    SolveHanoiRecursive(disks - 1, auxiliary, to, from, moves);
}

inline MutableArraySequence<HanoiMove> SolveHanoi(int disks, int from = 1, int to = 3, int auxiliary = 2) {
    if (disks < 0) {
        throw InvalidArgumentException("number of disks cannot be negative");
    }
    if (from == to || from == auxiliary || to == auxiliary) {
        throw InvalidArgumentException("hanoi rods must be different");
    }
    MutableArraySequence<HanoiMove> moves;
    SolveHanoiRecursive(disks, from, to, auxiliary, moves);
    return moves;
}

}

#endif
