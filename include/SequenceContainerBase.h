#ifndef LR3_SEQUENCE_CONTAINER_BASE_H
#define LR3_SEQUENCE_CONTAINER_BASE_H

#include <functional>
#include <memory>
#include <utility>

#include "SequenceFlavor.h"


template <class T>
class SequenceContainerBase {
public:
    int Size() const {
        return data_->GetLength();
    }

    bool Empty() const {
        return Size() == 0;
    }

    SequenceFlavor Flavor() const {
        return flavor_;
    }

    void ForEach(const std::function<void(const T&)>& action) const {
        data_->ForEach(action);
    }

    template <class TAcc>
    TAcc Reduce(const std::function<TAcc(TAcc, const T&)>& reducer, TAcc initial) const {
        return data_->template Reduce<TAcc>(reducer, initial);
    }

protected:
    std::unique_ptr<Sequence<T>> data_;
    SequenceFlavor flavor_;

    explicit SequenceContainerBase(SequenceFlavor flavor)
        : data_(CreateMutableSequence<T>(flavor)), flavor_(flavor) {}

    SequenceContainerBase(const T* items, int count, SequenceFlavor flavor)
        : data_(CreateMutableSequence(items, count, flavor)), flavor_(flavor) {}

    SequenceContainerBase(Sequence<T>* sequence, SequenceFlavor flavor)
        : data_(sequence), flavor_(flavor) {
        if (sequence == nullptr) {
            throw InvalidArgumentException("sequence must not be null");
        }
    }

    SequenceContainerBase(const SequenceContainerBase<T>& other)
        : data_(CloneToFlavor(*other.data_, other.flavor_)), flavor_(other.flavor_) {}

    SequenceContainerBase(SequenceContainerBase<T>&& other) noexcept = default;

    SequenceContainerBase<T>& operator=(const SequenceContainerBase<T>& other) {
        if (this == &other) {
            return *this;
        }
        SequenceContainerBase<T> copy(other);
        SwapBase(copy);
        return *this;
    }

    SequenceContainerBase<T>& operator=(SequenceContainerBase<T>&& other) noexcept = default;

    ~SequenceContainerBase() = default;

    void ResetData(Sequence<T>* newData) {
        if (newData == nullptr) {
            throw InvalidArgumentException("sequence must not be null");
        }
        if (newData != data_.get()) {
            data_.reset(newData);
        }
    }

    template <class TResult>
    Sequence<TResult>* MapToSequence(const std::function<TResult(const T&)>& mapper,
                                     SequenceFlavor resultFlavor) const {
        std::unique_ptr<Sequence<TResult>> mapped(data_->template Map<TResult>(mapper));
        return CloneToFlavor(*mapped, resultFlavor);
    }

    Sequence<T>* WhereToSequence(const std::function<bool(const T&)>& predicate) const {
        std::unique_ptr<Sequence<T>> filtered(data_->Where(predicate));
        return CloneToFlavor(*filtered, flavor_);
    }

    Sequence<T>* ConcatToSequence(const SequenceContainerBase<T>& other) const {
        std::unique_ptr<Sequence<T>> joined(data_->Concat(*other.data_));
        return CloneToFlavor(*joined, flavor_);
    }

    Sequence<T>* SubsequenceToSequence(int startIndex, int endIndex) const {
        std::unique_ptr<Sequence<T>> sub(data_->GetSubsequence(startIndex, endIndex));
        return CloneToFlavor(*sub, flavor_);
    }

    int FindSubsequenceIn(const SequenceContainerBase<T>& subsequence) const {
        return data_->FindSubsequence(*subsequence.data_);
    }

    Sequence<T>* RemoveFirstToSequence() const {
        return Size() == 1
            ? CreateMutableSequence<T>(flavor_)
            : data_->GetSubsequence(1, Size() - 1);
    }

    Sequence<T>* RemoveLastToSequence() const {
        return Size() == 1
            ? CreateMutableSequence<T>(flavor_)
            : data_->GetSubsequence(0, Size() - 2);
    }

    void ClearData() {
        ResetData(CreateMutableSequence<T>(flavor_));
    }

    void SwapBase(SequenceContainerBase<T>& other) noexcept {
        data_.swap(other.data_);
        std::swap(flavor_, other.flavor_);
    }
};

#endif
