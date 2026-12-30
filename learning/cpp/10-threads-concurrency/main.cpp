#include <chrono>
#include <iostream>
#include <syncstream>
#include <thread>
#include <unistd.h>

void worker(int id) {
    using namespace std::chrono_literals;

    std::osyncstream(std::cout) << "Worker " << id << " | TID: " << gettid() << '\n';

    std::this_thread::sleep_for(5s);

    std::osyncstream(std::cout) << "Worker " << id << " finished\n";
}

int main() {
    std::cout << "PID: " << getpid() << '\n';
    std::cout << "Main TID: " << gettid() << std::endl;

    std::jthread first{worker, 1};
    std::jthread second{worker, 2};

    first.join();
    second.join();

    std::cout << "All threads finished\n";

    return 0;
}