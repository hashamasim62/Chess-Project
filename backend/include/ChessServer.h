#pragma once

#include "Game.h"
#include <string>

class ChessServer {
private:
    Game game;
    int port;

    static std::string extractJsonString(const std::string& body, const std::string& key);
    static std::string extractQueryParam(const std::string& query, const std::string& key);
    static std::string urlDecode(const std::string& s);
    static std::string buildHttpResponse(int statusCode, const std::string& statusText,
                                         const std::string& body);
    std::string handleRequest(const std::string& method, const std::string& path,
                              const std::string& query, const std::string& body);

public:
    explicit ChessServer(int serverPort = 8080);
    bool start();
};
