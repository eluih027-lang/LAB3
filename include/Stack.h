#ifndef LR3_STACK_H
#define LR3_STACK_H

#include <functional>
#include <utility>

#include "SequenceContainerBase.h"


template <class T>
class Stack : public SequenceContainerBase<T> {
public:
    explicit Stack(SequenceFlavor flavor = SequenceFlavor::List)
        : SequenceContainerBase<T>(flavor) {}

    Stack(const T* items, int count, SequenceFlavor flavor = SequenceFlavor::List)
        : SequenceContainerBase<T>(items, count, flavor) {}

    Stack(Sequence<T>* sequence, SequenceFlavor flavor)
        : SequenceContainerBase<T>(sequence, flavor) {}

    Stack(const Stack<T>& other) = default;
    Stack(Stack<T>&& other) noexcept = default;
    Stack<T>& operator=(const Stack<T>& other) = default;
    Stack<T>& operator=(Stack<T>&& other) noexcept = default;
    ~Stack() = default;

    void Push(const T& value) {
        this->ResetData(this->data_->Append(value));
    }

    T Top() const {
        if (this->Empty()) {
            throw EmptyContainerException("stack is empty");
        }
        return this->data_->GetLast();
    }

    T Pop() {
        if (this->Empty()) {
            throw EmptyContainerException("stack is empty");
        }
        T value = this->data_->GetLast();
        this->ResetData(this->RemoveLastToSequence());
        return value;
    }

    template <class TResult>
    Stack<TResult>* Map(const std::function<TResult(const T&)>& mapper,
                        SequenceFlavor resultFlavor = SequenceFlavor::List) const {
        return new Stack<TResult>(this->template MapToSequence<TResult>(mapper, resultFlavor), resultFlavor);
    }

    Stack<T>* Where(const std::function<bool(const T&)>& predicate) const {
        return new Stack<T>(this->WhereToSequence(predicate), this->flavor_);
    }
};

#endif
