#include "ChessUI.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// ─────────────────────────────────────────────────────────────
//  Static member definitions
// ─────────────────────────────────────────────────────────────

unsigned int UIRenderer::RectangleVAO = 0;
unsigned int UIRenderer::RectangleVBO = 0;

// ─────────────────────────────────────────────────────────────
//  Asset paths  (resolved at startup, not at global-init time)
// ─────────────────────────────────────────────────────────────

static std::string assetPath(const std::string& rel) {
    return std::string(ASSET_ROOT) + "/" + rel;
}

// ─────────────────────────────────────────────────────────────
//  Free helpers
// ─────────────────────────────────────────────────────────────

std::string ReadFile(const std::string& path) {
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error("Cannot open file: " + path);
    std::stringstream buf;
    buf << file.rdbuf();
    return buf.str();
}

unsigned int LoadTexture(const std::string& path) {
    unsigned int tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);

    int w, h, ch;
    unsigned char* data = stbi_load(path.c_str(), &w, &h, &ch, 4);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0,
                     GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,     GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,     GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        stbi_image_free(data);
    } else {
        std::cerr << "Failed to load texture: " << path << '\n';
    }
    return tex;
}

float normalizeRGB(int v) { return v / 255.f; }

// ─────────────────────────────────────────────────────────────
//  Shader
// ─────────────────────────────────────────────────────────────

static unsigned int compileShader(GLenum type, const char* src) {
    unsigned int id = glCreateShader(type);
    glShaderSource(id, 1, &src, nullptr);
    glCompileShader(id);
    int ok; char log[512];
    glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        glGetShaderInfoLog(id, 512, nullptr, log);
        std::cerr << "Shader compile error:\n" << log << '\n';
    }
    return id;
}

Shader::Shader(const std::string& vertPath, const std::string& fragPath) {
    std::string vs = ReadFile(vertPath);
    std::string fs = ReadFile(fragPath);

    unsigned int v = compileShader(GL_VERTEX_SHADER,   vs.c_str());
    unsigned int f = compileShader(GL_FRAGMENT_SHADER, fs.c_str());

    ID = glCreateProgram();
    glAttachShader(ID, v);
    glAttachShader(ID, f);
    glLinkProgram(ID);

    int ok; char log[512];
    glGetProgramiv(ID, GL_LINK_STATUS, &ok);
    if (!ok) {
        glGetProgramInfoLog(ID, 512, nullptr, log);
        std::cerr << "Shader link error:\n" << log << '\n';
    }
    glDeleteShader(v);
    glDeleteShader(f);
}

void Shader::use() const { glUseProgram(ID); }

void Shader::setBool(const std::string& n, bool v) const {
    glUniform1i(glGetUniformLocation(ID, n.c_str()), (int)v);
}
void Shader::setInt(const std::string& n, int v) const {
    glUniform1i(glGetUniformLocation(ID, n.c_str()), v);
}
void Shader::setFloat(const std::string& n, float v) const {
    glUniform1f(glGetUniformLocation(ID, n.c_str()), v);
}
void Shader::setVec2(const std::string& n, float x, float y) const {
    glUniform2f(glGetUniformLocation(ID, n.c_str()), x, y);
}
void Shader::setVec3(const std::string& n, float x, float y, float z) const {
    glUniform3f(glGetUniformLocation(ID, n.c_str()), x, y, z);
}
void Shader::setMat4(const std::string& n, const glm::mat4& m) const {
    glUniformMatrix4fv(glGetUniformLocation(ID, n.c_str()), 1, GL_FALSE,
                       glm::value_ptr(m));
}

// ─────────────────────────────────────────────────────────────
//  Texture
// ─────────────────────────────────────────────────────────────

Texture::Texture(const std::string& path) {
    glGenTextures(1, &ID);
    glBindTexture(GL_TEXTURE_2D, ID);

    int w, h, ch;
    unsigned char* data = stbi_load(path.c_str(), &w, &h, &ch, 4);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0,
                     GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,     GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,     GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        stbi_image_free(data);
    } else {
        std::cerr << "Failed to load texture: " << path << '\n';
    }
}

void Texture::bind() const { glBindTexture(GL_TEXTURE_2D, ID); }

// ─────────────────────────────────────────────────────────────
//  UIRenderer
// ─────────────────────────────────────────────────────────────

void UIRenderer::init() {
    // Unit quad [0,1]×[0,1] — button shader maps to pixel space
    float verts[] = {
        0.f, 0.f,   1.f, 0.f,   1.f, 1.f,
        1.f, 1.f,   0.f, 1.f,   0.f, 0.f
    };
    glGenVertexArrays(1, &RectangleVAO);
    glGenBuffers(1, &RectangleVBO);

    glBindVertexArray(RectangleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, RectangleVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    // FIX #4 – always restore default state after setup
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void UIRenderer::drawRectangle() {
    glBindVertexArray(RectangleVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    // FIX #4 – restore board VAO will be re-bound by caller when needed
    glBindVertexArray(0);
}

// ─────────────────────────────────────────────────────────────
//  Button
// ─────────────────────────────────────────────────────────────

Button::Button(float x, float y, float w, float h, Shader* sh, Texture* tex)
    : x(x), y(y), width(w), height(h), shader(sh), texture(tex) {}

void Button::update(double mx, double my, bool leftDown) {
    hovered = contains(mx, my);
    pressed = hovered && leftDown;
    // FIX #3 – clicked is always computed; previousMouseDown always updated
    clicked = hovered && leftDown && !previousMouseDown;
    previousMouseDown = leftDown;
}

void Button::draw(int screenW, int screenH) const {
    if (!shader || !texture) return;

    shader->use();
    // FIX #5 – screenSize set inside draw() so home screen buttons are correct
    shader->setVec2("screenSize", (float)screenW, (float)screenH);
    shader->setVec2("position",   x, y);
    shader->setVec2("size",       width, height);
    shader->setFloat("hover",     hovered ? 1.f : 0.f);

    texture->bind();
    UIRenderer::drawRectangle();
}

bool Button::contains(double mx, double my) const {
    return mx >= x && mx <= x + width && my >= y && my <= y + height;
}

// ─────────────────────────────────────────────────────────────
//  ChessUI – init
// ─────────────────────────────────────────────────────────────

// FIX #9 – static callback uses user-pointer to reach the ChessUI instance
void ChessUI::framebufferSizeCallback(GLFWwindow* win, int w, int h) {
    auto* ui = static_cast<ChessUI*>(glfwGetWindowUserPointer(win));
    if (ui) ui->onResize(w, h);
}

bool ChessUI::init(GLFWwindow* win, Game* g) {
    window = win;
    game   = g;

    glfwGetWindowSize(window, &winW, &winH);

    createGeometry();
    createShaders();
    createTextures();
    UIRenderer::init();
    repositionButtons();

    glUseProgram(shaderProgram);
    glUniform1i(pieceTextureLoc, 0);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // FIX #9 – store this pointer so the resize callback can reach us
    glfwSetWindowUserPointer(window, this);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    return true;
}

void ChessUI::onResize(int w, int h) {
    glViewport(0, 0, w, h);
    winW = w; winH = h;

    // FIX #6 – recompute squareSize so board always fills the shorter side
    float shortSide = (float)std::min(w, h);
    squareSize = shortSide / 8.f * (2.f / shortSide); // = 2/8 * (shortSide/window) NDC
    // Simpler: board spans [-1,1] in NDC → squareSize = 2/8 = 0.25 always.
    // But if we want the board to be *boardFraction* of the short side:
    const float boardFraction = 0.90f;
    squareSize = (shortSide * boardFraction) / (float)std::max(w, h)
                 * (2.f * (float)std::max(w, h) / shortSide) / 8.f;
    // Cleaner derivation: squareSize in NDC = (boardFraction * shortSide / maxSide) / 4
    squareSize = boardFraction / 4.f * ((float)std::min(w,h) / (float)std::max(w,h));
    // When window is square this gives 0.225; keeps board off the edge.

    repositionButtons();
}

void ChessUI::repositionButtons() {
    float bW = winW * 0.40f, bH = winH * 0.09f;
    float cx  = (winW - bW) * 0.5f;

    homeButton   = Button(cx, winH * 0.04f, bW, bH,
                          &buttonShader, &HomebuttonTexture);
    playerButton = Button(cx, winH * 0.44f, bW, bH,
                          &buttonShader, &PlayerTexture);
    aiButton     = Button(cx, winH * 0.56f, bW, bH,
                          &buttonShader, &AITexture);
}

// ─────────────────────────────────────────────────────────────
//  ChessUI – geometry
//  FIX #6 – quad is a *unit* quad; scale is applied via the model
//  matrix in draw calls, so setSquareSize() works without a VBO rebuild.
// ─────────────────────────────────────────────────────────────

void ChessUI::createGeometry() {
    // Unit quad centred on origin [-0.5, 0.5]²  +  UV [0,1]²
    float verts[] = {
       -0.5f,  0.5f, 0.f,   0.f, 1.f,
       -0.5f, -0.5f, 0.f,   0.f, 0.f,
        0.5f,  0.5f, 0.f,   1.f, 1.f,
        0.5f, -0.5f, 0.f,   1.f, 0.f,
    };
    unsigned int idx[] = { 0,1,2, 1,2,3 };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(idx), idx, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

// ─────────────────────────────────────────────────────────────
//  ChessUI – shaders
// ─────────────────────────────────────────────────────────────

void ChessUI::createShaders() {
    std::string vs = ReadFile(assetPath("assets/shaders/board.vert"));
    std::string fs = ReadFile(assetPath("assets/shaders/board.frag"));

    unsigned int v = compileShader(GL_VERTEX_SHADER,   vs.c_str());
    unsigned int f = compileShader(GL_FRAGMENT_SHADER, fs.c_str());

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, v);
    glAttachShader(shaderProgram, f);
    glLinkProgram(shaderProgram);

    int ok; char log[512];
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &ok);
    if (!ok) {
        glGetProgramInfoLog(shaderProgram, 512, nullptr, log);
        std::cerr << "Board shader link error:\n" << log << '\n';
    }
    glDeleteShader(v);
    glDeleteShader(f);

    modelLoc        = glGetUniformLocation(shaderProgram, "model");
    colorLoc        = glGetUniformLocation(shaderProgram, "myColor");
    useTextureLoc   = glGetUniformLocation(shaderProgram, "useTexture");
    pieceTextureLoc = glGetUniformLocation(shaderProgram, "pieceTexture");

    buttonShader = Shader(assetPath("assets/shaders/button.vert"),
                          assetPath("assets/shaders/button.frag"));
}

// ─────────────────────────────────────────────────────────────
//  ChessUI – textures
// ─────────────────────────────────────────────────────────────

void ChessUI::createTextures() {
    pieceTextures[0]  = LoadTexture(assetPath("assets/textures/wr.png"));
    pieceTextures[1]  = LoadTexture(assetPath("assets/textures/wn.png"));
    pieceTextures[2]  = LoadTexture(assetPath("assets/textures/wb.png"));
    pieceTextures[3]  = LoadTexture(assetPath("assets/textures/wq.png"));
    pieceTextures[4]  = LoadTexture(assetPath("assets/textures/wp.png"));
    pieceTextures[5]  = LoadTexture(assetPath("assets/textures/wk.png"));
    pieceTextures[6]  = LoadTexture(assetPath("assets/textures/br.png"));
    pieceTextures[7]  = LoadTexture(assetPath("assets/textures/bn.png"));
    pieceTextures[8]  = LoadTexture(assetPath("assets/textures/bb.png"));
    pieceTextures[9]  = LoadTexture(assetPath("assets/textures/bq.png"));
    pieceTextures[10] = LoadTexture(assetPath("assets/textures/bp.png"));
    pieceTextures[11] = LoadTexture(assetPath("assets/textures/bk.png"));

    HomebuttonTexture = Texture(assetPath("assets/textures/Home.png"));
    PlayerTexture     = Texture(assetPath("assets/textures/2 Player.png"));
    AITexture         = Texture(assetPath("assets/textures/AI.png"));
}

// ─────────────────────────────────────────────────────────────
//  ChessUI – processInput
// ─────────────────────────────────────────────────────────────

void ChessUI::processInput() {
    if (!window || !game) return;

    glfwGetWindowSize(window, &winW, &winH);

    double mx, my;
    glfwGetCursorPos(window, &mx, &my);

    bool leftDown = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

    // FIX #2 & #3 – update all buttons every frame, unconditionally
    homeButton  .update(mx, my, leftDown);
    playerButton.update(mx, my, leftDown);
    aiButton    .update(mx, my, leftDown);

    // ── Mode-switch buttons ────────────────────────────────────
    if (game->appState == HOME)
    {
        if (playerButton.clicked)
            game->setMode(PLAYERTOPLAYER);

        if (aiButton.clicked)
            game->setMode(PLAYERTOAI);
    }
    else
    {
        if (homeButton.clicked)
            game->setMode(HOME);
    }

    // ── Board interaction (only in game states) ────────────────
    if (game->appState == PLAYERTOPLAYER || game->appState == PLAYERTOAI) {
        int row = -1, col = -1;
        bool onBoard = screenToBoard(mx, my, row, col);

        if (leftDown && !prevLeftDown && onBoard)
            onMousePress(row, col);

        if (leftDown && dragging) {
            dragX = mx;
            dragY = my;
        }

        // FIX #2 – release is checked regardless of whether cursor is on board
        if (!leftDown && prevLeftDown)
            onMouseRelease(row, col);
    }

    // FIX #2 – prevLeftDown updated OUTSIDE the appState branch
    prevLeftDown = leftDown;
}

// ─────────────────────────────────────────────────────────────
//  ChessUI – render
// ─────────────────────────────────────────────────────────────

void ChessUI::render() {
    glClearColor(0.13f, 0.13f, 0.15f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);

    switch (game->appState) {
        case HOME:          drawHomeScreen(); break;
        case PLAYERTOPLAYER:
        case PLAYERTOAI:    drawGameScreen(); break;
        default: break;
    }
}

// ─────────────────────────────────────────────────────────────
//  ChessUI – cleanup
// ─────────────────────────────────────────────────────────────

void ChessUI::cleanup() {
    glDeleteProgram(shaderProgram);
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    for (auto t : pieceTextures)
        if (t) glDeleteTextures(1, &t);
    glDeleteVertexArrays(1, &UIRenderer::RectangleVAO);
    glDeleteBuffers(1,     &UIRenderer::RectangleVBO);
}

// ─────────────────────────────────────────────────────────────
//  ChessUI – mouse handlers
// ─────────────────────────────────────────────────────────────

void ChessUI::onMousePress(int row, int col) {
    if (!inBoard(row, col)) return;
    if (!BoardUtils::isChessPiece(game->board.board[row][col])) return;

    selectedRow = row;
    selectedCol = col;
    legalMoves  = game->board.generateLegalMovesForSquare(row, col);
    dragging    = true;
    dragX = (double)(winW * 0.5); // initialise drag to board centre as fallback
    dragY = (double)(winH * 0.5);
}

void ChessUI::onMouseRelease(int row, int col) {
    if (!dragging) return;
    dragging = false;

    

    if (inBoard(row, col)) {
        // FIX #8 – use game->makePlayerMove which encapsulates move encoding
        bool isLegal = false;
        Move chosenMove;
        for (const auto& mv : legalMoves) {
            if (mv.to / 8 == row && mv.to % 8 == col) {
                isLegal   = true;
                chosenMove = mv;
                break;
            }
        }

        if (isLegal)
            game->makePlayerMove(chosenMove);

    }

    selectedRow = -1;
    selectedCol = -1;
    legalMoves.clear();
}

// ─────────────────────────────────────────────────────────────
//  ChessUI – coordinate helpers
// ─────────────────────────────────────────────────────────────

bool ChessUI::screenToBoard(double mx, double my, int& row, int& col) const {
    // Convert screen pixels to NDC
    float ndcX = 2.f * (float)mx / (float)winW - 1.f;
    float ndcY = 1.f - 2.f * (float)my / (float)winH;

    float boardHalf = squareSize * 4.f;

    if (ndcX < -boardHalf || ndcX > boardHalf ||
        ndcY < -boardHalf || ndcY > boardHalf)
        return false;

    col = (int)((ndcX + boardHalf) / squareSize);
    row = (int)((boardHalf - ndcY) / squareSize);

    // Clamp to [0,7] to handle floating-point edge cases
    col = std::max(0, std::min(7, col));
    row = std::max(0, std::min(7, row));
    return true;
}

bool ChessUI::inBoard(int row, int col) const {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

// ─────────────────────────────────────────────────────────────
//  ChessUI – texture lookup
// ─────────────────────────────────────────────────────────────

unsigned int ChessUI::getPieceTexture(int row, int col) const {
    switch (game->board.board[row][col]) {
        case WROOK:   return pieceTextures[0];
        case WKNIGHT: return pieceTextures[1];
        case WBISHOP: return pieceTextures[2];
        case WQUEEN:  return pieceTextures[3];
        case WPAWN:   return pieceTextures[4];
        case WKING:   return pieceTextures[5];
        case BROOK:   return pieceTextures[6];
        case BKNIGHT: return pieceTextures[7];
        case BBISHOP: return pieceTextures[8];
        case BQUEEN:  return pieceTextures[9];
        case BPAWN:   return pieceTextures[10];
        case BKING:   return pieceTextures[11];
        default:      return 0;
    }
}

// ─────────────────────────────────────────────────────────────
//  ChessUI – draw helpers
// ─────────────────────────────────────────────────────────────

void ChessUI::setSquareColor(int row, int col) {
    if ((row + col) % 2 == 0)
        glUniform4f(colorLoc, 1.f, 0.992f, 0.816f, 1.f);   // light cream
    else
        glUniform4f(colorLoc, 0.369f, 0.149f, 0.f, 1.f);   // dark brown
}

// FIX #7 – helper that builds the model matrix for a board square correctly.
// Pieces are scaled by squareSize (not a separate hardcoded pieceSize),
// centred on the square, and NOT rotated – UV flipping is done in the shader.
static glm::mat4 squareModelMatrix(int row, int col, float squareSize, float scale = 1.f) {
    float boardHalf = squareSize * 4.f;
    float cx = -boardHalf + (col + 0.5f) * squareSize;
    float cy =  boardHalf - (row + 0.5f) * squareSize;

    glm::mat4 m(1.f);
    m = glm::translate(m, glm::vec3(cx, cy, 0.f));
    m = glm::scale(m, glm::vec3(squareSize * scale, squareSize * scale, 1.f));
    return m;
}

void ChessUI::drawBoard() {
    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);
    glUniform1i(useTextureLoc, 0);

    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            glm::mat4 model = squareModelMatrix(r, c, squareSize);
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
            setSquareColor(r, c);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
        }
    }
}

void ChessUI::drawHighlights() {
    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);
    glUniform1i(useTextureLoc, 0);

    // Highlight selected square
    if (selectedRow >= 0) {
        glm::mat4 model = squareModelMatrix(selectedRow, selectedCol, squareSize);
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniform4f(colorLoc, 1.f, 0.85f, 0.f, 0.55f);   // gold
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    }

    // Highlight legal move targets
    for (const auto& mv : legalMoves) {
        int r = mv.to / 8, c = mv.to % 8;
        glm::mat4 model = squareModelMatrix(r, c, squareSize);
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniform4f(colorLoc, 0.f, 0.9f, 0.4f, 0.40f);   // green dot
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    }
}

void ChessUI::drawPieceAt(int row, int col, unsigned int tex) const {
    glm::mat4 model = squareModelMatrix(row, col, squareSize, pieceScale);
    model = glm::rotate(model, glm::radians(180.0f),
                    glm::vec3(0.0f, 0.0f, 1.0f));
    glBindTexture(GL_TEXTURE_2D, tex);
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
}

void ChessUI::drawPieces() {
    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);
    glUniform1i(useTextureLoc, 1);
    glActiveTexture(GL_TEXTURE0);

    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (!BoardUtils::isChessPiece(game->board.board[r][c])) continue;
            if (dragging && r == selectedRow && c == selectedCol) continue;
            drawPieceAt(r, c, getPieceTexture(r, c));
        }
    }
}

void ChessUI::drawDraggedPiece() {
    if (!dragging || selectedRow < 0) return;

    unsigned int tex = getPieceTexture(selectedRow, selectedCol);
    if (!tex) return;

    // FIX #7 – convert drag pixel position to NDC, then build model matrix
    // with translate AFTER scale so the piece centres on the cursor.
    float ndcX = 2.f * (float)dragX / (float)winW - 1.f;
    float ndcY = 1.f - 2.f * (float)dragY / (float)winH;

    float sz = squareSize * pieceScale;
    glm::mat4 model(1.f);
    model = glm::translate(model, glm::vec3(ndcX, ndcY, 0.02f));
    model = glm::scale(model, glm::vec3(sz, sz, 1.f));

    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);
    glUniform1i(useTextureLoc, 1);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex);
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
}

// ─────────────────────────────────────────────────────────────
//  ChessUI – screen draw entry points
// ─────────────────────────────────────────────────────────────

void ChessUI::drawHomeScreen() {
    // FIX #5 – screenSize is passed directly into draw()
    playerButton.draw(winW, winH);
    aiButton    .draw(winW, winH);
}

void ChessUI::drawGameScreen() {
    drawBoard();
    drawHighlights();
    drawPieces();
    drawDraggedPiece();

    // Home button on top of everything
    homeButton.draw(winW, winH);
}