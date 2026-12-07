#include <iostream>
#include <fstream>
#include "header.h"

int main() {
    std::ofstream f("1.csv", std::ios::out); 
    f << "n,time1,time2,time3,time4" << std::endl; 
    List list;
    hash_table h(1024);

    double t1,t2;
    int counter, sum;
    int n = 10000;
    for (int k = 0; k < 5; k++){
        for (int i = 0; i < n*(k+1); i++){
            list.insert(i, i);
            h.insert(i, i);
        }

        sum = 0;
        counter = 0;
        t1 = get_time();
        for (int j = 0; j < 5; j++){
            for(int i = 0; i < n*(k+1); i++){
                int val = 0;
                int* poin = &val;
                if(list.get(i, poin)){
                    sum += val;
                    counter += 1;
                }
            }
        }
        t2 = get_time();
        std::cout << "In list " <<sum << " " << counter << '\n';
        double time1 = t2-t1;

        sum = 0;
        counter = 0;
        t1 = get_time();
        for (int j = 0; j < 5; j++){
            for(int i = 0; i < n*(k+1); i++){
                int val = 0;
                int* poin = &val;
                if(h.get(i, poin)){
                    sum += val;
                    counter += 1;
                }
            }
        }
        t2 = get_time();
        std::cout << "In hash table " <<sum << " " << counter << '\n';
        double time2 = t2-t1;

        

        sum = 0;
        counter = 0;
        t1 = get_time();
        for (int j = 0; j < 5; j++){
            for(int i = 0; i < n*(k+1); i++){
                int value = 0;
                int* poin = &value;
                if(list.get(i+100000, poin)){
                    sum += value;
                    counter += 1;
                } 
            }
        }
        t2 = get_time();
        std::cout << "Out of list " << sum << " " << counter << '\n';
        double time3 = t2-t1;
        
        sum = 0;
        counter = 0;
        t1 = get_time();
        for (int j = 0; j < 5; j++){
            for(int i = 0; i < n*(k+1); i++){
                int value = 0;
                int* poin = &value;
                if(h.get(i+100000, poin)){
                    sum += value;
                    counter += 1;
                } 
            }
        }
        t2 = get_time();
        std::cout << "Out of hash table " << sum << " " << counter << '\n';
        double time4 = t2-t1;

        f << n*(k+1) << "," << time1 << "," << time2 << "," << time3 << "," << time4 << std::endl; 
    }

    f.close();
}