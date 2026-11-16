#ifndef OLLAMA_CLIENT_H
#define OLLAMA_CLIENT_H

#include "http_client.h"
#include "llm/ollama/ollama_api_types.h"

#include <string>

class OllamaClient {

 public:
  OllamaClient(const std::string& ip, int port, const std::string& modelName)
      : ip_(ip),
        port_(port),
        modelName_(modelName),
        httpClient_(ip, port) {};

  ollama::ChatResponse chat(ollama::ChatRequest apiPreset);

 private:
  std::string ip_{};
  int port_{};
  std::string modelName_{};
  HttpClient httpClient_;
};

#endif