#include <iostream>
#include <syncstream>
#include <thread>
#include <vector>
#include <latch>
#include <chrono>

using namespace std::chrono_literals;

void f(char setName, int index) {
    std::this_thread::sleep_for(10ms);
    std::osyncstream(std::cout) << "From set '" << setName
        << "' executed action " << index << ".\n";
}

void run_batch(char name, int count) {
    std::vector<std::pair<char, int>> tasks;
    tasks.reserve(count);
    for (int i = 1; i <= count; ++i) {
        tasks.push_back({ name, i });
    }
    for (auto& t : tasks) {
        f(t.first, t.second);
    }
}

int main() {
    const int Na = 9, Nb = 5, Nc = 7, Nd = 8, Ne = 9, Nf = 5, Ng = 5, Nh = 9, Ni = 6, Nj = 7;

    std::latch L_g(2);
    std::latch L_h(2);
    std::latch L_i(2);
    std::latch L_j(3);

    std::cout << "Computation started.\n";

    {
        std::jthread t1([&]() {
            run_batch('a', Na);
            L_g.arrive_and_wait();
            run_batch('g', Ng);
            L_j.count_down();
            });

        std::jthread t2([&]() {
            run_batch('e', Ne);
            L_g.count_down();

            run_batch('b', Nb);
            L_h.count_down();
            });

        std::jthread t3([&]() {
            run_batch('c', Nc);
            L_h.count_down();

            L_j.wait();
            run_batch('j', Nj);
            });

        std::jthread t4([&]() {
            run_batch('d', Nd);
            L_i.arrive_and_wait();

            run_batch('i', Ni);
            L_j.count_down();
            });

        std::jthread t5([&]() {
            run_batch('f', Nf);
            L_i.count_down();

            L_h.wait();
            run_batch('h', Nh);
            L_j.count_down();
            });

    }

    std::cout << "Computation finished.\n";
    return 0;
}
