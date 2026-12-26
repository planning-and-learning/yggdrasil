// Copyright (C) 2026 Dominik Drexler
// SPDX-License-Identifier: AGPL-3.0-only

#ifndef YGG_IO_PROJECT_PATH_HPP_
#define YGG_IO_PROJECT_PATH_HPP_

#include <cerrno>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <string_view>
#include <system_error>

namespace ygg::common
{

inline std::filesystem::path resolve_path(const std::filesystem::path& prefix, std::string_view path)
{
    const auto result = std::filesystem::path(std::string(path));
    return result.is_absolute() ? result : prefix / result;
}

/// The contents of the file; throws std::filesystem::filesystem_error where it cannot be opened (in Python an OSError: FileNotFoundError, ...).
inline std::string read_file(const std::filesystem::path& path)
{
    auto stream = std::ifstream(path, std::ios::binary);
    if (!stream)
        throw std::filesystem::filesystem_error("Could not open file", path, std::error_code(errno, std::generic_category()));

    return std::string(std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>());
}

#ifdef ROOT_DIR
inline std::filesystem::path root_path() { return std::filesystem::path(std::string(ROOT_DIR)); }

inline std::filesystem::path data_path(std::string_view path) { return resolve_path(root_path() / "data", path); }

inline std::filesystem::path benchmarks_path(std::string_view path) { return resolve_path(root_path() / "benchmarks", path); }
#endif

}  // namespace ygg::common

#endif
