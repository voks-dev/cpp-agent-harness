#ifndef HTTP_CLIENT_H
#define HTTP_CLIENT_H

#include <httplib.h>

#include <string>

struct HttpResponse {
  int status{};
  std::string body{};
};

class HttpClient {

 public:
  HttpClient(const std::string& ip, int port) : connection_(ip, port) {
    connection_.set_keep_alive(true);
  };

  HttpResponse post(const std::string& path, const std::string& body,
                    const std::string& contentType);

 private:
  httplib::Client connection_;
};

#endif