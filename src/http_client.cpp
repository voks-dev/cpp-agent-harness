#include "http_client.h"

#include <string>

HttpResponse HttpClient::post(const std::string& path, const std::string& body,
                              const std::string& contentType) {

  auto response{connection_.Post(path, body, contentType)};

  return {response->status, response->body};
}
