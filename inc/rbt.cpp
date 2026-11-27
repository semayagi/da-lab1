#include <iostream>
#include <string>
#include <cstdint>
namespace NDictionary {
    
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

        Node(
            const std::string& key,
            std::uint64_t value,
            Node *nil,
            Node *parent,
            Color color = RED
        )
            : key(key),
              value(value),
              color(color),
              l(nil),
              r(nil),
              parent(parent)
        {}
    };

    Node* root;
    Node* nil;

    bool NodeExists(const Node *node) const {
        return node != nil;
    }

    void LeftRotate(Node *node) {
        // Крутим влево:
        /*
            N            R
           / \    ->    /
          a   R        N
             /        / \
            b        a   b
        */
        Node *topNode = node->r; // topNode станет новым корнем данного поддерева
        Node *parent = node->parent;
        topNode->parent = parent;

        // Проверяем parent ноды и ставим ему детей
        if (NodeExists(parent)) {
            if (node == parent->l)
                parent->l = topNode;
            else
                parent->r = topNode;
        } else {
            root = topNode;
        }

        node->parent = topNode;
        node->r = topNode->l;   // Назначаем ноду b (левый сын R) правым сыном N
        if (NodeExists(node->r)) // Если нода b не nil, то надо указать, что её родитель теперь - нода N 
            node->r->parent = node;
        topNode->l = node;
    }

    void RightRotate(Node *node) {
        // Крутим вправо:
        /*
              N           R
             / \     ->    \
            R   a           N
             \             / \ 
              b           b   a         
             */
        Node *topNode = node->l; // topNode станет новым корнем данного поддерева
        Node *parent = node->parent;
        topNode->parent = parent;

        // Проверяем parent ноды и ставим ему детей
        if (NodeExists(parent)) {
            if (node == parent->l)
                parent->l = topNode;
            else
                parent->r = topNode;
        } else {
            root = topNode;
        }

        node->parent = topNode;
        node->l = topNode->r;   // Назначаем ноду b (правый сын R) левым сыном N
        if (NodeExists(node->l)) // Если нода b не nil, то надо указать, что её родитель теперь - нода N 
            node->l->parent = node;
        topNode->r = node;
    }

    void BalanceTreeAfterInsertion(Node *node) {
        if (node == root) {
            node->color = BLACK; // Например, мы вставили элемент в пустое дерево. Он рут и при этом красный. Надо поправить
            return;
        }

        Node *parent = node->parent;
        if (parent->color == BLACK) {
            return;
        }

        Node *grandparent = parent->parent;
        Node *uncle = grandparent->r;          // Изначально предполагаем, что наш дядя - правый сын деда
        if(parent == grandparent->r)     // Проверяем: может правый сын деда - это наш родитель?
            uncle = grandparent->l;            // Тогда дядя - это левый сын деда.

        // Случай I по лекции Макарова Н.К.
        if(uncle->color == RED) {
            parent->color = BLACK;
            uncle->color = BLACK;
            grandparent->color = RED;
            BalanceTreeAfterInsertion(grandparent);
            return;
        }

        // Цвет дяди - чёрный.
        if (parent == grandparent->l && node == parent->r) { // Случай II.2) - треугольник. Приводим к случаю II.1)
            LeftRotate(parent);
            // Теперь запускаемся от Parent:
            node = parent;
            parent = node->parent;
            // grandparent и uncle остались теми же
        }
        else if (parent == grandparent->r && node == parent->l) { 
            RightRotate(parent);
            node = parent;
            parent = node->parent;
        }

        // Случай II.1) - линия.
        grandparent->color = RED;
        parent->color = BLACK;
        if (parent == grandparent->l)
            RightRotate(grandparent);
        else
            LeftRotate(grandparent);
    }

    void BalanceTreeAfterRemoval(Node *node) {
        if (node->color == RED) {
            return;
        }
    }

    void DeleteSubtree(Node *node) {
        if (node == nil)
            return;

        DeleteSubtree(node->l);
        DeleteSubtree(node->r);

        delete node;
    }
    
public:
    RBTree() {
        nil = new Node("", 0, nullptr, nullptr, BLACK);

        nil->l = nil;
        nil->r = nil;
        nil->parent = nil;
        
        root = nil;
    }

    RBTree(const RBTree&) = delete;
    RBTree& operator=(const RBTree&) = delete;

    ~RBTree() {
        DeleteSubtree(root);
        delete nil;
    }    

    bool Insert(std::string key, std::uint64_t value) {
        Node *node = root;
        Node *parent = nil;
        while(NodeExists(node)) {
            parent = node;
            if (key < node->key) {
                node = node->l;
            }
            else if(key > node->key) {
                node = node->r;
            }
            else {  // ==
                std::cout << "Exist" << '\n';
                return false;
            }
        }
        node = new Node(key, value, nil, parent);
        if (parent == nil)
            root = node;
        else if (key < parent->key)
            parent->l = node;
        else
            parent->r = node;
        BalanceTreeAfterInsertion(node);
        return true;
    }

    bool Remove(std::string key) {
        Node *node = root;
        while(NodeExists(node)) {
            if (key < node->key) {
                node = node->l;
            }
            else if(key > node->key) {
                node = node->r;
            }
            else {  // ==
                Node *& son = node == node->parent->l ? node->parent->l : node->parent->r;
                // 0 детей
                if (node->l == nil && node->r == nil) {
                    if (node == root) {
                        root = nil;
                        return true;
                    }
                    else
                        son = nil;
                }
                // 1 ребёнок (левый)
                else if (!NodeExists(node->r)) {
                    son = node->l;
                    node->l->parent = node->parent;
                }
                // 1 ребёнок (правый)
                else if(!NodeExists(node->l)) {
                    son = node->r;
                    node->r->parent = node->parent;
                }
                // 2 ребёнка
                else {
                    // Ищем leftmost в правом subtree
                    Node *leftmost = node->r;
                    while(NodeExists(leftmost->l)) {
                        leftmost = leftmost->l;
                    }

                    // Сохраняем данные этой вершины в нашу ноду
                    node->key = leftmost->key;
                    node->value = leftmost->value;

                    // Удаляем эту вершнину
                    Node *& son_leftmost = leftmost == leftmost->parent->l ? leftmost->parent->l : leftmost->parent->r; // Leftmost может быть правым ребёнком, если мы сразу остановили поиск, лишь только отойдя вправо от node (у node->r нет левого ребёнка)
                    // 0 детей
                    if (leftmost->r == nil)
                        son_leftmost = nil;
                    // 1 ребёнок (правый)
                    else if(leftmost->l == nil) {
                        son_leftmost = leftmost->r;
                        leftmost->r->parent = leftmost->parent;
                    }
                    // 2-их детей у вершины не может быть, т.к. левого нет. Иначе мы бы взяли его как leftmost.
                }
                
                BalanceTreeAfterRemoval(node);
                return true;
            }
        }
   
        std::cout << "NoSuchWord" << '\n';
        return false;
    }
};

} // NDictionary

int main(void) {
    NDictionary::RBTree tree;
    return 0;
}