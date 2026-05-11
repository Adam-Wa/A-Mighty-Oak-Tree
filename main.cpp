#include <iostream>
#include <string>
#include <vector>
#include "src/BinaryTree.hpp"

// Print a simple menu and return the user's choice.
int show_menu() {
    std::cout << "\n=== Mighty Oak Tree Menu ===\n";
    std::cout << "1. Add a root node\n";
    std::cout << "2. Add a left child to an existing node\n";
    std::cout << "3. Add a right child to an existing node\n";
    std::cout << "4. Traverse tree from root\n";
    std::cout << "5. Quit\n";
    std::cout << "Choice: ";

    int choice = 0;
    std::cin >> choice;
    std::cin.ignore();
    return choice;
}

// Print all node names with their index so the user can pick one.
void list_nodes(const std::vector<Node<Squirrel>*>& nodes) {
    if (nodes.empty()) {
        std::cout << "  (no nodes yet)\n";
        return;
    }
    for (size_t i = 0; i < nodes.size(); ++i) {
        std::cout << "  [" << i << "] " << nodes[i]->get_data()->get_name() << "\n";
    }
}

// Ask the user to pick a valid node index.
int pick_node(const std::vector<Node<Squirrel>*>& nodes) {
    list_nodes(nodes);
    std::cout << "Enter node number: ";
    int idx = 0;
    std::cin >> idx;
    std::cin.ignore();

    if (idx < 0 || idx >= static_cast<int>(nodes.size())) {
        std::cout << "Invalid selection.\n";
        return -1;
    }
    return idx;
}

// Recursively print the tree with indentation so the shape is visible.
void print_tree(Node<Squirrel>* node, int depth = 0) {
    if (node == nullptr) return;

    // Right child printed first so the tree reads naturally top-to-bottom.
    print_tree(node->right(), depth + 1);

    for (int i = 0; i < depth; ++i) std::cout << "    ";
    std::cout << node->get_data()->get_name() << "\n";

    print_tree(node->left(), depth + 1);
}

int main() {
    std::cout << "=== A Mighty Oak Tree ===\n";
    std::cout << "Build a binary tree of squirrels!\n";

    std::vector<Node<Squirrel>*> nodes;    // all created nodes
    std::vector<Squirrel*>       squirrels; // keep pointers for cleanup
    Node<Squirrel>*              root = nullptr;

    bool running = true;
    while (running) {
        int choice = show_menu();

        switch (choice) {

        case 1: { // ── Add root ─────────────────────────────────────────────
            if (root != nullptr) {
                std::cout << "A root already exists ("
                          << root->get_data()->get_name() << ").\n";
                break;
            }
            std::cout << "Enter squirrel name for root: ";
            std::string name;
            std::getline(std::cin, name);

            Squirrel* s = new Squirrel(name);
            Node<Squirrel>* node = new Node<Squirrel>(s);
            squirrels.push_back(s);
            nodes.push_back(node);
            root = node;

            std::cout << "Root node '" << name << "' created.\n";
            break;
        }

        case 2: { // ── Add left child ────────────────────────────────────────
            if (nodes.empty()) {
                std::cout << "No nodes exist yet. Add a root first.\n";
                break;
            }
            std::cout << "Select the parent node:\n";
            int idx = pick_node(nodes);
            if (idx == -1) break;

            Node<Squirrel>* parent = nodes[idx];
            if (parent->left() != nullptr) {
                std::cout << "'" << parent->get_data()->get_name()
                          << "' already has a left child ("
                          << parent->left()->get_data()->get_name() << ").\n";
                break;
            }

            std::cout << "Enter squirrel name for left child: ";
            std::string name;
            std::getline(std::cin, name);

            Squirrel* s = new Squirrel(name);
            Node<Squirrel>* child = new Node<Squirrel>(s);
            squirrels.push_back(s);
            nodes.push_back(child);

            parent->set_left(child);
            std::cout << "'" << name << "' attached as left child of '"
                      << parent->get_data()->get_name() << "'.\n";
            break;
        }

        case 3: { // ── Add right child ───────────────────────────────────────
            if (nodes.empty()) {
                std::cout << "No nodes exist yet. Add a root first.\n";
                break;
            }
            std::cout << "Select the parent node:\n";
            int idx = pick_node(nodes);
            if (idx == -1) break;

            Node<Squirrel>* parent = nodes[idx];
            if (parent->right() != nullptr) {
                std::cout << "'" << parent->get_data()->get_name()
                          << "' already has a right child ("
                          << parent->right()->get_data()->get_name() << ").\n";
                break;
            }

            std::cout << "Enter squirrel name for right child: ";
            std::string name;
            std::getline(std::cin, name);

            Squirrel* s = new Squirrel(name);
            Node<Squirrel>* child = new Node<Squirrel>(s);
            squirrels.push_back(s);
            nodes.push_back(child);

            parent->set_right(child);
            std::cout << "'" << name << "' attached as right child of '"
                      << parent->get_data()->get_name() << "'.\n";
            break;
        }

        case 4: { // ── Traverse / print tree ─────────────────────────────────
            if (root == nullptr) {
                std::cout << "Tree is empty.\n";
            } else {
                std::cout << "\n--- Tree (right branch on top) ---\n";
                print_tree(root);
                std::cout << "----------------------------------\n";
            }
            break;
        }

        case 5: // ── Quit ─────────────────────────────────────────────────────
            running = false;
            break;

        default:
            std::cout << "Invalid choice. Please enter 1-5.\n";
            break;
        }
    }

    // ── Clean up all heap memory ──────────────────────────────────────────────
    for (Node<Squirrel>* n : nodes)     delete n;
    for (Squirrel*       s : squirrels) delete s;

    std::cout << "\nGoodbye!\n";
    return 0;
}