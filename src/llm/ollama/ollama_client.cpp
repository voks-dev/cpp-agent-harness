#include "llm/ollama/ollama_client.h"

#include "http_client.h"
#include "llm/ollama/ollama_api_json.h"
#include "llm/ollama/ollama_api_types.h"

#include <nlohmann/json.hpp>

#include <stdexcept>
#include <string>

ollama::ChatResponse OllamaClient::chat(ollama::ChatRequest apiPreset) {

  const std::string contentType{"application/json"};
  const std::string path{"/api/chat"};

  apiPreset.model = modelName_;

  nlohmann::json payload = apiPreset;
  std::string body{payload.dump()};

  HttpResponse response{httpClient_.post(path, body, contentType)};

  if (response.status != 200)
    throw std::runtime_error("[ollama] Ollama HTTP " +
                             std::to_string(response.status) + ": " +
                             response.body);
  if (response.body.empty())
    throw std::runtime_error(
        "[ollama] returned 200 with empty body for /api/chat");

  try {
    return nlohmann::json::parse(response.body).get<ollama::ChatResponse>();
  } catch (const nlohmann::json::exception& e) {
    throw std::runtime_error(
        std::string("[ollama] Failed to parse Ollama response: ") + e.what());
  }
};
