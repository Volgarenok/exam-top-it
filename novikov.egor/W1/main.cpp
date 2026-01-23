#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>

bool addSequence(int*** allSequences, int** sequenceSizes, int* sequencesCount, int* sequencesCapacity, int* currentSequence, int currentSize) {
    if (*sequencesCount >= *sequencesCapacity) {
        int newCapacity = (*sequencesCapacity == 0) ? 4 : (*sequencesCapacity * 2);
        int** newSequences = new int*[newCapacity];
        int* newSizes = new int[newCapacity];
        if (newSequences == nullptr || newSizes == nullptr) {
            delete[] newSequences;
            delete[] newSizes;
            return false;
        }
        for (int i = 0; i < *sequencesCount; i++) {
            newSequences[i] = (*allSequences)[i];
            newSizes[i] = (*sequenceSizes)[i];
        }
        delete[] *allSequences;
        delete[] *sequenceSizes;
        *allSequences = newSequences;
        *sequenceSizes = newSizes;
        *sequencesCapacity = newCapacity;
    }
    int* sequenceCopy = new int[currentSize];
    if (sequenceCopy == nullptr) {
        return false;
    }
    for (int i = 0; i < currentSize; i++) {
        sequenceCopy[i] = currentSequence[i];
    }
    (*allSequences)[*sequencesCount] = sequenceCopy;
    (*sequenceSizes)[*sequencesCount] = currentSize;
    (*sequencesCount)++;
    return true;
}

void freeMemory(int** sequences, int* sequenceSizes, int count) {
    for (int i = 0; i < count; i++) {
        delete[] sequences[i];
    }
    delete[] sequences;
    delete[] sequenceSizes;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        std::cerr << "Invalid number of arguments" << std::endl;
        return 4;
    }

    char *trait = argv[1];

    bool sizeSupported = false;
    bool maxlnSupported = false;
    bool minlnSupported = false;

    if (strcmp(trait, "size") == 0) {
        sizeSupported = true;
    } else if (strcmp(trait, "maxln") == 0) {
        maxlnSupported = true;
    } else if (strcmp(trait, "minln") == 0) {
        minlnSupported = true;
    } else if (strcmp(trait, "all") == 0) {
        sizeSupported = true;
        maxlnSupported = true;
        minlnSupported = true;
    } else {
        std::cout << "<NOT SUPPORT>" << std::endl;
        return 0;
    }

    int** allSequences = nullptr;
    int* sequenceSizes = nullptr;
    int sequencesCount = 0;
    int sequencesCapacity = 0;

    int* currentSequence = nullptr;
    int currentSize = 0;
    int currentCapacity = 0;

    int value;
    bool inputEmpty = true;
    bool hasAnyElements = false;
    bool expectingSize = true;
    int expectedElements = 0;
    int elementsReadInCurrent = 0;
    int totalElements = 0;
    int maxSequenceSize = 0;
    int minSequenceSize = std::numeric_limits<int>::max();
    int currentSequenceSize = 0;

    while (std::cin >> value) {
        inputEmpty = false;

        if (expectingSize) {
            if (value < 0) {
                std::cerr << "Invalid sequence size" << std::endl;
                if (currentSequence != nullptr) delete[] currentSequence;
                freeMemory(allSequences, sequenceSizes, sequencesCount);
                return 2;
            }
            expectedElements = value;
            elementsReadInCurrent = 0;
            currentSequenceSize = 0;
            expectingSize = false;

            if (expectedElements == 0) {
                if (!addSequence(&allSequences, &sequenceSizes, &sequencesCount, &sequencesCapacity, currentSequence, currentSize)) {
                    std::cerr << "Memory allocation failed" << std::endl;
                    if (currentSequence != nullptr) delete[] currentSequence;
                    freeMemory(allSequences, sequenceSizes, sequencesCount);
                    return 1;
                }
                if (currentSequence != nullptr) {
                    delete[] currentSequence;
                    currentSequence = nullptr;
                }
                currentSize = 0;
                currentCapacity = 0;
                expectingSize = true;
            } else {
                if (currentSequence != nullptr) {
                    delete[] currentSequence;
                }
                currentSequence = new int[expectedElements];
                if (currentSequence == nullptr) {
                    std::cerr << "Memory allocation failed" << std::endl;
                    freeMemory(allSequences, sequenceSizes, sequencesCount);
                    return 1;
                }
                currentSize = 0;
                currentCapacity = expectedElements;
            }
        } else {
            if (currentSequence == nullptr) {
                std::cerr << "Internal error: sequence not initialized" << std::endl;
                freeMemory(allSequences, sequenceSizes, sequencesCount);
                return 1;
            }
            currentSequence[currentSize] = value;
            currentSize++;
            elementsReadInCurrent++;
            totalElements++;
            currentSequenceSize++;
            hasAnyElements = true;

            if (elementsReadInCurrent >= expectedElements) {
                if (!addSequence(&allSequences, &sequenceSizes, &sequencesCount, &sequencesCapacity, currentSequence, currentSize)) {
                    std::cerr << "Memory allocation failed" << std::endl;
                    if (currentSequence != nullptr) delete[] currentSequence;
                    freeMemory(allSequences, sequenceSizes, sequencesCount);
                    return 1;
                }
                if (currentSequenceSize > maxSequenceSize) {
                    maxSequenceSize = currentSequenceSize;
                }
                if (currentSequenceSize < minSequenceSize) {
                    minSequenceSize = currentSequenceSize;
                }
                delete[] currentSequence;
                currentSequence = nullptr;
                currentSize = 0;
                currentCapacity = 0;
                expectingSize = true;
            }
        }
    }

    if (std::cin.fail() && !std::cin.eof()) {
        std::cerr << "Failed to read number" << std::endl;
        if (currentSequence != nullptr) delete[] currentSequence;
        freeMemory(allSequences, sequenceSizes, sequencesCount);
        return 2;
    }

    if (inputEmpty) {
        if (currentSequence != nullptr) delete[] currentSequence;
        freeMemory(allSequences, sequenceSizes, sequencesCount);
        std::cerr << "Empty input" << std::endl;
        return 6;
    }

    if (!expectingSize && elementsReadInCurrent < expectedElements) {
        std::cerr << "Incomplete sequence" << std::endl;
        if (currentSequence != nullptr) delete[] currentSequence;
        freeMemory(allSequences, sequenceSizes, sequencesCount);
        return 7;
    }

    if (!hasAnyElements && totalElements == 0) {
        if (currentSequence != nullptr) delete[] currentSequence;
        freeMemory(allSequences, sequenceSizes, sequencesCount);
        std::cerr << "No elements" << std::endl;
        return 3;
    }

    if (currentSequence != nullptr) {
        delete[] currentSequence;
    }

    if (strcmp(trait, "size") == 0 && sizeSupported) {
        std::cout << totalElements << std::endl;
    } else if (strcmp(trait, "maxln") == 0 && maxlnSupported) {
        std::cout << maxSequenceSize << std::endl;
    } else if (strcmp(trait, "minln") == 0 && minlnSupported) {
        if (minSequenceSize == std::numeric_limits<int>::max()) {
            std::cout << 0 << std::endl;
        } else {
            std::cout << minSequenceSize << std::endl;
        }
    } else if (strcmp(trait, "all") == 0) {
        std::cout << totalElements << std::endl;
        std::cout << maxSequenceSize << std::endl;
        if (minSequenceSize == std::numeric_limits<int>::max()) {
            std::cout << 0 << std::endl;
        } else {
            std::cout << minSequenceSize << std::endl;
        }
    }

    freeMemory(allSequences, sequenceSizes, sequencesCount);
    return 0;
}