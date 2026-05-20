#ifndef LR2_IMMUTABLE_ARRAY_SEQUENCE_H
#define LR2_IMMUTABLE_ARRAY_SEQUENCE_H

#include "ArraySequence.h"

template <class T>
class ImmutableArraySequence : public ArraySequence<T> {
public:
    using ArraySequence<T>::ArraySequence;

protected:
    ArraySequence<T>* MutationTarget() override { return new ImmutableArraySequence<T>(*this); }
    ImmutableArraySequence<T>* CloneConcrete() const override { return new ImmutableArraySequence<T>(*this); }
};

#endif
