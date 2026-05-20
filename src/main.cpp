#include <chrono>
#include <iostream>
#include <iomanip>
#include <limits>
#include <memory>
#include <string>

#include "AlgorithmTasks.h"
#include "BitSequence.h"
#include "ContainerIO.h"
#include "Deque.h"
#include "DynamicArray.h"
#include "ImmutableArraySequence.h"
#include "ImmutableListSequence.h"
#include "LinkedList.h"
#include "MutableArraySequence.h"
#include "MutableListSequence.h"
#include "Queue.h"
#include "SequenceMapSupport.h"
#include "Stack.h"
#include "Tests.h"
#include "Vector.h"

using std::cin;
using std::cout;
using std::endl;

int ReadInt(const std::string& prompt) {
    cout << prompt;
    int value;
    cin >> value;
    if (!cin) {
        throw std::runtime_error("invalid integer input");
    }
    return value;
}

SequenceFlavor ReadFlavor(SequenceFlavor defaultFlavor) {
    cout << "Implementation: 1 - ArraySequence, 2 - ListSequence, 0 - default ("
         << ToString(defaultFlavor) << ")\n> ";
    int value;
    cin >> value;
    if (!cin) {
        throw std::runtime_error("invalid integer input");
    }
    if (value == 0) {
        return defaultFlavor;
    }
    return ParseSequenceFlavor(value);
}

void PrintIntSequence(const Sequence<int>& seq) {
    cout << "[";
    for (int i = 0; i < seq.GetLength(); ++i) {
        if (i > 0) {
            cout << ", ";
        }
        cout << seq.Get(i);
    }
    cout << "]\n";
}

void PrintBitSequence(const BitSequence& seq) {
    cout << "[";
    for (int i = 0; i < seq.GetLength(); ++i) {
        if (i > 0) {
            cout << " ";
        }
        cout << seq.Get(i);
    }
    cout << "]\n";
}

template <class TCollection>
void PrintCollection(const TCollection& collection, const std::string& suffix = "") {
    cout << "[";
    bool first = true;
    collection.ForEach([&](const int& value) {
        if (!first) {
            cout << ", ";
        }
        cout << value;
        first = false;
    });
    cout << "]" << suffix << "\n";
}

Vector<int> ReadVectorFromInput(SequenceFlavor flavor) {
    Vector<int> vector(flavor);
    int size = ReadInt("Size: ");
    for (int i = 0; i < size; ++i) {
        vector.AppendCoordinate(ReadInt("Value: "));
    }
    return vector;
}

void RunDynamicArrayMenu() {
    DynamicArray<int> array;
    bool running = true;
    while (running) {
        cout << "\nDynamicArray<int>\n";
        cout << "1. Resize\n2. Set\n3. Get\n4. Print\n0. Back\n> ";
        int cmd = ReadInt("");
        switch (cmd) {
            case 1:
                array.Resize(ReadInt("New size: "));
                break;
            case 2: {
                int index = ReadInt("Index: ");
                int value = ReadInt("Value: ");
                array.Set(index, value);
                break;
            }
            case 3:
                cout << array.Get(ReadInt("Index: ")) << endl;
                break;
            case 4:
                cout << "[";
                for (int i = 0; i < array.GetSize(); ++i) {
                    if (i > 0) {
                        cout << ", ";
                    }
                    cout << array.Get(i);
                }
                cout << "]\n";
                break;
            case 0:
                running = false;
                break;
            default:
                cout << "Unknown command\n";
        }
    }
}

void RunLinkedListMenu() {
    LinkedList<int> list;
    bool running = true;
    while (running) {
        cout << "\nLinkedList<int>\n";
        cout << "1. Append\n2. Prepend\n3. InsertAt\n4. RemoveAt\n5. Get\n6. Print\n0. Back\n> ";
        int cmd = ReadInt("");
        switch (cmd) {
            case 1:
                list.Append(ReadInt("Value: "));
                break;
            case 2:
                list.Prepend(ReadInt("Value: "));
                break;
            case 3: {
                int value = ReadInt("Value: ");
                int index = ReadInt("Index: ");
                list.InsertAt(value, index);
                break;
            }
            case 4:
                list.RemoveAt(ReadInt("Index: "));
                break;
            case 5:
                cout << list.Get(ReadInt("Index: ")) << endl;
                break;
            case 6:
                cout << "[";
                for (int i = 0; i < list.GetLength(); ++i) {
                    if (i > 0) {
                        cout << ", ";
                    }
                    cout << list.Get(i);
                }
                cout << "]\n";
                break;
            case 0:
                running = false;
                break;
            default:
                cout << "Unknown command\n";
        }
    }
}

template <class TSequence>
void SequenceMenu(const std::string& title) {
    TSequence seq;
    bool running = true;
    while (running) {
        cout << "\n" << title << "\n";
        cout << "1. Append\n2. Prepend\n3. InsertAt\n4. Get\n5. Print\n6. Map x2\n7. Where even\n8. Reduce sum\n9. TryGetFirst > x\n0. Back\n> ";
        int cmd = ReadInt("");
        switch (cmd) {
            case 1: {
                Sequence<int>* updated = seq.Append(ReadInt("Value: "));
                if (updated != &seq) {
                    std::unique_ptr<Sequence<int>> holder(updated);
                    cout << "Returned immutable copy: ";
                    PrintIntSequence(*holder);
                }
                break;
            }
            case 2: {
                Sequence<int>* updated = seq.Prepend(ReadInt("Value: "));
                if (updated != &seq) {
                    std::unique_ptr<Sequence<int>> holder(updated);
                    cout << "Returned immutable copy: ";
                    PrintIntSequence(*holder);
                }
                break;
            }
            case 3: {
                int value = ReadInt("Value: ");
                int index = ReadInt("Index: ");
                Sequence<int>* updated = seq.InsertAt(value, index);
                if (updated != &seq) {
                    std::unique_ptr<Sequence<int>> holder(updated);
                    cout << "Returned immutable copy: ";
                    PrintIntSequence(*holder);
                }
                break;
            }
            case 4:
                cout << seq.Get(ReadInt("Index: ")) << endl;
                break;
            case 5:
                PrintIntSequence(seq);
                break;
            case 6: {
                std::unique_ptr<Sequence<int>> mapped(seq.template Map<int>([](const int& x) { return x * 2; }));
                PrintIntSequence(*mapped);
                break;
            }
            case 7: {
                std::unique_ptr<Sequence<int>> filtered(seq.Where([](const int& x) { return x % 2 == 0; }));
                PrintIntSequence(*filtered);
                break;
            }
            case 8:
                cout << seq.template Reduce<int>([](int acc, const int& x) { return acc + x; }, 0) << endl;
                break;
            case 9: {
                int limit = ReadInt("x = ");
                Option<int> found = seq.TryGetFirst([limit](const int& x) { return x > limit; });
                if (found.HasValue()) {
                    cout << "Found: " << found.Value() << endl;
                } else {
                    cout << "No element found\n";
                }
                break;
            }
            case 0:
                running = false;
                break;
            default:
                cout << "Unknown command\n";
        }
    }
}

void RunBitSequenceMenu() {
    BitSequence first;
    BitSequence second;
    int n = ReadInt("Length: ");
    cout << "Enter first sequence bits: ";
    for (int i = 0; i < n; ++i) {
        first.Append(Bit(ReadInt("")));
    }
    cout << "Enter second sequence bits: ";
    for (int i = 0; i < n; ++i) {
        second.Append(Bit(ReadInt("")));
    }

    std::unique_ptr<BitSequence> anded(first.BitwiseAnd(second));
    std::unique_ptr<BitSequence> ored(first.BitwiseOr(second));
    std::unique_ptr<BitSequence> xored(first.BitwiseXor(second));
    std::unique_ptr<BitSequence> notted(first.BitwiseNot());

    cout << "A      = "; PrintBitSequence(first);
    cout << "B      = "; PrintBitSequence(second);
    cout << "A AND B= "; PrintBitSequence(*anded);
    cout << "A OR B = "; PrintBitSequence(*ored);
    cout << "A XOR B= "; PrintBitSequence(*xored);
    cout << "NOT A  = "; PrintBitSequence(*notted);
}

void RunVectorMenu() {
    SequenceFlavor flavor = ReadFlavor(SequenceFlavor::Array);
    Vector<int> vector(flavor);
    bool running = true;
    while (running) {
        cout << "\nVector<int> based on " << ToString(vector.Flavor()) << "\n";
        cout << "1. Add coordinate\n2. Set coordinate\n3. Print coordinates\n4. Add vector\n5. Subtract vector\n";
        cout << "6. Multiply by scalar\n7. Dot product\n8. Norm\n9. Squared norm\n10. Create zero vector\n0. Back\n> ";
        int cmd = ReadInt("");
        switch (cmd) {
            case 1:
                vector.AppendCoordinate(ReadInt("Coordinate value: "));
                break;
            case 2: {
                int index = ReadInt("Coordinate index: ");
                int value = ReadInt("Coordinate value: ");
                vector.SetCoordinate(index, value);
                break;
            }
            case 3:
                cout << "v = " << vector << endl;
                break;
            case 4: {
                Vector<int> other = ReadVectorFromInput(vector.Flavor());
                cout << "v + u = " << vector.Add(other) << endl;
                break;
            }
            case 5: {
                Vector<int> other = ReadVectorFromInput(vector.Flavor());
                cout << "v - u = " << vector.Subtract(other) << endl;
                break;
            }
            case 6: {
                int scalar = ReadInt("Scalar: ");
                cout << "v * scalar = " << vector.MultiplyByScalar(scalar) << endl;
                break;
            }
            case 7: {
                Vector<int> other = ReadVectorFromInput(vector.Flavor());
                cout << "<v, u> = " << vector.DotProduct(other) << endl;
                break;
            }
            case 8:
                cout << "||v|| = " << vector.Norm() << endl;
                break;
            case 9:
                cout << "||v||^2 = " << vector.SquaredNorm() << endl;
                break;
            case 10: {
                int dimension = ReadInt("Dimension: ");
                vector = Vector<int>::Zero(dimension, vector.Flavor());
                cout << "v = " << vector << endl;
                break;
            }
            case 0:
                running = false;
                break;
            default:
                cout << "Unknown command\n";
        }
    }
}

void RunStackMenu() {
    SequenceFlavor flavor = ReadFlavor(SequenceFlavor::List);
    Stack<int> stack(flavor);
    bool running = true;
    while (running) {
        cout << "\nStack<int> based on " << ToString(stack.Flavor()) << "\n";
        cout << "1. Push\n2. Pop\n3. Top\n4. Print bottom->top\n5. Map x2\n6. Where even\n7. Reduce sum\n0. Back\n> ";
        int cmd = ReadInt("");
        switch (cmd) {
            case 1:
                stack.Push(ReadInt("Value: "));
                break;
            case 2:
                cout << "Popped: " << stack.Pop() << endl;
                break;
            case 3:
                cout << "Top: " << stack.Top() << endl;
                break;
            case 4:
                PrintCollection(stack, " <- top");
                break;
            case 5: {
                std::unique_ptr<Stack<int>> result(stack.Map<int>([](const int& x) { return x * 2; }, stack.Flavor()));
                PrintCollection(*result, " <- top");
                break;
            }
            case 6: {
                std::unique_ptr<Stack<int>> result(stack.Where([](const int& x) { return x % 2 == 0; }));
                PrintCollection(*result, " <- top");
                break;
            }
            case 7:
                cout << stack.Reduce<int>([](int acc, const int& x) { return acc + x; }, 0) << endl;
                break;
            case 0:
                running = false;
                break;
            default:
                cout << "Unknown command\n";
        }
    }
}

void RunQueueMenu() {
    SequenceFlavor flavor = ReadFlavor(SequenceFlavor::List);
    Queue<int> queue(flavor);
    bool running = true;
    while (running) {
        cout << "\nQueue<int> based on " << ToString(queue.Flavor()) << "\n";
        cout << "1. Enqueue\n2. Dequeue\n3. Front\n4. Print front->back\n5. Map x2\n6. Where even\n7. Reduce sum\n0. Back\n> ";
        int cmd = ReadInt("");
        switch (cmd) {
            case 1:
                queue.Enqueue(ReadInt("Value: "));
                break;
            case 2:
                cout << "Dequeued: " << queue.Dequeue() << endl;
                break;
            case 3:
                cout << "Front: " << queue.Front() << endl;
                break;
            case 4:
                PrintCollection(queue, " <- back");
                break;
            case 5: {
                std::unique_ptr<Queue<int>> result(queue.Map<int>([](const int& x) { return x * 2; }, queue.Flavor()));
                PrintCollection(*result, " <- back");
                break;
            }
            case 6: {
                std::unique_ptr<Queue<int>> result(queue.Where([](const int& x) { return x % 2 == 0; }));
                PrintCollection(*result, " <- back");
                break;
            }
            case 7:
                cout << queue.Reduce<int>([](int acc, const int& x) { return acc + x; }, 0) << endl;
                break;
            case 0:
                running = false;
                break;
            default:
                cout << "Unknown command\n";
        }
    }
}


void RunDequeMenu() {
    SequenceFlavor flavor = ReadFlavor(SequenceFlavor::List);
    Deque<int> deque(flavor);
    bool running = true;
    while (running) {
        cout << "\nDeque<int> based on " << ToString(deque.Flavor()) << "\n";
        cout << "1. PushFront\n2. PushBack\n3. PopFront\n4. PopBack\n5. Front\n6. Back\n";
        cout << "7. Print front->back\n8. Map x2\n9. Where even\n10. Reduce sum\n";
        cout << "11. Sort ascending\n12. Concat with another deque\n13. SubDeque\n14. Find subsequence\n15. Merge two sorted deques\n16. Clear\n0. Back\n> ";
        int cmd = ReadInt("");
        switch (cmd) {
            case 1:
                deque.PushFront(ReadInt("Value: "));
                break;
            case 2:
                deque.PushBack(ReadInt("Value: "));
                break;
            case 3:
                cout << "Popped front: " << deque.PopFront() << endl;
                break;
            case 4:
                cout << "Popped back: " << deque.PopBack() << endl;
                break;
            case 5:
                cout << "Front: " << deque.Front() << endl;
                break;
            case 6:
                cout << "Back: " << deque.Back() << endl;
                break;
            case 7:
                PrintCollection(deque, " <- back");
                break;
            case 8: {
                std::unique_ptr<Deque<int>> result(deque.Map<int>([](const int& x) { return x * 2; }, deque.Flavor()));
                PrintCollection(*result, " <- back");
                break;
            }
            case 9: {
                std::unique_ptr<Deque<int>> result(deque.Where([](const int& x) { return x % 2 == 0; }));
                PrintCollection(*result, " <- back");
                break;
            }
            case 10:
                cout << deque.Reduce<int>([](int acc, const int& x) { return acc + x; }, 0) << endl;
                break;
            case 11: {
                std::unique_ptr<Deque<int>> result(deque.Sort([](const int& a, const int& b) { return a < b; }));
                PrintCollection(*result, " <- sorted result");
                break;
            }
            case 12: {
                int count = ReadInt("Other deque size: ");
                Deque<int> other(deque.Flavor());
                for (int i = 0; i < count; ++i) {
                    other.PushBack(ReadInt("Value: "));
                }
                std::unique_ptr<Deque<int>> result(deque.Concat(other));
                PrintCollection(*result, " <- concatenated result");
                break;
            }
            case 13: {
                int start = ReadInt("Start index: ");
                int end = ReadInt("End index: ");
                std::unique_ptr<Deque<int>> result(deque.SubDeque(start, end));
                PrintCollection(*result, " <- subdeque result");
                break;
            }
            case 14: {
                int count = ReadInt("Subsequence size: ");
                Deque<int> pattern(deque.Flavor());
                for (int i = 0; i < count; ++i) {
                    pattern.PushBack(ReadInt("Value: "));
                }
                cout << "First occurrence index: " << deque.FindSubsequence(pattern) << endl;
                break;
            }
            case 15: {
                int leftCount = ReadInt("Left sorted deque size: ");
                Deque<int> left(deque.Flavor());
                for (int i = 0; i < leftCount; ++i) {
                    left.PushBack(ReadInt("Left value: "));
                }
                int rightCount = ReadInt("Right sorted deque size: ");
                Deque<int> right(deque.Flavor());
                for (int i = 0; i < rightCount; ++i) {
                    right.PushBack(ReadInt("Right value: "));
                }
                std::unique_ptr<Deque<int>> result(left.MergeSorted(right, [](const int& a, const int& b) { return a < b; }));
                PrintCollection(*result, " <- merged result");
                break;
            }
            case 16:
                deque.Clear();
                break;
            case 0:
                running = false;
                break;
            default:
                cout << "Unknown command\n";
        }
    }
}


void MenuAlgorithmTasks() {
    cout << "\nAvailable algorithmic tasks:\n";
    cout << "1. Count inversions by map-reduce\n";
    cout << "2. Count inversions by loops\n";
    cout << "3. Count inversions in one pass with helper list\n";
    cout << "4. Split sequence and make range\n";
    cout << "5. Filter prime numbers\n";
    cout << "6. Factorize a number into prime factors\n";
    cout << "7. Build sieve of Eratosthenes\n";
    cout << "8. Calculate factorial and Fibonacci sequence values\n";
    cout << "9. Build powerset and contiguous subsequences\n";
    cout << "10. Solve Tower of Hanoi\n";

    int values[] = {3, 1, 2, 5, 4};
    MutableArraySequence<int> sequence(values, 5);

    cout << "\nResults for sequence: ";
    PrintIntSequence(sequence);

    cout << "Inversions by map-reduce: " << AlgorithmTasks::CountInversionsMapReduce(sequence) << "\n";
    cout << "Inversions by loops: " << AlgorithmTasks::CountInversionsQuadratic(sequence) << "\n";
    cout << "Inversions by helper list: " << AlgorithmTasks::CountInversionsWithSortedHelper(sequence) << "\n";

    auto split = sequence.SplitAt(2);
    std::unique_ptr<Sequence<int>> left(split.first);
    std::unique_ptr<Sequence<int>> right(split.second);
    cout << "SplitAt(2), left = "; PrintIntSequence(*left);
    cout << "SplitAt(2), right = "; PrintIntSequence(*right);

    cout << "Range(1, 10): ";
    MutableArraySequence<int> range = AlgorithmTasks::Range(1, 10);
    PrintIntSequence(range);

    cout << "Primes in [1, 30]: ";
    MutableArraySequence<int> primes = AlgorithmTasks::PrimeNumbersInRange(1, 30);
    PrintIntSequence(primes);

    cout << "Prime factors of 84: ";
    MutableArraySequence<int> primeFactors = AlgorithmTasks::PrimeFactorize(84);
    PrintIntSequence(primeFactors);

    cout << "Sieve up to 30: ";
    MutableArraySequence<int> sieve = AlgorithmTasks::SieveOfEratosthenes(30);
    PrintIntSequence(sieve);

    cout << "Factorial(5): " << AlgorithmTasks::Factorial(5) << "\n";
    cout << "Fibonacci(10): " << AlgorithmTasks::Fibonacci(10) << "\n";

    int setValues[] = {1, 2, 3};
    MutableArraySequence<int> smallSet(setValues, 3);
    auto powerset = AlgorithmTasks::PowerSet(smallSet);
    auto subsequences = AlgorithmTasks::AllContiguousSubsequences(smallSet);
    cout << "Powerset size for [1,2,3]: " << powerset.GetLength() << "\n";
    cout << "Contiguous subsequences count for [1,2,3], including empty: " << subsequences.GetLength() << "\n";

    auto moves = AlgorithmTasks::SolveHanoi(3);
    cout << "Hanoi moves for 3 disks: " << moves.GetLength() << "\n";
    for (int i = 0; i < moves.GetLength(); ++i) {
        const auto move = moves.Get(i);
        cout << "disk " << move.disk << ": " << move.from << " -> " << move.to << "\n";
    }
}

void PrintBenchmarkRow(const std::string& operation,
                       long long arrayMicroseconds,
                       long long listMicroseconds) {
    cout << std::left << std::setw(28) << operation
         << std::right << std::setw(18) << arrayMicroseconds
         << std::setw(18) << listMicroseconds << "\n";
}

template <class TAction>
long long MeasureMicroseconds(const TAction& action) {
    auto started = std::chrono::high_resolution_clock::now();
    action();
    auto finished = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(finished - started).count();
}

void RunPerformanceBenchmark() {
    const int n = 5000;
    cout << "\nPerformance benchmark (" << n << " elements)\n";
    cout << std::left << std::setw(28) << "Operation"
         << std::right << std::setw(18) << "Array, microsec"
         << std::setw(18) << "List, microsec" << "\n";
    cout << std::string(64, '-') << "\n";

    long long arrayAppend = MeasureMicroseconds([&]() {
        MutableArraySequence<int> sequence;
        for (int i = 0; i < n; ++i) {
            sequence.Append(i);
        }
    });
    long long listAppend = MeasureMicroseconds([&]() {
        MutableListSequence<int> sequence;
        for (int i = 0; i < n; ++i) {
            sequence.Append(i);
        }
    });
    PrintBenchmarkRow("Append", arrayAppend, listAppend);

    long long arrayPrepend = MeasureMicroseconds([&]() {
        MutableArraySequence<int> sequence;
        for (int i = 0; i < n; ++i) {
            sequence.Prepend(i);
        }
    });
    long long listPrepend = MeasureMicroseconds([&]() {
        MutableListSequence<int> sequence;
        for (int i = 0; i < n; ++i) {
            sequence.Prepend(i);
        }
    });
    PrintBenchmarkRow("Prepend", arrayPrepend, listPrepend);

    MutableArraySequence<int> arraySequence;
    MutableListSequence<int> listSequence;
    for (int i = 0; i < n; ++i) {
        arraySequence.Append(i);
        listSequence.Append(i);
    }

    volatile int checksum = 0;
    long long arrayGet = MeasureMicroseconds([&]() {
        for (int i = 0; i < n; ++i) {
            checksum += arraySequence.Get(i);
        }
    });
    long long listGet = MeasureMicroseconds([&]() {
        for (int i = 0; i < n; ++i) {
            checksum += listSequence.Get(i);
        }
    });
    PrintBenchmarkRow("Get every index", arrayGet, listGet);

    long long arrayMap = MeasureMicroseconds([&]() {
        std::unique_ptr<Sequence<int>> mapped(arraySequence.Map<int>([](const int& x) { return x * 2; }));
        checksum += mapped->GetLength();
    });
    long long listMap = MeasureMicroseconds([&]() {
        std::unique_ptr<Sequence<int>> mapped(listSequence.Map<int>([](const int& x) { return x * 2; }));
        checksum += mapped->GetLength();
    });
    PrintBenchmarkRow("Map x2", arrayMap, listMap);

    long long arrayWhere = MeasureMicroseconds([&]() {
        std::unique_ptr<Sequence<int>> filtered(arraySequence.Where([](const int& x) { return x % 2 == 0; }));
        checksum += filtered->GetLength();
    });
    long long listWhere = MeasureMicroseconds([&]() {
        std::unique_ptr<Sequence<int>> filtered(listSequence.Where([](const int& x) { return x % 2 == 0; }));
        checksum += filtered->GetLength();
    });
    PrintBenchmarkRow("Where even", arrayWhere, listWhere);

    long long arrayReduce = MeasureMicroseconds([&]() {
        checksum += arraySequence.Reduce<int>([](int acc, const int& x) { return acc + x; }, 0);
    });
    long long listReduce = MeasureMicroseconds([&]() {
        checksum += listSequence.Reduce<int>([](int acc, const int& x) { return acc + x; }, 0);
    });
    PrintBenchmarkRow("Reduce sum", arrayReduce, listReduce);

    Vector<int> arrayVector(SequenceFlavor::Array);
    Vector<int> listVector(SequenceFlavor::List);
    for (int i = 0; i < n; ++i) {
        arrayVector.AppendCoordinate(i);
        listVector.AppendCoordinate(i);
    }
    long long vectorArrayDot = MeasureMicroseconds([&]() {
        checksum += arrayVector.DotProduct(arrayVector);
    });
    long long vectorListDot = MeasureMicroseconds([&]() {
        checksum += listVector.DotProduct(listVector);
    });
    PrintBenchmarkRow("Vector dot product", vectorArrayDot, vectorListDot);

    long long dequeArray = MeasureMicroseconds([&]() {
        Deque<int> deque(SequenceFlavor::Array);
        for (int i = 0; i < n; ++i) {
            if (i % 2 == 0) {
                deque.PushFront(i);
            } else {
                deque.PushBack(i);
            }
        }
        checksum += deque.Size();
    });
    long long dequeList = MeasureMicroseconds([&]() {
        Deque<int> deque(SequenceFlavor::List);
        for (int i = 0; i < n; ++i) {
            if (i % 2 == 0) {
                deque.PushFront(i);
            } else {
                deque.PushBack(i);
            }
        }
        checksum += deque.Size();
    });
    PrintBenchmarkRow("Deque push both ends", dequeArray, dequeList);

    cout << "Checksum: " << checksum << "\n";
    cout << "Note: timings depend on compiler, machine and current load.\n";
}

int main() {
    bool running = true;
    while (running) {
        try {
            cout << "\nLab work #3 menu\n";
            cout << "1. Run tests\n";
            cout << "2. DynamicArray menu\n";
            cout << "3. LinkedList menu\n";
            cout << "4. MutableArraySequence menu\n";
            cout << "5. ImmutableArraySequence menu\n";
            cout << "6. MutableListSequence menu\n";
            cout << "7. ImmutableListSequence menu\n";
            cout << "8. BitSequence menu\n";
            cout << "9. Vector menu\n";
            cout << "10. Stack menu\n";
            cout << "11. Queue menu\n";
            cout << "12. Deque menu\n";
            cout << "13. Performance menu\n";
            cout << "14. Algorithmic tasks\n";
            cout << "0. Exit\n> ";
            int cmd = ReadInt("");
            switch (cmd) {
                case 1: RunAllTests(); break;
                case 2: RunDynamicArrayMenu(); break;
                case 3: RunLinkedListMenu(); break;
                case 4: SequenceMenu<MutableArraySequence<int>>("MutableArraySequence<int>"); break;
                case 5: SequenceMenu<ImmutableArraySequence<int>>("ImmutableArraySequence<int>"); break;
                case 6: SequenceMenu<MutableListSequence<int>>("MutableListSequence<int>"); break;
                case 7: SequenceMenu<ImmutableListSequence<int>>("ImmutableListSequence<int>"); break;
                case 8: RunBitSequenceMenu(); break;
                case 9: RunVectorMenu(); break;
                case 10: RunStackMenu(); break;
                case 11: RunQueueMenu(); break;
                case 12: RunDequeMenu(); break;
                case 13: RunPerformanceBenchmark(); break;
                case 14: MenuAlgorithmTasks(); break;
                case 0: running = false; break;
                default: cout << "Unknown command\n"; break;
            }
        } catch (const std::exception& ex) {
            cout << "Error: " << ex.what() << endl;
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
    return 0;
}
