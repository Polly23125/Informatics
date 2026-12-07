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