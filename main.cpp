#include "queue.h"
#include "producer.h"
#include "consumer.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <unordered_map>
#include <filesystem>
#include <atomic>

void separation(const std::unordered_map<char, std::vector<Person>>& result){
    std::string dir = "/home/nastya/acos/info";

    if (!std::filesystem::exists(dir)) {
        if (std::filesystem::create_directory(dir)) {
            std::cout << "Создание папки с ФИО учащихся" << std::endl;
        }
        else{
            std::cerr<< "Ошибка при создании папки с ФИО учащихся" << std::endl;
            return;
        }
        
    }

    for( const auto& [letter, people] : result){
        std::string filename = dir + "/" + std::string(1, letter) + ".txt";
        std::ofstream out(filename);

        if (!out.is_open()){
            std::cerr << "Ошибка при создании одного из файлов."<< std::endl;
            continue;
        }
        for (const auto& person : people){
            out << person.surname << " " << person.name << " " << person.patronymic << "\n";
        }
        out.close();
        std::cout <<"Успешное создание файла " << filename << std::endl;
    }
}


int main(int argc, char* argv[]){
    if (argc < 2) {  
        std::cerr << "Использование: " << argv[0] << std::endl;
        return 1;
    }
    std::string filename = argv[1];
    Queue queue;
    std::mutex result_mutex;
    std::unordered_map<char, std::vector<Person>> result;
    std::atomic<int> processed{0};
    std::thread producer_thread(producer, filename, std::ref(queue));
    std::vector<std::thread> consumers;

    for ( int i = 0; i < 4; i++){
        consumers.emplace_back(consumer, std::ref(queue), std::ref(result), std::ref(result_mutex), std::ref(processed));

    }
    producer_thread.join();
    for(auto& thread : consumers) {
        thread.join();
    }
    separation(result);
    std::cout << "Работа завершена." << std::endl;
    return 0;
}