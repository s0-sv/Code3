#include "Computation.h"
#include <chrono>
#include <thread>

using namespace std;

void f(const string& set_name, int action_index) {
    osyncstream sync_out(cout);
    sync_out << "З набору " << set_name << " виконано дію " << action_index << "." << endl;
}

// Робочий Потік 1 (a - b - e)
void worker_thread_1(latch& latch_ef_to_i, latch& latch_gh_to_j, latch& main_wait_latch) {
    for (int i = 1; i <= ACTION_COUNTS.at("a"); ++i) {
        f("a", i);
    }
    
    for (int i = 1; i <= ACTION_COUNTS.at("b"); ++i) {
        f("b", i);
    }

    for (int i = 1; i <= ACTION_COUNTS.at("e"); ++i) {
        f("e", i);
    }
    
    latch_ef_to_i.count_down(); 
    main_wait_latch.count_down();
}

// Робочий Потік 2 (c - f)
void worker_thread_2(latch& latch_ef_to_i, latch& latch_gh_to_j, latch& main_wait_latch) {
    for (int i = 1; i <= ACTION_COUNTS.at("c"); ++i) {
        f("c", i);
    }

    for (int i = 1; i <= ACTION_COUNTS.at("f"); ++i) {
        f("f", i);
    }

    latch_ef_to_i.count_down(); 
    main_wait_latch.count_down();
}

// Робочий Потік 3 (d - g - i)
void worker_thread_3(latch& latch_ef_to_i, latch& latch_gh_to_j, latch& main_wait_latch) {
    for (int i = 1; i <= ACTION_COUNTS.at("d")/2; ++i) {
        f("d", i);
    }
    
    for (int i = 1; i <= ACTION_COUNTS.at("g"); ++i) {
        f("g", i);
    }
    
    latch_gh_to_j.count_down(); 
    latch_ef_to_i.wait();
    
    for (int i = 1; i <= ACTION_COUNTS.at("i"); ++i) {
        f("i", i);
    }
    
    main_wait_latch.count_down();
}

// Робочий Потік 4 (d - h -j)
void worker_thread_4(latch& latch_ef_to_i, latch& latch_gh_to_j, latch& main_wait_latch) {
    for (int i = (ACTION_COUNTS.at("d")/2) + 1; i <= ACTION_COUNTS.at("d"); ++i) {
        f("d", i);
    }
    
    for (int i = 1; i <= ACTION_COUNTS.at("h"); ++i) {
        f("h", i);
    }
    
    latch_gh_to_j.count_down(); 
    latch_gh_to_j.wait(); 
    
    for (int i = 1; i <= ACTION_COUNTS.at("j"); ++i) {
        f("j", i);
    }
    
    main_wait_latch.count_down();
}
