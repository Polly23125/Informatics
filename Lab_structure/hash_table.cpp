#include <iostream>
#include "header.h"

bool hash_table::insert(unsigned int id, int  value){
    int index = id % m_;
    return table_[index].insert(id,value);
}

bool hash_table::get(unsigned int id, int* value){
    int index = id % m_;
    return table_[index].get(id,value);
}

bool hash_table::erase (unsigned int id){
    int index = id % m_;
    return table_[index].erase(id);
}

// bool hash_table::rehash(int new_m){
//     List* table_new = new List[new_m];

//     for (int i = 0; i < m_; i++){
//         for (Node* n = table_[i].head;  n; n = n->next){
//             int index = n->id % new_m;
//             table_new[index].insert(n->id,n->value);
//         }
//     }

//     List* table = table_;
//     for (int i = 0; i < m_; i++){
//         Node* n = table[i].head;
//         while(n){
//             Node* n0 = n;
//             n = n->next;
//             delete n0;
//         }
//     }

//     m_ = new_m;
//     table_ = table_new;
//     delete[] table;
//     return true;
// }

bool hash_table::rehash(int new_m) {
    List* table_new = nullptr;
    table_new = new List[new_m];

    for (int i = 0; i < m_; ++i) {
        for (Node* n = table_[i].head; n; n = n->next) {
            unsigned index = n->id % static_cast<unsigned>(new_m);
            table_new[index].insert(n->id, n->value);
        }
    }

    // 3) сохраняем старое, подменяем новым
    List* old_table = table_;
    int   old_m     = m_;
    table_ = table_new;
    m_     = new_m;

    // 4) освобождаем старые цепочки (узлы + сам массив)
    for (int i = 0; i < old_m; ++i) {
        Node* n = old_table[i].head;
        while (n) {
            Node* next = n->next;
            delete n;
            n = next;
        }
        old_table[i].head = nullptr;   // чтобы деструктор List не сделал double free,
                                       // если он тоже чистит узлы
    }
    delete[] old_table;                // массив, созданный через new[]

    return true;
}