#include "ChessServer.h"

#ifdef _WIN32
  #ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
  #endif
  #include <winsock2.h>
  #include <ws2tcpip.h>
  using SocketHandle = SOCKET;
  static constexpr SocketHandle INVALID_SOCK = INVALID_SOCKET;
  #define CLOSE_SOCKET(s) closesocket(s)
#else
  #include <arpa/inet.h>
  #include <netinet/in.h>
  #include <sys/socket.h>
  #include <unistd.h>
  using SocketHandle = int;
  static constexpr SocketHandle INVALID_SOCK = -1;
  #define CLOSE_SOCKET(s) close(s)
#endif

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <sstream>

ChessServer::ChessServer(int serverPort)
    : game("Player 1", "Player 2"), port(serverPort) {}

std::string ChessServer::urlDecode(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '%' && i + 2 < s.size()) {
            std::string hex = s.substr(i + 1, 2);
            char ch = static_cast<char>(std::strtol(hex.c_str(), nullptr, 16));
            out.push_back(ch);
            i += 2;
        } else if (s[i] == '+') {
            out.push_back(' ');
        } else {
            out.push_back(s[i]);
        }
    }
    return out;
}

std::string ChessServer::extractQueryParam(const std::string& query, const std::string& key) {
    std::string prefix = key + "=";
    size_t start = 0;
    while (start < query.size()) {
        size_t amp = query.find('&', start);
        std::string pair = query.substr(start, amp == std::string::npos ? std::string::npos : amp - start);
        if (pair.rfind(prefix, 0) == 0) {
            return urlDecode(pair.substr(prefix.size()));
        }
        if (amp == std::string::npos) break;
        start = amp + 1;
    }
    return "";
}

std::string ChessServer::extractJsonString(const std::string& body, const std::string& key) {
    std::string pattern = "\"" + key + "\"";
    size_t pos = body.find(pattern);
    if (pos == std::string::npos) return "";

    pos = body.find(':', pos + pattern.size());
    if (pos == std::string::npos) return "";
    pos++;

    while (pos < body.size() && std::isspace(static_cast<unsigned char>(body[pos]))) {
        pos++;
    }
    if (pos >= body.size() || body[pos] != '"') return "";
    pos++;

    std::string result;
    while (pos < body.size() && body[pos] != '"') {
        if (body[pos] == '\\' && pos + 1 < body.size()) {
            pos++;
            switch (body[pos]) {
                case '"':  result.push_back('"'); break;
                case '\\': result.push_back('\\'); break;
                case 'n':  result.push_back('\n'); break;
                case 'r':  result.push_back('\r'); break;
                case 't':  result.push_back('\t'); break;
                default:   result.push_back(body[pos]); break;
            }
        } else {
            result.push_back(body[pos]);
        }
        pos++;
    }
    return result;
}

std::string ChessServer::buildHttpResponse(int statusCode, const std::string& statusText,
                                           const std::string& body) {
    std::ostringstream oss;
    oss << "HTTP/1.1 " << statusCode << " " << statusText << "\r\n"
        << "Content-Type: application/json; charset=utf-8\r\n"
        << "Content-Length: " << body.size() << "\r\n"
        << "Access-Control-Allow-Origin: *\r\n"
        << "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
        << "Access-Control-Allow-Headers: Content-Type\r\n"
        << "Connection: close\r\n"
        << "\r\n"
        << body;
    return oss.str();
}

std::string ChessServer::handleRequest(const std::string& method, const std::string& path,
                                       const std::string& query, const std::string& body) {
    if (method == "OPTIONS") {
        return buildHttpResponse(204, "No Content", "");
    }

    if (method == "GET" && path == "/api/health") {
        return buildHttpResponse(200, "OK", "{\"status\":\"ok\",\"engine\":\"C++ OOP Chess\"}");
    }

    if (method == "GET" && path == "/api/state") {
        return buildHttpResponse(200, "OK", game.toJson());
    }

    if (method == "GET" && path == "/api/moves") {
        std::string from = extractQueryParam(query, "from");
        if (from.empty()) {
            return buildHttpResponse(400, "Bad Request", "{\"error\":\"Missing 'from' query parameter.\"}");
        }
        return buildHttpResponse(200, "OK", game.legalMovesToJson(from));
    }

    if (method == "POST" && path == "/api/move") {
        std::string from = extractJsonString(body, "from");
        std::string to = extractJsonString(body, "to");
        std::string promoStr = extractJsonString(body, "promotion");
        char promo = promoStr.empty() ? '\0' : promoStr[0];

        MoveResult res = game.makeApiMove(from, to, promo);
        std::ostringstream oss;
        if (res.ok) {
            oss << "{\"ok\":true,\"move\":{"
                << "\"from\":\"" << res.record.from << "\","
                << "\"to\":\"" << res.record.to << "\","
                << "\"piece\":\"" << res.record.piece << "\","
                << "\"captured\":\"" << (res.record.captured ? std::string(1, res.record.captured) : "") << "\","
                << "\"isCheck\":" << (res.record.isCheck ? "true" : "false") << ","
                << "\"isCheckmate\":" << (res.record.isCheckmate ? "true" : "false") << ","
                << "\"isCastling\":" << (res.record.isCastling ? "true" : "false") << ","
                << "\"isEnPassant\":" << (res.record.isEnPassant ? "true" : "false") << ","
                << "\"notation\":\"" << res.record.notation << "\""
                << "},\"state\":" << game.toJson() << "}";
            return buildHttpResponse(200, "OK", oss.str());
        } else {
            oss << "{\"ok\":false,\"needsPromotion\":"
                << (res.needsPromotion ? "true" : "false")
                << ",\"error\":\"" << res.error
                << "\",\"state\":" << game.toJson() << "}";
            return buildHttpResponse(400, "Bad Request", oss.str());
        }
    }

    if (method == "POST" && path == "/api/reset") {
        std::string p1 = extractJsonString(body, "player1");
        std::string p2 = extractJsonString(body, "player2");
        game.reset(p1, p2);
        return buildHttpResponse(200, "OK", game.toJson());
    }

    return buildHttpResponse(404, "Not Found", "{\"error\":\"Endpoint not found.\"}");
}

bool ChessServer::start() {
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "Failed to initialize Winsock.\n";
        return false;
    }
#endif

    SocketHandle serverSock = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSock == INVALID_SOCK) {
        std::cerr << "Failed to create socket.\n";
#ifdef _WIN32
        WSACleanup();
#endif
        return false;
    }

    int opt = 1;
    setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&opt), sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(static_cast<unsigned short>(port));

    if (bind(serverSock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::cerr << "Failed to bind to port " << port << ".\n";
        CLOSE_SOCKET(serverSock);
#ifdef _WIN32
        WSACleanup();
#endif
        return false;
    }

    if (listen(serverSock, 16) < 0) {
        std::cerr << "Failed to listen on port " << port << ".\n";
        CLOSE_SOCKET(serverSock);
#ifdef _WIN32
        WSACleanup();
#endif
        return false;
    }

    std::cout << "============================================\n";
    std::cout << "  C++ OOP Chess API Server Running\n";
    std::cout << "  http://localhost:" << port << "/api/state\n";
    std::cout << "  Press Ctrl+C to stop.\n";
    std::cout << "============================================\n";
    std::cout.flush();

    while (true) {
        sockaddr_in clientAddr{};
        socklen_t clientLen = sizeof(clientAddr);
        SocketHandle clientSock = accept(serverSock, reinterpret_cast<sockaddr*>(&clientAddr), &clientLen);
        if (clientSock == INVALID_SOCK) {
            continue;
        }

        // Read HTTP request headers and body
        std::string request;
        char buffer[4096];
        size_t headerEnd = std::string::npos;
        int contentLength = 0;

        while (true) {
            int bytes = recv(clientSock, buffer, sizeof(buffer) - 1, 0);
            if (bytes <= 0) break;
            buffer[bytes] = '\0';
            request.append(buffer, bytes);

            if (headerEnd == std::string::npos) {
                headerEnd = request.find("\r\n\r\n");
                if (headerEnd != std::string::npos) {
                    std::string lowerHeaders = request.substr(0, headerEnd);
                    std::transform(lowerHeaders.begin(), lowerHeaders.end(), lowerHeaders.begin(),
                                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                    size_t clPos = lowerHeaders.find("content-length:");
                    if (clPos != std::string::npos) {
                        contentLength = std::atoi(lowerHeaders.c_str() + clPos + 15);
                    }
                }
            }

            if (headerEnd != std::string::npos) {
                size_t bodyRead = request.size() - (headerEnd + 4);
                if (static_cast<int>(bodyRead) >= contentLength) {
                    break;
                }
            }
        }

        if (!request.empty()) {
            size_t lineEnd = request.find("\r\n");
            std::string requestLine = (lineEnd == std::string::npos) ? request : request.substr(0, lineEnd);
            std::istringstream lineStream(requestLine);
            std::string method, target;
            lineStream >> method >> target;

            std::string path = target;
            std::string query;
            size_t qPos = target.find('?');
            if (qPos != std::string::npos) {
                path = target.substr(0, qPos);
                query = target.substr(qPos + 1);
            }

            std::string body;
            if (headerEnd != std::string::npos && headerEnd + 4 < request.size()) {
                body = request.substr(headerEnd + 4);
            }

            std::string response = handleRequest(method, path, query, body);
            size_t totalSent = 0;
            while (totalSent < response.size()) {
                int sent = send(clientSock, response.c_str() + totalSent,
                                static_cast<int>(response.size() - totalSent), 0);
                if (sent <= 0) break;
                totalSent += static_cast<size_t>(sent);
            }
        }

        CLOSE_SOCKET(clientSock);
    }

    CLOSE_SOCKET(serverSock);
#ifdef _WIN32
    WSACleanup();
#endif
    return true;
}
