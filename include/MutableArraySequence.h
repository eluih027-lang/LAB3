#ifndef LR2_MUTABLE_ARRAY_SEQUENCE_H
#define LR2_MUTABLE_ARRAY_SEQUENCE_H

#include "ArraySequence.h"

template <class T>
class MutableArraySequence : public ArraySequence<T> {
public:
    using ArraySequence<T>::ArraySequence;

protected:
    ArraySequence<T>* MutationTarget() override { return this; }
    MutableArraySequence<T>* CloneConcrete() const override { return new MutableArraySequence<T>(*this); }
};

#endif
