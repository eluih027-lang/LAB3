#ifndef LR2_IMMUTABLE_LIST_SEQUENCE_H
#define LR2_IMMUTABLE_LIST_SEQUENCE_H

#include "ListSequence.h"

template <class T>
class ImmutableListSequence : public ListSequence<T> {
public:
    using ListSequence<T>::ListSequence;

protected:
    ListSequence<T>* MutationTarget() override { return new ImmutableListSequence<T>(*this); }
    ImmutableListSequence<T>* CloneConcrete() const override { return new ImmutableListSequence<T>(*this); }
};

#endif
