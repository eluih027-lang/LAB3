#ifndef LR3_QUEUE_H
#define LR3_QUEUE_H

#include <functional>
#include <utility>

#include "SequenceContainerBase.h"


template <class T>
class Queue : public SequenceContainerBase<T> {
public:
    explicit Queue(SequenceFlavor flavor = SequenceFlavor::List)
        : SequenceContainerBase<T>(flavor) {}

    Queue(const T* items, int count, SequenceFlavor flavor = SequenceFlavor::List)
        : SequenceContainerBase<T>(items, count, flavor) {}

    Queue(Sequence<T>* sequence, SequenceFlavor flavor)
        : SequenceContainerBase<T>(sequence, flavor) {}

    Queue(const Queue<T>& other) = default;
    Queue(Queue<T>&& other) noexcept = default;
    Queue<T>& operator=(const Queue<T>& other) = default;
    Queue<T>& operator=(Queue<T>&& other) noexcept = default;
    ~Queue() = default;

    void Enqueue(const T& value) {
        this->ResetData(this->data_->Append(value));
    }

    T Front() const {
        if (this->Empty()) {
            throw EmptyContainerException("queue is empty");
        }
        return this->data_->GetFirst();
    }

    T Dequeue() {
        if (this->Empty()) {
            throw EmptyContainerException("queue is empty");
        }
        T value = this->data_->GetFirst();
        this->ResetData(this->RemoveFirstToSequence());
        return value;
    }

    template <class TResult>
    Queue<TResult>* Map(const std::function<TResult(const T&)>& mapper,
                        SequenceFlavor resultFlavor = SequenceFlavor::List) const {
        return new Queue<TResult>(this->template MapToSequence<TResult>(mapper, resultFlavor), resultFlavor);
    }

    Queue<T>* Where(const std::function<bool(const T&)>& predicate) const {
        return new Queue<T>(this->WhereToSequence(predicate), this->flavor_);
    }
};

#endif
