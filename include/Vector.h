#ifndef LR3_VECTOR_H
#define LR3_VECTOR_H

#include <cmath>
#include <complex>
#include <memory>
#include <utility>

#include "Exceptions.h"
#include "SequenceFlavor.h"


template <class TValue>
double AbsSquaredValue(const TValue& value) {
    const double v = static_cast<double>(value);
    return v * v;
}

template <class TValue>
double AbsSquaredValue(const std::complex<TValue>& value) {
    return std::norm(value);
}

template <class TValue>
TValue DotProductTerm(const TValue& left, const TValue& right) {
    return left * right;
}

template <class TValue>
std::complex<TValue> DotProductTerm(const std::complex<TValue>& left,
                                    const std::complex<TValue>& right) {
    return std::conj(left) * right;
}


template <class T>
class Vector {
public:
    explicit Vector(SequenceFlavor flavor = SequenceFlavor::Array)
        : data_(CreateMutableSequence<T>(flavor)), flavor_(flavor) {}

    Vector(const T* items, int count, SequenceFlavor flavor = SequenceFlavor::Array)
        : data_(CreateMutableSequence(items, count, flavor)), flavor_(flavor) {}

    explicit Vector(const Sequence<T>& sequence, SequenceFlavor flavor = SequenceFlavor::Array)
        : data_(CloneToFlavor(sequence, flavor)), flavor_(flavor) {}

    Vector(Sequence<T>* sequence, SequenceFlavor flavor)
        : data_(sequence), flavor_(flavor) {
        if (sequence == nullptr) {
            throw InvalidArgumentException("sequence must not be null");
        }
    }

    Vector(const Vector<T>& other)
        : data_(CloneToFlavor(*other.data_, other.flavor_)), flavor_(other.flavor_) {}

    Vector(Vector<T>&& other) noexcept = default;

    Vector<T>& operator=(const Vector<T>& other) {
        if (this == &other) {
            return *this;
        }
        Vector<T> copy(other);
        Swap(copy);
        return *this;
    }

    Vector<T>& operator=(Vector<T>&& other) noexcept = default;
    ~Vector() = default;

    int Dimension() const {
        return data_->GetLength();
    }

    int Size() const {
        return Dimension();
    }

    bool Empty() const {
        return Dimension() == 0;
    }

    SequenceFlavor Flavor() const {
        return flavor_;
    }

    T GetCoordinate(int index) const {
        return data_->Get(index);
    }

    T GetCoefficient(int index) const {
        return GetCoordinate(index);
    }

    T Get(int index) const {
        return GetCoordinate(index);
    }

    T operator[](int index) const {
        return GetCoordinate(index);
    }

    void AppendCoordinate(const T& value) {
        ResetData(data_->Append(value));
    }

    void PushBack(const T& value) {
        AppendCoordinate(value);
    }

    void SetCoordinate(int index, const T& value) {
        if (index < 0 || index >= Dimension()) {
            throw IndexOutOfRangeException("vector coordinate index out of range");
        }
        Sequence<T>* result = CreateMutableSequence<T>(flavor_);
        for (int i = 0; i < Dimension(); ++i) {
            result->Append(i == index ? value : data_->Get(i));
        }
        ResetData(result);
    }

    void SetCoefficient(int index, const T& value) {
        SetCoordinate(index, value);
    }

    void Set(int index, const T& value) {
        SetCoordinate(index, value);
    }

    Vector<T> Add(const Vector<T>& other) const {
        CheckSameDimension(other);
        Vector<T> result(flavor_);
        for (int i = 0; i < Dimension(); ++i) {
            result.AppendCoordinate(GetCoordinate(i) + other.GetCoordinate(i));
        }
        return result;
    }

    Vector<T> Subtract(const Vector<T>& other) const {
        CheckSameDimension(other);
        Vector<T> result(flavor_);
        for (int i = 0; i < Dimension(); ++i) {
            result.AppendCoordinate(GetCoordinate(i) - other.GetCoordinate(i));
        }
        return result;
    }

    Vector<T> MultiplyByScalar(const T& scalar) const {
        Vector<T> result(flavor_);
        for (int i = 0; i < Dimension(); ++i) {
            result.AppendCoordinate(GetCoordinate(i) * scalar);
        }
        return result;
    }

    T DotProduct(const Vector<T>& other) const {
        CheckSameDimension(other);
        T result = T();
        for (int i = 0; i < Dimension(); ++i) {
            result += DotProductTerm(GetCoordinate(i), other.GetCoordinate(i));
        }
        return result;
    }

    double SquaredNorm() const {
        double sum = 0.0;
        for (int i = 0; i < Dimension(); ++i) {
            sum += AbsSquaredValue(GetCoordinate(i));
        }
        return sum;
    }

    double Norm() const {
        return std::sqrt(SquaredNorm());
    }

    Vector<T> operator+(const Vector<T>& other) const {
        return Add(other);
    }

    Vector<T> operator-(const Vector<T>& other) const {
        return Subtract(other);
    }

    Vector<T> operator*(const T& scalar) const {
        return MultiplyByScalar(scalar);
    }

    Vector<T>& operator+=(const Vector<T>& other) {
        *this = Add(other);
        return *this;
    }

    Vector<T>& operator-=(const Vector<T>& other) {
        *this = Subtract(other);
        return *this;
    }

    Vector<T>& operator*=(const T& scalar) {
        *this = MultiplyByScalar(scalar);
        return *this;
    }

    bool operator==(const Vector<T>& other) const {
        if (Dimension() != other.Dimension()) {
            return false;
        }
        for (int i = 0; i < Dimension(); ++i) {
            if (GetCoordinate(i) != other.GetCoordinate(i)) {
                return false;
            }
        }
        return true;
    }

    bool operator!=(const Vector<T>& other) const {
        return !(*this == other);
    }

    static Vector<T> Zero(int dimension, SequenceFlavor flavor = SequenceFlavor::Array) {
        if (dimension < 0) {
            throw InvalidArgumentException("dimension must not be negative");
        }
        Vector<T> result(flavor);
        for (int i = 0; i < dimension; ++i) {
            result.AppendCoordinate(T());
        }
        return result;
    }

private:
    std::unique_ptr<Sequence<T>> data_;
    SequenceFlavor flavor_;

    void CheckSameDimension(const Vector<T>& other) const {
        if (Dimension() != other.Dimension()) {
            throw DimensionMismatchException("vector dimensions must be equal");
        }
    }

    void ResetData(Sequence<T>* newData) {
        if (newData == nullptr) {
            throw InvalidArgumentException("sequence must not be null");
        }
        if (newData != data_.get()) {
            data_.reset(newData);
        }
    }

    void Swap(Vector<T>& other) noexcept {
        data_.swap(other.data_);
        std::swap(flavor_, other.flavor_);
    }
};

template <class T>
Vector<T> operator*(const T& scalar, const Vector<T>& vector) {
    return vector.MultiplyByScalar(scalar);
}

#endif
