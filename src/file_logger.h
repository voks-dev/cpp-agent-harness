#ifndef FILE_LOGGER_H
#define FILE_LOGGER_H

#include "llm/ollama/ollama_api_types.h"

#include <memory>
#include <string_view>

namespace spdlog {
class logger;
}

class FileLogger {
 public:
  explicit FileLogger(std::string_view logDir);
  ~FileLogger();

  FileLogger(const FileLogger&) = delete;
  FileLogger& operator=(const FileLogger&) = delete;
  FileLogger(FileLogger&&) = default;
  FileLogger& operator=(FileLogger&&) = default;

  void logEvent(std::string_view event);
  void logLlmResponse(ollama::ChatResponse llmResponse);

 private:
  std::unique_ptr<spdlog::logger> logger_;
};

#endif