#pragma once

#include <string>
#include <vector>

namespace ninfer::serve {

struct RouteParam {
    std::string name;
    std::string in;         // path|query|header|body
    std::string type;
    std::string description;
};

struct RouteSchemaEntry {
    std::string method;        // GET|POST|DELETE
    std::string path;          // "/v1/responses/{id}"
    std::string path_pattern;  // regex form or "" when the path has no parameters
    std::vector<RouteParam> params;
    std::string request_type;  // "application/json" or "" for GET/DELETE without body
    std::string response_type; // "application/json" | "text/event-stream" | ""
    std::string description;
    bool auth_required = false;
};

// Fixed schema of all firefly HTTP routes registered by HttpServer.
[[nodiscard]] std::vector<RouteSchemaEntry> firefly_route_schema_entries();

// Valid JSON array of the schema entries (nlohmann/json).
[[nodiscard]] std::string firefly_route_schema_json();

} // namespace ninfer::serve
