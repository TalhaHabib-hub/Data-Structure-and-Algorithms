#include <iostream>
using namespace std;

class Node {
public:
    char data;
    Node* nex_ptr;

    Node(char x) {
        data = x;
        nex_ptr = NULL;
    }
};

class linked_list {
    Node* str_ptr; // Points to the first node (the head).
    Node* end_ptr; // Points to the last node (the tail).

public:
    linked_list() {
        str_ptr = NULL;
        end_ptr = NULL;
    }

    linked_list(const linked_list&) = delete;
    linked_list& operator=(const linked_list&) = delete;

    // Free every node when the linked_list object is destroyed.
    ~linked_list() {
        Node* current = str_ptr;
        while (current != NULL) {
            Node* next = current->nex_ptr;
            delete current;
            current = next;
        }
    }

    // Insert at the beginning.
    void Inser_at_start(char y) {
        Node* node_1 = new Node(y);

        if (str_ptr == NULL) {
            str_ptr = node_1;
            end_ptr = node_1;
        } else {
            node_1->nex_ptr = str_ptr; // New node points to the old first node.
            str_ptr = node_1;          // The new node becomes the first node.
        }
    }

    // Insert at the end.
    void Insert_at_end(char j) {
        Node* node = new Node(j);

        if (str_ptr == NULL) {
            str_ptr = node;
            end_ptr = node;
        } else {
            end_ptr->nex_ptr = node; // Old last node points to the new node.
            end_ptr = node;          // The new node becomes the last node.
        }
    }

    // Insert at a 1-based position: position 1 means the beginning.
    // For example, position 3 in A -> B -> C inserts between B and C.
    bool Insert_at_position(char value, int position) {
        if (position < 1) {
            return false;
        }

        if (position == 1) {
            Inser_at_start(value);
            return true;
        }

        // Stop at the node immediately before the requested position.
        Node* previous = str_ptr;
        for (int current_position = 1;
             previous != NULL && current_position < position - 1;
             current_position++) {
            previous = previous->nex_ptr;
        }

        // No previous node means the position is beyond the end.
        if (previous == NULL) {
            return false;
        }

        Node* new_node = new Node(value);
        new_node->nex_ptr = previous->nex_ptr; // New node takes over previous's link.
        previous->nex_ptr = new_node;          // Previous now points to the new node.

        // If there was no node after previous, the new node is the tail.
        if (new_node->nex_ptr == NULL) {
            end_ptr = new_node;
        }

        return true;
    }

    // Delete the node at a 1-based position.
    bool Delete_at_position(int position) {
        if (position < 1 || str_ptr == NULL) {
            return false;
        }

        if (position == 1) {
            Node* node_to_delete = str_ptr;
            str_ptr = str_ptr->nex_ptr; // Move the head to the second node.

            if (str_ptr == NULL) {
                end_ptr = NULL; // The list is now empty.
            }

            delete node_to_delete;
            return true;
        }

        // Find the node immediately before the one to delete.
        Node* previous = str_ptr;
        for (int current_position = 1;
             previous != NULL && current_position < position - 1;
             current_position++) {
            previous = previous->nex_ptr;
        }

        if (previous == NULL || previous->nex_ptr == NULL) {
            return false; // The requested position does not exist.
        }

        Node* node_to_delete = previous->nex_ptr;
        previous->nex_ptr = node_to_delete->nex_ptr; // Skip over the deleted node.

        if (node_to_delete == end_ptr) {
            end_ptr = previous; // The previous node is now the tail.
        }

        delete node_to_delete;
        return true;
    }

    // Delete the first node whose data matches value.
    bool Delete_by_value(char value) {
        Node* current = str_ptr;
        Node* previous = NULL;

        while (current != NULL && current->data != value) {
            previous = current;
            current = current->nex_ptr;
        }

        if (current == NULL) {
            return false; // The value was not found.
        }

        if (previous == NULL) {
            str_ptr = current->nex_ptr; // The matching node was the head.
        } else {
            previous->nex_ptr = current->nex_ptr; // Link around the matching node.
        }

        if (current == end_ptr) {
            end_ptr = previous; // Keep the tail correct when deleting the last node.
        }

        delete current;
        return true;
    }

    void print() {
        for (Node* i = str_ptr; i != NULL; i = i->nex_ptr) {
            cout << i->data << " -> ";
        }
        cout << "NULL\n";
    }
};

int main() {
    linked_list object_1;

    object_1.Insert_at_end('A');
    object_1.Insert_at_end('B');
    object_1.Insert_at_end('C');
    cout << "Original list: ";
    object_1.print();

    // Position 3 puts X between B (position 2) and C (position 4).
    object_1.Insert_at_position('X', 3);
    cout << "After inserting X at position 3: ";
    object_1.print();

    object_1.Delete_at_position(2);
    cout << "After deleting position 2: ";
    object_1.print();

    object_1.Delete_by_value('C');
    cout << "After deleting the node containing C: ";
    object_1.print();
}
