#include "serve/routes_schema.h"

#include <nlohmann/json.hpp>

#include <string>
#include <vector>

namespace ninfer::serve {
namespace {

RouteParam path_param(const std::string& name, const std::string& description) {
    return RouteParam{name, "path", "string", description};
}

std::vector<RouteSchemaEntry> build_entries() {
    std::vector<RouteSchemaEntry> entries;

    entries.push_back(RouteSchemaEntry{
        "GET", "/health", "", {}, "", "application/json",
        "Liveness probe. Reports service status without requiring authentication.", false});

    entries.push_back(RouteSchemaEntry{
        "POST", "/ninfer/model/defaults", "", {}, "application/json", "application/json",
        "Updates per-process serving defaults. Requires the launcher token header and is "
        "restricted to the owning launcher.",
        true});

    entries.push_back(RouteSchemaEntry{
        "GET", "/ninfer/model", "", {}, "", "application/json",
        "Reports the current model residency state and offload phase.", true});

    entries.push_back(RouteSchemaEntry{
        "POST", "/ninfer/model/offload", "", {}, "", "application/json",
        "Offloads the loaded model from GPU memory to host memory.", true});

    entries.push_back(RouteSchemaEntry{
        "POST", "/ninfer/model/load", "", {}, "", "application/json",
        "Loads the model from host memory back into GPU memory.", true});

    entries.push_back(RouteSchemaEntry{
        "GET", "/v1/models", "", {}, "", "application/json",
        "Lists the models available for inference (OpenAI-compatible).", true});

    entries.push_back(RouteSchemaEntry{
        "GET", "/v1/models/{id}", "/v1/models/(.+)", {path_param("id", "Model identifier.")},
        "", "application/json", "Returns the model object for the given identifier.", true});

    entries.push_back(RouteSchemaEntry{
        "POST", "/v1/chat/completions", "", {}, "application/json", "application/json",
        "OpenAI-compatible chat completions. Streams text/event-stream when stream is true.",
        true});

    entries.push_back(RouteSchemaEntry{
        "POST", "/v1/responses", "", {}, "application/json", "application/json",
        "Creates a response object. Streams text/event-stream when stream is true.", true});

    entries.push_back(RouteSchemaEntry{
        "POST", "/v1/ninfer/visual-preread", "", {}, "application/json", "application/json",
        "Pre-reads visual inputs attached to a response request.", true});

    entries.push_back(RouteSchemaEntry{
        "POST", "/v1/ninfer/visual-choice", "", {}, "application/json", "application/json",
        "Resolves a visual choice for a response request.", true});

    entries.push_back(RouteSchemaEntry{
        "POST", "/v1/responses/input_tokens", "", {}, "application/json", "application/json",
        "Counts the input tokens of a responses request without generating.", true});

    entries.push_back(RouteSchemaEntry{
        "POST", "/v1/responses/compact", "", {}, "application/json", "application/json",
        "Compacts the stored input history of a response.", true});

    entries.push_back(RouteSchemaEntry{
        "POST", "/v1/responses/{id}/cancel", "/v1/responses/([^/]+)/cancel",
        {path_param("id", "Response identifier.")}, "", "application/json",
        "Cancels an in-flight response by id.", true});

    entries.push_back(RouteSchemaEntry{
        "GET", "/v1/responses/{id}/input_items", "/v1/responses/([^/]+)/input_items",
        {path_param("id", "Response identifier.")}, "", "application/json",
        "Returns the input items of a stored response.", true});

    entries.push_back(RouteSchemaEntry{
        "GET", "/v1/responses/{id}", "/v1/responses/([^/]+)",
        {path_param("id", "Response identifier.")}, "", "application/json",
        "Retrieves a stored response by id.", true});

    entries.push_back(RouteSchemaEntry{
        "DELETE", "/v1/responses/{id}", "/v1/responses/([^/]+)",
        {path_param("id", "Response identifier.")}, "", "application/json",
        "Deletes a stored response by id.", true});

    entries.push_back(RouteSchemaEntry{
        "POST", "/v1/messages/count_tokens", "", {}, "application/json", "application/json",
        "Counts tokens for an Anthropic messages request.", true});

    entries.push_back(RouteSchemaEntry{
        "POST", "/v1/messages", "", {}, "application/json", "application/json",
        "Anthropic-compatible messages endpoint. Streams text/event-stream when stream is true.",
        true});

    return entries;
}

} // namespace

std::vector<RouteSchemaEntry> firefly_route_schema_entries() { return build_entries(); }

std::string firefly_route_schema_json() {
    nlohmann::json array = nlohmann::json::array();
    for (const RouteSchemaEntry& entry : firefly_route_schema_entries()) {
        nlohmann::json params = nlohmann::json::array();
        for (const RouteParam& param : entry.params) {
            params.push_back(nlohmann::json{{"name", param.name},
                                            {"in", param.in},
                                            {"type", param.type},
                                            {"description", param.description}});
        }
        array.push_back(nlohmann::json{{"method", entry.method},
                                       {"path", entry.path},
                                       {"path_pattern", entry.path_pattern},
                                       {"params", params},
                                       {"request", entry.request_type},
                                       {"response", entry.response_type},
                                       {"description", entry.description},
                                       {"auth_required", entry.auth_required}});
    }
    return array.dump();
}

} // namespace ninfer::serve
