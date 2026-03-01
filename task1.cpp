#include <iostream>
#include <thread>
#include <chrono>

void client_thread(int& queue, int& arrived, int maxClients ){
    while (arrived<maxClients) {

        std::this_thread::sleep_for(std::chrono::seconds(1));
        queue++;
        arrived++;
        std::cout<<"Пришел " << arrived << " клиент и в очереди: " << queue << std::endl;
    }
}

 void operator_thread(int& queue, int& served, int maxClients) { 
    while(served < maxClients) {
        std::this_thread::sleep_for(std::chrono::seconds(2)); 
        if(queue > 0) {
            queue--; 
            served++; 
            std::cout<<"Обслужен "<< served << " клиент" << std::endl; 
            std::cout<<"Ожидают в очереди: "<<queue<<std::endl;
        } else {
            std::cout<<"Очередь пуста, ожидаю " << std::endl;
        }
    } 
};

int main() {

    int queue = 0;
    int arrived = 0;
    int served = 0;
    int maxClients = 20;

    std::thread t1(client_thread, std::ref(queue), std::ref(arrived), maxClients);
    std::thread t2(operator_thread, std::ref(queue), std::ref(served), maxClients);
    t1.join();
    t2.join();

}