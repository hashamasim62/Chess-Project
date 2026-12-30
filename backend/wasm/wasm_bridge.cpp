// WebAssembly bridge: exposes the C++ OOP engine to the browser.
// Mirrors the JSON produced by the Android JNI bridge and the HTTP server.
#include <emscripten/emscripten.h>
#include "Game.h"

#include <sstream>
#include <string>

namespace {
Game g_game("Player 1", "Player 2");
std::string g_result;  // keeps the returned char* alive until the next call

const char* reply(const std::string& json) {
    g_result = json;
    return g_result.c_str();
}

std::string jsonEscape(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:   out.push_back(c); break;
        }
    }
    return out;
}
} // namespace

extern "C" {

EMSCRIPTEN_KEEPALIVE const char* chess_get_state() {
    return reply(g_game.toJson());
}

EMSCRIPTEN_KEEPALIVE const char* chess_get_legal_moves(const char* from) {
    return reply(g_game.legalMovesToJson(from));
}

EMSCRIPTEN_KEEPALIVE const char* chess_make_move(const char* from, const char* to,
                                                 const char* promotion) {
    MoveResult res = g_game.makeApiMove(from, to, promotion[0]);

    std::ostringstream oss;
    if (res.ok) {
        oss << "{\"ok\":true,\"move\":{"
            << "\"from\":\"" << jsonEscape(res.record.from) << "\","
            << "\"to\":\"" << jsonEscape(res.record.to) << "\","
            << "\"piece\":\"" << res.record.piece << "\","
            << "\"captured\":\"" << (res.record.captured ? std::string(1, res.record.captured) : "") << "\","
            << "\"isCheck\":" << (res.record.isCheck ? "true" : "false") << ","
            << "\"isCheckmate\":" << (res.record.isCheckmate ? "true" : "false") << ","
            << "\"isCastling\":" << (res.record.isCastling ? "true" : "false") << ","
            << "\"isEnPassant\":" << (res.record.isEnPassant ? "true" : "false") << ","
            << "\"notation\":\"" << jsonEscape(res.record.notation) << "\""
            << "},\"state\":" << g_game.toJson() << "}";
    } else {
        oss << "{\"ok\":false,\"needsPromotion\":"
            << (res.needsPromotion ? "true" : "false")
            << ",\"error\":\"" << jsonEscape(res.error)
            << "\",\"state\":" << g_game.toJson() << "}";
    }

    return reply(oss.str());
}

EMSCRIPTEN_KEEPALIVE const char* chess_reset(const char* p1, const char* p2) {
    g_game.reset(p1, p2);
    return reply(g_game.toJson());
}

} // extern "C"
