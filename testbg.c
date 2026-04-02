#include "types.h"
#include "stat.h"
#include "user.h"

// Test program for the background job manager
// This program can be run in the background and will loop, printing messages

int
main(int argc, char *argv[])
{
  int count = 0;
  int max_iterations = 100;
  int crash_after = -1;
  
  // Parse arguments
  if(argc > 1){
    max_iterations = atoi(argv[1]);
  }
  if(argc > 2 && argv[2][0] == 'c'){
    // Crash mode: crash after N iterations
    crash_after = max_iterations / 2;
  }
  
  printf(1, "[testbg] Started (PID=%d) max_iter=%d\n", getpid(), max_iterations);
  
  while(count < max_iterations){
    count++;
    
    if(crash_after > 0 && count == crash_after){
      printf(1, "[testbg] PID=%d Crashing at iteration %d!\n", getpid(), count);
      // Simulate crash by dereferencing null pointer or exiting
      exit();
    }
    
    if(count % 10 == 0){
      printf(1, "[testbg] PID=%d Iteration %d/%d\n", getpid(), count, max_iterations);
    }
    
    sleep(100);  // Sleep for 1 second (100 ticks)
  }
  
  printf(1, "[testbg] PID=%d Completed %d iterations. Exiting.\n", getpid(), count);
  exit();
}
