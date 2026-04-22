#pragma once

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace gcad::algo {

enum class AlgoStatus {
  Ok,
  Partial,
  Failed,
};

struct AlgoDiagnostics {
  int code{0};
  std::string message;
  std::vector<std::uint64_t> relatedTopo;
};

template <class T>
struct AlgoResult {
  AlgoStatus status{AlgoStatus::Failed};
  T value{};
  AlgoDiagnostics diag{};

  static AlgoResult Ok(T v) {
    AlgoResult r;
    r.status = AlgoStatus::Ok;
    r.value = std::move(v);
    return r;
  }

  static AlgoResult Failed(int code, std::string msg) {
    AlgoResult r;
    r.status = AlgoStatus::Failed;
    r.diag.code = code;
    r.diag.message = std::move(msg);
    return r;
  }
};

} // namespace gcad::algo

