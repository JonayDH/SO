#include <thread>
#include <atomic>
#include <stop_token>
#include <iostream>

#include "funciones.h"

int main(int argc, char* argv[]) {

  sigset_t signal_set;

  sigemptyset(&signal_set);
  sigaddset(&signal_set, SIGTERM);
  sigaddset(&signal_set, SIGUSR1);
  sigaddset(&signal_set, SIGUSR2);
  sigaddset(&signal_set, SIGPIPE);

  int error = pthread_sigmask(SIG_BLOCK, &signal_set, nullptr);

  if (error != 0) {

    std::cerr << "Error al bloquear las señales." << std::endl;
    return EXIT_FAILURE;
  }

  std::atomic<double> contador;
  std::stop_source stop_contador;

  std::jthread HiloSignal(WaitForSignals, signal_set, stop_contador, std::ref(contador));

  {
    //std::jthread Contador(CountInfinite, std::ref(contador), stop_contador.get_token());
  }

  CheckLineFile(argv[1], argv[2]);

  return EXIT_SUCCESS;

  //void WaitForSignals(std::stop_token stop_token, sigset_t signal_set, std::stop_source stop_contador, std::atomic<double>& contador);
  //void CountInfinite(std::atomic<double>& contador, std::stop_token stop_token);
}