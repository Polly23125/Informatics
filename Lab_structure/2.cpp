#include <iostream>
#include <fstream>
#include "header.h"

int main() {
    std::ofstream f("2.csv", std::ios::out); 
    f << "n,time1,time2,time3,time4" << std::endl;
    hash_table h1(1024);
    hash_table h2(1024);
    int a=100;

    double t1,t2;
    int n = 1024;
        for (int i = 0; i < n; i++){
            h1.insert(i, i);
            h2.insert(i*1024, i);
        }

        t1 = get_time();
        for (int j = 0; j < a; j++){
            for(int i = 0; i < n; i++){
                int val = 0;
                int* poin = &val;
                h1.get(i, poin);
            }
        }
        t2 = get_time();
        double time1 = t2-t1;

        t1 = get_time();
        for (int j = 0; j < a; j++){
            for(int i = 0; i < n; i++){
                int val = 0;
                int* poin = &val;
                h2.get(i*1024, poin);
            }
        }
        t2 = get_time();
        double time2 = t2-t1;

        t1 = get_time();
        for (int j = 0; j < a; j++){
            for(int i = 0; i < n; i++){
                int value = 0;
                int* poin = &value;
                h1.get(i+1024, poin);
            }
        }
        t2 = get_time();
        double time3 = t2-t1;
        
        t1 = get_time();
        for (int j = 0; j < a; j++){
            for(int i = 0; i < n; i++){
                int value = 0;
                int* poin = &value;
                h2.get(i*1024+1, poin);
            }
        }
        t2 = get_time();
        double time4 = t2-t1;

        f << n << "," << time1 << "," << time2 << "," << time3 << "," << time4 << std::endl; 

    f.close();
}
