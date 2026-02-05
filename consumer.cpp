#include "queue.h"
#include "consumer.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cctype>
#include <mutex>
#include <unordered_map>

void consumer(Queue& queue, std::unordered_map<char, std::vector<Person>>& result, std::mutex& result_mutex, std::atomic<int>& processed){
    while(true){
        
        std::vector<Person> chunk;
        bool ischunk = queue.pop(chunk);
        if (!ischunk){
            break;
        }
        for (const auto& person : chunk) {
            if (!person.surname.empty()){
                char first_letter = person.surname[0];
                std::lock_guard<std::mutex> lock(result_mutex);
                result[first_letter].push_back(person);
            }
        }
        processed += chunk.size();
    }
}