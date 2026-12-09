#pragma once

#include <string>
#include <vector>

#include <absl/status/statusor.h>

namespace core {
    absl::StatusOr<std::vector<int>> FromIntLines(const std::string& str);

    absl::StatusOr<std::string> ReadInput(const std::string& name);
    absl::StatusOr<std::vector<int>> ReadIntLines(const std::string& name);
}