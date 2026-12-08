#include <thread>
#include <iostream>
#include <atomic>
#include <stop_token>
#include <sys/wait.h>
#include <signal.h>

#include "funciones.h"

int main() {

  sigset_t signal_set;

  sigemptyset(&signal_set);
  sigaddset(&signal_set, SIGUSR1);
  sigaddset(&signal_set, SIGUSR2);

  if (pthread_sigmask(SIG_BLOCK, &signal_set, NULL) == -1) {

    return EXIT_FAILURE;
  }

  std::atomic<int> contador{};
  std::stop_source stop_count;

  std::jthread hilo(SignalThread, std::cref(signal_set), stop_count, std::cref(contador));
  std::jthread hilo2(CountInfinite, std::ref(contador), stop_count.get_token());

  return EXIT_SUCCESS;
}

