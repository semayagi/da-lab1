#include <iostream>
#include <string>
#include <cstdint>
namespace NDictionary {

const int INITIAL_CAPACITY = 64;
    
int main(void) {
    RBTree tree;
    return 0;
}

enum Color {
    BLACK = 0,
    RED = 1
};

class RBTree {
    struct Node {
        std::string key;
        std::uint64_t value;
        Color color;
        Node *l, *r, *parent;

        Node(std::string key, std::uint64_t value, Color color = RED, Node *parent = nullptr) {
            this->key = key;
            this->value = value;
            this->color = color;
            this->parent = parent;
        }
        // Плохо? Две сигнатуры отличаются лишь расположение необязательных параметров. Для того, чтобы можно было удобно использовать как в случаях, когда color нужен, а parent нет, так и наоборот.
        Node(std::string key, std::uint64_t value, Node *parent = nullptr, Color color = RED) {
            this->key = key;
            this->value = value;
            this->color = color;
            this->parent = parent;
        }
    };

    Node* root;
    Node* nil;
public:
    RBTree() {
        nil = new Node("", 0, BLACK);
    }

    void Fix(Node *node) {
        if (node->parent->color == BLACK) {
            return;
        }

        
    }

    void Insert(std::string key, std::uint64_t value) {
        Node *node = root;
        Node *parent;
        while(node != nullptr) {
            parent = node;
            if (node->key > key) {
                node = node->r;
            }
            else if(node->key < key) {
                node = node->l;
            }
            else {  // ==
                std::cout << "Exist" << '\n';
                return;
            }
        }
        node = new Node(key, value, parent);
        Fix(node);
    }
};

} // NDictionary