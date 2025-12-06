/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 10/27/2025
 zbasler@pdx.edu
 DLL.h
 Assignment #2
 Purpose: Template Doubly Linked List and Node classes for storing obstacles.
*/

#ifndef DLL_H
#define DLL_H

#include <iostream>

template <typename Type>
class Node
{
protected:
    Type data;
    Node<Type>* next;
    Node<Type>* prev;

public:
    Node();
    Node(const Type& item);

    Type& get_data();
    const Type& get_data() const;

    Node<Type>*& get_next();
    void set_next(Node<Type>* n);

    Node<Type>*& get_prev();
    void set_prev(Node<Type>* p);
};

template <typename Type>
class DLL
{
protected:
    Node<Type>* head;
    Node<Type>* tail;

    // Recursive helper functions
    bool insert_at_head_helper(Node<Type>*& current, const Type& item);
    bool insert_at_tail_helper(Node<Type>*& current, const Type& item);
    int display_helper(Node<Type>* current) const;
    bool remove_helper(Node<Type>*& current, const Type& item);
    int remove_all_helper(Node<Type>*& current);
    bool copy_helper(Node<Type>* source_current);
    bool retrieve_helper(Node<Type>* current, const Type& item, Type& found) const;
    bool retrieve_by_index_helper(Node<Type>* current, int index, int& counter, Type& found) const;
    int count_helper(Node<Type>* current) const;

public:
    DLL();
    ~DLL();
    DLL(const DLL<Type>& source);
    DLL<Type>& operator=(const DLL<Type>& source);

    bool insert_at_head(const Type& item);
    bool insert_at_tail(const Type& item);
    bool remove(const Type& item);
    int remove_all();

    int display() const;

    bool retrieve(const Type& item, Type& found) const;
    bool retrieve(Type& found, int index) const;
    bool is_empty() const;
    int count() const;
};

#include "DLL.tpp"
#endif
