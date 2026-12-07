#include <iostream>


struct Node{
    int value;
    Node* next;
    Node* prev;
};

class List{
    Node* head = nullptr;
    int size = 0;

public:
    bool append(Node* new_node){
        if (!head){
            head = new_node;
            size ++;
            return true;
        }

        head->prev = new_node;
        new_node->next = head;
        head = new_node;
        size ++;

        return true;
    }

    bool append(int value){
        Node* new_node = new Node{value, nullptr, nullptr};

        if (!head){
            head = new_node;
            size ++;
            return true;
        }

        head->prev = new_node;
        new_node->next = head;
        head = new_node;
        size ++;

        return true;
    }

    bool search(int value){
        for (Node* n = head; n; n=n->next){
            if (n->value == value){
                return true;
            }
        }
        return false;
    }

    bool delete_node (int index){
        if (index > size){
            return false;
        }
        Node* n = head;
        for (int i = 0; i < index; i++){
            n = n->next;
        }
        n->prev->next = n->next;
        n->next->prev = n->prev;

        delete n;
        return true;
    }

    void print(){
        for (Node* n = head; n; n=n->next){
            std::cout<< n->value << ' ';
            }

        std::cout << '\n';
    }
};