#ifndef COPYPROGRESS_H
#define COPYPROGRESS_H

#include <string>
#include <atomic>

struct CopyProgress {

  std::string src_path;
  std::string dest_path;
  std::uintmax_t total_bytes;
  std::atomic<std::uintmax_t> copied_bytes = 0;
};

#endif