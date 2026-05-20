#include "Tests.h"

#include <cmath>
#include <complex>
#include <functional>
#include <iostream>
#include <initializer_list>
#include <memory>
#include <stdexcept>
#include <string>

#include "AlgorithmTasks.h"
#include "BitSequence.h"
#include "Deque.h"
#include "DynamicArray.h"
#include "Exceptions.h"
#include "ICollection.h"
#include "IEnumerable.h"
#include "ImmutableArraySequence.h"
#include "ImmutableListSequence.h"
#include "LinkedList.h"
#include "MutableArraySequence.h"
#include "MutableListSequence.h"
#include "Queue.h"
#include "SequenceMapSupport.h"
#include "Stack.h"
#include "Vector.h"

using std::cout;
using std::endl;

namespace {

class TestContext {
public:
    void Section(const std::string& title) {
        cout << "\n========== " << title << " ==========" << endl;
    }

    void Check(const std::string& name, bool condition) {
        if (condition) {
            ++passed_;
            cout << "[OK]   " << name << endl;
        } else {
            ++failed_;
            cout << "[FAIL] " << name << endl;
        }
    }

    int Passed() const {
        return passed_;
    }

    int Failed() const {
        return failed_;
    }

    void Summary() const {
        cout << "\nTests passed: " << passed_ << endl;
        cout << "Tests failed: " << failed_ << endl;
    }

private:
    int passed_ = 0;
    int failed_ = 0;
};

bool ExpectThrow(const std::function<void()>& action) {
    try {
        action();
    } catch (...) {
        return true;
    }
    return false;
}

template <class TException>
bool ExpectThrowType(const std::function<void()>& action) {
    try {
        action();
    } catch (const TException&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

bool NearlyEqual(double left, double right, double eps = 1e-9) {
    return std::fabs(left - right) < eps;
}

template <class TSequence, class T>
bool SequenceEquals(const TSequence& sequence, std::initializer_list<T> expected) {
    if (sequence.GetLength() != static_cast<int>(expected.size())) {
        return false;
    }
    int index = 0;
    for (const T& value : expected) {
        if (sequence.Get(index) != value) {
            return false;
        }
        ++index;
    }
    return true;
}

template <class T>
bool VectorEquals(const Vector<T>& vector, std::initializer_list<T> expected) {
    if (vector.Dimension() != static_cast<int>(expected.size())) {
        return false;
    }
    int index = 0;
    for (const T& value : expected) {
        if (vector.GetCoordinate(index) != value) {
            return false;
        }
        ++index;
    }
    return true;
}

bool VectorNear(const Vector<double>& vector, std::initializer_list<double> expected, double eps = 1e-9) {
    if (vector.Dimension() != static_cast<int>(expected.size())) {
        return false;
    }
    int index = 0;
    for (double value : expected) {
        if (!NearlyEqual(vector.GetCoordinate(index), value, eps)) {
            return false;
        }
        ++index;
    }
    return true;
}

bool ComplexVectorNear(const Vector<std::complex<double>>& vector,
                       std::initializer_list<std::complex<double>> expected,
                       double eps = 1e-9) {
    if (vector.Dimension() != static_cast<int>(expected.size())) {
        return false;
    }
    int index = 0;
    for (const std::complex<double>& value : expected) {
        const std::complex<double> actual = vector.GetCoordinate(index);
        if (!NearlyEqual(actual.real(), value.real(), eps) || !NearlyEqual(actual.imag(), value.imag(), eps)) {
            return false;
        }
        ++index;
    }
    return true;
}

template <class TCollection, class T>
bool CollectionEquals(const TCollection& collection, std::initializer_list<T> expected) {
    if (collection.Size() != static_cast<int>(expected.size())) {
        return false;
    }

    auto expectedIt = expected.begin();
    bool equals = true;
    collection.ForEach([&](const T& value) {
        if (expectedIt == expected.end() || value != *expectedIt) {
            equals = false;
            return;
        }
        ++expectedIt;
    });

    return equals && expectedIt == expected.end();
}

void TestDynamicArray(TestContext& ctx) {
    ctx.Section("DynamicArray");

    int values[] = {1, 2, 3};
    DynamicArray<int> array(values, 3);

    ctx.Check("constructor copies source values", array.GetSize() == 3 && array.Get(0) == 1 && array.Get(2) == 3);

    array.Set(1, 10);
    ctx.Check("Set updates selected item", array.Get(1) == 10);

    array.Resize(5);
    ctx.Check("Resize grows and keeps old values", array.GetSize() == 5 && array.Get(0) == 1 && array.Get(1) == 10 && array.Get(2) == 3);

    array.Resize(2);
    ctx.Check("Resize shrinks", array.GetSize() == 2 && array.Get(0) == 1 && array.Get(1) == 10);

    ctx.Check("Get rejects invalid index", ExpectThrow([&]() { (void)array.Get(2); }));
    ctx.Check("constructor rejects negative size", ExpectThrow([]() { DynamicArray<int> invalid(-1); }));
    ctx.Check("constructor rejects null source with positive size", ExpectThrow([]() { DynamicArray<int> invalid(nullptr, 1); }));
}

void TestLinkedList(TestContext& ctx) {
    ctx.Section("LinkedList");

    int values[] = {1, 2, 3};
    LinkedList<int> list(values, 3);

    list.Append(4);
    ctx.Check("Append adds item to tail", list.GetLast() == 4 && SequenceEquals(list, {1, 2, 3, 4}));

    list.Prepend(0);
    ctx.Check("Prepend adds item to head", list.GetFirst() == 0 && SequenceEquals(list, {0, 1, 2, 3, 4}));

    list.InsertAt(99, 2);
    ctx.Check("InsertAt inserts in the middle", SequenceEquals(list, {0, 1, 99, 2, 3, 4}));

    LinkedList<int> sub = list.GetSubList(1, 3);
    ctx.Check("GetSubList returns inclusive range", SequenceEquals(sub, {1, 99, 2}));

    LinkedList<int> tail(values, 3);
    LinkedList<int> joined = list.Concat(tail);
    ctx.Check("Concat keeps both lists in order", SequenceEquals(joined, {0, 1, 99, 2, 3, 4, 1, 2, 3}));

    list.RemoveAt(2);
    ctx.Check("RemoveAt deletes selected item", SequenceEquals(list, {0, 1, 2, 3, 4}));

    ctx.Check("InsertAt rejects invalid index", ExpectThrow([&]() { list.InsertAt(1, 100); }));
    ctx.Check("GetSubList rejects invalid range", ExpectThrow([&]() { (void)list.GetSubList(-1, 2); }));
}

void TestMutableImmutable(TestContext& ctx) {
    ctx.Section("Mutable/Immutable Sequence");

    int values[] = {1, 2, 3};

    MutableArraySequence<int> mutableArray(values, 3);
    Sequence<int>* sameArray = mutableArray.Append(4);
    ctx.Check("MutableArraySequence mutates itself", sameArray == &mutableArray && SequenceEquals(mutableArray, {1, 2, 3, 4}));

    ImmutableArraySequence<int> immutableArray(values, 3);
    std::unique_ptr<Sequence<int>> newArray(immutableArray.Append(4));
    ctx.Check("ImmutableArraySequence returns changed copy", newArray.get() != &immutableArray &&
              SequenceEquals(immutableArray, {1, 2, 3}) && SequenceEquals(*newArray, {1, 2, 3, 4}));

    MutableListSequence<int> mutableList(values, 3);
    Sequence<int>* sameList = mutableList.Prepend(0);
    ctx.Check("MutableListSequence mutates itself", sameList == &mutableList && SequenceEquals(mutableList, {0, 1, 2, 3}));

    ImmutableListSequence<int> immutableList(values, 3);
    std::unique_ptr<Sequence<int>> newList(immutableList.InsertAt(10, 1));
    ctx.Check("ImmutableListSequence returns changed copy", newList.get() != &immutableList &&
              SequenceEquals(immutableList, {1, 2, 3}) && SequenceEquals(*newList, {1, 10, 2, 3}));
}

void TestInterfacesAndExceptions(TestContext& ctx) {
    ctx.Section("Interfaces and custom exceptions");

    int values[] = {10, 20, 30};
    MutableArraySequence<int> sequence(values, 3);

    const ICollection<int>& collection = sequence;
    ctx.Check("ICollection exposes GetCount and Get", collection.GetCount() == 3 && collection.Get(1) == 20);

    const IEnumerable<int>& enumerable = sequence;
    std::unique_ptr<IEnumerator<int>> enumerator = enumerable.GetEnumerator();
    ctx.Check("IEnumerator rejects Current before MoveNext",
              ExpectThrowType<IndexOutOfRangeException>([&]() { (void)enumerator->Current(); }));

    int sum = 0;
    while (enumerator->MoveNext()) {
        sum += enumerator->Current();
    }
    ctx.Check("IEnumerator walks through Sequence without exposing storage", sum == 60);

    enumerator->Reset();
    ctx.Check("IEnumerator Reset moves before the first element",
              ExpectThrowType<IndexOutOfRangeException>([&]() { (void)enumerator->Current(); }));

    DynamicArray<int> array(values, 3);
    Stack<int> emptyStack;
    Vector<int> left(values, 3);
    int shortValues[] = {1, 2};
    Vector<int> right(shortValues, 2);

    ctx.Check("index errors use IndexOutOfRangeException",
              ExpectThrowType<IndexOutOfRangeException>([&]() { (void)array.Get(10); }));
    ctx.Check("empty containers use EmptyContainerException",
              ExpectThrowType<EmptyContainerException>([&]() { (void)emptyStack.Top(); }));
    ctx.Check("dimension mismatch uses DimensionMismatchException",
              ExpectThrowType<DimensionMismatchException>([&]() { (void)left.DotProduct(right); }));
    ctx.Check("invalid arguments use InvalidArgumentException",
              ExpectThrowType<InvalidArgumentException>([]() { DynamicArray<int> invalid(-1); }));
}

void TestMapWhereReduce(TestContext& ctx) {
    ctx.Section("Sequence map/where/reduce");

    int values[] = {1, 2, 3, 4};
    MutableArraySequence<int> arraySequence(values, 4);

    std::unique_ptr<Sequence<int>> mapped(arraySequence.Map<int>([](const int& x) { return x + 1; }));
    ctx.Check("Map transforms every item", SequenceEquals(*mapped, {2, 3, 4, 5}));

    std::unique_ptr<Sequence<int>> filtered(arraySequence.Where([](const int& x) { return x % 2 == 0; }));
    ctx.Check("Where filters by predicate", SequenceEquals(*filtered, {2, 4}));

    int sum = arraySequence.Reduce<int>([](int acc, const int& x) { return acc + x; }, 0);
    ctx.Check("Reduce folds items", sum == 10);

    Option<int> found = arraySequence.TryGetFirst([](const int& x) { return x > 3; });
    ctx.Check("TryGetFirst returns matching value", found.HasValue() && found.Value() == 4);

    Option<int> missing = arraySequence.TryGetFirst([](const int& x) { return x > 100; });
    ctx.Check("TryGetFirst returns empty option", !missing.HasValue() && missing.ValueOr(-1) == -1);

    MutableListSequence<int> listSequence(values, 4);
    std::unique_ptr<Sequence<int>> listFiltered(listSequence.Where([](const int& x) { return x >= 3; }));
    ctx.Check("Where works for ListSequence", SequenceEquals(*listFiltered, {3, 4}));

    int patternItems[] = {2, 3};
    MutableArraySequence<int> pattern(patternItems, 2);
    ctx.Check("FindSubsequence is implemented once in Sequence", arraySequence.FindSubsequence(pattern) == 1);
}

void TestBitSequence(TestContext& ctx) {
    ctx.Section("BitSequence");

    Bit firstBits[] = {1, 0, 1, 0};
    Bit secondBits[] = {1, 1, 0, 0};
    BitSequence first(firstBits, 4);
    BitSequence second(secondBits, 4);

    std::unique_ptr<BitSequence> anded(first.BitwiseAnd(second));
    std::unique_ptr<BitSequence> ored(first.BitwiseOr(second));
    std::unique_ptr<BitSequence> xored(first.BitwiseXor(second));
    std::unique_ptr<BitSequence> notted(first.BitwiseNot());

    ctx.Check("BitwiseAnd", anded->Get(0) == Bit(1) && anded->Get(1) == Bit(0) && anded->Get(2) == Bit(0) && anded->Get(3) == Bit(0));
    ctx.Check("BitwiseOr", ored->Get(0) == Bit(1) && ored->Get(1) == Bit(1) && ored->Get(2) == Bit(1) && ored->Get(3) == Bit(0));
    ctx.Check("BitwiseXor", xored->Get(0) == Bit(0) && xored->Get(1) == Bit(1) && xored->Get(2) == Bit(1) && xored->Get(3) == Bit(0));
    ctx.Check("BitwiseNot", notted->Get(0) == Bit(0) && notted->Get(1) == Bit(1) && notted->Get(2) == Bit(0) && notted->Get(3) == Bit(1));

    Bit shortBits[] = {1, 0};
    BitSequence shortSequence(shortBits, 2);
    ctx.Check("bitwise operations reject different lengths", ExpectThrow([&]() {
        std::unique_ptr<BitSequence> tmp(first.BitwiseAnd(shortSequence));
    }));
}

void TestVector(TestContext& ctx) {
    ctx.Section("Vector");

    int firstItems[] = {1, 2, 3};
    int secondItems[] = {4, -2, 1};
    Vector<int> first(firstItems, 3, SequenceFlavor::Array);
    Vector<int> second(secondItems, 3, SequenceFlavor::Array);

    first.SetCoordinate(1, 5);
    ctx.Check("coordinates can be read and updated", first.Dimension() == 3 && VectorEquals(first, {1, 5, 3}));
    ctx.Check("storage flavor is preserved", first.Flavor() == SequenceFlavor::Array);

    ctx.Check("addition is coordinate-wise", VectorEquals(first.Add(second), {5, 3, 4}));
    ctx.Check("subtraction is coordinate-wise", VectorEquals(first.Subtract(second), {-3, 7, 2}));
    ctx.Check("scalar multiplication", VectorEquals(first.MultiplyByScalar(2), {2, 10, 6}));
    ctx.Check("dot product", first.DotProduct(second) == -3);
    ctx.Check("squared norm", NearlyEqual(first.SquaredNorm(), 35.0));
    ctx.Check("norm", NearlyEqual(first.Norm(), std::sqrt(35.0)));

    Vector<int> zero = Vector<int>::Zero(4, SequenceFlavor::List);
    ctx.Check("Zero creates vector with selected dimension/flavor", zero.Dimension() == 4 &&
              VectorEquals(zero, {0, 0, 0, 0}) && zero.Flavor() == SequenceFlavor::List);

    Vector<int> operatorSum = first + second;
    Vector<int> operatorDiff = first - second;
    Vector<int> operatorScaled = 2 * first;
    ctx.Check("vector operators match required operations",
              VectorEquals(operatorSum, {5, 3, 4}) && VectorEquals(operatorDiff, {-3, 7, 2}) &&
              VectorEquals(operatorScaled, {2, 10, 6}) && first != second);

    using Complex = std::complex<double>;
    Complex complexItems[] = {Complex(3.0, 4.0), Complex(1.0, 0.0)};
    Vector<Complex> complexVector(complexItems, 2);
    Complex complexDot = complexVector.DotProduct(complexVector);
    ctx.Check("complex vector uses conjugate dot product", NearlyEqual(complexVector.Norm(), std::sqrt(26.0)) &&
              NearlyEqual(complexDot.real(), 26.0) && NearlyEqual(complexDot.imag(), 0.0));

    Vector<int> shortVector;
    shortVector.AppendCoordinate(1);
    ctx.Check("dimension mismatch is rejected", ExpectThrow([&]() { (void)first.Add(shortVector); }));
    ctx.Check("negative zero-vector dimension is rejected", ExpectThrow([]() { (void)Vector<int>::Zero(-1); }));
}

void TestStack(TestContext& ctx) {
    ctx.Section("Stack");

    Stack<int> stack(SequenceFlavor::List);
    stack.Push(1);
    stack.Push(2);
    stack.Push(3);

    ctx.Check("Push/Top use the tail as stack top", stack.Size() == 3 && stack.Top() == 3);
    ctx.Check("Pop removes and returns top", stack.Pop() == 3 && CollectionEquals(stack, {1, 2}) && stack.Top() == 2);

    stack.Push(3);
    stack.Push(4);
    std::unique_ptr<Stack<int>> mapped(stack.Map<int>([](const int& x) { return x * 2; }, SequenceFlavor::List));
    std::unique_ptr<Stack<int>> filtered(stack.Where([](const int& x) { return x % 2 == 0; }));
    int reduced = stack.Reduce<int>([](int acc, const int& x) { return acc + x; }, 0);

    ctx.Check("Map preserves stack order", CollectionEquals(*mapped, {2, 4, 6, 8}) && mapped->Top() == 8);
    ctx.Check("Where preserves relative order", CollectionEquals(*filtered, {2, 4}));
    ctx.Check("Reduce folds bottom to top", reduced == 10);


    Stack<int> empty;
    ctx.Check("empty stack rejects Pop", ExpectThrow([&]() { (void)empty.Pop(); }));
    ctx.Check("empty stack rejects Top", ExpectThrow([&]() { (void)empty.Top(); }));
}

void TestQueue(TestContext& ctx) {
    ctx.Section("Queue");

    Queue<int> queue(SequenceFlavor::Array);
    queue.Enqueue(1);
    queue.Enqueue(2);
    queue.Enqueue(3);

    ctx.Check("Enqueue/Front use the head as queue front", queue.Size() == 3 && queue.Front() == 1);
    ctx.Check("Dequeue removes and returns front", queue.Dequeue() == 1 && CollectionEquals(queue, {2, 3}) && queue.Front() == 2);

    queue.Enqueue(4);
    queue.Enqueue(5);
    std::unique_ptr<Queue<int>> mapped(queue.Map<int>([](const int& x) { return x + 10; }, SequenceFlavor::Array));
    std::unique_ptr<Queue<int>> filtered(queue.Where([](const int& x) { return x % 2 == 0; }));
    int reduced = queue.Reduce<int>([](int acc, const int& x) { return acc + x; }, 0);

    ctx.Check("Map preserves queue order", CollectionEquals(*mapped, {12, 13, 14, 15}));
    ctx.Check("Where preserves relative order", CollectionEquals(*filtered, {2, 4}));
    ctx.Check("Reduce folds front to back", reduced == 14);


    Queue<int> empty;
    ctx.Check("empty queue rejects Dequeue", ExpectThrow([&]() { (void)empty.Dequeue(); }));
    ctx.Check("empty queue rejects Front", ExpectThrow([&]() { (void)empty.Front(); }));
}

void TestDeque(TestContext& ctx) {
    ctx.Section("Deque");

    Deque<int> deque(SequenceFlavor::Array);
    deque.PushBack(2);
    deque.PushFront(1);
    deque.PushBack(3);
    deque.PushFront(0);

    ctx.Check("PushFront/PushBack add values to both ends", CollectionEquals(deque, {0, 1, 2, 3}));
    ctx.Check("Front/Back return end values", deque.Front() == 0 && deque.Back() == 3);
    ctx.Check("PopFront removes head", deque.PopFront() == 0 && CollectionEquals(deque, {1, 2, 3}));
    ctx.Check("PopBack removes tail", deque.PopBack() == 3 && CollectionEquals(deque, {1, 2}));

    deque.PushBack(4);
    deque.PushFront(0);
    std::unique_ptr<Deque<int>> mapped(deque.Map<int>([](const int& x) { return x * 2; }, SequenceFlavor::List));
    std::unique_ptr<Deque<int>> filtered(deque.Where([](const int& x) { return x % 2 == 0; }));
    int reduced = deque.Reduce<int>([](int acc, const int& x) { return acc + x; }, 0);

    ctx.Check("Map preserves deque order", CollectionEquals(*mapped, {0, 2, 4, 8}) && mapped->Flavor() == SequenceFlavor::List);
    ctx.Check("Where preserves relative order", CollectionEquals(*filtered, {0, 2, 4}));
    ctx.Check("Reduce folds front to back", reduced == 7);

    int otherValues[] = {5, 6};
    Deque<int> other(otherValues, 2, SequenceFlavor::Array);
    std::unique_ptr<Deque<int>> joined(deque.Concat(other));
    ctx.Check("Concat joins two deques", CollectionEquals(*joined, {0, 1, 2, 4, 5, 6}));

    std::unique_ptr<Deque<int>> sub(joined->SubDeque(1, 3));
    ctx.Check("SubDeque returns selected inclusive range", CollectionEquals(*sub, {1, 2, 4}));
    ctx.Check("FindSubsequence delegates to Sequence", joined->FindSubsequence(*sub) == 1);

    int unsortedValues[] = {5, 1, 4, 2, 3};
    Deque<int> unsorted(unsortedValues, 5, SequenceFlavor::List);
    std::unique_ptr<Deque<int>> sorted(unsorted.Sort([](const int& a, const int& b) { return a < b; }));
    ctx.Check("Sort orders values without changing the source", CollectionEquals(*sorted, {1, 2, 3, 4, 5}) &&
              CollectionEquals(unsorted, {5, 1, 4, 2, 3}));

    int sortedLeftValues[] = {1, 3, 5};
    int sortedRightValues[] = {2, 4, 6};
    Deque<int> sortedLeft(sortedLeftValues, 3, SequenceFlavor::Array);
    Deque<int> sortedRight(sortedRightValues, 3, SequenceFlavor::Array);
    std::unique_ptr<Deque<int>> merged(sortedLeft.MergeSorted(sortedRight, [](const int& a, const int& b) { return a < b; }));
    ctx.Check("MergeSorted merges two sorted deques", CollectionEquals(*merged, {1, 2, 3, 4, 5, 6}));

    Deque<int> copied(deque);
    deque.PopFront();
    ctx.Check("copy constructor owns independent data", CollectionEquals(copied, {0, 1, 2, 4}) && CollectionEquals(deque, {1, 2, 4}));

    deque.Clear();
    ctx.Check("Clear removes all items", deque.Empty() && deque.Size() == 0);

    Deque<int> empty;
    ctx.Check("empty deque rejects PopFront", ExpectThrow([&]() { (void)empty.PopFront(); }));
    ctx.Check("empty deque rejects PopBack", ExpectThrow([&]() { (void)empty.PopBack(); }));
    ctx.Check("empty deque rejects Front", ExpectThrow([&]() { (void)empty.Front(); }));
    ctx.Check("empty deque rejects Back", ExpectThrow([&]() { (void)empty.Back(); }));
}


void TestAlgorithmTasks(TestContext& ctx) {
    ctx.Section("Algorithmic task algorithms");

    int values[] = {1, 2, 3, 4, 5};
    MutableArraySequence<int> sequence(values, 5);

    std::unique_ptr<Sequence<int>> slice(sequence.Slice(1, 3));
    ctx.Check("M-2.4 Slice returns inclusive range", SequenceEquals(*slice, {2, 3, 4}));

    auto splitAt = sequence.SplitAt(2);
    std::unique_ptr<Sequence<int>> left(splitAt.first);
    std::unique_ptr<Sequence<int>> right(splitAt.second);
    ctx.Check("M-2.4 SplitAt divides sequence by index",
              SequenceEquals(*left, {1, 2}) && SequenceEquals(*right, {3, 4, 5}));

    auto splitByPredicate = sequence.SplitByPredicate([](const int& value) { return value % 2 == 0; });
    std::unique_ptr<Sequence<int>> evens(splitByPredicate.first);
    std::unique_ptr<Sequence<int>> odds(splitByPredicate.second);
    ctx.Check("M-2.4 SplitByPredicate divides sequence by rule",
              SequenceEquals(*evens, {2, 4}) && SequenceEquals(*odds, {1, 3, 5}));

    int inversionValues[] = {3, 1, 2, 5, 4};
    MutableArraySequence<int> inversionSequence(inversionValues, 5);
    ctx.Check("A-1.1 inversions by map-reduce",
              AlgorithmTasks::CountInversionsMapReduce(inversionSequence) == 3);
    ctx.Check("A-1.2 inversions by nested loops",
              AlgorithmTasks::CountInversionsQuadratic(inversionSequence) == 3);
    ctx.Check("A-1.3 inversions with sorted helper list",
              AlgorithmTasks::CountInversionsWithSortedHelper(inversionSequence) == 3);

    ctx.Check("A-2.1 factorial recurrence example", AlgorithmTasks::Factorial(5) == 120);
    ctx.Check("A-2.2 fibonacci recurrence example", AlgorithmTasks::Fibonacci(10) == 55);

    long long coeffValues[] = {1, 1};
    long long initialValues[] = {0, 1};
    MutableArraySequence<long long> coefficients(coeffValues, 2);
    MutableArraySequence<long long> initial(initialValues, 2);
    MutableArraySequence<long long> recurrence = AlgorithmTasks::LinearRecurrence(coefficients, initial, 7);
    ctx.Check("A-2.3 recurrence of arbitrary order", SequenceEquals(recurrence, {0LL, 1LL, 1LL, 2LL, 3LL, 5LL, 8LL}));

    MutableArraySequence<int> range = AlgorithmTasks::Range(3, 7);
    ctx.Check("A-3 Range generates closed integer segment", SequenceEquals(range, {3, 4, 5, 6, 7}));

    MutableArraySequence<int> factors = AlgorithmTasks::Factorize(12);
    ctx.Check("A-3.1 factorization returns all divisors", SequenceEquals(factors, {1, 2, 3, 4, 6, 12}));

    MutableArraySequence<int> primes = AlgorithmTasks::PrimeNumbersInRange(1, 10);
    ctx.Check("A-3.2 prime numbers use where-style filtering", SequenceEquals(primes, {2, 3, 5, 7}));

    MutableArraySequence<int> primeFactors = AlgorithmTasks::PrimeFactorize(84);
    ctx.Check("A-3.3 prime factorization", SequenceEquals(primeFactors, {2, 2, 3, 7}));

    MutableArraySequence<int> sieve = AlgorithmTasks::SieveOfEratosthenes(20);
    ctx.Check("A-3.4 sieve of Eratosthenes", SequenceEquals(sieve, {2, 3, 5, 7, 11, 13, 17, 19}));

    int setValues[] = {1, 2, 3};
    MutableArraySequence<int> sourceSet(setValues, 3);
    auto powerset = AlgorithmTasks::PowerSet(sourceSet);
    ctx.Check("A-9 powerset has 2^n subsets", powerset.GetLength() == 8 &&
              SequenceEquals(powerset.Get(0), std::initializer_list<int>{}) && SequenceEquals(powerset.Get(7), {1, 2, 3}));

    auto subsequences = AlgorithmTasks::AllContiguousSubsequences(sourceSet);
    ctx.Check("A-10 all contiguous subsequences include empty and all ranges",
              subsequences.GetLength() == 7 && SequenceEquals(subsequences.Get(0), std::initializer_list<int>{}) &&
              SequenceEquals(subsequences.Get(1), {1}) && SequenceEquals(subsequences.Get(3), {1, 2, 3}) &&
              SequenceEquals(subsequences.Get(6), {3}));

    MutableArraySequence<AlgorithmTasks::HanoiMove> moves = AlgorithmTasks::SolveHanoi(3);
    ctx.Check("A-13 hanoi tower produces minimum number of moves",
              moves.GetLength() == 7 && moves.Get(0) == AlgorithmTasks::HanoiMove{1, 1, 3} &&
              moves.Get(6) == AlgorithmTasks::HanoiMove{1, 1, 3});

    ctx.Check("algorithmic tasks reject invalid input",
              ExpectThrow([]() { (void)AlgorithmTasks::Range(5, 1); }) &&
              ExpectThrow([]() { (void)AlgorithmTasks::Factorial(-1); }) &&
              ExpectThrow([]() { (void)AlgorithmTasks::SolveHanoi(-1); }));
}

void RunSelectedTest(const std::function<void(TestContext&)>& test) {
    TestContext ctx;
    test(ctx);
    ctx.Summary();
}

}

void RunDynamicArrayTests() {
    RunSelectedTest(TestDynamicArray);
}

void RunLinkedListTests() {
    RunSelectedTest(TestLinkedList);
}

void RunMutableImmutableTests() {
    RunSelectedTest(TestMutableImmutable);
}

void RunMapReduceTests() {
    RunSelectedTest(TestMapWhereReduce);
}

void RunInterfaceTests() {
    RunSelectedTest(TestInterfacesAndExceptions);
}

void RunBitSequenceTests() {
    RunSelectedTest(TestBitSequence);
}

void RunVectorTests() {
    RunSelectedTest(TestVector);
}

void RunStackTests() {
    RunSelectedTest(TestStack);
}

void RunQueueTests() {
    RunSelectedTest(TestQueue);
}

void RunDequeTests() {
    RunSelectedTest(TestDeque);
}

void RunAlgorithmicTaskTests() {
    RunSelectedTest(TestAlgorithmTasks);
}

void RunAllTests() {
    TestContext ctx;
    cout << "RUNNING TESTS" << endl;
    TestDynamicArray(ctx);
    TestLinkedList(ctx);
    TestMutableImmutable(ctx);
    TestInterfacesAndExceptions(ctx);
    TestMapWhereReduce(ctx);
    TestBitSequence(ctx);
    TestVector(ctx);
    TestStack(ctx);
    TestQueue(ctx);
    TestDeque(ctx);
    TestAlgorithmTasks(ctx);
    ctx.Summary();
    cout << (ctx.Failed() == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << endl;
}
