#include "ollama_api_types.h"

#include <nlohmann/json.hpp>



inline void to_json(nlohmann::json &j, const ollama::Message &message) {
  j = nlohmann::json{{"role", message.role}, {"content", message.content}};
}

inline void from_json(const nlohmann::json &j, ollama::Message &message) {
  j.at("role").get_to(message.role);
  j.at("content").get_to(message.content);
}

inline void to_json(nlohmann::json &j, const ollama::ChatRequest &request) {
  j = nlohmann::json{{"model", request.model},
                     {"message", request.message}};
}

inline void from_json(const nlohmann::json &j, ollama::ChatResponse &response) {
  j.at("model").get_to(response.model);
  j.at("created_at").get_to(response.createdAt);
  j.at("message").get_to(response.message);
  j.at("done").get_to(response.done);
  j.at("done_reason").get_to(response.doneReason);
}