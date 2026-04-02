#include "types.h"
#include "stat.h"
#include "user.h"

// Display all background jobs with their status
// Shows: PID, State, AutoRestart, RestartCount, Name

int
main(int argc, char *argv[])
{
  char buf[2048];
  int n;
  
  // Get job information from kernel
  n = getjobs(buf, sizeof(buf));
  
  if(n < 0){
    printf(2, "jobs: failed to get job information\n");
    exit();
  }
  
  if(n == 0){
    printf(1, "No background jobs running\n");
    exit();
  }
  
  // Display header
  printf(1, "PID    STATE      AUTO  RESTARTS  NAME\n");
  printf(1, "-----  ---------  ----  --------  ----------------\n");
  
  // Parse and display job information
  // Format: "pid state auto_restart restart_count name\n"
  char *p = buf;
  while(*p){
    // Print the formatted line directly
    char *line_start = p;
    while(*p && *p != '\n') p++;
    if(*p == '\n'){
      *p = 0;
      printf(1, "%s\n", line_start);
      p++;
    }
  }
  
  exit();
}
