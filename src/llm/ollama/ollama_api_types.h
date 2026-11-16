#ifndef OLLAMA_API_H
#define OLLAMA_API_H

#include <string>
#include <vector>

namespace ollama {

struct Message {
  std::string role{};
  std::string content{};
};

struct ChatRequest {
  std::string model{};
  std::vector<Message> messages{};
  bool stream{};
};

struct ChatResponse {
  std::string model{};
  std::string createdAt{};
  Message message{};
  bool done{false};
  std::string doneReason{};
};
};  // namespace ollama

#endif