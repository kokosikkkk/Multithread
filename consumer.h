#ifndef CONSUMER_H
#define CONSUMER_H
#include "queue.h"
#include <string>
#include <atomic>
#include <mutex>
#include <unordered_map>

void consumer(Queue& queue, std::unordered_map<char, std::vector<Person>>& result, std::mutex& result_mutex, std::atomic<int>& processed);

#endif