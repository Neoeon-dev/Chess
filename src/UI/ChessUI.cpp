#include "ChessUI.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

std::string asset = std::string(ASSET_ROOT);

std::string VertexShaderSource = std::string(ASSET_ROOT) + "/assets/shaders/VertexShaders.glsl";
std::string FragmentShaderSource = std::string(ASSET_ROOT) + "/assets/shaders/FragmentShaders.glsl";

std::string wr_source = (asset + "/assets/textures/wr.png");
std::string wn_source = (asset + "/assets/textures/wn.png");
std::string wb_source = (asset + "/assets/textures/wb.png");
std::string wk_source = (asset + "/assets/textures/wk.png");
std::string wq_source = (asset + "/assets/textures/wq.png");
std::string wp_source = (asset + "/assets/textures/wp.png");
std::string br_source = (asset + "/assets/textures/br.png");
std::string bn_source = (asset + "/assets/textures/bn.png");
std::string bb_source = (asset + "/assets/textures/bb.png");
std::string bk_source = (asset + "/assets/textures/bk.png");
std::string bq_source = (asset + "/assets/textures/bq.png");
std::string bp_source = (asset + "/assets/textures/bp.png");

std::string ReadFile(const std::string& path){
    std::ifstream file(path);

    std::cout << path << "\n";

    if(!file)
        throw std::runtime_error("Cannot Open File");
    
    std::stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

unsigned int LoadTexture(const std::string& path)
{
    unsigned int texture;

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    int width;
    int height;
    int channels;

    unsigned char* data =
        stbi_load(
            path.c_str(),
            &width,
            &height,
            &channels,
            4
        );

    if(data)
    {
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA,
            width,
            height,
            0,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            data
        );

        glGenerateMipmap(GL_TEXTURE_2D);
    }

    stbi_image_free(data);

    return texture;
}

float normalizeRGB(int hexValue){
    return (float)hexValue/255.0f;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height){
    glViewport(0, 0, width, height);
}


bool ChessUI::init(GLFWwindow* win) {
    window = win;

    // shaders/resources created once
    createGeometry();
    createShaders();
    createTextures();

    glUseProgram(shaderProgram);
    glUniform1i(pieceTextureLoc, 0);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    return true;
}

void ChessUI::setBoard(Board* b) {
    board = b;
}

void ChessUI::processInput() {
    if (!window || !board) return;

    double mx, my;
    glfwGetCursorPos(window, &mx, &my);

    int w, h;
    glfwGetWindowSize(window, &w, &h);

    int row = screenToRow(my, h);
    int col = screenToCol(mx, w);

    bool leftDown = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

    // click start
    if (leftDown && !prevLeftDown) {
        onMousePress(row, col);
    }

    // drag update
    if (leftDown && dragging) {
        dragX = mx;
        dragY = my;
    }

    // click release
    if (!leftDown && prevLeftDown) {
        onMouseRelease(row, col);
    }

    prevLeftDown = leftDown;
}

void ChessUI::render() {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);

    drawBoard();
    drawHighlights();
    drawPieces();
    drawDraggedPiece();
}

void ChessUI::cleanup() {
    glDeleteProgram(shaderProgram);
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);

    for (auto tex : pieceTextures) {
        if (tex) glDeleteTextures(1, &tex);
    }
}

void ChessUI::createGeometry() {
    float vertices[] = {
        // pos                     // uv
        -0.125f,  0.125f, 0.0f,     0.0f, 1.0f,
        -0.125f, -0.125f, 0.0f,     0.0f, 0.0f,
            0.125f,  0.125f, 0.0f,     1.0f, 1.0f,
            0.125f, -0.125f, 0.0f,     1.0f, 0.0f
    };

    unsigned int indices[] = {
        0, 1, 2,
        1, 2, 3
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0
    );
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float))
    );
    glEnableVertexAttribArray(1);
}

void ChessUI::createShaders() {
    // Put your shader compilation code here.
    // After linking, fetch uniforms:
    std::string VertexShaderCode = ReadFile(VertexShaderSource);
    std::string FragmentShaderCode = ReadFile(FragmentShaderSource);

    const char *vertexShaderSource = VertexShaderCode.c_str();
    const char *fragmentShaderSource = FragmentShaderCode.c_str();

    unsigned int VertexShader, FragmentShader;

    VertexShader = glCreateShader(GL_VERTEX_SHADER);

    glShaderSource(VertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(VertexShader);

    int  success;
    char infoLog[512];
    glGetShaderiv(VertexShader, GL_COMPILE_STATUS, &success);

    if(!success)
    {
        glGetShaderInfoLog(VertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    FragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(FragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(FragmentShader);

    glGetShaderiv(FragmentShader, GL_COMPILE_STATUS, &success);

    if(!success)
    {
        glGetShaderInfoLog(FragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }


    // shaderProgram = ...
    // glUseProgram(shaderProgram);

    shaderProgram = glCreateProgram();

    glAttachShader(shaderProgram, VertexShader);
    glAttachShader(shaderProgram, FragmentShader);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if(!success){
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_S,
        GL_CLAMP_TO_EDGE
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_T,
        GL_CLAMP_TO_EDGE
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );

    glUseProgram(shaderProgram);
    glDeleteShader(VertexShader);
    glDeleteShader(FragmentShader);

    modelLoc = glGetUniformLocation(shaderProgram, "model");
    colorLoc = glGetUniformLocation(shaderProgram, "myColor");
    useTextureLoc = glGetUniformLocation(shaderProgram, "useTexture");
    pieceTextureLoc = glGetUniformLocation(shaderProgram, "pieceTexture");
}

void ChessUI::createTextures() {
    // Load your 12 textures here.
    // For now leave placeholders.
    // pieceTextures[0] = LoadTexture("assets/textures/wr.png");
    pieceTextures[0] = LoadTexture(wr_source);
    pieceTextures[1] = LoadTexture(wn_source);
    pieceTextures[2] = LoadTexture(wb_source);
    pieceTextures[3] = LoadTexture(wq_source);
    pieceTextures[4] = LoadTexture(wp_source);
    pieceTextures[5] = LoadTexture(wk_source);
    pieceTextures[6] = LoadTexture(br_source);
    pieceTextures[7] = LoadTexture(bn_source);
    pieceTextures[8] = LoadTexture(bb_source);
    pieceTextures[9] = LoadTexture(bq_source);
    pieceTextures[10] = LoadTexture(bp_source);
    pieceTextures[11] = LoadTexture(bk_source);
}

void ChessUI::onMousePress(int row, int col) {
    if (!inBoard(row, col)) return;
    if (!BoardUtils::isChessPiece(board->board[row][col])) return;

    selectedRow = row;
    selectedCol = col;
    legalMoves = board->generateLegalMovesForSquare(row, col);
    dragging = true;
}

void ChessUI::onMouseRelease(int row, int col) {
    if (!dragging) return;

    dragging = false;

    for (const auto& m : legalMoves) {
        if ((m.to/8) == row && (m.to%8) == col) {
            *board = board->movePiece(m);
            break;
        }
    }

    selectedRow = -1;
    selectedCol = -1;
    legalMoves.clear();
}

unsigned int ChessUI::getPieceTexture(int row, int col){
    Pieces piece = board->board[row][col];
    unsigned int texture;
    switch (piece)
    {
    case WROOK:
        texture = pieceTextures[0];
        break;
    
    case WKNIGHT:
        texture = pieceTextures[1];
        break;
    
    case WBISHOP:
        texture = pieceTextures[2];
        break;

    case WQUEEN:
        texture = pieceTextures[3];
        break;

    case WPAWN:
        texture = pieceTextures[4];
        break;

    case WKING:
        texture = pieceTextures[5];
        break;
    
    case BROOK:
        texture = pieceTextures[6];
        break;
    
    case BKNIGHT:
        texture = pieceTextures[7];
        break;
    
    case BBISHOP:
        texture = pieceTextures[8];
        break;

    case BQUEEN:
        texture = pieceTextures[9];
        break;

    case BPAWN:
        texture = pieceTextures[10];
        break;

    case BKING:
        texture = pieceTextures[11];
        break;

    default:
        texture = 0;
        break;
    }
    return texture;
}

void ChessUI::drawBoard() {
    glUniform1i(useTextureLoc, 0);

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            glm::mat4 model(1.0f);
            model = glm::translate(
                model,
                glm::vec3(
                    -0.875f + col * 0.25f,
                        0.875f - row * 0.25f,
                        0.0f
                )
            );

            setSquareColor(row, col);

            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
    }
}

void ChessUI::drawHighlights() {
    glUniform1i(useTextureLoc, 0);

    for (const auto& m : legalMoves) {
        glm::mat4 model(1.0f);
        model = glm::translate(
            model,
            glm::vec3(
                -0.875f + (m.to%8) * 0.25f,
                0.875f - (m.to/8) * 0.25f,
                0.01f
            )
        );

        glUniform4f(colorLoc, 0.0f, 1.0f, 0.0f, 0.35f);
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }
}

void ChessUI::drawPieces() {
    glUniform1i(useTextureLoc, 1);

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            if (!BoardUtils::isChessPiece(board->board[row][col])) continue;

            if (dragging && row == selectedRow && col == selectedCol) {
                continue; // dragged piece will be drawn separately
            }

            unsigned int tex = getPieceTexture(row, col);
            drawPieceAtSquare(row, col, tex);
        }
    }
}

void ChessUI::drawDraggedPiece() {
    if (!dragging || selectedRow < 0 || selectedCol < 0) return;

    unsigned int tex = getPieceTexture(selectedRow, selectedCol);
    if (!tex) return;

    int w, h;
    glfwGetWindowSize(window, &w, &h);

    float x = (float)(dragX / w) * 2.0f - 1.0f;
    float y = 1.0f - (float)(dragY / h) * 2.0f;

    glm::mat4 model(1.0f);
    model = glm::translate(model, glm::vec3(x, y, 0.02f));
    model = glm::rotate(
        model,
        glm::radians(180.0f),
        glm::vec3(0.0f, 0.0f, 1.0f)
    );
    model = glm::scale(model, glm::vec3(0.95f, 0.95f, 1.0f));

    glUniform1i(useTextureLoc, 1);
    glBindTexture(GL_TEXTURE_2D, tex);
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void ChessUI::drawPieceAtSquare(int row, int col, unsigned int tex) {
    glm::mat4 model(1.0f);
    model = glm::translate(
        model,
        glm::vec3(
            -0.875f + col * 0.25f,
                0.875f - row * 0.25f,
                0.02f
        )
    );

    model = glm::rotate(
        model,
        glm::radians(180.0f),
        glm::vec3(0.0f, 0.0f, 1.0f)
    );

    model = glm::scale(model, glm::vec3(0.95f, 0.95f, 1.0f));

    glBindTexture(GL_TEXTURE_2D, tex);
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void ChessUI::setSquareColor(int row, int col) {
    if ((row + col) % 2 == 0) {
        glUniform4f(colorLoc, 255.0f/255.0f, 253.0f/255.0f, 208.0f/255.0f, 1.0f);
    } else {
        glUniform4f(colorLoc, 94.0f/255.0f, 38.0f/255.0f, 0.0f, 1.0f);
    }
}

bool ChessUI::inBoard(int row, int col) const {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

int ChessUI::screenToRow(double y, int height) const {
    int row = (int)(y / (height / 8.0));
    return row;
}

int ChessUI::screenToCol(double x, int width) const {
    int col = (int)(x / (width / 8.0));
    return col;
}