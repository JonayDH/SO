#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <thread>
#include <iostream>
#include <atomic>
#include <stop_token>
#include <sys/wait.h>
#include <signal.h>

void CountTo100(std::atomic<int>& contador);
void Multiply3Times(std::atomic<int>& contador);
void CountInfinite(std::atomic<int>& contador, std::stop_token stop_token);
void SignalThread(std::stop_token stop_token, const sigset_t& signal_set, std::stop_source stop_source, const std::atomic<int>& contador);

#endif