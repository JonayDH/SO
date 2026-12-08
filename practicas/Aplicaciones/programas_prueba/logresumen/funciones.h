#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <string>
#include <expected>
#include <system_error>
#include <vector>
#include <stop_token>

struct Progress {

  std::string path = "";
  size_t total_bytes_read = 0;
  size_t total_bytes_jump = 0;
};

bool parse_arguments(int argc, char* argv[]);
bool is_regular_file(const std::string& path);
bool is_directory(const std::string& path);

std::unexpected<std::system_error> system_error_from_errno(std::string context);
std::expected<void, std::system_error> read_file(const std::string& file_path, size_t& total_bytes_read, size_t& total_bytes_jump, std::stop_token stop_token);

std::expected<void, std::system_error> informe_write(const std::string& ruta, const std::vector<Progress>& progresos);
std::string get_file_path(const std::string& origen, const std::string& carpeta_destino);

void wait_for_signals(std::stop_token stop_token, sigset_t signal_set, std::stop_source copy_stop, const std::atomic<int>& ficheros_procesados); // 
void copy_worker(std::vector<Progress>& progreso, const std::atomic<int>& ficheros_procesados, int argc, char* argv[], std::stop_token stop_token, bool& copy_failed);

//std::stop_token --> Indica al hilo cuando pararse
//stop_source --> Pide a otro hilo que se pare
//std::atomic<int> --> Los hilos no puedan modificar una variable al mismo tiempo


// int dinero{};

// {
//   if (deuda < dinero) {

//     dinero -= deuda;
//   }
// }

// {
//   if (deuda2 < dinero) {

//     dinero -= deuda2;
//   }
// }

#endif