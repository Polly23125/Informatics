#include <iostream>
#include <fstream>
#include <random>
#include <vector>
#include <numeric>
#include <algorithm>
#include "header.h"

int main() {
    std::ofstream f("4.csv", std::ios::out); 
    f << "m,time1,time2" << std::endl;

    int m[] = {64, 256, 1024, 4096,8192};
    // Пул: 0..999999
    std::vector<int> pool(1000000);
    std::iota(pool.begin(), pool.end(), 0);

    std::mt19937 rng(std::random_device{}());

    // Статический массив на 8192 элемента
    int arr[8192];

    std::sample(pool.begin(), pool.end(),
                arr,                      // сюда пишем
                std::size(arr),           // сколько (8192)
                rng);

    // arr — 8192 уникальных числа в [0, 999999]

    double t1,t2;
    double time1[8], time2[8], time3;
    int q[] = {64, 128, 256, 512, 1024, 2048, 4096, 8192};
    hash_table h(64);

    for (int i = 0; i < 8192; i++){
            h.insert(arr[i], i);
        }

    for(int k = 0; k < 8; k++){
        t1 = get_time();
        for(int i = 0; i < q[k]; i++){
                int val = 0;
                int* poin = &val;
                h.get(arr[i], poin);
        }
        t2 = get_time();
        time1[k] = t2 - t1;
    }
    
    t1 = get_time();
    h.rehash(8192);
    t2 = get_time();
    time3 = t2 - t1;

    for(int k = 0; k < 8; k++){
        t1 = get_time();
        for(int i = 0; i < q[k]; i++){
                int val = 0;
                int* poin = &val;
                h.get(arr[i], poin);
        }
        t2 = get_time();
        time2[k] = t2 - t1;
    }

    for(int k = 0; k < 8; k++){
        f << q[k] << "," << time1[k] << "," << time2[k]+time3 << std::endl;
    }

    f.close();
}