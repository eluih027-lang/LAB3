#ifndef LR2_SEQUENCE_H
#define LR2_SEQUENCE_H

#include <functional>
#include <memory>
#include <vector>
#include <utility>
#include "Exceptions.h"
#include "ICollection.h"
#include "IEnumerable.h"
#include "Option.h"

template <class T>
class SequenceEnumerator;

template <class T>
class Sequence : public ICollection<T>, public IEnumerable<T> {
public:
    Sequence() = default;
    Sequence(const Sequence<T>& other) = default;
    virtual ~Sequence() = default;

    virtual T GetFirst() const = 0;
    virtual T GetLast() const = 0;
    virtual T Get(int index) const = 0;
    virtual Sequence<T>* GetSubsequence(int startIndex, int endIndex) const = 0;
    virtual int GetLength() const = 0;

    int GetCount() const override {
        return GetLength();
    }

    std::unique_ptr<IEnumerator<T>> GetEnumerator() const override;

    virtual Sequence<T>* Append(const T& item) = 0;
    virtual Sequence<T>* Prepend(const T& item) = 0;
    virtual Sequence<T>* InsertAt(const T& item, int index) = 0;
    virtual Sequence<T>* Concat(const Sequence<T>& list) const = 0;
    virtual Sequence<T>* Clone() const = 0;

    virtual void ForEach(const std::function<void(const T&)>& action) const = 0;

    int FindSubsequence(const Sequence<T>& subsequence) const {
        std::vector<T> values;
        std::vector<T> pattern;
        values.reserve(GetLength());
        pattern.reserve(subsequence.GetLength());

        ForEach([&](const T& value) {
            values.push_back(value);
        });
        subsequence.ForEach([&](const T& value) {
            pattern.push_back(value);
        });

        if (pattern.empty()) {
            return 0;
        }
        if (pattern.size() > values.size()) {
            return -1;
        }

        std::vector<int> prefix(pattern.size(), 0);
        for (int i = 1; i < static_cast<int>(pattern.size()); ++i) {
            int matched = prefix[i - 1];
            while (matched > 0 && !(pattern[i] == pattern[matched])) {
                matched = prefix[matched - 1];
            }
            if (pattern[i] == pattern[matched]) {
                ++matched;
            }
            prefix[i] = matched;
        }

        int matched = 0;
        for (int i = 0; i < static_cast<int>(values.size()); ++i) {
            while (matched > 0 && !(values[i] == pattern[matched])) {
                matched = prefix[matched - 1];
            }
            if (values[i] == pattern[matched]) {
                ++matched;
            }
            if (matched == static_cast<int>(pattern.size())) {
                return i - matched + 1;
            }
        }
        return -1;
    }

    template <class TResult>
    Sequence<TResult>* Map(const std::function<TResult(const T&)>& mapper) const {
        Sequence<TResult>* result = CreateMappedEmpty<TResult>();
        ForEach([&](const T& value) {
            result->Append(mapper(value));
        });
        return result;
    }

    Sequence<T>* Where(const std::function<bool(const T&)>& predicate) const {
        Sequence<T>* result = CreateEmptySameKind();
        ForEach([&](const T& value) {
            if (predicate(value)) {
                result->Append(value);
            }
        });
        return result;
    }

    template <class TAcc>
    TAcc Reduce(const std::function<TAcc(TAcc, const T&)>& reducer, TAcc initial) const {
        TAcc acc = initial;
        ForEach([&](const T& value) {
            acc = reducer(acc, value);
        });
        return acc;
    }

    Option<T> TryGetFirst(const std::function<bool(const T&)>& predicate) const {
        Option<T> result;
        bool found = false;
        ForEach([&](const T& value) {
            if (!found && predicate(value)) {
                result = Option<T>(value);
                found = true;
            }
        });
        return result;
    }

    Sequence<T>* Slice(int startIndex, int endIndex) const {
        return GetSubsequence(startIndex, endIndex);
    }

    std::pair<Sequence<T>*, Sequence<T>*> SplitAt(int index) const {
        if (index < 0 || index > GetLength()) {
            throw IndexOutOfRangeException("split index out of range");
        }

        Sequence<T>* left = CreateEmptySameKind();
        Sequence<T>* right = CreateEmptySameKind();
        for (int i = 0; i < GetLength(); ++i) {
            if (i < index) {
                left->Append(Get(i));
            } else {
                right->Append(Get(i));
            }
        }
        return std::make_pair(left, right);
    }

    std::pair<Sequence<T>*, Sequence<T>*> SplitByPredicate(const std::function<bool(const T&)>& predicate) const {
        Sequence<T>* accepted = CreateEmptySameKind();
        Sequence<T>* rejected = CreateEmptySameKind();
        ForEach([&](const T& value) {
            if (predicate(value)) {
                accepted->Append(value);
            } else {
                rejected->Append(value);
            }
        });
        return std::make_pair(accepted, rejected);
    }

protected:
    virtual Sequence<T>* CreateEmptySameKind() const = 0;

private:
    template <class TResult>
    Sequence<TResult>* CreateMappedEmpty() const;
};


template <class T>
class SequenceEnumerator : public IEnumerator<T> {
public:
    explicit SequenceEnumerator(const Sequence<T>& sequence)
        : sequence_(sequence), index_(-1) {}

    bool MoveNext() override {
        if (index_ + 1 >= sequence_.GetLength()) {
            return false;
        }
        ++index_;
        return true;
    }

    T Current() const override {
        if (index_ < 0 || index_ >= sequence_.GetLength()) {
            throw IndexOutOfRangeException("enumerator is not positioned on an element");
        }
        return sequence_.Get(index_);
    }

    void Reset() override {
        index_ = -1;
    }

private:
    const Sequence<T>& sequence_;
    int index_;
};

template <class T>
std::unique_ptr<IEnumerator<T>> Sequence<T>::GetEnumerator() const {
    return std::unique_ptr<IEnumerator<T>>(new SequenceEnumerator<T>(*this));
}

#endif
