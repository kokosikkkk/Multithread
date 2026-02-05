#include "producer.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

const int MAX_COUNT = 15;

void producer(const std::string& filename, Queue& chunksqueue){
    std::ifstream in(filename);
    if(!in.is_open()){
        std::cerr<< "Ошибка при открытии файла."<< std::endl;
        return;
    }
    std::vector<Person> currentchunk;
    std::string line;
    int count = 0;
    int all_count = 0;

    while (std::getline(in,line)){
        std::istringstream iss(line);
        std:: string surname, name, patronymic; //переменные для временного хранения
        if (iss >> surname >> name >> patronymic){ //цикл, который извлекает следующее слово из потока
            Person person;
            person.surname = surname;
            person.name = name;
            person.patronymic = patronymic;
            currentchunk.push_back(person);
            count++;
            all_count++;
            if (count >= MAX_COUNT){
                chunksqueue.push(currentchunk);
                currentchunk.clear();
                count = 0;
            }
        }
        
    }
    if (!currentchunk.empty()){
        chunksqueue.push(currentchunk);
    }
    in.close();
    chunksqueue.set_done();
    

}