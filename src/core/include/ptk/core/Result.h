#pragma once

#include <string>

namespace ptk {

enum class Status {
  Ok = 0,
  Error = 1,
};

struct Result {
  Status status{Status::Ok};
  std::string message{};

  static Result ok() { return Result{Status::Ok, {}}; }
  static Result error(std::string msg) { return Result{Status::Error, std::move(msg)}; }
  explicit operator bool() const { return status == Status::Ok; }
};

template <class T>
struct ResultT {
  Status status{Status::Ok};
  std::string message{};
  T value{};

  static ResultT ok(T v) {
    ResultT r;
    r.status = Status::Ok;
    r.value = std::move(v);
    return r;
  }

  static ResultT error(std::string msg) {
    ResultT r;
    r.status = Status::Error;
    r.message = std::move(msg);
    return r;
  }

  explicit operator bool() const { return status == Status::Ok; }
};

} // namespace ptk

