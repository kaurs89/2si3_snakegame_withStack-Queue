#include "objPosDLinkedList.h"
#include <iostream>
using namespace std;

// Develop the objPos Doubly Linked List WITH DUMMY HEADER here.  
// Use the Test cases Test.cpp to complete the Test-Driven Development

objPosDLinkedList::objPosDLinkedList()
{
    listHead = new DNode();
    listTail = new DNode();

    listTail->next = nullptr;
    listHead->prev = nullptr;

    listHead->next = listTail;
    listTail->prev = listHead;

    listSize = 0;
}

objPosDLinkedList::~objPosDLinkedList()
{
    resetReadPos();

    while (persistHead->next != NULL)
    {
        DNode* target = persistHead;
        persistHead = persistHead->next;
        delete target;
    }

    delete persistHead;
    persistHead = NULL;
    listHead = NULL;
    listTail = NULL;
}

int objPosDLinkedList::getSize()
{
    return listSize;
}

bool objPosDLinkedList::isEmpty()
{
    if(listSize == 0)
    {
        return true;
    }

    return false;
}

void objPosDLinkedList::insertHead(const objPos &thisPos)
{
    DNode* newNode = new DNode(); //new node
    newNode->data = thisPos; //setting new node to its position 

    newNode->next = listHead->next;
    newNode->prev = listHead;
    listHead->next = newNode;
    newNode->next->prev = newNode;

    listSize++; //adding 1 to listSize
}

void objPosDLinkedList::insertTail(const objPos &thisPos)
{
    DNode* newNode = new DNode(); //new node
    newNode->data = thisPos; //setting new node to its position 

    newNode->next = listTail;
    newNode->prev = listTail->prev;
    
    listTail->prev = newNode;
    newNode->prev->next = newNode;

    listSize++;
}

void objPosDLinkedList::insert(const objPos &thisPos, int index)
{
    
    if(index > (listSize - 1))
    {
        insertTail(thisPos);
        return;
    }

    else if(index < 0)
    {
        insertHead(thisPos);
        return;
    }

    resetReadPos(); 
    int i;
    for(i = 0; i < index; i++)
    {
        persistHead = persistHead->next;
    }

    DNode* newNode = new DNode();
    newNode->data = thisPos;
    newNode->next = persistHead->next;
    newNode->prev = persistHead;

    newNode->next->prev = newNode;
    newNode->prev->next = newNode;

    listSize++;
}

objPos objPosDLinkedList::getHead() const
{
    if(listSize == 0)
    {
        return objPos(-99, 0, 0, 0, 0);
    }
    return listHead->next->data;
}

objPos objPosDLinkedList::getTail() const
{
    if(listSize == 0)
    {
        return objPos(-99, 0, 0, 0, 0);
    }

    return listTail->prev->data;
}

objPos objPosDLinkedList::get(int index) const
{    
    if(index <= 0)
    {
        return getHead();
    }

    else if(index >= (listSize - 1))
    {
        return getTail();
    }

    else if(listSize == 0)
    {
        return objPos(-99, 0, 0, 0, 0);
    }
    
    else 
    {
        DNode* r_head;
        r_head = listHead->next;
        int i;

        for(i = 0; i < index; i++)
        {
            r_head = r_head->next;
        }
        return r_head->data;
    }
    
}

objPos objPosDLinkedList::getNext()
{
    if(persistHead->next == nullptr)
    {
        resetReadPos();
        return objPos(-99, 0, 0, 0, 0);
    }

    persistHead = persistHead->next;
    return persistHead->data;
}

void objPosDLinkedList::resetReadPos()
{
    persistHead = listHead;
}

void objPosDLinkedList::set(const objPos &thisPos, int index)
{
    if(isEmpty())
    {
        return;
    }
    
    else if(index <= 0)
    {
        index = 0;
    }

    else if(index >= (listSize - 1))
    {
        index = listSize - 1;
    }

    persistHead = listHead->next;
    int i;
    for(i = 0; i < index; i++)
    {
        persistHead = persistHead->next;
    }
    persistHead->data = thisPos;
    return;

}


objPos objPosDLinkedList::removeHead()
{
    printf("size %d\n", listSize);
    resetReadPos();
    if(persistHead->next == nullptr)
    {
        resetReadPos();
        return objPos(-99, 0, 0, 0, 0);
    }
    
    printf("size %d\n", listSize);
    DNode* target;
    target = listHead->next; 
    objPos deadData = target->data;

    target->next->prev = listHead;
    listHead->next = target->next;

    delete target;
    listSize--;

    return deadData;
}

objPos objPosDLinkedList::removeTail()
{
    resetReadPos();
    if(persistHead->next == nullptr)
    {
        resetReadPos();
        return objPos(-99, 0, 0, 0, 0);
    }
    
    DNode* target;
    target = listTail->prev;
    objPos deadData = target->data;

    target->prev->next = listTail;
    listTail->prev = target->prev;

    delete target;
    listSize--;

    return deadData;
}

objPos objPosDLinkedList::remove(int index)
{
    resetReadPos();
    if(persistHead->next == nullptr)
    {
        resetReadPos();
        return objPos(-99, 0, 0, 0, 0);
    }
    
    if(index <= 0)
    {
        return removeHead();
    }

    if(index >= (listSize - 1))
    {
        return removeTail();
    }

    resetReadPos();
    int i;
    for(i = 0; i < index; i++)
    {
        persistHead = persistHead->next;
    }

    DNode* target = persistHead->next;
    objPos deadData = target->data;

    target->prev->next = target->next;
    target->next->prev = persistHead;

    delete target;
    listSize--;
    return deadData;
}


void objPosDLinkedList::printList() const
{
    DNode* r_head = persistHead;
    int count = 1;

    cout << "\nHEAD: " << listHead << endl << endl;
    cout << "Dummy Head: " << "(Address: " << listHead << ")" << endl;
    cout << "Data: "; listHead->data.printObjPos();
    cout << "Next: " << listHead->next << endl;
    cout << "Previous: " << listHead->prev << endl;
    
    if (listSize != 0)
    {
        for(r_head = listHead->next; r_head != listTail; r_head = r_head->next)
        {
            cout << "Element: " << count++ << "(Address: " << r_head << ")" << endl;
            cout << "Data: "; r_head->data.printObjPos();
            cout << "Next: " << r_head->next << endl;
            cout << "Previous: " << r_head->prev << endl << endl;

            listTail->prev = r_head;
        }
    }

    cout << "Dummy Tail: " << "(Address: " << listTail << ")" << endl;
    cout << "Data: "; listTail->data.printObjPos();
    cout << "Next: " << listTail->next << endl;
    cout << "Prev: " << listTail->prev << endl << endl;
    cout << "Tail: " << listTail << endl << endl;

    cout << "List size: " << listSize << endl << endl;

}


