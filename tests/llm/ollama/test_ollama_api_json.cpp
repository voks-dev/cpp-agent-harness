#include "llm/ollama/ollama_api_json.h"
#include "llm/ollama/ollama_api_types.h"

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

TEST(OllamaApiSerializeTest, ToJsonThenMessageFromJson) {
  const ollama::Message messageOriginal{"user", "test message"};

  nlohmann::json j = messageOriginal;
  const ollama::Message messageRestored(j.get<ollama::Message>());

  EXPECT_EQ(messageRestored.role, messageOriginal.role);
  EXPECT_EQ(messageRestored.content, messageOriginal.content);
}

TEST(OllamaApiSerializeTest, ToJsonSerializeChatRequest) {
  const std::vector<ollama::Message> messages{{"user", "test message"}};
  const ollama::ChatRequest original("model", messages, false);

  nlohmann::json j = original;

  EXPECT_EQ(j.at("model").get<std::string>(), original.model);
  EXPECT_EQ(j.at("stream").get<bool>(), original.stream);
  ASSERT_EQ(j.at("messages").size(), 1u);
  EXPECT_EQ(j.at("messages")[0].at("role").get<std::string>(), "user");
  EXPECT_EQ(j.at("messages")[0].at("content").get<std::string>(),
            "test message");
}

TEST(OllamaApiSerializeTest, FromJsonThenChatResponse) {
  const nlohmann::json raw = nlohmann::json::parse(R"({
        "model": "model",
        "created_at": "2026-11-09T10:30:00.123456Z",
        "message": {
            "role": "assistant",
            "content": "test message"
        },
        "done": true,
        "done_reason": "stop"
    })");

  ollama::ChatResponse response{};
  ollama::from_json(raw, response);

  EXPECT_EQ(response.model, "model");
  EXPECT_EQ(response.createdAt, "2026-11-09T10:30:00.123456Z");
  EXPECT_EQ(response.message.role, "assistant");
  EXPECT_EQ(response.message.content, "test message");
  EXPECT_TRUE(response.done);
  EXPECT_EQ(response.doneReason, "stop");
}

TEST(OllamaApiSerializeTest, ToJsonSerializeChatResponse) {
  ollama::ChatResponse original{"model", "2026-11-09T10:30:00.123456Z",
                                ollama::Message{"assistant", "test message"},
                                true, "stop"};

  nlohmann::json j = original;

  EXPECT_EQ(j.at("model").get<std::string>(), "model");
  EXPECT_EQ(j.at("created_at").get<std::string>(),
            "2026-11-09T10:30:00.123456Z");
  EXPECT_EQ(j.at("message").at("role").get<std::string>(), "assistant");
  EXPECT_EQ(j.at("message").at("content").get<std::string>(), "test message");
  EXPECT_TRUE(j.at("done").get<bool>());
  EXPECT_EQ(j.at("done_reason").get<std::string>(), "stop");
}

TEST(OllamaApiSerializeTest, ToJsonChatResponseKeepsEscapingSafe) {
  ollama::ChatResponse original{};
  original.model = "model";
  original.message =
      ollama::Message{"assistant", "line1\nline2 \"quoted\" \\slash\\"};

  nlohmann::json j = original;
  const auto dumped = j.dump();

  EXPECT_EQ(dumped.find('\n'), std::string::npos);

  const auto parsed = nlohmann::json::parse(dumped);
  EXPECT_EQ(parsed.at("message").at("content").get<std::string>(),
            original.message.content);
}