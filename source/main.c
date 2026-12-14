#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <switch.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>

typedef struct {
    EGLDisplay display;
    EGLContext context;
    EGLSurface surface;
} Window;

#define MESSAGE "HELLO SWITCH 2!"
#define MAX_VERTICES ((sizeof(MESSAGE) - 1) * 35 * 6)
#define PIXEL_W 0.0195f
#define PIXEL_H 0.035f

static const char *vertex_source =
    "#version 300 es\n"
    "layout(location=0) in vec2 position;\n"
    "layout(location=1) in float glyph_x;\n"
    "uniform float time;\n"
    "out float rainbow_x;\n"
    "void main() {\n"
    "  float wave = sin(glyph_x * 6.2831853 - time * 3.1415927) * 0.14;\n"
    "  gl_Position = vec4(position.x, position.y + wave, 0.0, 1.0);\n"
    "  rainbow_x = position.x;\n"
    "}\n";

static const char *fragment_source =
    "#version 300 es\n"
    "precision highp float;\n"
    "in float rainbow_x;\n"
    "uniform float time;\n"
    "out vec4 fragColor;\n"
    "vec3 hsv(float h) {\n"
    "  vec3 p = abs(fract(h + vec3(0.0, 0.6666667, 0.3333333))"
    " * 6.0 - 3.0);\n"
    "  return clamp(p - 1.0, 0.0, 1.0);\n"
    "}\n"
    "void main() {\n"
    "  float hue = fract(rainbow_x * 0.58 - time * 0.20);\n"
    "  fragColor = vec4(hsv(hue), 1.0);\n"
    "}\n";

// Five-by-seven bitmap font.
static const unsigned char font[][7] = {
    // H
    {17,17,17,31,17,17,17},
    // E
    {31,16,16,30,16,16,31},
    // L
    {16,16,16,16,16,16,31},
    // O
    {14,17,17,17,17,17,14},
    // W
    {17,17,17,21,21,21,10},
    // R
    {30,17,17,30,20,18,17},
    // D
    {30,17,17,17,17,17,30},
    // !
    {4,4,4,4,4,0,4},
    // S, I, T, C, 2
    {15,16,16,14,1,1,30},
    {31,4,4,4,4,4,31},
    {31,4,4,4,4,4,4},
    {15,16,16,16,16,16,15},
    {14,17,1,2,4,8,31}
};

static int glyph_index(char c)
{
    switch (c) {
        case 'H': return 0;
        case 'E': return 1;
        case 'L': return 2;
        case 'O': return 3;
        case 'W': return 4;
        case 'R': return 5;
        case 'D': return 6;
        case '!': return 7;
        case 'S': return 8;
        case 'I': return 9;
        case 'T': return 10;
        case 'C': return 11;
        case '2': return 12;
        default: return -1;
    }
}

static float vertices[MAX_VERTICES * 3];
static int vertex_count = 0;

static void add_vertex(float x, float y, float glyph_x)
{
    int i = vertex_count * 3;

    vertices[i] = x;
    vertices[i + 1] = y;
    vertices[i + 2] = glyph_x;

    vertex_count++;
}

static void add_quad(float x, float y, float glyph_x)
{
    float w = PIXEL_W * 0.85f;
    float h = PIXEL_H * 0.85f;

    add_vertex(x,     y,     glyph_x);
    add_vertex(x + w, y,     glyph_x);
    add_vertex(x,     y + h, glyph_x);

    add_vertex(x,     y + h, glyph_x);
    add_vertex(x + w, y,     glyph_x);
    add_vertex(x + w, y + h, glyph_x);
}

static void create_text(void)
{
    const char *text = MESSAGE;
    int length = strlen(text);

    float total_width = (length * 6 - 1) * PIXEL_W;
    float start_x = -total_width / 2.0f;
    float start_y = 7 * PIXEL_H / 2.0f;

    vertex_count = 0;

    for (int i = 0; i < length; i++) {
        int glyph = glyph_index(text[i]);

        if (glyph < 0)
            continue;

        float char_x = start_x + i * 6 * PIXEL_W;
        float glyph_center = char_x + 2.5f * PIXEL_W;

        for (int row = 0; row < 7; row++) {
            for (int col = 0; col < 5; col++) {

                if (font[glyph][row] & (1 << (4 - col))) {
                    float x = char_x + col * PIXEL_W;
                    float y = start_y - (row + 1) * PIXEL_H;

                    add_quad(x, y, glyph_center);
                }
            }
        }
    }
}

static void fail(const char *what)
{
    printf("%s failed: EGL error 0x%x\n", what, eglGetError());
    exit(1);
}

static void create_window(Window *w)
{
    w->display = eglGetDisplay(EGL_DEFAULT_DISPLAY);

    if (!eglInitialize(w->display, NULL, NULL))
        fail("eglInitialize");

    eglBindAPI(EGL_OPENGL_ES_API);

    const EGLint config_attributes[] = {
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
        EGL_RED_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8,
        EGL_NONE
    };

    EGLConfig config;
    EGLint count;

    if (!eglChooseConfig(w->display, config_attributes,
                         &config, 1, &count) || count == 0)
        fail("eglChooseConfig");

    w->surface = eglCreateWindowSurface(
        w->display, config, nwindowGetDefault(), NULL);

    if (w->surface == EGL_NO_SURFACE)
        fail("eglCreateWindowSurface");

    const EGLint context_attributes[] = {
        EGL_CONTEXT_MAJOR_VERSION, 3,
        EGL_NONE
    };

    w->context = eglCreateContext(
        w->display, config, EGL_NO_CONTEXT, context_attributes);

    if (w->context == EGL_NO_CONTEXT)
        fail("eglCreateContext");

    if (!eglMakeCurrent(w->display, w->surface,
                        w->surface, w->context))
        fail("eglMakeCurrent");
}

static GLuint compile_shader(GLenum type, const char *source)
{
    GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), NULL, log);
        printf("Shader error: %s\n", log);
        exit(1);
    }

    return shader;
}

static GLuint create_program(void)
{
    GLuint vertex = compile_shader(GL_VERTEX_SHADER, vertex_source);
    GLuint fragment = compile_shader(GL_FRAGMENT_SHADER, fragment_source);

    GLuint program = glCreateProgram();

    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success) {
        char log[1024];
        glGetProgramInfoLog(program, sizeof(log), NULL, log);
        printf("Program link error: %s\n", log);
        exit(1);
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return program;
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    padConfigureInput(1, HidNpadStyleSet_NpadStandard);

    PadState pad;
    padInitializeDefault(&pad);

    Window window;
    create_window(&window);

   EGLint width, height;

   eglQuerySurface(window.display, window.surface, EGL_WIDTH, &width);
   eglQuerySurface(window.display, window.surface, EGL_HEIGHT, &height);

   glViewport(0, 0, width, height);


    printf("Renderer: %s\n", glGetString(GL_RENDERER));
    printf("OpenGL: %s\n", glGetString(GL_VERSION));

    GLuint program = create_program();

    GLint time_location = glGetUniformLocation(program, "time");

    create_text();

    GLuint vao, vbo;

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    glBufferData(GL_ARRAY_BUFFER,
                 vertex_count * 3 * sizeof(float),
                 vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(
        0, 2, GL_FLOAT, GL_FALSE,
        3 * sizeof(float), (void *)0);

    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1, 1, GL_FLOAT, GL_FALSE,
        3 * sizeof(float), (void *)(2 * sizeof(float)));

    glEnableVertexAttribArray(1);

    const u64 start = armGetSystemTick();
    while (appletMainLoop()) {

        padUpdate(&pad);

        if (padGetButtonsDown(&pad) & HidNpadButton_Plus)
            break;

        // Both effects repeat after 10 seconds. Keep shader time precise.
        u64 ns = armTicksToNs(armGetSystemTick() - start);
        float time = (float)(ns % 10000000000ULL) * 1e-9f;

        glClearColor(0.025f, 0.015f, 0.055f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
        glUniform1f(time_location, time);

        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, vertex_count);

        eglSwapBuffers(window.display, window.surface);
    }

    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glDeleteProgram(program);

    eglMakeCurrent(window.display,
                   EGL_NO_SURFACE,
                   EGL_NO_SURFACE,
                   EGL_NO_CONTEXT);

    eglDestroyContext(window.display, window.context);
    eglDestroySurface(window.display, window.surface);
    eglTerminate(window.display);

    return 0;
}
