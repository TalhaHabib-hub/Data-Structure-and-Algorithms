#include <iostream>

/*
    LINKED LISTS: FROM THE FIRST IDEA TO MEMORY AND OPERATIONS

    Imagine a small task queue. Each task has an ID, and each task points to
    the next task. The tasks do not have to sit beside one another in memory:
    the links tell us how to travel through them.

    An array is like numbered seats in one row:
        index:   0       1       2
        value:  [10]    [20]    [30]

    A singly linked list is like a chain of notes:
        head -> [10 | next] -> [20 | next] -> [30 | nullptr]

    `head` is the address of the first node. Each node stores:
      1. data: the value we care about
      2. next: the address of the following node

    The last node's `next` is nullptr, which means "there is no next node."
    An empty list has head == nullptr.
*/

struct Node {
    int data;
    Node* next;
};

/*
    MEMORY: WHAT THESE POINTERS MEAN

    Suppose the program creates three nodes. A simplified picture could be:

       STACK (local variables)                 HEAP (dynamically allocated)
       +---------------------+                 +--------------------------+
       | head = 0xA100 ------|---------------> | 0xA100: data=10           |
       |                     |                 |         next = 0xB540 ----|---+
       | tail = 0xC220 ------|------------------------- ...               |   |
       +---------------------+                 +--------------------------+   |
                                                 +--------------------------+  |
                                      +--------->| 0xB540: data=20           |<-+
                                      |          |         next = 0xC220 ----|---+
                                      |          +--------------------------+   |
                                      |          +--------------------------+  |
                                      +----------| 0xC220: data=30           |<-+
                                                 |         next = nullptr    |
                                                 +--------------------------+

    The addresses above are made-up examples. Real addresses differ each run.
    A Node is requested with `new`, and its lifetime continues until `delete`.
    The local pointers `head`, `tail`, and `current` are pointer variables;
    they usually live in the current function's stack frame. The nodes created
    with `new` live in dynamically allocated storage (commonly called the heap).

    Important: C++ does NOT promise that heap nodes are physically adjacent.
    Their addresses can be scattered. The `next` pointers connect the nodes
    logically, even when the nodes are far apart in memory.

    Each node uses space for an int, a pointer, and possibly padding/alignment.
    The allocator may also use internal bookkeeping. Pointer size and exact
    layout depend on the machine, compiler, and runtime; do not assume a fixed
    number of bytes from this drawing.
*/

Node* createNode(int value) {
    return new Node{value, nullptr};
}

void printList(const Node* head) {
    std::cout << "head -> ";
    for (const Node* current = head; current != nullptr;
         current = current->next) {
        std::cout << '[' << current->data << "] -> ";
    }
    std::cout << "nullptr\n";
}

// Show real addresses from this run. Address values are not predictable.
void printMemoryView(const Node* head) {
    std::cout << "Node addresses for this run:\n";
    for (const Node* current = head; current != nullptr;
         current = current->next) {
        std::cout << "  node at " << static_cast<const void*>(current)
                  << ": data=" << current->data << ", next="
                  << static_cast<const void*>(current->next) << '\n';
    }
}

int listSize(const Node* head) {
    int count = 0;
    for (const Node* current = head; current != nullptr;
         current = current->next) {
        ++count;
    }
    return count;
}

Node* findNode(Node* head, int value) {
    for (Node* current = head; current != nullptr; current = current->next) {
        if (current->data == value) {
            return current;
        }
    }
    return nullptr;
}

/*
    INSERT AT THE FRONT

    Before: head -> [20] -> [30] -> nullptr
    Add 10:
      1. Make a new node whose next is the old head.
      2. Move head to the new node.
    After:  head -> [10] -> [20] -> [30] -> nullptr

    The `Node*& head` parameter is a reference to the caller's head pointer.
    This lets the function update the actual list, including when it was empty.
*/
void insertAtFront(Node*& head, Node*& tail, int value) {
    Node* newNode = createNode(value);
    newNode->next = head;
    head = newNode;

    if (tail == nullptr) {
        tail = newNode;
    }
}

/*
    APPEND AT THE END

    Keeping a tail pointer means we can reach the last node immediately.
    Without tail, finding the end first would require walking from head.
*/
void append(Node*& head, Node*& tail, int value) {
    Node* newNode = createNode(value);

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
        return;
    }

    tail->next = newNode;
    tail = newNode;
}

/*
    INSERT AFTER A NODE WE ALREADY HAVE

    If `position` is a valid node in this list, insertion takes constant time:
        newNode->next = position->next;
        position->next = newNode;
    Finding the position by value still takes a traversal.
*/
bool insertAfter(Node* position, int value, Node*& tail) {
    if (position == nullptr) {
        return false;
    }

    Node* newNode = createNode(value);
    newNode->next = position->next;
    position->next = newNode;

    if (tail == position) {
        tail = newNode;
    }
    return true;
}

/*
    DELETE THE FIRST NODE WITH A GIVEN VALUE

    We must reconnect the list before deleting the node. Save its address,
    bypass it, update tail if needed, and only then return its memory with
    `delete`. After delete, do not read through that old node pointer.
*/
bool eraseFirst(Node*& head, Node*& tail, int value) {
    Node* previous = nullptr;
    Node* current = head;

    while (current != nullptr && current->data != value) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr) {
        return false;
    }

    if (previous == nullptr) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    if (tail == current) {
        tail = previous;
    }

    delete current;
    return true;
}

/*
    REVERSE IN PLACE

    For each node, turn its arrow around. `previous` becomes the new next,
    `current` walks forward using the saved `nextNode`, and then the process
    repeats. No new list nodes are allocated.
*/
void reverseList(Node*& head, Node*& tail) {
    tail = head;
    Node* previous = nullptr;
    Node* current = head;

    while (current != nullptr) {
        Node* nextNode = current->next;
        current->next = previous;
        previous = current;
        current = nextNode;
    }

    head = previous;
}

/*
    CLEAN UP

    Every node created with `new` must eventually be released with `delete`.
    Save the next address before deleting the current node: after delete,
    reading current->next would access an object whose lifetime has ended.
*/
void clearList(Node*& head, Node*& tail) {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }

    head = nullptr;
    tail = nullptr;
}

/*
    COMMON POINTER AND MEMORY BUGS

    Memory leak:
      If a node is removed from the chain without `delete`, its address may
      become unreachable, so the program can no longer release that node.

    Dangling pointer:
      A pointer still holds an old address after the object at that address
      was deleted. Do not dereference it. Set your own pointer to nullptr
      when appropriate.

    Lost list:
      Overwriting the only head pointer without first saving/using it can
      leave every node unreachable and leak all of them.

    Double delete:
      Deleting the same node twice is invalid. Delete each allocated node once.

    `nullptr` is not a node. It is the special value meaning "points to no
    object." Check for it before accessing `pointer->data` or `pointer->next`.
*/

/*
    PERFORMANCE: n is the number of nodes

    Operation                         Singly linked list
    Read the item at index i          O(n) - walk from head
    Search by value                   O(n)
    Insert at front                   O(1)
    Append with a tail pointer        O(1)
    Insert after a known node         O(1)
    Delete after finding the node     O(n) search, then O(1) relink
    Reverse                           O(n)
    Extra storage                     O(n) nodes, each with a next pointer

    Arrays/vectors offer fast indexing (typically O(1)) and usually better
    cache locality because elements are stored contiguously. A linked list
    is useful when links and frequent insertions/removals matter, especially
    when the relevant node is already known. It is not automatically faster:
    pointer storage, allocation work, and walking from node to node have costs.
*/

int main() {
    Node* taskHead = nullptr;
    Node* taskTail = nullptr;

    std::cout << "An empty list:\n";
    printList(taskHead);

    // Example: a simple queue of task IDs.
    append(taskHead, taskTail, 101);
    append(taskHead, taskTail, 102);
    append(taskHead, taskTail, 104);
    insertAtFront(taskHead, taskTail, 100);
    insertAfter(findNode(taskHead, 102), 103, taskTail);

    std::cout << "\nTask IDs after adding tasks:\n";
    printList(taskHead);
    std::cout << "Number of tasks: " << listSize(taskHead) << "\n\n";

    printMemoryView(taskHead);

    eraseFirst(taskHead, taskTail, 102);
    std::cout << "\nAfter completing task 102:\n";
    printList(taskHead);

    reverseList(taskHead, taskTail);
    std::cout << "\nAfter reversing the task order:\n";
    printList(taskHead);

    clearList(taskHead, taskTail);
    std::cout << "\nAfter clearing the list:\n";
    printList(taskHead);
    std::cout << "Empty-list head is nullptr: "
              << (taskHead == nullptr ? "yes" : "no") << '\n';

    return 0;
}