#include <signal.h>
#include <stdio.h>
#include <unistd.h>

volatile sig_atomic_t count = 0;
volatile sig_atomic_t running = 1;

void handle_sigint(int sig) {
  count++;
  write(STDOUT_FILENO, "\a", 1);
}

void handle_sigquit(int sig) { running = 0; }

int main(void) {
  signal(SIGINT, handle_sigint);
  signal(SIGQUIT, handle_sigquit);

  while (running)
    pause();

  printf("\nBeep count: %d\n", (int)count);

  return 0;
}
