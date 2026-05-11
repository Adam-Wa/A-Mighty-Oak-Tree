#include <string>

class Squirrel {
private:
    std::string name;

public:
    Squirrel(std::string name) {
        this->name = name;
    }

    std::string get_name() {
        return this->name;
    }
};

template <typename T>
class Node {
private:
    T*       data;
    Node<T>* left_child;
    Node<T>* right_child;

public:
    // Constructor — takes a pointer to a T object; both children start nullptr.
    Node(T* data)
        : data(data),
          left_child(nullptr),
          right_child(nullptr)
    {}

    // Attach another node as the left child.
    void set_left(Node<T>* node) {
        left_child = node;
    }

    // Attach another node as the right child.
    void set_right(Node<T>* node) {
        right_child = node;
    }

    // Return the left child (nullptr if none).
    Node<T>* left() {
        return left_child;
    }

    // Return the right child (nullptr if none).
    Node<T>* right() {
        return right_child;
    }

    // Return the data stored in this node.
    T* get_data() {
        return data;
    }
};