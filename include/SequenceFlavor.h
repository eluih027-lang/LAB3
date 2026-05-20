#ifndef LR3_SEQUENCE_FLAVOR_H
#define LR3_SEQUENCE_FLAVOR_H

#include <stdexcept>
#include "Exceptions.h"
#include <string>

#include "MutableArraySequence.h"
#include "MutableListSequence.h"


enum class SequenceFlavor {
    Array,
    List
};

inline const char* ToString(SequenceFlavor flavor) {
    switch (flavor) {
        case SequenceFlavor::Array:
            return "ArraySequence";
        case SequenceFlavor::List:
            return "ListSequence";
        default:
            return "Unknown";
    }
}

inline SequenceFlavor ParseSequenceFlavor(int value) {
    if (value == 1) {
        return SequenceFlavor::Array;
    }
    if (value == 2) {
        return SequenceFlavor::List;
    }
    throw InvalidArgumentException("sequence flavor must be 1 (array) or 2 (list)");
}

template <class T>
Sequence<T>* CreateMutableSequence(SequenceFlavor flavor) {
    switch (flavor) {
        case SequenceFlavor::Array:
            return new MutableArraySequence<T>();
        case SequenceFlavor::List:
            return new MutableListSequence<T>();
        default:
            throw InvalidArgumentException("unknown sequence flavor");
    }
}

template <class T>
Sequence<T>* CreateMutableSequence(const T* items, int count, SequenceFlavor flavor) {
    switch (flavor) {
        case SequenceFlavor::Array:
            return new MutableArraySequence<T>(items, count);
        case SequenceFlavor::List:
            return new MutableListSequence<T>(items, count);
        default:
            throw InvalidArgumentException("unknown sequence flavor");
    }
}

template <class T>
Sequence<T>* CloneToFlavor(const Sequence<T>& source, SequenceFlavor flavor) {
    switch (flavor) {
        case SequenceFlavor::Array:
            return new MutableArraySequence<T>(source);
        case SequenceFlavor::List:
            return new MutableListSequence<T>(source);
        default:
            throw InvalidArgumentException("unknown sequence flavor");
    }
}

#endif
