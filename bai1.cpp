// Specification file for the NumberLinkedList class


class NumberLinkedList {
    private:
    // Declare a structure for the list
    struct ListNode
    {
    int value;    // The value in this node
    struct ListNode *next;  // To point to the next node
    };
    ListNode *head;    // List head pointer
public:
    // Constructor
    NumberLinkedList()
    { head = nullptr; }

    // Destructor
    ~NumberLinkedList();

    // Linked list operations
    void insertFirst(int);
    void insertLast(int);
    void deleteFirst();
    void deleteLast();
    int length();
    void deleted(int);
    void displayList() const;
};

void NumberLinkedList::insertFirst(int value_insert)
{
    ListNode* newNode = new ListNode() ;
    newNode -> value = value_insert;
    newNode -> next = head;
    head = newNode;
}
void NumberLinkedList::insertLast(int value_insert)
{
    ListNode* newNode = new ListNode();
    ListNode* tmp = head; 
    while(tmp->next != nullptr )
    {
      tmp = tmp->next;
    }
    newNode -> value = value_insert;
    tmp->next = newNode;

}
void NumberLinkedList:: deleteFirst()
{
    ListNode* newNode = new ListNode();
    head = newNode;
}