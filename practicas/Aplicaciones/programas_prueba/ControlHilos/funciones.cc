#include <thread>
#include <iostream>
#include <atomic>
#include <stop_token>
#include <sys/wait.h>
#include <signal.h>

#include "funciones.h"

void CountTo100(std::atomic<int>& contador) {

  for (int i{}; i < 100; i++) {

    contador++;
  }
}

void Multiply3Times(std::atomic<int>& contador) {

  contador = contador * 2;
  contador = contador * 2;
  contador = contador * 2;
}

void CountInfinite(std::atomic<int>& contador, std::stop_token stop_token) {

  while (!stop_token.stop_requested()) {

    contador++;
  }
}

void SignalThread(std::stop_token stop_token, const sigset_t& signal_set, std::stop_source stop_source, const std::atomic<int>& contador) {

  while (!stop_token.stop_requested()) {

    siginfo_t signal_info;
    timespec timeout{.tv_sec = 0, .tv_nsec = 100'000'000};

    int signo = sigtimedwait(&signal_set, &signal_info, &timeout);

    if (signo == -1) {
      
      if (errno == EAGAIN || errno == EINTR) {

        continue;
      }
    }

    if (signo == SIGUSR1) {

      std::cout << std::format("Contador actual: {}", contador.load()) << std::endl;
    }

    if (signo == SIGUSR2) {

      stop_source.request_stop();
      std::cout << std::format("Hilo contador parado: {}", contador.load()) << std::endl;
      break;
    }
  }
}