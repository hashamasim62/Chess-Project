#include <jni.h>
#include "Game.h"

#include <mutex>
#include <sstream>
#include <string>

namespace {
std::mutex g_gameMutex;
Game g_game("Player 1", "Player 2");

std::string jstringToStdString(JNIEnv* env, jstring jstr) {
    if (jstr == nullptr) return "";
    const char* chars = env->GetStringUTFChars(jstr, nullptr);
    if (chars == nullptr) return "";
    std::string out(chars);
    env->ReleaseStringUTFChars(jstr, chars);
    return out;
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

JNIEXPORT jstring JNICALL
Java_com_oopchess_app_ChessBridge_nativeGetState(JNIEnv* env, jobject /*thiz*/) {
    std::lock_guard<std::mutex> lock(g_gameMutex);
    std::string json = g_game.toJson();
    return env->NewStringUTF(json.c_str());
}

JNIEXPORT jstring JNICALL
Java_com_oopchess_app_ChessBridge_nativeGetLegalMoves(JNIEnv* env, jobject /*thiz*/, jstring jFrom) {
    std::string from = jstringToStdString(env, jFrom);
    std::lock_guard<std::mutex> lock(g_gameMutex);
    std::string json = g_game.legalMovesToJson(from);
    return env->NewStringUTF(json.c_str());
}

JNIEXPORT jstring JNICALL
Java_com_oopchess_app_ChessBridge_nativeMakeMove(
    JNIEnv* env, jobject /*thiz*/, jstring jFrom, jstring jTo, jstring jPromotion) {
    std::string from = jstringToStdString(env, jFrom);
    std::string to = jstringToStdString(env, jTo);
    std::string promoStr = jstringToStdString(env, jPromotion);
    char promo = promoStr.empty() ? '\0' : promoStr[0];

    std::lock_guard<std::mutex> lock(g_gameMutex);
    MoveResult res = g_game.makeApiMove(from, to, promo);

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

    std::string out = oss.str();
    return env->NewStringUTF(out.c_str());
}

JNIEXPORT jstring JNICALL
Java_com_oopchess_app_ChessBridge_nativeResetGame(
    JNIEnv* env, jobject /*thiz*/, jstring jP1, jstring jP2) {
    std::string p1 = jstringToStdString(env, jP1);
    std::string p2 = jstringToStdString(env, jP2);

    std::lock_guard<std::mutex> lock(g_gameMutex);
    g_game.reset(p1, p2);
    std::string json = g_game.toJson();
    return env->NewStringUTF(json.c_str());
}

} // extern "C"
