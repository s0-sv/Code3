#pragma once

#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <thread>
#include <latch>
#include <syncstream>

using namespace std;

const int NT_THREADS = 4; 

const map<string, int> ACTION_COUNTS = {
    {"a", 5}, {"b", 6}, {"c", 4}, {"d", 8}, 
    {"e", 9}, {"f", 6}, {"g", 6}, {"h", 9}, 
    {"i", 7}, {"j", 6}
};

void f(const string& set_name, int action_index);

void worker_thread_1(latch& latch_ef_to_i, latch& latch_gh_to_j, latch& main_wait_latch);
void worker_thread_2(latch& latch_ef_to_i, latch& latch_gh_to_j, latch& main_wait_latch);
void worker_thread_3(latch& latch_ef_to_i, latch& latch_gh_to_j, latch& main_wait_latch);
void worker_thread_4(latch& latch_ef_to_i, latch& latch_gh_to_j, latch& main_wait_latch);
