#ifndef OLLAMA_API_JSON_H
#define OLLAMA_API_JSON_H

#include "llm/ollama/ollama_api_types.h"

#include <nlohmann/json.hpp>

namespace ollama {

inline void to_json(nlohmann::json& j, const Message& message) {
  j = nlohmann::json{{"role", message.role}, {"content", message.content}};
}

inline void from_json(const nlohmann::json& j, Message& message) {
  j.at("role").get_to(message.role);
  j.at("content").get_to(message.content);
}

inline void to_json(nlohmann::json& j, const ChatRequest& request) {
  j = nlohmann::json{{"model", request.model},
                     {"messages", request.messages},
                     {"stream", request.stream}};
}

inline void from_json(const nlohmann::json& j, ChatResponse& response) {
  j.at("model").get_to(response.model);
  j.at("created_at").get_to(response.createdAt);
  j.at("message").get_to(response.message);
  j.at("done").get_to(response.done);
  j.at("done_reason").get_to(response.doneReason);
}
inline void to_json(nlohmann::json& j, const ChatResponse& response) {
  j = nlohmann::json{
      {"model", response.model},
      {"created_at", response.createdAt},
      {"message", response.message},
      {"done", response.done},
      {"done_reason", response.doneReason},
  };
}

}  // namespace ollama

#endif