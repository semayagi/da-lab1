#include <cstdint>
#include <exception>
#include <fstream>
#include <iostream>
#include <limits>
#include <new>
#include <sstream>
#include <string>

namespace NDictionary {

enum Color { BLACK, RED };

class RBTree {
    struct Node {
        std::string key;
        std::uint64_t value;
        Color color;
        Node *l, *r;
        Node *parent;

        Node(const std::string& key_, std::uint64_t value_, Node *nil,
             Node *parent_, Color color_ = RED)
            : key(key_), value(value_), color(color_),
              l(nil), r(nil), parent(parent_) {}
    };

    Node *root;
    Node *nil;

    // Проверяем, что узел не является общим листом nil.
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

    // Оставил исходные случаи и вращения из моей первой версии.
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

    // Переставляем child на место удаляемого узла.
    void TransplantNode(Node *nodeToDelete, Node *child) {
        if (nodeToDelete == root) {
            root = child;
        } else {
            // Назначаем родителю его сына (правого или левого)
            // (если root, то у него нет родителя и назначать сына никому не надо)
            Node *&son = nodeToDelete == nodeToDelete->parent->l
                ? nodeToDelete->parent->l
                : nodeToDelete->parent->r;
            son = child;
        }
        // Назначаем сыну его родителя
        child->parent = nodeToDelete->parent;
    }

    // Минимум в поддереве — самый левый узел.
    Node *GetMin(Node *node) const {
        while (NodeExists(node->l))
            node = node->l;
        return node;
    }

    // Эти функции нужны, когда у удаляемого узла один ребёнок или нет детей.
    int GetChildrenCount(Node *node) const {
        int count = 0;
        if (NodeExists(node->l))
            ++count;
        if (NodeExists(node->r))
            ++count;
        return count;
    }

    // Исправляем лишний чёрный цвет после удаления чёрного узла.
    void BalanceTreeAfterRemoval(Node *node) {
        while (node != root && node->color == BLACK) {
            Node *brother;
            if (node == node->parent->l) {
                brother = node->parent->r;

                // Красный брат: поворачиваем и дальше рассматриваем чёрного брата.
                if (brother->color == RED) {
                    brother->color = BLACK;
                    node->parent->color = RED;
                    LeftRotate(node->parent);
                    brother = node->parent->r;
                }

                // Дети брата чёрные: переносим лишний цвет на родителя.
                if (brother->l->color == BLACK && brother->r->color == BLACK) {
                    if (brother != nil)
                        brother->color = RED;
                    node = node->parent;
                } else {
                    // Ближний племянник красный, дальний чёрный.
                    if (brother->r->color == BLACK) {
                        brother->l->color = BLACK;
                        brother->color = RED;
                        RightRotate(brother);
                        brother = node->parent->r;
                    }

                    // Дальний племянник красный — завершаем поворотом.
                    brother->color = node->parent->color;
                    node->parent->color = BLACK;
                    brother->r->color = BLACK;
                    LeftRotate(node->parent);
                    node = root;
                }
            } else {
                // Для правой стороны случаи те же, только зеркальные.
                brother = node->parent->l;
                if (brother->color == RED) {
                    brother->color = BLACK;
                    node->parent->color = RED;
                    RightRotate(node->parent);
                    brother = node->parent->l;
                }

                if (brother->r->color == BLACK && brother->l->color == BLACK) {
                    if (brother != nil)
                        brother->color = RED;
                    node = node->parent;
                } else {
                    if (brother->l->color == BLACK) {
                        brother->r->color = BLACK;
                        brother->color = RED;
                        LeftRotate(brother);
                        brother = node->parent->l;
                    }

                    brother->color = node->parent->color;
                    node->parent->color = BLACK;
                    brother->l->color = BLACK;
                    RightRotate(node->parent);
                    node = root;
                }
            }
        }

        // После исправления оба sentinel и корень чёрные.
        // В простейшем случае: у чёрной ноды один красный ребёнок, после того, как мы поставили красного ребёнка на место родителя, 
        // остаётся лишь перекрасить его в чёрный. Весь цикл пропускается, т.к. условие node->color == BLACK не выполняется, а перекрас в чёрный выполняется ниже
        node->color = BLACK;
        nil->color = BLACK;
    }

    Node *FindNode(const std::string& key) const {
        Node *node = root;
        while (node != nil && node->key != key) {
            if (key < node->key)
                node = node->l;
            else
                node = node->r;
        }
        return node;
    }

    void DeleteSubtree(Node *node) {
        if (node == nil)
            return;
        DeleteSubtree(node->l);
        DeleteSubtree(node->r);
        delete node;
    }

    static void WriteU64(std::ostream& out, std::uint64_t value) {
        out.write(reinterpret_cast<const char*>(&value), sizeof(value));
    }

    static bool ReadU64(std::istream& in, std::uint64_t& value) {
        return static_cast<bool>(in.read(reinterpret_cast<char*>(&value), sizeof(value)));
    }

    // Ключи не зависят от регистра, поэтому в дереве храню их маленькими.
    static std::string NormalizeKey(const std::string& key) {
        std::string result = key;
        for (std::size_t i = 0; i < result.size(); ++i) {
            if (result[i] >= 'A' && result[i] <= 'Z')
                result[i] = static_cast<char>(result[i] - 'A' + 'a');
        }
        return result;
    }

    // Проверяем длину и что в ключе только английские буквы.
    static bool ValidKey(const std::string& key) {
        if (key.empty() || key.size() > 256)
            return false;
        for (std::size_t i = 0; i < key.size(); ++i) {
            char c = key[i];
            if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')))
                return false;
        }
        return true;
    }

    // Обходим дерево по порядку и записываем ключи по алфавиту.
    void WriteNodes(std::ostream& out, Node *node) const {
        if (node == nil)
            return;
        WriteNodes(out, node->l);
        std::uint16_t length = static_cast<std::uint16_t>(node->key.size());
        out.write(reinterpret_cast<const char*>(&length), sizeof(length));
        out.write(node->key.data(), length);
        WriteU64(out, node->value);
        WriteNodes(out, node->r);
    }

    // Число записей записывается в начале файла.
    std::uint64_t CountNodes(Node *node) const {
        if (node == nil)
            return 0;
        return 1 + CountNodes(node->l) + CountNodes(node->r);
    }

public:
    // main проверяет ключ до вызова операции дерева.
    static bool IsValidKey(const std::string& key) {
        return ValidKey(key);
    }

    // Все пустые дети указывают на один чёрный узел nil.
    RBTree() : root(nullptr), nil(nullptr) {
        nil = new Node("", 0, nullptr, nullptr, BLACK);
        nil->l = nil;
        nil->r = nil;
        nil->parent = nil;
        root = nil;
    }

    RBTree(const RBTree&) = delete;
    RBTree& operator=(const RBTree&) = delete;

    // Сначала удаляем обычные узлы, потом сам nil.
    ~RBTree() {
        DeleteSubtree(root);
        delete nil;
    }

    // Добавляем ключ в обычное место, затем восстанавливаем свойства дерева.
    bool Insert(const std::string& inputKey, std::uint64_t value) {
        std::string key = NormalizeKey(inputKey);
        Node *parent = nil;
        Node *node = root;
        while (node != nil) {
            parent = node;
            if (key < node->key)
                node = node->l;
            else if (key > node->key)
                node = node->r;
            else
                return false;
        }
        // Новый узел красный; цвет поправит BalanceTreeAfterInsertion.
        Node *added = new Node(key, value, nil, parent);
        if (parent == nil)
            root = added;
        else if (key < parent->key)
            parent->l = added;
        else
            parent->r = added;
        BalanceTreeAfterInsertion(added);
        return true;
    }

    bool Remove(std::string key) {
        key = NormalizeKey(key);
        // Сначала ищем узел, как в обычном дереве поиска.
        Node *node = root;
        while (NodeExists(node)) {
            if (key < node->key)
                node = node->l;
            else if (key > node->key)
                node = node->r;
            else
                break;
        }

        if (!NodeExists(node))
            return false;

        // Удаляем сам узел или его преемника, если детей два.
        Node *nodeToDelete = node;
        Color removedNodeColor = nodeToDelete->color;
        Node *child;
        
        // Физически удаляется только нода с 0 или 1 ребёнком
        if (GetChildrenCount(nodeToDelete) < 2) {
            child = NodeExists(nodeToDelete->l) ? nodeToDelete->l : nodeToDelete->r;
            TransplantNode(nodeToDelete, child);
        } else {
            Node *minNode = GetMin(nodeToDelete->r);
            nodeToDelete->key = minNode->key;
            nodeToDelete->value = minNode->value;

            // У minNode максимум 1 ребёнок - правый. Поэтому действуем, как в предыдущей ветке
            nodeToDelete = minNode;
            removedNodeColor = nodeToDelete->color;
            child = nodeToDelete->r;
            TransplantNode(nodeToDelete, child);
        }

        delete nodeToDelete;
        if (removedNodeColor == BLACK)
            BalanceTreeAfterRemoval(child);

        if (root != nil)
            root->parent = nil;
        nil->color = BLACK;
        nil->parent = nil;
        return true;
    }

    // Ищем нормализованный ключ и возвращаем число, которое с ним хранится.
    bool Find(const std::string& inputKey, std::uint64_t& value) const {
        Node *node = FindNode(NormalizeKey(inputKey));
        if (node == nil)
            return false;
        value = node->value;
        return true;
    }

    // Сохраняем количество элементов и пары ключ-значение.
    bool Save(const std::string& path) const {
        std::ofstream out(path.c_str(), std::ios::binary | std::ios::trunc);
        if (!out)
            return false;
            
        WriteU64(out, CountNodes(root));
        WriteNodes(out, root);
        out.close();
        return true;
    }

    // Загружаем элементы из файла.
    bool Load(const std::string& path) {
        std::ifstream in(path.c_str(), std::ios::binary);
        if (!in)
            return false;

        std::uint64_t count;
        if (!ReadU64(in, count))
            return false;

        DeleteSubtree(root);
        root = nil;

        for (std::uint64_t i = 0; i < count; ++i) {
            std::uint16_t length;
            if (!in.read(reinterpret_cast<char*>(&length), sizeof(length)))
                return false;
                
            if (length == 0 || length > 256)
                return false;

            std::string key(length, '\0');
            if (!in.read(&key[0], length))
                return false;

            std::uint64_t value;
            if (!ReadU64(in, value) || !ValidKey(key))
                return false;

            Insert(key, value);
        }
        return true;
    }
};

static bool ParseValue(const std::string& text, std::uint64_t& value) {
    if (text.empty())
        return false;
    try {
        size_t pos;
        value = std::stoull(text, &pos);
        return pos == text.length();
    } catch (...) {
        return false;
    }
}

} // namespace NDictionary

int main() {
    NDictionary::RBTree tree;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty())
            continue;
        std::istringstream input(line);
        std::string command;
        input >> command;

        if (command == "+") {
            std::string key, number;
            std::uint64_t value;
            if (!(input >> key >> number) ||
                !NDictionary::RBTree::IsValidKey(key) ||
                !NDictionary::ParseValue(number, value)) {
                std::cout << "ERROR: invalid add command\n";
            } else {
                std::cout << (tree.Insert(key, value) ? "OK" : "Exist") << '\n';
            }
        } else if (command == "-") {
            std::string key;
            if (!(input >> key) || !NDictionary::RBTree::IsValidKey(key)) {
                std::cout << "ERROR: invalid remove command\n";
            } else {
                std::cout << (tree.Remove(key) ? "OK" : "NoSuchWord") << '\n';
            }
        } else if (command == "!") {
            std::string operation, path;
            if (!(input >> operation >> path)) {
                std::cout << "ERROR: invalid file command\n";
            } else if (operation == "Save") {
                std::cout << (tree.Save(path) ? "OK" : "ERROR: cannot save file") << '\n';
            } else if (operation == "Load") {
                std::cout << (tree.Load(path) ? "OK" : "ERROR: cannot load file") << '\n';
            } else {
                std::cout << "ERROR: unknown file command\n";
            }
        } else {
            std::uint64_t value;
            if (!NDictionary::RBTree::IsValidKey(command)) {
                std::cout << "ERROR: invalid lookup command\n";
            } else if (tree.Find(command, value)) {
                std::cout << "OK: " << value << '\n';
            } else {
                std::cout << "NoSuchWord\n";
            }
        }
    }
    return 0;
}