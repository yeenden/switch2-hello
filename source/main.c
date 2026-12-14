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

#include "scene.h"

static const char *vertex_source =
    "#version 300 es\n"
    "layout(location=0) in vec2 origin;\n"
    "uniform float size;\n"
    "out vec2 uv; flat out float rainbow_x;\n"
    "void main() {\n"
    "  uv = vec2(gl_VertexID & 1, gl_VertexID >> 1);\n"
    "  vec2 p = origin + uv * size;\n"
    "  gl_Position = vec4(p / vec2(640., -360.) + vec2(-1., 1.), 0., 1.);\n"
    "  rainbow_x = origin.x / 1068.;\n"
    "}\n";

static const char *fragment_source =
    "#version 300 es\n"
    "precision highp float;\n"
    "in vec2 uv; flat in float rainbow_x;\n"
    "uniform float time; uniform bool sprite; uniform sampler2D artwork;\n"
    "out vec4 fragColor;\n"
    "void main() {\n"
    "  float h = rainbow_x - time * 0.2;\n"
    "  vec3 p = abs(fract(h + vec3(0., 0.6666667, 0.3333333)) * 6. - 3.);\n"
    "  fragColor = sprite ? texture(artwork, uv) : vec4(clamp(p-1., 0., 1.), 1.);\n"
    "}\n";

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

    GLint size_location = glGetUniformLocation(program, "size");
    GLint sprite_location = glGetUniformLocation(program, "sprite");
    GLuint texture, vao, vbo;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 256, 256, 0, GL_RGBA, GL_UNSIGNED_BYTE, icon);
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glVertexAttribPointer(0, 2, GL_INT, GL_FALSE, sizeof(Block), 0);
    glVertexAttribDivisor(0, 1);

    const u64 start = armGetSystemTick();
    while (appletMainLoop()) {

        padUpdate(&pad);

        if (padGetButtonsDown(&pad) & HidNpadButton_Plus)
            break;

        const Scene *s = scene_update(armTicksToNs(armGetSystemTick() - start));
        glClearColor(0.025f, 0.015f, 0.055f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(program);
        glUniform1f(time_location, s->time);
        glUniform1i(sprite_location, 0);
        glUniform1f(size_location, 10);
        glBufferData(GL_ARRAY_BUFFER, s->count*sizeof(Block), s->blocks, GL_STREAM_DRAW);
        glEnableVertexAttribArray(0);
        glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, s->count);

        glDisableVertexAttribArray(0);
        glVertexAttrib2f(0, s->x, s->y);
        glUniform1i(sprite_location, 1);
        glUniform1f(size_location, s->size);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        eglSwapBuffers(window.display, window.surface);
    }

    glDeleteTextures(1, &texture);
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
