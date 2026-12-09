#include <iostream>
#include <fstream>
#include <random>
#include <vector>
#include <numeric>
#include <algorithm>
#include "header.h"

int main() {
    std::ofstream f("3.csv", std::ios::out); 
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

    List list;
    double t1,t2;
    double time1, time2;
    
    for (int i = 0; i < 4096; i++){
        list.insert(arr[i], i);
    }

    t1 = get_time();
    for(int i = 0; i < 4096; i++){
            int val = 0;
            int* poin = &val;
            list.get(arr[i], poin);
    }
    t2 = get_time();
    time1 = t2 - t1;

    t1 = get_time();
    for(int i = 0; i < 4096; i++){
            int val = 0;
            int* poin = &val;
            list.get(arr[i + 4096], poin);
    }
    t2 = get_time();
    time1 = t2 - t1;
    f << 1 << "," << time1 << "," << time2 << std::endl;

    hash_table h1(64);
    hash_table h2(256);
    hash_table h3(1024);
    hash_table h4(4096);
    hash_table h5(8152);
    hash_table h[5] = {h1, h2, h3, h4, h5};


    for (int k = 0;  k < 5; k++){

        for (int i = 0; i < 4096; i++){
            h[k].insert(arr[i], i);
        }

        t1 = get_time();
        for(int i = 0; i < 4096; i++){
                int val = 0;
                int* poin = &val;
                h[k].get(arr[i], poin);
        }
        t2 = get_time();
        time1 = t2 - t1;

        t1 = get_time();
        for(int i = 0; i < 4096; i++){
                int val = 0;
                int* poin = &val;
                h[k].get(arr[i + 4096], poin);
        }
        t2 = get_time();
        time1 = t2 - t1;

        f << m[k] << "," << time1 << "," << time2 << std::endl;
    }

    f.close();
}