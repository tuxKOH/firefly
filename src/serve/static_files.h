#pragma once

#include <string>

namespace ninfer::serve {

// Resolves url_path to a filesystem path under root. Returns "" when unsafe
// (path traversal "..", escaping root) or when the path names no file.
// Otherwise returns root + normalized url_path.
[[nodiscard]] std::string resolve_static_file_path(const std::string& root,
                                                   const std::string& url_path);

// Content-Type by extension: .html->text/html, .css->text/css,
// .js->application/javascript, .json->application/json, .png->image/png,
// .svg->image/svg+xml, otherwise application/octet-stream.
[[nodiscard]] std::string static_file_content_type(const std::string& path);

// true when the last segment of url_path has no dot (SPA route -> fallback to
// index.html); false when it carries an extension (static file).
[[nodiscard]] bool spa_fallback_needed(const std::string& url_path);

} // namespace ninfer::serve
