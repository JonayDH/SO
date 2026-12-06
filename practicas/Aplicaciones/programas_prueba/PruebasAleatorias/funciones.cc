#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <vector>
#include <stdint.h>

#include "funciones.h"

std::unexpected<std::system_error> SystemErrorFromErrno(const std::string& context) {

  return std::unexpected(std::system_error(errno, std::system_category(), std::move(context)));
}

bool IsDirectory(const std::string& path) {

  struct stat st;

  if (stat(path.c_str(), &st) == -1) {

    return false;
  }

  if (S_ISDIR(st.st_mode)) {

    return true;
  } else {

    return false;
  }
}

bool IsSameFile(const std::string& path1, const std::string& path2) {

  struct stat st1;
  struct stat st2;

  if ((stat(path1.c_str(), &st1) == -1) || (stat(path2.c_str(), &st2) == -1)) {

    return false;
  }

  if ((st1.st_ino == st2.st_ino) && (st1.st_dev == st2.st_dev)) {

    return true;
  }

  return false;
}

std::expected<void,std::system_error> Copy(const std::string& source_path, const std::string& dest_path, mode_t dst_perms) {

  int src_fd = open(source_path.c_str(), O_RDONLY);

  if (src_fd == -1) {

    return SystemErrorFromErrno("No se pudo abrir el fichero de origen.");
  }

  int dst_fd = open(dest_path.c_str(), O_WRONLY | O_TRUNC | O_CREAT, dst_perms);

  if (dst_fd == -1) {

    auto aux = SystemErrorFromErrno("No se pudo abrir el fichero de destino.");
    close(src_fd);

    return aux;
  }

  ssize_t bytes_read{};
  size_t total_read{};
  size_t bytes_need_read{2048};

  ssize_t bytes_write{};
  size_t total_write{};
  size_t bytes_need_write{};

  std::vector<uint8_t> buffer;

  while (true) {

    buffer.resize(bytes_need_read);

    while (total_read < bytes_need_read) {

      bytes_read = read(src_fd, buffer.data() + total_read, bytes_need_read - total_read);

      if (bytes_read == -1) {

        auto aux = SystemErrorFromErrno("No se pudo leer el fichero de origen");

        close(src_fd);
        close(dst_fd);

        return aux;
      } else if (bytes_read == 0) {

        break;
      }

      total_read += static_cast<size_t>(bytes_read);
    }

    buffer.resize(total_read);
    bytes_need_write = total_read;

    while (total_write < bytes_need_write) {

      bytes_write = write(dst_fd, buffer.data() + total_write, bytes_need_write - total_write);

      if (bytes_write == -1) {

        auto aux = SystemErrorFromErrno("No se pudo escribir en el fichero destino.");

        close(src_fd);
        close(dst_fd);

        return aux;
      } else if (bytes_write == 0) {

        break;
      }

      total_write += static_cast<size_t>(bytes_write);
    }

    if (bytes_read == 0) {

      break;
    }
  
    bytes_read = 0;
    total_read = 0;
    bytes_need_read = 2048;

    bytes_write = 0;
    total_write = 0;
    bytes_need_write = 0;
  }

  close(src_fd);
  close(dst_fd);

  return {};
}