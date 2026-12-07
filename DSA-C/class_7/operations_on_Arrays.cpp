/*
Algorithm: a well defined computational procedure  that takes some value  as input and genertate some as  an output
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <iomanip>

using namespace std;

using Array1D = vector<int>;
using Array2D = vector<vector<int>>;
using Array3D = vector<vector<vector<int>>>;

// ========================= Common 1D operations =========================
void printArray(const Array1D& array) {
    cout << "[ ";
    for (int value : array)
        cout << value << ' ';
    cout << "]\n";
}

void printArray(const string& name, const Array1D& array) {
    cout << name << ": ";
    printArray(array);
}

int linearSearch(const Array1D& array, int target) {
    for (size_t i = 0; i < array.size(); ++i)
        if (array[i] == target)
            return static_cast<int>(i);
    return -1;
}

bool binarySearch(const Array1D& array, int target) {
    size_t left = 0;
    size_t right = array.size();

    while (left < right) {
        size_t middle = left + (right - left) / 2;
        if (array[middle] == target)
            return true;
        if (array[middle] < target)
            left = middle + 1;
        else
            right = middle;
    }
    return false;
}

void insertAt(Array1D& array, size_t index, int value) {
    if (index > array.size()) {
        cout << "Invalid 1D insertion index.\n";
        return;
    }
    array.insert(array.begin() + static_cast<long>(index), value);
}

void deleteAt(Array1D& array, size_t index) {
    if (index >= array.size()) {
        cout << "Invalid 1D deletion index.\n";
        return;
    }
    array.erase(array.begin() + static_cast<long>(index));
}

void reverseArray(Array1D& array) {
    reverse(array.begin(), array.end());
}

void leftRotate(Array1D& array, size_t positions) {
    if (array.empty())
        return;
    positions %= array.size();
    rotate(array.begin(), array.begin() + static_cast<long>(positions),
           array.end());
}

void rightRotate(Array1D& array, size_t positions) {
    if (array.empty())
        return;
    positions %= array.size();
    rotate(array.rbegin(), array.rbegin() + static_cast<long>(positions),
           array.rend());
}

void removeDuplicates(Array1D& array) {
    Array1D uniqueValues;
    for (int value : array) {
        if (find(uniqueValues.begin(), uniqueValues.end(), value) ==
            uniqueValues.end())
            uniqueValues.push_back(value);
    }
    array = uniqueValues;
}

void removeValue(Array1D& array, int value) {
    array.erase(remove(array.begin(), array.end(), value), array.end());
}

void filterEven(Array1D& array) {
    array.erase(remove_if(array.begin(), array.end(),
                          [](int value) { return value % 2 != 0; }),
                array.end());
}

Array1D copyArray(const Array1D& source) {
    Array1D copy(source);
    return copy;
}

Array1D mergeArrays(const Array1D& first, const Array1D& second) {
    Array1D result = first;
    result.insert(result.end(), second.begin(), second.end());
    return result;
}

void arrayInformation(const string& name, const Array1D& array) {
    cout << '\n' << name << " information:\n";

    if (array.empty()) {
        cout << "Array is empty.\n";
        return;
    }

    int minimum = *min_element(array.begin(), array.end());
    int maximum = *max_element(array.begin(), array.end());
    long long sum = accumulate(array.begin(), array.end(), 0LL);
    int evenCount = count_if(array.begin(), array.end(),
                             [](int value) { return value % 2 == 0; });

    cout << "  Size: " << array.size() << '\n';
    cout << "  Minimum: " << minimum << '\n';
    cout << "  Maximum: " << maximum << '\n';
    cout << "  Sum: " << sum << '\n';
    cout << "  Average: " << fixed << setprecision(2)
         << static_cast<double>(sum) / array.size() << '\n';
    cout << "  Even count: " << evenCount << '\n';
}

// ========================= 2D array operations =========================
Array1D flatten(const Array2D& array) {
    Array1D result;
    for (const auto& row : array)
        result.insert(result.end(), row.begin(), row.end());
    return result;
}

Array2D reshapeTo2D(const Array1D& values, size_t columns) {
    if (columns == 0)
        return {};

    Array2D result;
    for (size_t i = 0; i < values.size(); i += columns)
        result.push_back(
            Array1D(values.begin() + static_cast<long>(i),
                    values.begin() +
                        static_cast<long>(min(values.size(), i + columns))));
    return result;
}

void printArray(const string& name, const Array2D& array) {
    cout << name << ":\n";
    for (const auto& row : array) {
        cout << "  [ ";
        for (int value : row)
            cout << value << ' ';
        cout << "]\n";
    }
}

void update(Array2D& array, size_t row, size_t column, int value) {
    if (row < array.size() && column < array[row].size())
        array[row][column] = value;
    else
        cout << "Invalid 2D update position.\n";
}

// ========================= 3D array operations =========================
Array1D flatten(const Array3D& array) {
    Array1D result;
    for (const auto& plane : array)
        for (const auto& row : plane)
            result.insert(result.end(), row.begin(), row.end());
    return result;
}

Array3D reshapeTo3D(const Array1D& values, size_t rows,
                    size_t columns) {
    if (rows == 0 || columns == 0)
        return {};

    Array3D result;
    size_t planeSize = rows * columns;
    size_t planes = (values.size() + planeSize - 1) / planeSize;
    for (size_t p = 0; p < planes; ++p) {
        Array2D plane;
        for (size_t r = 0; r < rows; ++r) {
            size_t start = p * planeSize + r * columns;
            if (start >= values.size())
                break;
            size_t finish = min(values.size(), start + columns);
            plane.push_back(
                Array1D(values.begin() + static_cast<long>(start),
                        values.begin() + static_cast<long>(finish)));
        }
        result.push_back(plane);
    }
    return result;
}

void printArray(const string& name, const Array3D& array) {
    cout << name << ":\n";
    for (size_t plane = 0; plane < array.size(); ++plane) {
        cout << "  Plane " << plane << ":\n";
        for (const auto& row : array[plane]) {
            cout << "    [ ";
            for (int value : row)
                cout << value << ' ';
            cout << "]\n";
        }
    }
}

void update(Array3D& array, size_t plane, size_t row,
            size_t column, int value) {
    if (plane < array.size() &&
        row < array[plane].size() &&
        column < array[plane][row].size())
        array[plane][row][column] = value;
    else
        cout << "Invalid 3D update position.\n";
}

void demonstrateAddressCalculation() {
    cout << "\nRow-major address calculation:\n";

    cout << "1D: address(arr[i]) = base + i * sizeof(int)\n";
    cout << "2D: address(arr[i][j]) = base + (i * columns + j) * sizeof(int)\n";
    cout << "3D: address(arr[i][j][k]) = base\n";
    cout << "     + (i * columns * depth + j * depth + k) * sizeof(int)\n";

    int array2D[3][4] = {};
    array2D[2][1] = 42;
    cout << "Example 2D arr[2][1] = " << array2D[2][1] << '\n';
}

int main() {
    cout << "=== 1D ARRAY OPERATIONS ===\n";
    Array1D array1D = {10, 20, 30, 20, 40};
    printArray("Initial 1D", array1D);

    array1D[2] = 35;
    printArray("After direct update", array1D);

    cout << "Linear search for 20: index "
         << linearSearch(array1D, 20) << '\n';

    sort(array1D.begin(), array1D.end());
    printArray("After sorting", array1D);
    cout << "Binary search for 35: "
         << (binarySearch(array1D, 35) ? "found" : "not found") << '\n';

    insertAt(array1D, 2, 25);
    printArray("After insertion at index 2", array1D);

    deleteAt(array1D, 0);
    printArray("After deletion at index 0", array1D);

    reverseArray(array1D);
    printArray("After reversal", array1D);

    leftRotate(array1D, 2);
    printArray("After left rotation by 2", array1D);
    rightRotate(array1D, 1);
    printArray("After right rotation by 1", array1D);

    arrayInformation("1D", array1D);

    Array1D copiedArray = copyArray(array1D);
    printArray("Copied 1D", copiedArray);

    Array1D secondArray = {50, 60};
    printArray("Merged 1D",
               mergeArrays(array1D, secondArray));

    Array1D uniqueArray = {1, 2, 2, 3, 3, 3, 4};
    removeDuplicates(uniqueArray);
    printArray("After removing duplicates", uniqueArray);

    removeValue(uniqueArray, 3);
    printArray("After removing value 3", uniqueArray);

    filterEven(uniqueArray);
    printArray("After even filtering", uniqueArray);

    cout << "\n=== 2D ARRAY OPERATIONS ===\n";
    Array2D array2D = {
        {1, 2, 3},
        {4, 5, 6}
    };
    printArray("Initial 2D", array2D);

    update(array2D, 1, 1, 50);
    printArray("After update arr[1][1]", array2D);

    Array1D flat2D = flatten(array2D);
    printArray("Row-major traversal", flat2D);

    cout << "Linear search for 50 in 2D: index "
         << linearSearch(flat2D, 50) << '\n';
    arrayInformation("2D flattened", flat2D);

    reverseArray(flat2D);
    array2D = reshapeTo2D(flat2D, 3);
    printArray("After reversing and reshaping", array2D);

    insertAt(flat2D, 2, 99);
    array2D = reshapeTo2D(flat2D, 3);
    printArray("After flat insertion at index 2", array2D);

    deleteAt(flat2D, 4);
    array2D = reshapeTo2D(flat2D, 3);
    printArray("After flat deletion at index 4", array2D);

    sort(flat2D.begin(), flat2D.end());
    array2D = reshapeTo2D(flat2D, 3);
    printArray("After sorting", array2D);

    leftRotate(flat2D, 2);
    array2D = reshapeTo2D(flat2D, 3);
    printArray("After left rotation", array2D);

    printArray("Copied 2D flat array", copyArray(flat2D));
    printArray("Merged 2D flat array",
               mergeArrays(flat2D, Array1D{200, 300}));

    Array1D filtered2D = flat2D;
    filterEven(filtered2D);
    printArray("Even values after 2D filtering", filtered2D);

    cout << "\n=== 3D ARRAY OPERATIONS ===\n";
    Array3D array3D = {
        {
            {1, 2, 3},
            {4, 5, 6}
        },
        {
            {7, 8, 9},
            {10, 11, 12}
        }
    };
    printArray("Initial 3D", array3D);

    update(array3D, 1, 0, 2, 55);
    printArray("After update arr[1][0][2]", array3D);

    Array1D flat3D = flatten(array3D);
    printArray("Row-major traversal", flat3D);

    cout << "Linear search for 55 in 3D: index "
         << linearSearch(flat3D, 55) << '\n';
    arrayInformation("3D flattened", flat3D);

    reverseArray(flat3D);
    array3D = reshapeTo3D(flat3D, 2, 3);
    printArray("After reversing and reshaping", array3D);

    insertAt(flat3D, 5, 99);
    array3D = reshapeTo3D(flat3D, 2, 3);
    printArray("After flat insertion at index 5", array3D);

    deleteAt(flat3D, 8);
    array3D = reshapeTo3D(flat3D, 2, 3);
    printArray("After flat deletion at index 8", array3D);

    sort(flat3D.begin(), flat3D.end());
    array3D = reshapeTo3D(flat3D, 2, 3);
    printArray("After sorting", array3D);

    rightRotate(flat3D, 3);
    array3D = reshapeTo3D(flat3D, 2, 3);
    printArray("After right rotation", array3D);

    removeDuplicates(flat3D);
    array3D = reshapeTo3D(flat3D, 2, 3);
    printArray("After duplicate removal", array3D);

    Array1D evenFiltered = flat3D;
    filterEven(evenFiltered);
    printArray("Even values after 3D filtering", evenFiltered);

    printArray("Copied 3D flat array", copyArray(flat3D));
    printArray("Merged 3D flat array",
               mergeArrays(flat3D, Array1D{200, 300}));

    demonstrateAddressCalculation();

    cout << "\nAll demonstrated array operations completed.\n";
    return 0;
}

/*
Array Operations
|
├── 1. Declaration
│   ├── int arr[5];
│   │   └── Creates an array of five integer elements.
│   ├── int arr[5] = {10, 20, 30, 40, 50};
│   │   └── Declares and initializes the array.
│   └── int arr[] = {10, 20, 30};
│       └── Compiler determines the array size automatically.
|
├── 2. Accessing Elements
│   ├── arr[0] → first element
│   ├── arr[4] → fifth element
│   ├── arr[index] → element at a valid index
│   └── Index range: 0 to n - 1
|
├── 3. Traversal
│   ├── Linear Traversal
│   │   └── Visits every element once.
│   │
│   ├── for (int i = 0; i < n; i++)
│   │   └── Standard forward traversal.
│   │
│   └── for (int i = n - 1; i >= 0; i--)
│       └── Reverse traversal.
|
├── 4. Input and Output
│   ├── Input
│   │   ├── cin >> arr[i]
│   │   └── Stores a value at index i.
│   │
│   └── Output
│       ├── cout << arr[i]
│       └── Displays the value at index i.
|
├── 5. Updating an Element
│   ├── arr[index] = newValue
│   └── Replaces the existing value.
|
├── 6. Searching
│   ├── Linear Search
│   │   ├── Checks elements sequentially.
│   │   ├── Time: O(n)
│   │   └── Suitable for unsorted arrays.
│   │
│   └── Binary Search
│       ├── Applies to sorted arrays.
│       ├── Compares the target with the middle element.
│       ├── Discards half of the remaining array each time.
│       └── Time: O(log n)
|
├── 7. Insertion
│   ├── At the End
│   │   ├── arr[n] = value
│   │   ├── Array size must permit the new element.
│   │   └── Time: O(1)
│   │
│   ├── At a Given Position
│   │   ├── Shift existing elements right.
│   │   ├── Place the new value at the target index.
│   │   └── Time: O(n)
│   │
│   └── At the Beginning
│       ├── Shift all elements one position right.
│       ├── Place the value at index 0.
│       └── Time: O(n)
|
├── 8. Deletion
│   ├── From the End
│   │   ├── Decrease the logical array size.
│   │   └── Time: O(1)
│   │
│   ├── From a Given Position
│   │   ├── Move later elements one position left.
│   │   ├── Decrease the logical array size.
│   │   └── Time: O(n)
│   │
│   └── From the Beginning
│       ├── Shift every remaining element left.
│       └── Time: O(n)
|
├── 9. Finding Information
│   ├── Maximum Element
│   │   └── Scans the array and tracks the largest value.
│   │
│   ├── Minimum Element
│   │   └── Scans the array and tracks the smallest value.
│   │
│   ├── Sum
│   │   └── Adds all element values.
│   │
│   ├── Average
│   │   └── Divides the sum by the number of elements.
│   │
│   └── Count
│       └── Counts elements matching a condition.
|
├── 10. Reversing
│   ├── Two-Pointer Method
│   │   ├── Start at the first and last indexes.
│   │   ├── Swap the elements.
│   │   └── Move both pointers toward the center.
│   │
│   └── Time: O(n)
|
├── 11. Sorting
│   ├── Bubble Sort
│   │   └── Repeatedly swaps adjacent elements.
│   │
│   ├── Selection Sort
│   │   └── Selects the minimum or maximum for each position.
│   │
│   ├── Insertion Sort
│   │   └── Inserts each element into its correct position.
│   │
│   └── STL Methods
│       └── sort(arr, arr + n)
|
├── 12. Rotation
│   ├── Left Rotation
│   │   └── Moves every element toward a lower index.
│   │
│   └── Right Rotation
│       └── Moves every element toward a higher index.
|
├── 13. Copying
│   ├── copy(arr1, arr1 + n, arr2)
│   │   └── Copies arr1 into arr2.
│   │
│   └── copy_n(arr1, n, arr2)
│       └── Copies a specified number of elements.
|
├── 14. Combining Arrays
│   ├── Merging
│   │   └── Combines two arrays into one array.
│   │
│   └── Concatenation
│       └── Adds all elements of the second array after the first.
|
├── 15. Removing and Filtering
│   ├── Remove Duplicate Values
│   ├── Remove a Particular Value
│   ├── Remove Even or Odd Elements
│   └── Filter Elements by a Condition
|
├── 16. STL Array Operations
│   ├── std::array
│   │   ├── Fixed-size array with C++ type safety.
│   │   ├── arr.size()
│   │   ├── arr.front()
│   │   ├── arr.back()
│   │   └── arr.at(index)
│   │
│   └── std::vector
│       ├── Dynamic array
│       ├── push_back()
│       ├── pop_back()
│       ├── insert()
│       ├── erase()
│       └── size()
|
└── 17. Multi-Dimensional Arrays
    ├── Two-Dimensional Array
    │   ├── int arr[rows][columns];
    │   ├── arr[row][column]
    │   └── Represented as rows and columns.
    │
    └── Traversal
        ├── Outer loop → rows
        └── Inner loop → columns


*/
