#include "ChessUI.h"
#include <unistd.h>
#include <string>

Board *b = new Board();

uint64_t perft(Board& board, int depth){
    if(depth == 0)
        return 1;

    uint64_t nodes = 0;

    std::vector<Move> moves = board.generateValidMoves();

    for(const Move& move : moves){
        Board newBoard = board.movePiece(move);

        nodes += perft(newBoard, depth - 1);
    }

    return nodes;
}

int main(){
    // Initialize GLFW

    if(!glfwInit()){
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 800, "Triangle", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glViewport(0, 0, 800, 800);

    ChessUI ui;
    
    ui.init(window);

    ui.setBoard(b);

    while(!glfwWindowShouldClose(window)){
        ui.processInput();
        ui.render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    ui.cleanup();
    glfwTerminate();
}