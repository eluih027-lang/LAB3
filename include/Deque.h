#ifndef LR3_DEQUE_H
#define LR3_DEQUE_H

#include <algorithm>
#include <functional>
#include <utility>
#include <vector>

#include "SequenceContainerBase.h"


template <class T>
class Deque : public SequenceContainerBase<T> {
public:
    explicit Deque(SequenceFlavor flavor = SequenceFlavor::List)
        : SequenceContainerBase<T>(flavor) {}

    Deque(const T* items, int count, SequenceFlavor flavor = SequenceFlavor::List)
        : SequenceContainerBase<T>(items, count, flavor) {}

    Deque(Sequence<T>* sequence, SequenceFlavor flavor)
        : SequenceContainerBase<T>(sequence, flavor) {}

    Deque(const Deque<T>& other) = default;
    Deque(Deque<T>&& other) noexcept = default;
    Deque<T>& operator=(const Deque<T>& other) = default;
    Deque<T>& operator=(Deque<T>&& other) noexcept = default;
    ~Deque() = default;

    void PushFront(const T& value) {
        this->ResetData(this->data_->Prepend(value));
    }

    void PushBack(const T& value) {
        this->ResetData(this->data_->Append(value));
    }

    T Front() const {
        if (this->Empty()) {
            throw EmptyContainerException("deque is empty");
        }
        return this->data_->GetFirst();
    }

    T Back() const {
        if (this->Empty()) {
            throw EmptyContainerException("deque is empty");
        }
        return this->data_->GetLast();
    }

    T PopFront() {
        if (this->Empty()) {
            throw EmptyContainerException("deque is empty");
        }
        T value = this->data_->GetFirst();
        this->ResetData(this->RemoveFirstToSequence());
        return value;
    }

    T PopBack() {
        if (this->Empty()) {
            throw EmptyContainerException("deque is empty");
        }
        T value = this->data_->GetLast();
        this->ResetData(this->RemoveLastToSequence());
        return value;
    }

    void Clear() {
        this->ClearData();
    }

    template <class TResult>
    Deque<TResult>* Map(const std::function<TResult(const T&)>& mapper,
                        SequenceFlavor resultFlavor = SequenceFlavor::List) const {
        return new Deque<TResult>(this->template MapToSequence<TResult>(mapper, resultFlavor), resultFlavor);
    }

    Deque<T>* Where(const std::function<bool(const T&)>& predicate) const {
        return new Deque<T>(this->WhereToSequence(predicate), this->flavor_);
    }

    Deque<T>* Concat(const Deque<T>& other) const {
        return new Deque<T>(this->ConcatToSequence(other), this->flavor_);
    }

    Deque<T>* SubDeque(int startIndex, int endIndex) const {
        return new Deque<T>(this->SubsequenceToSequence(startIndex, endIndex), this->flavor_);
    }

    int FindSubsequence(const Deque<T>& subsequence) const {
        return this->FindSubsequenceIn(subsequence);
    }

    Deque<T>* Sort(const std::function<bool(const T&, const T&)>& less) const {
        std::vector<T> values = ToVector();
        std::stable_sort(values.begin(), values.end(), less);
        return CreateFromVector(values, this->flavor_);
    }

    Deque<T>* MergeSorted(const Deque<T>& other,
                          const std::function<bool(const T&, const T&)>& less) const {
        std::vector<T> left = ToVector();
        std::vector<T> right = other.ToVector();
        std::vector<T> merged;
        merged.reserve(left.size() + right.size());

        auto leftIt = left.begin();
        auto rightIt = right.begin();
        while (leftIt != left.end() && rightIt != right.end()) {
            if (less(*rightIt, *leftIt)) {
                merged.push_back(*rightIt);
                ++rightIt;
            } else {
                merged.push_back(*leftIt);
                ++leftIt;
            }
        }
        merged.insert(merged.end(), leftIt, left.end());
        merged.insert(merged.end(), rightIt, right.end());
        return CreateFromVector(merged, this->flavor_);
    }

private:
    std::vector<T> ToVector() const {
        std::vector<T> values;
        values.reserve(this->Size());
        this->data_->ForEach([&](const T& value) {
            values.push_back(value);
        });
        return values;
    }

    static Deque<T>* CreateFromVector(const std::vector<T>& values, SequenceFlavor flavor) {
        std::unique_ptr<Sequence<T>> sequence(CreateMutableSequence<T>(flavor));
        for (const T& value : values) {
            sequence->Append(value);
        }
        return new Deque<T>(sequence.release(), flavor);
    }
};

#endif
