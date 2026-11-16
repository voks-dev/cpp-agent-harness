#ifndef OLLAMA_API_PRESETS_H
#define OLLAMA_API_PRESETS_H

#include "llm/ollama/ollama_api_types.h"

#include <vector>

namespace ollama::presets {

ollama::ChatRequest nonStreaming(const std::vector<ollama::Message>& messages);

}  // namespace ollama::presets

#endif