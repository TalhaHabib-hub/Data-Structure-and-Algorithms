#include <iostream>

using namespace std;

const int ONE_MAX = 100;
const int TWO_ROWS = 3;
const int TWO_COLUMNS = 4;
const int THREE_PLANES = 2;
const int THREE_ROWS = 3;
const int THREE_COLUMNS = 3;

// ========================= 1D array operations =========================
// Practice - Printing and traversal:
// https://leetcode.com/problems/richest-customer-wealth/
void printOne(const int array[], int size) {
    cout << "[ ";
    for (int i = 0; i < size; ++i)
        cout << array[i] << ' ';
    cout << "]\n";
}

// Practice - Copying and merging arrays:
// https://leetcode.com/problems/merge-sorted-array/
void copyOne(const int source[], int destination[], int size) {
    for (int i = 0; i < size; ++i)
        destination[i] = source[i];
}

// Practice - Linear search:
// https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/
int linearSearchOne(const int array[], int size, int target) {
    for (int i = 0; i < size; ++i)
        if (array[i] == target)
            return i;
    return -1;
}

// Practice - Binary search:
// https://leetcode.com/problems/binary-search/
bool binarySearchOne(const int array[], int size, int target) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int middle = left + (right - left) / 2;
        if (array[middle] == target)
            return true;
        if (array[middle] < target)
            left = middle + 1;
        else
            right = middle - 1;
    }
    return false;
}

// Practice - Insertion:
// https://leetcode.com/problems/insert-delete-getrandom-o1/
void insertOne(int array[], int& size, int index, int value) {
    if (index < 0 || index > size || size >= ONE_MAX) {
        cout << "Invalid 1D insertion.\n";
        return;
    }
    for (int i = size; i > index; --i)
        array[i] = array[i - 1];
    array[index] = value;
    ++size;
}

// Practice - Deletion:
// https://leetcode.com/problems/remove-element/
void deleteOne(int array[], int& size, int index) {
    if (index < 0 || index >= size) {
        cout << "Invalid 1D deletion.\n";
        return;
    }
    for (int i = index; i < size - 1; ++i)
        array[i] = array[i + 1];
    --size;
}

// Practice - Reversing:
// https://leetcode.com/problems/reverse-string/
void reverseOne(int array[], int size) {
    for (int left = 0, right = size - 1; left < right;
         ++left, --right) {
        int temporary = array[left];
        array[left] = array[right];
        array[right] = temporary;
    }
}

// Practice - Sorting:
// https://leetcode.com/problems/sort-an-array/
void bubbleSortOne(int array[], int size) {
    for (int i = 0; i < size - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < size - i - 1; ++j) {
            if (array[j] > array[j + 1]) {
                int temporary = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temporary;
                swapped = true;
            }
        }
        if (!swapped)
            break;
    }
}

// Practice - Left/right rotation:
// https://leetcode.com/problems/rotate-array/
void leftRotateOne(int array[], int size, int positions) {
    if (size == 0)
        return;
    positions %= size;
    int copy[ONE_MAX];
    copyOne(array, copy, size);
    for (int i = 0; i < size; ++i)
        array[i] = copy[(i + positions) % size];
}

void rightRotateOne(int array[], int size, int positions) {
    if (size == 0)
        return;
    positions %= size;
    int copy[ONE_MAX];
    copyOne(array, copy, size);
    for (int i = 0; i < size; ++i)
        array[(i + positions) % size] = copy[i];
}

// Practice - Remove duplicates:
// https://leetcode.com/problems/remove-duplicates-from-sorted-array/
int removeDuplicatesOne(int array[], int size) {
    int resultSize = 0;
    for (int i = 0; i < size; ++i) {
        bool alreadyExists = false;
        for (int j = 0; j < resultSize; ++j) {
            if (array[i] == array[j]) {
                alreadyExists = true;
                break;
            }
        }
        if (!alreadyExists)
            array[resultSize++] = array[i];
    }
    return resultSize;
}

// Practice - Remove a value:
// https://leetcode.com/problems/remove-element/
int removeValueOne(int array[], int size, int value) {
    int resultSize = 0;
    for (int i = 0; i < size; ++i)
        if (array[i] != value)
            array[resultSize++] = array[i];
    return resultSize;
}

// Practice - Filtering / partitioning:
// https://leetcode.com/problems/move-zeroes/
int filterEvenOne(int source[], int sourceSize, int destination[]) {
    int destinationSize = 0;
    for (int i = 0; i < sourceSize; ++i)
        if (source[i] % 2 == 0)
            destination[destinationSize++] = source[i];
    return destinationSize;
}

// Practice - Minimum, maximum, sum, and average:
// https://leetcode.com/problems/maximum-subarray/
void showOneInformation(const int array[], int size) {
    cout << "\n1D information:\n";
    if (size == 0) {
        cout << "Array is empty.\n";
        return;
    }

    int minimum = array[0];
    int maximum = array[0];
    long long sum = 0;
    int evenCount = 0;

    for (int i = 0; i < size; ++i) {
        if (array[i] < minimum)
            minimum = array[i];
        if (array[i] > maximum)
            maximum = array[i];
        sum += array[i];
        if (array[i] % 2 == 0)
            ++evenCount;
    }

    cout << "Size: " << size << '\n';
    cout << "Minimum: " << minimum << '\n';
    cout << "Maximum: " << maximum << '\n';
    cout << "Sum: " << sum << '\n';
    cout << "Average: " << static_cast<double>(sum) / size << '\n';
    cout << "Even count: " << evenCount << '\n';
}

// ========================= 2D array operations =========================
// Practice - Flattening and reshaping:
// https://leetcode.com/problems/reshape-the-matrix/
void flattenTwo(const int array[TWO_ROWS][TWO_COLUMNS],
                int result[], int& size) {
    size = 0;
    for (int i = 0; i < TWO_ROWS; ++i)
        for (int j = 0; j < TWO_COLUMNS; ++j)
            result[size++] = array[i][j];
}

void reshapeTwo(const int flat[], int size,
                int array[TWO_ROWS][TWO_COLUMNS]) {
    int index = 0;
    for (int i = 0; i < TWO_ROWS; ++i)
        for (int j = 0; j < TWO_COLUMNS; ++j)
            array[i][j] = (index < size) ? flat[index++] : 0;
}

void printTwo(const char name[], const int array[TWO_ROWS][TWO_COLUMNS]) {
    cout << name << ":\n";
    for (int i = 0; i < TWO_ROWS; ++i) {
        cout << "  [ ";
        for (int j = 0; j < TWO_COLUMNS; ++j)
            cout << array[i][j] << ' ';
        cout << "]\n";
    }
}

// Practice - Updating and searching a 2D matrix:
// https://leetcode.com/problems/search-a-2d-matrix/
void updateTwo(int array[TWO_ROWS][TWO_COLUMNS],
               int row, int column, int value) {
    if (row >= 0 && row < TWO_ROWS &&
        column >= 0 && column < TWO_COLUMNS)
        array[row][column] = value;
    else
        cout << "Invalid 2D update position.\n";
}

// ========================= 3D array operations =========================
// Practice - 3D traversal is an extension of these 2D problems:
// https://leetcode.com/problems/reshape-the-matrix/
// https://leetcode.com/problems/spiral-matrix/
// https://leetcode.com/problems/search-a-2d-matrix/
void flattenThree(
    const int array[THREE_PLANES][THREE_ROWS][THREE_COLUMNS],
    int result[], int& size) {
    size = 0;
    for (int i = 0; i < THREE_PLANES; ++i)
        for (int j = 0; j < THREE_ROWS; ++j)
            for (int k = 0; k < THREE_COLUMNS; ++k)
                result[size++] = array[i][j][k];
}

void reshapeThree(const int flat[], int size,
                  int array[THREE_PLANES][THREE_ROWS][THREE_COLUMNS]) {
    int index = 0;
    for (int i = 0; i < THREE_PLANES; ++i)
        for (int j = 0; j < THREE_ROWS; ++j)
            for (int k = 0; k < THREE_COLUMNS; ++k)
                array[i][j][k] = (index < size) ? flat[index++] : 0;
}

void printThree(
    const char name[],
    const int array[THREE_PLANES][THREE_ROWS][THREE_COLUMNS]) {
    cout << name << ":\n";
    for (int i = 0; i < THREE_PLANES; ++i) {
        cout << "  Plane " << i << ":\n";
        for (int j = 0; j < THREE_ROWS; ++j) {
            cout << "    [ ";
            for (int k = 0; k < THREE_COLUMNS; ++k)
                cout << array[i][j][k] << ' ';
            cout << "]\n";
        }
    }
}

void updateThree(
    int array[THREE_PLANES][THREE_ROWS][THREE_COLUMNS],
    int plane, int row, int column, int value) {
    if (plane >= 0 && plane < THREE_PLANES &&
        row >= 0 && row < THREE_ROWS &&
        column >= 0 && column < THREE_COLUMNS)
        array[plane][row][column] = value;
    else
        cout << "Invalid 3D update position.\n";
}

void showAddressCalculation() {
    cout << "\nRow-major address calculation:\n";
    cout << "1D:  address(arr[i])\n";
    cout << "     = base + i * sizeof(int)\n";
    cout << "2D:  address(arr[i][j])\n";
    cout << "     = base + (i * columns + j) * sizeof(int)\n";
    cout << "3D:  address(arr[i][j][k])\n";
    cout << "     = base + (i * rows * columns\n";
    cout << "              + j * columns + k) * sizeof(int)\n";
    cout << "Example 1D arr[3] offset: "
         << 3 * static_cast<int>(sizeof(int)) << " bytes\n";
}

/*
LeetCode links for the operations used in main():

Traversal:
https://leetcode.com/problems/richest-customer-wealth/

Update:
https://leetcode.com/problems/spiral-matrix-ii/

Linear search:
https://leetcode.com/problems/find-all-numbers-disappeared-in-an-array/

Binary search:
https://leetcode.com/problems/binary-search/

Insertion:
https://leetcode.com/problems/merge-sorted-array/

Deletion:
https://leetcode.com/problems/remove-element/

Minimum, maximum, sum, average:
https://leetcode.com/problems/kids-with-the-greatest-number-of-candies/

Reverse:
https://leetcode.com/problems/reverse-string/

Sorting:
https://leetcode.com/problems/sort-an-array/

Left/right rotation:
https://leetcode.com/problems/rotate-array/

Copy and merge:
https://leetcode.com/problems/merge-sorted-array/

Remove duplicates:
https://leetcode.com/problems/remove-duplicates-from-sorted-array/

Remove a value:
https://leetcode.com/problems/remove-element/

Filter even values / partition values:
https://leetcode.com/problems/move-zeroes/

2D traversal and reshape:
https://leetcode.com/problems/reshape-the-matrix/

2D search and update:
https://leetcode.com/problems/search-a-2d-matrix/

2D rotation:
https://leetcode.com/problems/rotate-image/

3D: apply one index loop per additional dimension after learning
2D flattening and row-major traversal:
https://leetcode.com/problems/reshape-the-matrix/
*/

int main() {
    cout << "=== 1D ARRAY OPERATIONS ===\n";

    int array1D[ONE_MAX] = {10, 20, 30, 20, 40};
    int size1D = 5;
    cout << "Initial 1D: ";
    printOne(array1D, size1D);

    array1D[2] = 35;
    cout << "After direct update: ";
    printOne(array1D, size1D);

    cout << "Linear search for 20: "
         << linearSearchOne(array1D, size1D, 20) << '\n';

    bubbleSortOne(array1D, size1D);
    cout << "After bubble sorting: ";
    printOne(array1D, size1D);
    cout << "Binary search for 35: "
         << (binarySearchOne(array1D, size1D, 35) ? "found" : "not found")
         << '\n';

    insertOne(array1D, size1D, 2, 25);
    cout << "After insertion at index 2: ";
    printOne(array1D, size1D);

    deleteOne(array1D, size1D, 0);
    cout << "After deletion at index 0: ";
    printOne(array1D, size1D);

    reverseOne(array1D, size1D);
    cout << "After reversal: ";
    printOne(array1D, size1D);

    leftRotateOne(array1D, size1D, 2);
    cout << "After left rotation by 2: ";
    printOne(array1D, size1D);

    rightRotateOne(array1D, size1D, 1);
    cout << "After right rotation by 1: ";
    printOne(array1D, size1D);

    showOneInformation(array1D, size1D);

    int copied1D[ONE_MAX];
    copyOne(array1D, copied1D, size1D);
    cout << "Copied 1D: ";
    printOne(copied1D, size1D);

    int merged1D[ONE_MAX];
    int mergedSize = 0;
    for (int i = 0; i < size1D; ++i)
        merged1D[mergedSize++] = array1D[i];
    int secondArray[] = {50, 60};
    for (int i = 0; i < 2; ++i)
        merged1D[mergedSize++] = secondArray[i];
    cout << "Merged 1D: ";
    printOne(merged1D, mergedSize);

    int duplicateArray[] = {1, 2, 2, 3, 3, 3, 4};
    int duplicateSize = removeDuplicatesOne(duplicateArray, 7);
    cout << "After removing duplicates: ";
    printOne(duplicateArray, duplicateSize);

    duplicateSize = removeValueOne(duplicateArray, duplicateSize, 3);
    cout << "After removing value 3: ";
    printOne(duplicateArray, duplicateSize);

    int evenArray[ONE_MAX];
    int evenSize = filterEvenOne(duplicateArray, duplicateSize, evenArray);
    cout << "After even filtering: ";
    printOne(evenArray, evenSize);

    cout << "\n=== 2D ARRAY OPERATIONS ===\n";
    int array2D[TWO_ROWS][TWO_COLUMNS] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12}
    };
    printTwo("Initial 2D", array2D);

    updateTwo(array2D, 1, 2, 50);
    printTwo("After update arr[1][2]", array2D);

    int flat2D[ONE_MAX];
    int sizeFlat2D;
    flattenTwo(array2D, flat2D, sizeFlat2D);
    cout << "Row-major traversal: ";
    printOne(flat2D, sizeFlat2D);

    cout << "Linear search for 50: "
         << linearSearchOne(flat2D, sizeFlat2D, 50) << '\n';
    showOneInformation(flat2D, sizeFlat2D);

    reverseOne(flat2D, sizeFlat2D);
    reshapeTwo(flat2D, sizeFlat2D, array2D);
    printTwo("After reversal and reshape", array2D);

    insertOne(flat2D, sizeFlat2D, 2, 99);
    reshapeTwo(flat2D, sizeFlat2D, array2D);
    printTwo("After flat insertion at index 2", array2D);

    deleteOne(flat2D, sizeFlat2D, 4);
    reshapeTwo(flat2D, sizeFlat2D, array2D);
    printTwo("After flat deletion at index 4", array2D);

    bubbleSortOne(flat2D, sizeFlat2D);
    reshapeTwo(flat2D, sizeFlat2D, array2D);
    printTwo("After flat sorting", array2D);

    leftRotateOne(flat2D, sizeFlat2D, 2);
    reshapeTwo(flat2D, sizeFlat2D, array2D);
    printTwo("After flat left rotation", array2D);

    int copiedFlat2D[ONE_MAX];
    copyOne(flat2D, copiedFlat2D, sizeFlat2D);
    cout << "Copied 2D flat array: ";
    printOne(copiedFlat2D, sizeFlat2D);

    int mergedFlat2D[ONE_MAX];
    int mergedFlat2DSize = 0;
    for (int i = 0; i < sizeFlat2D; ++i)
        mergedFlat2D[mergedFlat2DSize++] = flat2D[i];
    mergedFlat2D[mergedFlat2DSize++] = 200;
    mergedFlat2D[mergedFlat2DSize++] = 300;
    cout << "Merged 2D flat array: ";
    printOne(mergedFlat2D, mergedFlat2DSize);

    int evenFlat2D[ONE_MAX];
    int evenFlat2DSize =
        filterEvenOne(flat2D, sizeFlat2D, evenFlat2D);
    cout << "Even values after 2D filtering: ";
    printOne(evenFlat2D, evenFlat2DSize);

    cout << "\n=== 3D ARRAY OPERATIONS ===\n";
    int array3D[THREE_PLANES][THREE_ROWS][THREE_COLUMNS] = {
        {
            {1, 2, 3},
            {4, 5, 6},
            {7, 8, 9}
        },
        {
            {10, 11, 12},
            {13, 14, 15},
            {16, 17, 18}
        }
    };
    printThree("Initial 3D", array3D);

    updateThree(array3D, 1, 1, 2, 55);
    printThree("After update arr[1][1][2]", array3D);

    int flat3D[ONE_MAX];
    int sizeFlat3D;
    flattenThree(array3D, flat3D, sizeFlat3D);
    cout << "Row-major traversal: ";
    printOne(flat3D, sizeFlat3D);

    cout << "Linear search for 55: "
         << linearSearchOne(flat3D, sizeFlat3D, 55) << '\n';
    showOneInformation(flat3D, sizeFlat3D);

    reverseOne(flat3D, sizeFlat3D);
    reshapeThree(flat3D, sizeFlat3D, array3D);
    printThree("After reversal and reshape", array3D);

    insertOne(flat3D, sizeFlat3D, 5, 99);
    reshapeThree(flat3D, sizeFlat3D, array3D);
    printThree("After flat insertion at index 5", array3D);

    deleteOne(flat3D, sizeFlat3D, 8);
    reshapeThree(flat3D, sizeFlat3D, array3D);
    printThree("After flat deletion at index 8", array3D);

    bubbleSortOne(flat3D, sizeFlat3D);
    reshapeThree(flat3D, sizeFlat3D, array3D);
    printThree("After flat sorting", array3D);

    rightRotateOne(flat3D, sizeFlat3D, 3);
    reshapeThree(flat3D, sizeFlat3D, array3D);
    printThree("After flat right rotation", array3D);

    sizeFlat3D = removeDuplicatesOne(flat3D, sizeFlat3D);
    reshapeThree(flat3D, sizeFlat3D, array3D);
    printThree("After duplicate removal", array3D);

    int evenFlat3D[ONE_MAX];
    int evenFlat3DSize =
        filterEvenOne(flat3D, sizeFlat3D, evenFlat3D);
    cout << "Even values after 3D filtering: ";
    printOne(evenFlat3D, evenFlat3DSize);

    int copiedFlat3D[ONE_MAX];
    copyOne(flat3D, copiedFlat3D, sizeFlat3D);
    cout << "Copied 3D flat array: ";
    printOne(copiedFlat3D, sizeFlat3D);

    int mergedFlat3D[ONE_MAX];
    int mergedFlat3DSize = 0;
    for (int i = 0; i < sizeFlat3D; ++i)
        mergedFlat3D[mergedFlat3DSize++] = flat3D[i];
    mergedFlat3D[mergedFlat3DSize++] = 200;
    mergedFlat3D[mergedFlat3DSize++] = 300;
    cout << "Merged 3D flat array: ";
    printOne(mergedFlat3D, mergedFlat3DSize);

    showAddressCalculation();

    cout << "\nAll operations completed using pure C++ arrays.\n";
    return 0;
}
