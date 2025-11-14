#include "objPosSLinkedList.h"
#include <iostream>
using namespace std;

// Develop the objPos Singly Linked List WITHOUT DUMMY HEADER.  
// Use the Test cases Test.cpp to complete the Test-Driven Development

objPosSLinkedList::objPosSLinkedList()
{
    listHead = nullptr; 
    persistHead = nullptr;
    listSize = 0;
}

objPosSLinkedList::~objPosSLinkedList()
{
    SNode* cp = listHead;
    while(cp != nullptr)
    {
        SNode* target = cp;
        cp = cp->next;
        delete target;
    }
}

int objPosSLinkedList::getSize()
{
    return listSize;
}

bool objPosSLinkedList::isEmpty()
{
    if(listSize == 0)
    {
        return true;
    }

    return false;
}

void objPosSLinkedList::insertHead(const objPos &thisPos)
{
    SNode* newNode = new SNode();
    newNode->data = thisPos;
    newNode->next = listHead;
    listHead = newNode;
    listSize++;
}

void objPosSLinkedList::insertTail(const objPos &thisPos)
{
    SNode* newNode = new SNode();
    newNode->data = thisPos;
    newNode->next = nullptr;
    if (listHead==nullptr)
    {
        listHead = newNode;
    }
    else{
        SNode* cp = listHead;
        while(cp->next != nullptr)
            cp = cp->next;
        cp->next = newNode;
    }
    listSize++;
}

void objPosSLinkedList::insert(const objPos &thisPos, int index)
{
    if(index <= 0){
        insertHead(thisPos);
        return;
    }
    if (index >= listSize - 1)
    {
        insertTail(thisPos);
        return;
    }
    SNode* newNode = new SNode();
    newNode->data = thisPos;
    SNode* cp = listHead;
    for(int i = 0; i < index - 1;i++)
    {
        cp = cp->next;
    }
    newNode->next = cp->next;
    cp->next = newNode;
    listSize++;
}

objPos objPosSLinkedList::getHead() const
{
    if(listHead == nullptr)
    {
        return objPos(-99, 0, 0, 0, 0);
    }
    return listHead->data;
}

objPos objPosSLinkedList::getTail() const
{
    if(listHead == nullptr)
    {
        return objPos(-99, 0, 0, 0, 0);
    }

    SNode* cp = listHead;
    while(cp->next != nullptr)
    {
        cp = cp->next;
    }
    return cp->data;
}

objPos objPosSLinkedList::get(int index) const
{    
    if(listHead == nullptr)
    {
        return objPos(-99, 0, 0, 0, 0);
    }

    if(index <= 0)
    {
        return getHead();
    }

    if(index >= listSize - 1)
    {
        return getTail();
    }
        
    SNode* cp = listHead;
    for(int i = 0; i < index; i++)
    {
        cp = cp->next;
    }
    return cp->data;
}

objPos objPosSLinkedList::getNext()
{
    if(persistHead == nullptr)
    {
        resetReadPos();
    }

    if(persistHead == nullptr)
    {
        return objPos(-99, 0, 0, 0, 0);
    }
    
    objPos data = persistHead->data;
    persistHead = persistHead->next;
    if(persistHead == nullptr)

    {
        resetReadPos();
    }

    return data; 
}

void objPosSLinkedList::resetReadPos()
{    
   persistHead = listHead;
}

void objPosSLinkedList::set(const objPos &thisPos, int index)
{
    if(listHead == nullptr)
    {
        return;
    }

    if(index < 0)
    {
        index = 0;
    }
    
    if(index >= listSize)
    {
        index = listSize - 1;
    }
    
    SNode* cp = listHead;
    for (int i = 0; i< index; i++)
    {
        cp = cp->next;
    }
    cp->data = thisPos;

}


objPos objPosSLinkedList::removeHead()
{
    if(listHead==nullptr)
    {
        return objPos(-99, 0, 0, 0, 0);
    }
    SNode* target = listHead;
    objPos deadData = target->data;
    listHead = listHead->next;
    delete target;
    listSize--;
    return deadData;
}

objPos objPosSLinkedList::removeTail()
{
    if (listHead == nullptr)
    {
        return objPos(-99, 0, 0, 0, 0);
    }
    
    if (listHead->next == nullptr)
    {
        return removeHead();
    }
    
    SNode* cp = listHead;
    while (cp->next->next != nullptr)
    {
        cp = cp->next;
    }
    
    objPos deadData = cp->next->data;
    delete cp->next;
    cp->next = nullptr;
    listSize--;
    return deadData;
}

objPos objPosSLinkedList::remove(int index)
{
    if(listHead == nullptr)
    {
        return objPos(-99, 0, 0, 0, 0);
    }

    if(index <= 0)
    {
        return removeHead();
    }
        
    if(index >= listSize-1)
    {
        return removeTail();
    }
        
    SNode* cp = listHead;
    for (int i = 0; i < index - 1; i++)
    {
        cp = cp->next;
    }
    SNode* target = cp->next;
    objPos deadData = target->data;
    cp->next = target->next;
    delete target;
    listSize--;
    return deadData;
}

void objPosSLinkedList::printList() const
{
    cout << "Head: " << listHead << endl;
    SNode* current = listHead;
    int index=0;
    while (current != nullptr) 
    {
        cout << "Element" <<index<< "(Address: " << current << ")" << endl;
        cout << "Data: ";
        current->data.printObjPos();
        cout << "Next: " << current->next << endl;
        current = current->next;
        index++;
    }
}


