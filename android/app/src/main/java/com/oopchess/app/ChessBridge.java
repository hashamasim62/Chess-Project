package com.oopchess.app;

import android.webkit.JavascriptInterface;

/**
 * Exposes the native C++ OOP chess engine (libchess_engine.so) to the React WebView.
 */
public class ChessBridge {

    static {
        System.loadLibrary("chess_engine");
    }

    private native String nativeGetState();
    private native String nativeGetLegalMoves(String from);
    private native String nativeMakeMove(String from, String to, String promotion);
    private native String nativeResetGame(String player1, String player2);

    @JavascriptInterface
    public String getState() {
        return nativeGetState();
    }

    @JavascriptInterface
    public String getLegalMoves(String from) {
        return nativeGetLegalMoves(from == null ? "" : from);
    }

    @JavascriptInterface
    public String makeMove(String from, String to, String promotion) {
        return nativeMakeMove(
                from == null ? "" : from,
                to == null ? "" : to,
                promotion == null ? "" : promotion
        );
    }

    @JavascriptInterface
    public String resetGame(String player1, String player2) {
        return nativeResetGame(
                player1 == null ? "Player 1" : player1,
                player2 == null ? "Player 2" : player2
        );
    }
}
