#include "llm/ollama/ollama_api_presets.h"

#include "llm/ollama/ollama_api_types.h"

ollama::ChatRequest ollama::presets::nonStreaming(
    const std::vector<ollama::Message>& messages) {

  ollama::ChatRequest chatRequest{};

  chatRequest.messages = messages;
  chatRequest.stream = false;

  return chatRequest;
}