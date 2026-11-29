/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Sistemas Operativos 2026/2027
  *
  * @file threads.h
  * @author Jonay Déniz Hernández  alu0101791623@ull.edu.es
  * @date Nov 29 2026
  * @brief Declaración de las funciones de los hilos usados en main.
  * @bug There are no known bugs
  * @see https://campusvirtual.ull.es/2627/ingenieriaytecnologia/pluginfile.php/9516/mod_resource/content/22/practica-cpp.pdf
  * 
  * This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License 
  * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
  *
  * This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of 
  * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
  *
  * You should have received a copy of the GNU General Public License along with this program. If not, see <https://www.gnu.org/licenses/>. 
  */

#ifndef THREADS_H
#define THREADS_H

#include <vector>
#include <stop_token>

#include "class.h"

void copy_worker(const Options& options, std::vector<CopyProgress>& progress, bool& failed, std::stop_token stop_token);
void wait_for_signals(std::stop_token stop_token, sigset_t signal_set, std::stop_source copy_stop, const std::vector<CopyProgress>& progress);

#endif