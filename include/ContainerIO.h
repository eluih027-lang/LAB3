#ifndef LR3_CONTAINER_IO_H
#define LR3_CONTAINER_IO_H

#include <ostream>

#include "Sequence.h"
#include "Stack.h"
#include "Queue.h"
#include "Vector.h"

template <class T>
std::ostream& operator<<(std::ostream& os, const Vector<T>& vector) {
    os << "(";
    for (int i = 0; i < vector.Dimension(); ++i) {
        if (i > 0) {
            os << ", ";
        }
        os << vector.GetCoordinate(i);
    }
    os << ")";
    return os;
}

template <class T>
void PrintSequence(std::ostream& os, const Sequence<T>& sequence) {
    os << "[";
    bool first = true;
    sequence.ForEach([&](const T& value) {
        if (!first) {
            os << ", ";
        }
        os << value;
        first = false;
    });
    os << "]";
}

template <class T>
void PrintStack(std::ostream& os, const Stack<T>& stack) {
    os << "[";
    bool first = true;
    stack.ForEach([&](const T& value) {
        if (!first) {
            os << ", ";
        }
        os << value;
        first = false;
    });
    os << "] <- top";
}

template <class T>
void PrintQueue(std::ostream& os, const Queue<T>& queue) {
    os << "[";
    bool first = true;
    queue.ForEach([&](const T& value) {
        if (!first) {
            os << ", ";
        }
        os << value;
        first = false;
    });
    os << "] <- back";
}

#endif
