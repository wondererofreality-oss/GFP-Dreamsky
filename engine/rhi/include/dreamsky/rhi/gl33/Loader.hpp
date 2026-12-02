#pragma once

#include <cstddef>

#include "dreamsky/core/Types.hpp"

namespace dreamsky::gl33 {

using GLenum = u32;
using GLboolean = u8;
using GLuint = u32;
using GLint = i32;
using GLsizei = i32;
using GLbitfield = u32;
using GLchar = char;
using GLubyte = u8;
using GLfloat = f32;
using GLsizeiptr = std::ptrdiff_t;
using GLsync = void*;

using GetProcAddressFn = void* (*)(const char* name, void* user);

bool load(GetProcAddressFn loader, void* user);
bool is_loaded();
const char* missing_function();

enum : GLenum {
    GL_FALSE = 0,
    GL_TRUE = 1,
    GL_NO_ERROR = 0,
    GL_VENDOR = 0x1F00,
    GL_RENDERER = 0x1F01,
    GL_VERSION = 0x1F02,
    GL_POINTS = 0x0000,
    GL_LINES = 0x0001,
    GL_TRIANGLES = 0x0004,
    GL_DEPTH_TEST = 0x0B71,
    GL_BLEND = 0x0BE2,
    GL_CULL_FACE = 0x0B44,
    GL_CCW = 0x0901,
    GL_CW = 0x0900,
    GL_NEAREST = 0x2600,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_TEXTURE_WRAP_S = 0x2802,
    GL_TEXTURE_WRAP_T = 0x2803,
    GL_REPEAT = 0x2901,
    GL_CLAMP_TO_EDGE = 0x812F,
    GL_BGR = 0x80E0,
    GL_BGRA = 0x80E1,
    GL_RED = 0x1903,
    GL_RGB = 0x1907,
    GL_RGBA = 0x1908,
    GL_UNSIGNED_BYTE = 0x1401,
    GL_FLOAT = 0x1406,
    GL_UNSIGNED_INT = 0x1405,
    GL_UNSIGNED_SHORT = 0x1403,
    GL_COLOR_BUFFER_BIT = 0x4000,
    GL_DEPTH_BUFFER_BIT = 0x100,
    GL_TEXTURE_2D = 0x0DE1,
    GL_ARRAY_BUFFER = 0x8892,
    GL_ELEMENT_ARRAY_BUFFER = 0x8893,
    GL_STREAM_DRAW = 0x88E0,
    GL_STATIC_DRAW = 0x88E4,
    GL_DYNAMIC_DRAW = 0x88E8,
    GL_VERTEX_SHADER = 0x8B31,
    GL_FRAGMENT_SHADER = 0x8B30,
    GL_COMPILE_STATUS = 0x8B81,
    GL_LINK_STATUS = 0x8B82,
    GL_SHADING_LANGUAGE_VERSION = 0x8B8C,
    GL_BLEND_SRC_ALPHA = 0x80CB,
    GL_BLEND_ONE_MINUS_SRC_ALPHA = 0x0303,
    GL_ZERO = 0,
    GL_ONE = 1,
    GL_SRC_ALPHA = 0x0302,
    GL_TEXTURE0 = 0x84C0,
    GL_BACK = 0x0405,
};

extern void (*Viewport)(GLint x, GLint y, GLsizei width, GLsizei height);
extern void (*ClearColor)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
extern void (*Clear)(GLbitfield mask);
extern void (*Enable)(GLenum cap);
extern void (*Disable)(GLenum cap);
extern void (*BlendFunc)(GLenum sfactor, GLenum dfactor);
extern void (*DepthFunc)(GLenum func);
extern void (*FrontFace)(GLenum mode);
extern void (*CullFace)(GLenum mode);
extern void (*PixelStorei)(GLenum pname, GLint param);
extern const GLubyte* (*GetString)(GLenum name);
extern GLenum (*GetError)();

extern GLuint (*CreateShader)(GLenum type);
extern void (*ShaderSource)(GLuint shader, GLsizei count, const GLchar* const* string,
                            const GLint* length);
extern void (*CompileShader)(GLuint shader);
extern void (*GetShaderiv)(GLuint shader, GLenum pname, GLint* params);
extern void (*GetShaderInfoLog)(GLuint shader, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
extern void (*DeleteShader)(GLuint shader);
extern GLuint (*CreateProgram)();
extern void (*AttachShader)(GLuint program, GLuint shader);
extern void (*LinkProgram)(GLuint program);
extern void (*GetProgramiv)(GLuint program, GLenum pname, GLint* params);
extern void (*GetProgramInfoLog)(GLuint program, GLsizei bufSize, GLsizei* length,
                                 GLchar* infoLog);
extern void (*DeleteProgram)(GLuint program);
extern void (*UseProgram)(GLuint program);
extern GLint (*GetUniformLocation)(GLuint program, const GLchar* name);
extern GLint (*GetAttribLocation)(GLuint program, const GLchar* name);
extern void (*Uniform1i)(GLint location, GLint v0);
extern void (*Uniform1f)(GLint location, GLfloat v0);
extern void (*Uniform2f)(GLint location, GLfloat v0, GLfloat v1);
extern void (*Uniform3f)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
extern void (*Uniform4f)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3);
extern void (*UniformMatrix4fv)(GLint location, GLsizei count, GLboolean transpose,
                                const GLfloat* value);

extern void (*GenVertexArrays)(GLsizei n, GLuint* arrays);
extern void (*BindVertexArray)(GLuint array);
extern void (*DeleteVertexArrays)(GLsizei n, const GLuint* arrays);
extern void (*GenBuffers)(GLsizei n, GLuint* buffers);
extern void (*BindBuffer)(GLenum target, GLuint buffer);
extern void (*DeleteBuffers)(GLsizei n, const GLuint* buffers);
extern void (*BufferData)(GLenum target, GLsizeiptr size, const void* data, GLenum usage);
extern void (*EnableVertexAttribArray)(GLuint index);
extern void (*VertexAttribPointer)(GLuint index, GLint size, GLenum type, GLboolean normalized,
                                   GLsizei stride, const void* pointer);
extern void (*VertexAttribDivisor)(GLuint index, GLuint divisor);

extern void (*GenTextures)(GLsizei n, GLuint* textures);
extern void (*BindTexture)(GLenum target, GLuint texture);
extern void (*DeleteTextures)(GLsizei n, const GLuint* textures);
extern void (*TexImage2D)(GLenum target, GLint level, GLint internalformat, GLsizei width,
                          GLsizei height, GLint border, GLenum format, GLenum type,
                          const void* data);
extern void (*TexParameteri)(GLenum target, GLenum pname, GLint param);
extern void (*ActiveTexture)(GLenum texture);
extern void (*GenerateMipmap)(GLenum target);

extern void (*DrawArrays)(GLenum mode, GLint first, GLsizei count);
extern void (*DrawElements)(GLenum mode, GLsizei count, GLenum type, const void* indices);
extern void (*DrawArraysInstanced)(GLenum mode, GLint first, GLsizei count, GLsizei instancecount);
extern void (*DrawElementsInstanced)(GLenum mode, GLsizei count, GLenum type,
                                     const void* indices, GLsizei instancecount);

}  // namespace dreamsky::gl33
