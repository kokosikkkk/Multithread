#ifndef QUEUE_H
#define QUEUE_H

#include <queue>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <string>

struct Person {
    std::string surname;
    std::string name;
    std::string patronymic;
};

class Queue {
public:
    using Chunk = std::vector<Person>;
    void push(const Chunk& task);
    bool pop(Chunk& task);
    void set_done();

private:
    std::queue<Chunk> m_tasks;
    std::mutex m_mutex;
    std::condition_variable m_cond;
    bool done = false;
};

#endif 