#ifndef LR3_ICOLLECTION_H
#define LR3_ICOLLECTION_H

#include <cstddef>

template <class T>
class ICollection {
public:
    ICollection() = default;
    ICollection(const ICollection<T>& other) = default;
    virtual ~ICollection() = default;

    virtual T Get(int index) const = 0;
    virtual int GetCount() const = 0;
};

#endif
