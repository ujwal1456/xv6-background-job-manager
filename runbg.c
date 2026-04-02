#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

// Run a command in the background with optional auto-restart
// Usage: runbg [-r] command [args...]
//   -r: enable auto-restart if the process crashes

void
parse_args(int argc, char *argv[], int *auto_restart, int *cmd_start)
{
  *auto_restart = 0;
  *cmd_start = 1;
  
  if(argc > 1 && argv[1][0] == '-' && argv[1][1] == 'r'){
    *auto_restart = 1;
    *cmd_start = 2;
  }
}

int
main(int argc, char *argv[])
{
  int pid;
  int auto_restart;
  int cmd_start;
  
  if(argc < 2){
    printf(2, "Usage: runbg [-r] command [args...]\n");
    printf(2, "  -r: enable auto-restart on crash\n");
    exit();
  }
  
  parse_args(argc, argv, &auto_restart, &cmd_start);
  
  if(cmd_start >= argc){
    printf(2, "Error: no command specified\n");
    exit();
  }
  
  // Fork to create background process
  pid = fork();
  
  if(pid < 0){
    printf(2, "runbg: fork failed\n");
    exit();
  }
  
  if(pid == 0){
    // Child process - will become the background job
    
    // Close stdin, redirect stdout/stderr to /dev/null or keep them
    // For demo purposes, we'll keep output visible
    
    // Execute the command
    exec(argv[cmd_start], &argv[cmd_start]);
    
    // If exec fails
    printf(2, "runbg: exec %s failed\n", argv[cmd_start]);
    exit();
  }
  
  // Parent process
  // Mark the child as a background job
  if(setbg(pid, auto_restart) < 0){
    printf(2, "runbg: failed to set background job\n");
    exit();
  }
  
  printf(1, "[Background job started] PID=%d AutoRestart=%s\n", 
         pid, auto_restart ? "yes" : "no");
  
  // Don't wait for the child - let it run in background
  exit();
}
