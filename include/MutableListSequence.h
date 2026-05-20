#ifndef LR2_MUTABLE_LIST_SEQUENCE_H
#define LR2_MUTABLE_LIST_SEQUENCE_H

#include "ListSequence.h"

template <class T>
class MutableListSequence : public ListSequence<T> {
public:
    using ListSequence<T>::ListSequence;

protected:
    ListSequence<T>* MutationTarget() override { return this; }
    MutableListSequence<T>* CloneConcrete() const override { return new MutableListSequence<T>(*this); }
};

#endif
