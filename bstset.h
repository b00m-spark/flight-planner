#ifndef BSTSET_H
#define BSTSET_H
//fix
#include <iostream>

template <typename T>
class BSTSet
{
public:
    BSTSet();
    ~BSTSet();
    void insert(const T& value);

    class SetIterator
    {
    public:
        SetIterator(typename BSTSet::Node* start)
            :ptr(start)
        {
        }
        const T* get_and_advance();
    private:
        typename BSTSet::Node* ptr;
    };
    SetIterator find(const T& value) const;
    SetIterator find_first_not_smaller(const T& value) const;

private:
    struct Node
    {
        Node(T value)
            :val(value), left(nullptr), right(nullptr), parent(nullptr)
        {
        }
        T val;
        Node* left;
        Node* right;
        Node* parent;
    };
    void destructor(Node* p);
    Node* find(const T& value, Node* cur) const;

    Node* root;
};

template <typename T>
BSTSet<T>::BSTSet()
    :root(nullptr)
{
}

template <typename T>
void BSTSet<T>::destructor(Node* p)
{
    if (p == nullptr)
        return;
    destructor(p->left);
    destructor(p->right);
    delete p;
}

template <typename T>
BSTSet<T>::~BSTSet()
{
    destructor(root);
}

template <typename T>
void BSTSet<T>::insert(const T& value)
{
    Node* p = root;
    if (root == nullptr) {
        root = new Node(value);
        return;
    }
    while (true)
    {
        if (!(p->val < value || value < p->val))//if value == p->val
        {
            p->val = value;
            return;
        }
        else if (value < p->val)
        {
            if (p->left == nullptr) {
                p->left = new Node(value);
                p->left->parent = p;
                return;
            }
            p = p->left;
        }
        else if (p->val < value)
        {
            if (p->right == nullptr) {
                p->right = new Node(value);
                p->right->parent = p;
                return;
            }
            p = p->right;
        }
    }
}

template <typename T>
const T* BSTSet<T>::SetIterator::get_and_advance()
{
    if (ptr == nullptr)
        return nullptr;

    Node* p = ptr;
    const T* value = &(p->val);
    if (ptr->right != nullptr) //if ptr has a right child
    {
        ptr = ptr->right;
        while (ptr->left != nullptr)
            ptr = ptr->left;
        return value;
    }

    //now, ptr must have no right child

    while (true)
    {
        if (ptr->parent == nullptr) { //if ptr is root node
            ptr = nullptr;
            return value;
        }
        if (ptr->parent->left == ptr) { //go up the tree until ptr is the left child
            ptr = ptr->parent;
            break;
        }
        ptr = ptr->parent;
    }
    return value;
}

template <typename T>
typename BSTSet<T>::Node* BSTSet<T>::find(const T& value, Node* cur) const//ÎÊÌâ
{
    if (cur == nullptr)
        return nullptr;
    if (!(cur->val < value || value < cur->val)) // if cur->val == value
        return cur;

    if (cur->val < value)
        return find(value, cur->right);
    else //value < cur->val
        return find(value, cur->left);
}
template <typename T>
typename BSTSet<T>::SetIterator BSTSet<T>::find(const T& value) const
{
    Node* n = find(value, root);
    if (n == nullptr) // if value is not found
        return SetIterator(nullptr);
    return SetIterator(n);
}

template <typename T>
typename BSTSet<T>::SetIterator BSTSet<T>::find_first_not_smaller(const T& value) const {
    Node* cur = root;
    Node* greater = nullptr;

    while (cur != nullptr) {
        if (!(cur->val < value)) // found a potential greater value
        {
            greater = cur;
            cur = cur->left;  // try to find one even smaller
        }
        else {
            cur = cur->right;
        }
    }

    return SetIterator(greater);  // Return the first not-smaller node or nullptr
}

#endif