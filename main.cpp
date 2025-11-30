#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

std::mutex mtx;
std::condition_variable cv;
bool firstDone = false;

void countUp() {
    for (int i = 1; i <= 20; ++i) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            std::cout << "Count Up: " << i << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Signal that counting up is done
    {
        std::lock_guard<std::mutex> lock(mtx);
        firstDone = true;
    }
    cv.notify_one();
}

void countDown() {
    std::unique_lock<std::mutex> lock(mtx);

    // Wait until first thread completes
    cv.wait(lock, [] { return firstDone; });

    lock.unlock(); 

    for (int i = 20; i >= 0; --i) {
        {
            std::lock_guard<std::mutex> innerLock(mtx);
            std::cout << "Count Down: " << i << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

int main() {
    std::thread t1(countUp);
    std::thread t2(countDown);

    t1.join();
    t2.join();

    return 0;
}
