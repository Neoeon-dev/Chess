#pragma once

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

#include "Game.h"
#include "stb_image.h"

#if !defined(ASSET_ROOT)
#define ASSET_ROOT "."
#endif

// ─────────────────────────────────────────────────────────────
//  Free helpers
// ─────────────────────────────────────────────────────────────

std::string  ReadFile(const std::string& path);
unsigned int LoadTexture(const std::string& path);
float        normalizeRGB(int hexValue);

// ─────────────────────────────────────────────────────────────
//  Shader
// ─────────────────────────────────────────────────────────────

class Shader {
public:
    unsigned int ID = 0;

    Shader() = default;
    Shader(const std::string& vertexPath, const std::string& fragmentPath);

    void use() const;

    void setBool (const std::string& name, bool             value) const;
    void setInt  (const std::string& name, int              value) const;
    void setFloat(const std::string& name, float            value) const;
    void setVec2 (const std::string& name, float x, float y)       const;
    void setVec3 (const std::string& name, float x, float y, float z) const;
    void setMat4 (const std::string& name, const glm::mat4& mat)   const;
};

// ─────────────────────────────────────────────────────────────
//  Texture
// ─────────────────────────────────────────────────────────────

class Texture {
public:
    unsigned int ID = 0;

    Texture() = default;
    explicit Texture(const std::string& path);

    void bind() const;
};

// ─────────────────────────────────────────────────────────────
//  UIRenderer  –  shared unit-square quad [0,1]×[0,1]
//  The button shader transforms it to pixel space via uniforms.
// ─────────────────────────────────────────────────────────────

class UIRenderer {
public:
    static unsigned int RectangleVAO;
    static unsigned int RectangleVBO;

    static void init();
    static void drawRectangle();
};

// ─────────────────────────────────────────────────────────────
//  Button
//  Positions and sizes are in SCREEN PIXELS.
//  The button shader receives "screenSize" so it can convert
//  to NDC internally – call setScreenSize() once per frame
//  before drawing any button.
// ─────────────────────────────────────────────────────────────

class Button {
public:
    float x      = 0.f;
    float y      = 0.f;
    float width  = 0.f;
    float height = 0.f;

    bool hovered            = false;
    bool pressed            = false;
    bool previousMouseDown  = false;   // renamed – was previousMousePressed
    bool clicked            = false;   // renamed to lower-case

    Texture* texture = nullptr;
    Shader*  shader  = nullptr;

    Button() = default;
    Button(float x, float y, float w, float h, Shader* sh, Texture* tex);

    // Call every frame BEFORE draw()
    void update(double mouseX, double mouseY, bool leftMouse);

    // Draws using currently bound screenSize uniform
    void draw(int screenW, int screenH) const;

    bool contains(double mouseX, double mouseY) const;
};

// ─────────────────────────────────────────────────────────────
//  ChessUI
//  Owns all OpenGL resources.
//  Talks to the game exclusively through a Game* pointer.
// ─────────────────────────────────────────────────────────────

class ChessUI {
public:
    // Call once after a valid OpenGL context exists.
    bool init(GLFWwindow* win, Game* game);

    // Call every frame (handles mouse input + button clicks).
    void processInput();

    // Call every frame after processInput().
    void render();

    // Release all OpenGL resources.
    void cleanup();

private:
    // ── External handles ──────────────────────────────────────
    GLFWwindow* window = nullptr;
    Game*       game   = nullptr;   // single source of truth for state

    // ── Board / piece shader (NDC-space quads) ────────────────
    unsigned int VAO = 0, VBO = 0, EBO = 0;
    unsigned int shaderProgram  = 0;
    unsigned int modelLoc       = 0;
    unsigned int colorLoc       = 0;
    unsigned int useTextureLoc  = 0;
    unsigned int pieceTextureLoc = 0;

    // squareSize is in NDC units (2 / 8 = 0.25 fills the screen).
    // It is recomputed on resize so the board always fits the
    // shorter window dimension.
    float squareSize = 0.18f;
    float pieceScale = 0.94f;   // pieceSize = squareSize * pieceScale

    // ── Button shader (pixel-space) ───────────────────────────
    Shader buttonShader;

    // ── Piece textures [0..11] ────────────────────────────────
    // Index map (same order as original):
    //   0 WROOK  1 WKNIGHT  2 WBISHOP  3 WQUEEN  4 WPAWN  5 WKING
    //   6 BROOK  7 BKNIGHT  8 BBISHOP  9 BQUEEN 10 BPAWN 11 BKING
    std::array<unsigned int, 12> pieceTextures{};

    // ── UI textures & buttons ─────────────────────────────────
    Texture HomebuttonTexture;
    Texture PlayerTexture;
    Texture AITexture;

    Button homeButton;
    Button playerButton;
    Button aiButton;

    // ── Drag / selection state ────────────────────────────────
    int  selectedRow   = -1;
    int  selectedCol   = -1;
    bool dragging      = false;
    bool prevLeftDown  = false;   // always updated, not gated by appState
    double dragX = 0.0, dragY = 0.0;

    std::vector<Move> legalMoves;

    // ── Cached window size (updated in processInput) ──────────
    int winW = 800, winH = 800;

private:
    // ── Init helpers ──────────────────────────────────────────
    void createGeometry();    // builds VAO/VBO/EBO for a unit quad
    void createShaders();
    void createTextures();
    void repositionButtons(); // called on init + resize

    // ── Input handlers ────────────────────────────────────────
    void onMousePress  (int row, int col);
    void onMouseRelease(int row, int col);

    // ── Coordinate helpers ────────────────────────────────────
    // Convert screen-pixel mouse position to board row/col.
    // Returns false if the coordinate is outside the board.
    bool screenToBoard(double mx, double my, int& row, int& col) const;
    bool inBoard(int row, int col) const;

    // ── Texture lookup ────────────────────────────────────────
    unsigned int getPieceTexture(int row, int col) const;

    // ── Draw methods ──────────────────────────────────────────
    void drawHomeScreen();
    void drawGameScreen();   // shared by PvP and PvAI

    void drawBoard();
    void drawHighlights();
    void drawPieces();
    void drawDraggedPiece();
    void drawPieceAt(int row, int col, unsigned int tex) const;

    void setSquareColor(int row, int col);

    // ── Resize ────────────────────────────────────────────────
    // Recomputes squareSize from current winW/winH.
    void onResize(int w, int h);

    // Framebuffer size callback stored as a static + user pointer.
    static void framebufferSizeCallback(GLFWwindow* win, int w, int h);
};