/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 10/27/2025
 zbasler@pdx.edu
 DLL.tpp
 Assignment #2
 Purpose: Template implementation file for Doubly Linked List.
 All operations are implemented recursively.
*/

using namespace std;

/*
 Function:Default Constructor
 Purpose: Initialize a Node with default values
 Input: None
 Output: A Node object with data initialized to default
 */
template <typename Type>
Node<Type>::Node() : data(), next(nullptr), prev(nullptr){}

/*
 Function: Parameterized Constructor
 Purpose: Initialize a Node with provided data
 Input: item
 Output: A Node object containing the provided data,
 */
template <typename Type>
Node<Type>::Node(const Type& item) : data(item), next(nullptr), prev(nullptr){}


//Getters and Setters
template <typename Type>
Type& Node<Type>::get_data() { return data; }

template <typename Type>
const Type& Node<Type>::get_data() const { return data; }

template <typename Type>
Node<Type>*& Node<Type>::get_next() { return next; }

template <typename Type>
void Node<Type>::set_next(Node<Type>* n) { next = n; }

template <typename Type>
Node<Type>*& Node<Type>::get_prev() { return prev; }

template <typename Type>
void Node<Type>::set_prev(Node<Type>* p) { prev = p; }

/*
 Function: Default Constructor
 Purpose: Initialize an empty Doubly Linked List
 Input: None
 Output: A DLL object with head and tail set to nullptr
 */
template <typename Type>
DLL<Type>::DLL() : head(nullptr), tail(nullptr){}

/*
 Function: Destructor
 Purpose: Destroy the DLL and free all dynamically allocated memory
 Input: None
 Output: All nodes removed and memory deallocated
 */
template <typename Type>
DLL<Type>::~DLL()
{
    remove_all();
}

/*
 Function:Copy Constructor
 Purpose: Create a deep copy of another DLL
 Input: source
 Output: A new DLL containing copies of all nodes from source
 */
template <typename Type>
DLL<Type>::DLL(const DLL<Type>& source) : head(nullptr), tail(nullptr)
{
    if(source.head)
    {
        copy_helper(source.head);
    }
}

/*
 Function: Assignment Operator
 Purpose: Perform deep copy assignment from another DLL
 Input: source
 Output: Reference to this DLL
 */
template <typename Type>
DLL<Type>& DLL<Type>::operator=(const DLL<Type>& source)
{
    if(this == &source)
    {
        return *this;
    }

    remove_all();

    if(source.head)
    {
        copy_helper(source.head);
    }

    return *this;
}

/*
 Function: insert_at_head(const Type& item)
 Purpose: Insert a new item at the head of the list
 Input: item
 Output: Returns true if insertion successful, false otherwise
 */
template <typename Type>
bool DLL<Type>::insert_at_head(const Type& item)
{
    return insert_at_head_helper(head, item);
}

/*
 Function: insert_at_head_helper(Node<Type>*& current, const Type& item)
 Purpose: Recursive helper function to insert at head
 Input: current, item
 Output: Returns true if insertion successful
 */
template <typename Type>
bool DLL<Type>::insert_at_head_helper(Node<Type>*& current, const Type& item)
{
    if(!current)
    {
        current = new Node<Type>(item);
        head = tail = current;
        return true;
    }

    Node<Type>* new_node = new Node<Type>(item);
    new_node->set_next(current);
    current->set_prev(new_node);
    current = new_node;
    head = current;

    return true;
}

/*
 Function: insert_at_tail(const Type& item)
 Purpose: Insert a new item at the tail of the list
 Input: item
 Output: Returns true if insertion successful, false otherwise
 */
template <typename Type>
bool DLL<Type>::insert_at_tail(const Type& item)
{
    return insert_at_tail_helper(head, item);
}

/*
 Function: insert_at_tail_helper(Node<Type>*& current, const Type& item)
 Purpose: Recursive helper function to insert at tail
 Input: current, item
 Output: Returns true if insertion successful
 */
template <typename Type>
bool DLL<Type>::insert_at_tail_helper(Node<Type>*& current, const Type& item)
{
    if(!current)
    {
        current = new Node<Type>(item);
        head = tail = current;
        return true;
    }

    if(!current->get_next())
    {
        Node<Type>* new_node = new Node<Type>(item);
        current->set_next(new_node);
        new_node->set_prev(current);
        tail = new_node;
        return true;
    }

    return insert_at_tail_helper(current->get_next(), item);
}

/*
 Function: remove(const Type& item)
 Purpose: Remove the first occurrence of an item from the list
 Input: item
 Output: Returns true if item found and removed, false if not found
 */
template <typename Type>
bool DLL<Type>::remove(const Type& item)
{
    return remove_helper(head, item);
}

/*
 Function: remove_helper(Node<Type>*& current, const Type& item)
 Purpose: Recursive helper function to remove an item
 Input: current, item
 Output: Returns true if item found and removed, false otherwise
 */
template <typename Type>
bool DLL<Type>::remove_helper(Node<Type>*& current, const Type& item)
{

    if (!current) return false;

    if (current->get_data() == item)
    {
        Node<Type>* to_delete = current;

        // Case 1: Only one node in list
        if (!current->get_prev() && !current->get_next())
        {
            head = tail = nullptr;
        }
        // Case 2: Removing head
        else if (!current->get_prev())
        {
            current = current->get_next();
            current->set_prev(nullptr);
            head = current;
        }
        // Case 3: Removing tail
        else if (!current->get_next())
        {
            current->get_prev()->set_next(nullptr);
            tail = current->get_prev();
            current = nullptr;
        }
        // Case 4: Removing middle node
        else
        {
            current->get_prev()->set_next(current->get_next());
            current->get_next()->set_prev(current->get_prev());
            current = current->get_next();
        }

        delete to_delete;
        return true;
    }

    return remove_helper(current->get_next(), item);
}

/*
 Function: remove_all()
 Purpose: Remove all items from the list and deallocate memory
 Input: None
 Output: Returns count of items removed
 */
template <typename Type>
int DLL<Type>::remove_all()
{
    if(!head) return 0;

    int count = remove_all_helper(head);
    head = tail = nullptr;
    return count;
}

/*
 Function: remove_all_helper(Node<Type>*& current)
 Purpose: Recursive helper function to remove all items
 Input: current
 Output: Returns count of nodes removed
 */
template <typename Type>
int DLL<Type>::remove_all_helper(Node<Type>*& current)
{
    if(!current) return 0;

    int count = remove_all_helper(current->get_next());
    delete current;
    current = nullptr;

    return count + 1;

}

/*
 Function: display() const
 Purpose: Display all items in the list to standard output
 Input: None
 Output: Returns count of items displayed; prints all items to cout
 */
template <typename Type>
int DLL<Type>::display() const
{
    if(!head)
    {
        cout << "Empty list" << endl;
        return 0;
    }

    int count = display_helper(head);
    return count;
}

/*
 Function: display_helper(Node<Type>* current) const
 Purpose: Recursive helper function to display all items
 Input: current - pointer to current node
 Output: Returns count of nodes displayed and prints
 */
template <typename Type>
int DLL<Type>::display_helper(Node<Type>* current) const
{
    if(!current) return 0;

    cout << current->get_data() << endl;

    return 1 + display_helper(current->get_next());

}

/*
 Function: retrieve(const Type& item, Type& found) const
 Purpose: Search for and retrieve an item from the list
 Input: item, found
 Output: Returns true if item found and found item, false otherwise
 */
template <typename Type>
bool DLL<Type>::retrieve(const Type& item, Type& found) const
{
    return retrieve_helper(head, item, found);
}

/*
 Function: retrieve_helper(Node<Type>* current, const Type& item, Type& found) const
 Purpose: Recursive helper function to retrieve an item
 Input: current, item, found
 Output: Returns true if item found and found, false otherwise
 */
template <typename Type>
bool DLL<Type>::retrieve_helper(Node<Type>* current, const Type& item, Type& found) const
{
    if(!current) return false;

    if(current->get_data() == item)
    {
        found = current->get_data();
        return true;
    }

    return retrieve_helper(current->get_next(), item, found);
}

/*
 Function: copy_helper(Node<Type>* source_current)
 Purpose: Recursive helper function to copy all nodes from source list
 Input: source_current
 Output: Returns true when copy is complete, adds all nodes to this list
 */
template <typename Type>
bool DLL<Type>::copy_helper(Node<Type>* source_current)
{
    if(!source_current)
    {
        return true;
    }

    Node<Type>* new_node = new Node<Type>(source_current->get_data());

    if(!head)
    {
        head = tail = new_node;
    }

    else
    {
        tail->set_next(new_node);
        new_node->set_prev(tail);
        tail = new_node;
    }

    return copy_helper(source_current->get_next());
}

/*
 Function: is_empty() const
 Purpose: Check if the list is empty
 Input: None
 Output: Returns true if list is empty, false otherwise
 */
template <typename Type>
bool DLL<Type>::is_empty() const
{
    return head == nullptr;
}

/*
 Function: count() const
 Purpose: Count the total number of nodes in the list
 Input: None
 Output: Returns integer count of nodes in the list
 */
template <typename Type>
int DLL<Type>::count() const
{
    return count_helper(head);
}

/*
 Function: count_helper(Node<Type>* current) const
 Purpose: Recursive helper function to count nodes
 Input: current - pointer to current node
 Output: Returns count of nodes from current to end of list
 */
template <typename Type>
int DLL<Type>::count_helper(Node<Type>* current) const
{
    if(!current) return 0;

    return 1 + count_helper(current->get_next());
}

/*
 Function: retrieve(
 Purpose: Retrieve an item by its index position
 Input: found , index
 Output: Returns true if index is valid and item retrieved, false otherwise
 */
template <typename Type>
bool DLL<Type>::retrieve(Type& found, int index) const
{
    if (index < 0 || !head) return false;

    int counter = 0;
    return retrieve_by_index_helper(head, index, counter, found);
}

/*
 Function: retrieve_by_index_helper
 Purpose: Recursive helper to retrieve item by index
 Input: current - current node, index, counter, found
 Output: Returns true if found, false if index out of bounds
 */
template <typename Type>
bool DLL<Type>::retrieve_by_index_helper(Node<Type>* current, int index, int& counter, Type& found) const
{
    if (!current) return false;

    if (counter == index)
    {
        found = current->get_data();
        return true;
    }

    counter++;
    return retrieve_by_index_helper(current->get_next(), index, counter, found);
}
