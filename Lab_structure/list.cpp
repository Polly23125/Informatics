#include <iostream>
#include "header.h"

bool List::insert(unsigned int id, int  value){
        for (Node* n = head; n; n=n->next){
            if (n->id == id){
                return false;
            }
        }

        Node* new_node = new Node{id, value, nullptr};

        if (!head){
            head = new_node;
            size ++;
            return true;
        }

        new_node->next = head;
        head = new_node;
        size ++;

        return true;
    }

bool List::get(unsigned int id, int* value){
    for (Node* n = head; n; n=n->next){
        if (n->id == id){
            *value = n->value;
            return true;
        }
    }
    return false;
}

bool List::erase (unsigned int id){
    Node* n0;
    for (Node* n = head; n; n=n->next){
        if (n->next = nullptr){
                return false;
        }
        if(n->next->id = id){
            n0 = n->next;
            n->next = n->next->next;
            delete n0;
            return true;
        }
    }
}