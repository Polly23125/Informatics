#ifndef HEADER_H
#define HEADER_H
#include <iostream>

struct Node{
    unsigned int id;
    int value;
    Node* next;
};

class List{
public:
    Node* head = nullptr;
    int size = 0;
    bool insert(unsigned int id, int  value);
    bool get(unsigned int id, int* value);
    bool erase (unsigned int id);
    ~List(){
        Node* n = head;
        while(n){
            Node* n0 = n;
            n = n->next;
            delete n0;
        }
    }
};

class hash_table{
    List* table_ = nullptr;
    int m_;
public:
    hash_table(int m){
        m_ = m;
        table_ = new List[m];
    }
    bool insert(unsigned int id, int  value);
    bool get(unsigned int id, int* value);
    bool erase (unsigned int id);
    ~hash_table(){
        for (int i = 0; i < m_; i++){
            Node* n = table_[i].head;
            while(n){
                Node* n0 = n;
                n = n->next;
                delete n0;
            }
            std::cout << "Delete" << '\n';
            delete table_;
        }
    }
};

double get_time();

#endif