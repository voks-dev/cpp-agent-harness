#include "file_logger.h"
#include "llm/ollama/ollama_api_json.h"

#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/spdlog.h>
#include <nlohmann/json.hpp>

#include <chrono>
#include <filesystem>
#include <format>
#include <string_view>
#include <utility>

namespace {
constexpr std::string_view kLoggerName{"session_logger"};

std::chrono::sys_seconds getTimeNow() {
  return std::chrono::floor<std::chrono::seconds>(
      std::chrono::system_clock::now());
}

std::string makeSessionLogPath(std::string_view logDir) {
  if (!logDir.empty() && logDir.back() == '/')
    logDir.remove_suffix(1);

  return std::format("{}/session_log_{:%d-%m-%Y_%H-%M-%S}.jsonl", logDir,
                     getTimeNow());
}

}  // namespace

FileLogger::FileLogger(std::string_view logDir) {
  std::filesystem::create_directories(logDir);

  auto fileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(
      makeSessionLogPath(logDir));

  logger_ = std::make_unique<spdlog::logger>(std::string{kLoggerName},
                                             std::move(fileSink));

  logger_->set_pattern("%v");
  logger_->set_level(spdlog::level::info);
  logger_->flush_on(spdlog::level::info);
};

FileLogger::~FileLogger() = default;

void FileLogger::logEvent(std::string_view event) {
  nlohmann::json j;
  j["time"] = std::format("{:%FT%T}", getTimeNow());
  j["level"] = "info";
  j["type"] = "event";
  j["payload"] = event;

  logger_->info("{}", j.dump());
};

void FileLogger::logLlmResponse(ollama::ChatResponse llmResponse) {
  nlohmann::json j;
  j["time"] = std::format("{:%FT%T}", getTimeNow());
  j["level"] = "info";
  j["type"] = "llmResponse";
  j["payload"] = llmResponse;

  logger_->info("{}", j.dump());
};
