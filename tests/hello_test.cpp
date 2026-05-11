#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/BinaryTree.hpp"

TEST_CASE("Nodes are objects", "[node]") {

    Squirrel* s = new Squirrel("Acorn");
    Node<Squirrel>* node = new Node<Squirrel>(s);

    REQUIRE(node != nullptr);

    delete node;
    delete s;
}

TEST_CASE("A node stores a Squirrel and returns it via get_data", "[node]") {
    Squirrel* s = new Squirrel("Cheeks");
    Node<Squirrel>* node = new Node<Squirrel>(s);

    REQUIRE(node->get_data()->get_name() == "Cheeks");

    delete node;
    delete s;
}

TEST_CASE("set_left attaches a node as the left child", "[node][attachment]") {

    Squirrel* parent_sq = new Squirrel("Parent");
    Squirrel* child_sq  = new Squirrel("LeftChild");

    Node<Squirrel>* parent = new Node<Squirrel>(parent_sq);
    Node<Squirrel>* child  = new Node<Squirrel>(child_sq);

    parent->set_left(child);

    REQUIRE(parent->left() == child);
    REQUIRE(parent->left()->get_data()->get_name() == "LeftChild");

    delete child;
    delete parent;
    delete child_sq;
    delete parent_sq;
}

TEST_CASE("set_right attaches a node as the right child", "[node][attachment]") {

    Squirrel* parent_sq = new Squirrel("Parent");
    Squirrel* child_sq  = new Squirrel("RightChild");

    Node<Squirrel>* parent = new Node<Squirrel>(parent_sq);
    Node<Squirrel>* child  = new Node<Squirrel>(child_sq);

    parent->set_right(child);

    REQUIRE(parent->right() == child);
    REQUIRE(parent->right()->get_data()->get_name() == "RightChild");

    delete child;
    delete parent;
    delete child_sq;
    delete parent_sq;
}

TEST_CASE("left() and right() return nullptr when no children are set", "[node][traversal]") {

    Squirrel* s = new Squirrel("Lone Squirrel");
    Node<Squirrel>* node = new Node<Squirrel>(s);

    REQUIRE(node->left()  == nullptr);
    REQUIRE(node->right() == nullptr);

    delete node;
    delete s;
}

TEST_CASE("Tree can be traversed from root to leaves using left and right", "[traversal]") {

    Squirrel* root_sq  = new Squirrel("Cheeks");
    Squirrel* left_sq  = new Squirrel("Squeaks");
    Squirrel* right_sq = new Squirrel("Mr. Fluffy Butt");

    Node<Squirrel>* root       = new Node<Squirrel>(root_sq);
    Node<Squirrel>* left_node  = new Node<Squirrel>(left_sq);
    Node<Squirrel>* right_node = new Node<Squirrel>(right_sq);

    root->set_left(left_node);
    root->set_right(right_node);

    Node<Squirrel>* retrieved_left  = root->left();
    Node<Squirrel>* retrieved_right = root->right();

    REQUIRE(retrieved_left->get_data()->get_name()  == "Squeaks");
    REQUIRE(retrieved_right->get_data()->get_name() == "Mr. Fluffy Butt");

    REQUIRE(retrieved_left->left()   == nullptr);
    REQUIRE(retrieved_left->right()  == nullptr);
    REQUIRE(retrieved_right->left()  == nullptr);
    REQUIRE(retrieved_right->right() == nullptr);

    delete right_node;
    delete left_node;
    delete root;
    delete right_sq;
    delete left_sq;
    delete root_sq;
}

TEST_CASE("set_left overwrites an existing left child", "[node][attachment]") {
    Squirrel* parent_sq = new Squirrel("Root");
    Squirrel* first_sq  = new Squirrel("First");
    Squirrel* second_sq = new Squirrel("Second");

    Node<Squirrel>* parent = new Node<Squirrel>(parent_sq);
    Node<Squirrel>* first  = new Node<Squirrel>(first_sq);
    Node<Squirrel>* second = new Node<Squirrel>(second_sq);

    parent->set_left(first);
    parent->set_left(second);

    REQUIRE(parent->left()->get_data()->get_name() == "Second");

    delete second;
    delete first;
    delete parent;
    delete second_sq;
    delete first_sq;
    delete parent_sq;
}

TEST_CASE("set_right overwrites an existing right child", "[node][attachment]") {
    Squirrel* parent_sq = new Squirrel("Root");
    Squirrel* first_sq  = new Squirrel("First");
    Squirrel* second_sq = new Squirrel("Second");

    Node<Squirrel>* parent = new Node<Squirrel>(parent_sq);
    Node<Squirrel>* first  = new Node<Squirrel>(first_sq);
    Node<Squirrel>* second = new Node<Squirrel>(second_sq);

    parent->set_right(first);
    parent->set_right(second);

    REQUIRE(parent->right()->get_data()->get_name() == "Second");

    delete second;
    delete first;
    delete parent;
    delete second_sq;
    delete first_sq;
    delete parent_sq;
}

TEST_CASE("Multi-level traversal across three layers", "[traversal]") {
    //        A
    //       / \
    //      B   C
    //     /
    //    D
    Squirrel* a = new Squirrel("A");
    Squirrel* b = new Squirrel("B");
    Squirrel* c = new Squirrel("C");
    Squirrel* d = new Squirrel("D");

    Node<Squirrel>* nA = new Node<Squirrel>(a);
    Node<Squirrel>* nB = new Node<Squirrel>(b);
    Node<Squirrel>* nC = new Node<Squirrel>(c);
    Node<Squirrel>* nD = new Node<Squirrel>(d);

    nA->set_left(nB);
    nA->set_right(nC);
    nB->set_left(nD);

    REQUIRE(nA->left()->get_data()->get_name()         == "B");
    REQUIRE(nA->right()->get_data()->get_name()        == "C");
    REQUIRE(nA->left()->left()->get_data()->get_name() == "D");
    REQUIRE(nA->left()->right()                        == nullptr);
    REQUIRE(nA->right()->left()                        == nullptr);
    REQUIRE(nA->right()->right()                       == nullptr);

    delete nD;
    delete nC;
    delete nB;
    delete nA;
    delete d;
    delete c;
    delete b;
    delete a;
}

// A minimal non-Squirrel type to verify the template works with other classes.
class Acorn {
public:
    std::string label;
    explicit Acorn(std::string label) : label(label) {}
};

TEST_CASE("Generic Node<Acorn> stores and retrieves data", "[template]") {
    Acorn* a = new Acorn("big acorn");
    Node<Acorn>* node = new Node<Acorn>(a);

    REQUIRE(node->get_data()->label == "big acorn");
    REQUIRE(node->left()  == nullptr);
    REQUIRE(node->right() == nullptr);

    delete node;
    delete a;
}

TEST_CASE("Generic Node<Acorn> supports set_left and set_right", "[template]") {
    Acorn* root_a  = new Acorn("root");
    Acorn* left_a  = new Acorn("left");
    Acorn* right_a = new Acorn("right");

    Node<Acorn>* root       = new Node<Acorn>(root_a);
    Node<Acorn>* left_node  = new Node<Acorn>(left_a);
    Node<Acorn>* right_node = new Node<Acorn>(right_a);

    root->set_left(left_node);
    root->set_right(right_node);

    REQUIRE(root->left()->get_data()->label  == "left");
    REQUIRE(root->right()->get_data()->label == "right");

    delete right_node;
    delete left_node;
    delete root;
    delete right_a;
    delete left_a;
    delete root_a;
}

TEST_CASE("Node<Squirrel> and Node<Acorn> instances are independent", "[template]") {
    Squirrel* sq = new Squirrel("Fluffy");
    Acorn*    ac = new Acorn("tiny acorn");

    Node<Squirrel>* sq_node = new Node<Squirrel>(sq);
    Node<Acorn>*    ac_node = new Node<Acorn>(ac);

    REQUIRE(sq_node->get_data()->get_name() == "Fluffy");
    REQUIRE(ac_node->get_data()->label      == "tiny acorn");

    delete ac_node;
    delete sq_node;
    delete ac;
    delete sq;
}