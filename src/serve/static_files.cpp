#include "serve/static_files.h"

#include <string>
#include <string_view>
#include <vector>

namespace ninfer::serve {
namespace {

// Splits a URL path on '/' and drops empty segments.
std::vector<std::string> split_path_segments(std::string_view path) {
    std::vector<std::string> segments;
    std::string_view::size_type start = 0;
    while (start <= path.size()) {
        const std::string_view::size_type slash = path.find('/', start);
        const std::string_view segment =
            slash == std::string_view::npos ? path.substr(start) : path.substr(start, slash - start);
        if (!segment.empty()) {
            segments.emplace_back(segment);
        }
        if (slash == std::string_view::npos) {
            break;
        }
        start = slash + 1;
    }
    return segments;
}

std::string_view extension_of(std::string_view path) {
    const std::string_view::size_type slash = path.find_last_of('/');
    const std::string_view name = slash == std::string_view::npos ? path : path.substr(slash + 1);
    const std::string_view::size_type dot = name.find_last_of('.');
    if (dot == std::string_view::npos || dot + 1 == name.size()) {
        return {};
    }
    return name.substr(dot + 1);
}

} // namespace

std::string resolve_static_file_path(const std::string& root, const std::string& url_path) {
    if (root.empty() || url_path.empty()) {
        return {};
    }
    if (url_path.find('\0') != std::string::npos) {
        return {};
    }

    std::string normalized = url_path;
    if (normalized.front() != '/') {
        normalized.insert(normalized.begin(), '/');
    }

    std::string joined;
    for (const std::string& segment : split_path_segments(normalized)) {
        if (segment == "..") {
            return {}; // path traversal
        }
        if (segment == ".") {
            continue;
        }
        if (!joined.empty()) {
            joined.push_back('/');
        }
        joined += segment;
    }
    if (joined.empty()) {
        return {}; // no file name (e.g. "/")
    }

    std::string resolved = root;
    if (resolved.back() != '/') {
        resolved.push_back('/');
    }
    resolved += joined;

    // Defense in depth: the result must stay under root.
    if (resolved.rfind(root, 0) != 0) {
        return {};
    }
    return resolved;
}

std::string static_file_content_type(const std::string& path) {
    const std::string_view extension = extension_of(path);
    if (extension == "html" || extension == "htm") {
        return "text/html";
    }
    if (extension == "css") {
        return "text/css";
    }
    if (extension == "js") {
        return "application/javascript";
    }
    if (extension == "json") {
        return "application/json";
    }
    if (extension == "png") {
        return "image/png";
    }
    if (extension == "svg") {
        return "image/svg+xml";
    }
    return "application/octet-stream";
}

bool spa_fallback_needed(const std::string& url_path) {
    const std::string_view::size_type slash = url_path.find_last_of('/');
    const std::string_view last_segment =
        slash == std::string_view::npos ? std::string_view(url_path) : url_path.substr(slash + 1);
    return last_segment.find('.') == std::string_view::npos;
}

} // namespace ninfer::serve
