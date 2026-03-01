#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <functional>

void sum_part(const std::vector<int>& a, const std::vector<int>& b, std::vector<int>& c, size_t start, size_t end) {
    for (size_t i = start; i < end; i++) {
        c[i] = a[i] + b[i];
    }
}

double measure(size_t N, int T) {
    std::vector<int> a(N, 1);
    std::vector<int> b(N, 2);
    std::vector<int> c(N, 0);

    std::vector<std::thread> threads;

    size_t chunk = N / T;

    std::chrono::steady_clock::time_point start_time = std::chrono::steady_clock::now();

    for (int i = 0; i < T; i++) {
        size_t start = i * chunk;
        size_t end;
        if (i == T - 1) {
            end = N;
        } else {
            end = start + chunk;}
        threads.push_back(std::thread(sum_part, std::cref(a), std::cref(b), std::ref(c), start, end));
    }

    for (int i = 0; i < threads.size(); i++) {
        threads[i].join();
    }
    std::chrono::steady_clock::time_point end_time = std::chrono::steady_clock::now();
    std::chrono::duration<double> sec = end_time - start_time;
    return sec.count();
}

int main()
{
    std::vector<size_t> sizes;
    sizes.push_back(1000);
    sizes.push_back(10000);
    sizes.push_back(100000);
    sizes.push_back(1000000);

    std::vector<int> threadCounts;
    threadCounts.push_back(1);
    threadCounts.push_back(2);
    threadCounts.push_back(4);
    threadCounts.push_back(8);
    threadCounts.push_back(16);

    std::cout << "Количество аппаратных ядер - " << std::thread::hardware_concurrency() << std::endl << std::endl;

    std::cout << "Потоки ";
    for (int i = 0; i < sizes.size(); i++) {
        std::cout << sizes[i] << " ";
    }
    std::cout << std::endl;

    for (int i = 0; i < threadCounts.size(); i++) {
        int T = threadCounts[i];
        std::cout << T << " ";
        for (int j = 0; j < sizes.size(); j++) {
            size_t N = sizes[j];
            double s = measure(N, T);
            std::cout << s << "s ";
        }
        std::cout << std::endl;
    }
}