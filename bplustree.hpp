#pragma once
#include <string>
#include <vector>
#include <iostream>

struct Persona {
    int DNI;
    std::string nombresApellidos;
    std::string nacionalidad;
    std::string lugarNacimiento;
    std::string direccion;
    std::string telefono;
    std::string correoElectronico;
    std::string estadoCivil;
};

struct Node {
    int t;
    int n;
    bool leaf;

    std::vector<int> keys;         // DNIs
    std::vector<Node*> children;   // hijos (solo internos)
    std::vector<Persona*> values;  // solo hojas

    Node* next;

    Node(int t_, bool leaf_);
};


class BPlusTree {
public:
    explicit BPlusTree(int t_);
    void insert(int key, Persona* value);
    Persona* search(int key);
    inline bool exists(int key);

    inline void deleteKey(int key);

    std::size_t visitFirstN(std::size_t N, bool print = true) const;

    Node* getRoot() const { return root; }

private:
    Node* root;
    int t;

    Node* createNode(bool leaf);
    void splitChild(Node* parent, int index, Node* child);
    void insertNonFull(Node* node, int key, Persona* value);
    Persona* search(Node* node, int key);

    //Helpers para borrar
    inline void deleteKeyHelper(Node* node, int key);
    inline int  findKey(Node* node, int key);
    inline void removeFromLeaf(Node* node, int idx);
    inline int  getPredecessor(Node* node, int idx);
    inline void fill(Node* node, int idx);
    inline void borrowFromPrev(Node* node, int idx);
    inline void borrowFromNext(Node* node, int idx);
    inline void merge(Node* node, int idx);
};


inline Node::Node(int t_, bool leaf_)
    : t(t_),
        n(0),
        leaf(leaf_),
        keys(2 * t_ - 1),
        children(leaf_ ? 0 : 2 * t_),
        values(leaf_ ? 2 * t_ - 1 : 0),
        next(nullptr)
{}

//Funciones del B+ Tree

inline BPlusTree::BPlusTree(int t_)
    : root(nullptr),
        t(t_)
{}

inline Node* BPlusTree::createNode(bool leaf)
{
    return new Node(t, leaf);
}

inline void BPlusTree::insertNonFull(Node* node, int key, Persona* value)
{
    int i = node->n - 1;

    if (node->leaf) {
        while (i >= 0 && node->keys[i] > key) {
            node->keys[i + 1]   = node->keys[i];
            node->values[i + 1] = node->values[i];
            --i;
        }
        node->keys[i + 1]   = key;
        node->values[i + 1] = value;
        node->n += 1;
    } else {
        while (i >= 0 && node->keys[i] > key) {
            --i;
        }
        ++i;

        if (node->children[i]->n == 2 * t - 1) {
            splitChild(node, i, node->children[i]);
            if (node->keys[i] < key) {
                ++i;
            }
        }
        insertNonFull(node->children[i], key, value);
    }
}

inline void BPlusTree::splitChild(Node* parent, int index, Node* child)
{
    int tt = child->t;
    Node* z = createNode(child->leaf);

    if (child->leaf) {
        //Hoja
        z->n = tt;

        for (int j = 0; j < tt; ++j) {
            z->keys[j]   = child->keys[j + (tt - 1)];
            z->values[j] = child->values[j + (tt - 1)];
        }

        child->n = tt - 1;

        z->next = child->next;
        child->next = z;

        parent->children.insert(parent->children.begin() + (index + 1), z);
        parent->keys.insert(parent->keys.begin() + index, z->keys[0]);
        parent->n += 1;
    } else {
        z->n = tt - 1;

        for (int j = 0; j < tt - 1; ++j) {
            z->keys[j] = child->keys[j + tt];
        }
        for (int j = 0; j < tt; ++j) {
            z->children[j] = child->children[j + tt];
        }

        child->n = tt - 1;

        parent->children.insert(parent->children.begin() + (index + 1), z);
        parent->keys.insert(parent->keys.begin() + index, child->keys[tt - 1]);
        parent->n += 1;
    }
}

inline void BPlusTree::insert(int key, Persona* value)
{
    if (root == nullptr) {
        root = createNode(true);
        root->keys[0]   = key;
        root->values[0] = value;
        root->n = 1;
        return;
    }

    if (root->n == 2 * t - 1) {
        Node* newRoot = createNode(false);
        newRoot->children[0] = root;
        splitChild(newRoot, 0, root);

        int i = 0;
        if (newRoot->keys[0] < key) {
            i = 1;
        }
        insertNonFull(newRoot->children[i], key, value);
        root = newRoot;
    } else {
        insertNonFull(root, key, value);
    }
}

inline bool BPlusTree::exists(int key) {
    return search(key) != nullptr;
}

inline Persona* BPlusTree::search(int key)
{
    return search(root, key);
}

inline Persona* BPlusTree::search(Node* node, int key)
{
    if (node == nullptr) return nullptr;

    int i = 0;
    while (i < node->n && key > node->keys[i]) {
        ++i;
    }

    if (node->leaf) {
        if (i < node->n && node->keys[i] == key) {
            return node->values[i];
        }
        return nullptr;
    }

    return search(node->children[i], key);
}

inline void BPlusTree::deleteKey(int key)
{
    if (root == nullptr) {
        return;
    }

    //Llamar a la función de ayuda para borrar la clave
    deleteKeyHelper(root, key);

    //Si la raíz se quedó sin claves y no es hoja,
    //hacemos que su primer hijo sea la nueva raíz
    if (root->n == 0 && !root->leaf) {
        Node* oldRoot = root;
        root = root->children[0];
        delete oldRoot;
    }
}

inline void BPlusTree::deleteKeyHelper(Node* node, int key)
{
    int idx = findKey(node, key);

    //Si la clave está presente en este nodo
    if (idx < node->n && node->keys[idx] == key) {
        if (node->leaf) {
            //Si el nodo es hoja, eliminar la clave directamente
            removeFromLeaf(node, idx);
        } else {
            //Si el nodo no es hoja, obtener el predecesor
            int predecessor = getPredecessor(node, idx);
            node->keys[idx] = predecessor;
            //Borrar el predecesor recursivamente
            deleteKeyHelper(node->children[idx], predecessor);
        }
    } else {
        //Si el nodo es hoja, la clave no está presente
        if (node->leaf) {
            std::cout << "DNI " << key << " no encontrado.\n";
            return;
        }

        bool isLastChild = (idx == node->n);

        //Si el hijo donde debe estar la clave tiene menos de t claves, llenarlo
        if (node->children[idx]->n < node->t) {   // o < this->t si prefieres
            fill(node, idx);
        }

        //Si el último hijo fue fusionado, llamar recursivamente en el (idx-1)-ésimo hijo
        if (isLastChild && idx > node->n) {
            deleteKeyHelper(node->children[idx - 1], key);
        } else {
            deleteKeyHelper(node->children[idx], key);
        }
    }
}

inline int BPlusTree::findKey(Node* node, int key)
{
    int idx = 0;
    while (idx < node->n && key > node->keys[idx]) {
        idx++;
    }
    return idx;
}

inline void BPlusTree::removeFromLeaf(Node* node, int idx)
{
    //Mover keys e values a la izquierda
    for (int i = idx + 1; i < node->n; ++i) {
        node->keys[i - 1]   = node->keys[i];
        node->values[i - 1] = node->values[i];
    }

    node->n--;
}

inline int BPlusTree::getPredecessor(Node* node, int idx)
{
    Node* curr = node->children[idx];
    while (!curr->leaf) {
        curr = curr->children[curr->n];
    }
    return curr->keys[curr->n - 1];
}

inline void BPlusTree::fill(Node* node, int idx)
{
    if (idx != 0 && node->children[idx - 1]->n >= node->t) {
        borrowFromPrev(node, idx);
    }
    else if (idx != node->n && node->children[idx + 1]->n >= node->t) {
        borrowFromNext(node, idx);
    }
    else {
        if (idx != node->n) {
            merge(node, idx);
        }
        else {
            merge(node, idx - 1);
        }
    }
}

inline void BPlusTree::borrowFromPrev(Node* node, int idx)
{
    Node* child   = node->children[idx];
    Node* sibling = node->children[idx - 1];

    if (child->leaf) {
        //Caso hoja
        //Desplazar keys y values de child una posición a la derecha
        for (int i = child->n - 1; i >= 0; --i) {
            child->keys[i + 1]   = child->keys[i];
            child->values[i + 1] = child->values[i];
        }

        //Pasar la última clave/valor del hermano izquierdo al inicio de child
        child->keys[0]   = sibling->keys[sibling->n - 1];
        child->values[0] = sibling->values[sibling->n - 1];

        //Actualizar la clave separadora en el padre:
        //en B+ tree, node->keys[idx-1] debe ser la primera clave del hijo derecho
        node->keys[idx - 1] = child->keys[0];

        //Actualizar contadores
        child->n   += 1;
        sibling->n -= 1;
    } else {
        //Caso interno
        //Mover claves del hijo una posición a la derecha
        for (int i = child->n - 1; i >= 0; --i) {
            child->keys[i + 1] = child->keys[i];
        }

        //Mover hijos del hijo una posición a la derecha
        for (int i = child->n; i >= 0; --i) {
            child->children[i + 1] = child->children[i];
        }

        //Poner la clave del padre en la primera posición del hijo
        child->keys[0] = node->keys[idx - 1];

        //Pasar el último hijo del sibling al hijo
        child->children[0] = sibling->children[sibling->n];

        //Mover la última clave del sibling al padre
        node->keys[idx - 1] = sibling->keys[sibling->n - 1];

        //Actualizar contadores
        child->n   += 1;
        sibling->n -= 1;
    }
}

inline void BPlusTree::borrowFromNext(Node* node, int idx)
{
    Node* child   = node->children[idx];
    Node* sibling = node->children[idx + 1];

    if (child->leaf) {
        //Caso hoja
        //Poner la primera clave/valor del hermano derecho al final de child
        child->keys[child->n]   = sibling->keys[0];
        child->values[child->n] = sibling->values[0];

        child->n   += 1;
        sibling->n -= 1;

        //Desplazar claves/valores del sibling una posición a la izquierda
        for (int i = 0; i < sibling->n; ++i) {
            sibling->keys[i]   = sibling->keys[i + 1];
            sibling->values[i] = sibling->values[i + 1];
        }

        //Actualizar la clave separadora en el padre:
        //en B+ tree, node->keys[idx] == primera clave del hijo derecho
        node->keys[idx] = sibling->keys[0];
    } else {
        //Caso interno
        //Poner la clave del padre al final del hijo
        child->keys[child->n] = node->keys[idx];

        //Pasar el primer hijo del sibling al final de child
        child->children[child->n + 1] = sibling->children[0];

        //La primera clave del sibling sube al padre
        node->keys[idx] = sibling->keys[0];

        //Desplazar claves del sibling una posición a la izquierda
        for (int i = 1; i < sibling->n; ++i) {
            sibling->keys[i - 1] = sibling->keys[i];
        }

        //Desplazar hijos del sibling una posición a la izquierda
        for (int i = 1; i <= sibling->n; ++i) {
            sibling->children[i - 1] = sibling->children[i];
        }

        //Actualizar contadores
        child->n   += 1;
        sibling->n -= 1;
    }
}

inline void BPlusTree::merge(Node* node, int idx)
{
    Node* child   = node->children[idx];
    Node* sibling = node->children[idx + 1];

    if (child->leaf)
    {
        //Copiar claves y valores del sibling al final de child
        for (int i = 0; i < sibling->n; ++i) {
            child->keys[child->n + i]   = sibling->keys[i];
            child->values[child->n + i] = sibling->values[i];
        }

        //Actualizar conteo
        child->n += sibling->n;

        //Ajustar la lista enlazada de hojas
        child->next = sibling->next;

        //Eliminar clave separadora del padre
        for (int i = idx + 1; i < node->n; ++i) {
            node->keys[i - 1] = node->keys[i];
        }

        //Mover los hijos en el padre
        for (int i = idx + 2; i <= node->n; ++i) {
            node->children[i - 1] = node->children[i];
        }

        //Actualizar número de claves del padre
        node->n -= 1;

        //Liberar sibling
        delete sibling;
    }
    else
    {
        //Insertar la clave separadora del padre en child
        child->keys[child->n] = node->keys[idx];

        //Copiar claves del sibling
        for (int i = 0; i < sibling->n; ++i) {
            child->keys[child->n + 1 + i] = sibling->keys[i];
        }

        //Copiar hijos del sibling
        for (int i = 0; i <= sibling->n; ++i) {
            child->children[child->n + 1 + i] = sibling->children[i];
        }

        //Actualizar conteo del hijo fusionado
        child->n += sibling->n + 1;

        //Mover claves en el padre
        for (int i = idx + 1; i < node->n; ++i) {
            node->keys[i - 1] = node->keys[i];
        }

        //Mover hijos en el padre
        for (int i = idx + 2; i <= node->n; ++i) {
            node->children[i - 1] = node->children[i];
        }

        //Actualizar número de claves del padre
        node->n -= 1;

        delete sibling;
    }
}

inline std::size_t BPlusTree::visitFirstN(std::size_t N, bool print) const {
    if (!root || N == 0) return 0;

    Node* curr = root;
    //Bajar a la hoja más izquierda
    while (!curr->leaf) {
        curr = curr->children[0];
    }

    std::size_t count = 0;

    while (curr && count < N) {
        for (int i = 0; i < curr->n && count < N; ++i) {
            Persona* p = curr->values[i];
            if (p && print) {
                std::cout << (count + 1) << ") "
                            << "DNI: " << p->DNI
                            << " | " << p->nombresApellidos
                            << " | " << p->correoElectronico
                            << " | " << p->estadoCivil
                            << "\n";
            }
            ++count;
        }
        curr = curr->next;
    }

    return count;
}
