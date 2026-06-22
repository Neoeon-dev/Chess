#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <array>
#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>
#include "Board.h"
#include "stb_image.h"

#if !defined(ASSET_ROOT)
#define ASSET_ROOT "."
#endif // ASSET_ROOT

std::string ReadFile(const std::string& path);

unsigned int LoadTexture(const std::string& path);

float normalizeRGB(int hexValue);

class ChessUI{
public:

    bool init(GLFWwindow* win);

    void setBoard(Board* b);

    void processInput();

    void render();

    void cleanup();

private:
    
    GLFWwindow* window = nullptr;
    Board* board = nullptr;

    // OpenGL resources
    unsigned int VAO = 0, VBO = 0, EBO = 0;
    unsigned int shaderProgram = 0;
    unsigned int modelLoc = 0;
    unsigned int colorLoc = 0;
    unsigned int useTextureLoc = 0;
    unsigned int pieceTextureLoc = 0;

    // textures: [white rook, white knight, ... black king]
    std::array<unsigned int, 12> pieceTextures{};

    // UI state
    int selectedRow = -1;
    int selectedCol = -1;
    bool dragging = false;
    bool prevLeftDown = false;
    double dragX = 0.0;
    double dragY = 0.0;

    std::vector<Move> legalMoves;

private:

    void createGeometry();

    void createShaders();

    void createTextures();

    void onMousePress(int,int);

    void onMouseRelease(int, int);

    unsigned int getPieceTexture(int, int);

    void drawBoard();

    void drawHighlights();

    void drawPieces();

    void drawDraggedPiece();

    void drawPieceAtSquare(int row, int col, unsigned int tex);

    void setSquareColor(int, int);

    bool inBoard(int, int) const;

    int screenToRow(double, int) const;

    int screenToCol(double, int) const;

};