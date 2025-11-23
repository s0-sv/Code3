#include "Computation.h"
#include <vector>
#include <iostream>
#include <thread>
#include <latch>

using namespace std;

int main() {
    cout << "Обчислення розпочато." << endl;

    latch latch_ef_to_i(2); 
    latch latch_gh_to_j(2);
    latch main_wait_latch(NT_THREADS); 

    jthread t1(worker_thread_1, ref(latch_ef_to_i), ref(latch_gh_to_j), ref(main_wait_latch));
    jthread t2(worker_thread_2, ref(latch_ef_to_i), ref(latch_gh_to_j), ref(main_wait_latch));
    jthread t3(worker_thread_3, ref(latch_ef_to_i), ref(latch_gh_to_j), ref(main_wait_latch));
    jthread t4(worker_thread_4, ref(latch_ef_to_i), ref(latch_gh_to_j), ref(main_wait_latch));

    main_wait_latch.wait(); 

    cout << "Обчислення завершено." << endl;
    
    return 0;
}
