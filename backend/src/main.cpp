#include "ChessServer.h"
#include "Game.h"
#include <cstdlib>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    bool serverMode = false;
    int port = 8080;

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--server" || arg == "-s") {
            serverMode = true;
        } else if (arg == "--port" && i + 1 < argc) {
            port = std::atoi(argv[++i]);
            if (port <= 0 || port > 65535) {
                port = 8080;
            }
        }
    }

    if (serverMode) {
        ChessServer server(port);
        return server.start() ? 0 : 1;
    }

    // Classic console OOP Chess mode
    Game game;
    game.startGame();
    return 0;
}
