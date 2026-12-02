#include "dreamsky/rhi/gl33/Loader.hpp"

#include "dreamsky/core/Log.hpp"

namespace dreamsky::gl33 {

namespace {

bool g_loaded = false;
const char* g_missing = nullptr;

void ClearColorFn(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
void ClearFn(GLbitfield mask);
void ViewportFn(GLint x, GLint y, GLsizei width, GLsizei height);
void EnableFn(GLenum cap);
void DisableFn(GLenum cap);
void BlendFuncFn(GLenum sfactor, GLenum dfactor);
void DepthFuncFn(GLenum func);
void FrontFaceFn(GLenum mode);
void CullFaceFn(GLenum mode);
void PixelStoreiFn(GLenum pname, GLint param);
const GLubyte* GetStringFn(GLenum name);
GLenum GetErrorFn();
GLuint CreateShaderFn(GLenum type);
void ShaderSourceFn(GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length);
void CompileShaderFn(GLuint shader);
void GetShaderivFn(GLuint shader, GLenum pname, GLint* params);
void GetShaderInfoLogFn(GLuint shader, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
void DeleteShaderFn(GLuint shader);
GLuint CreateProgramFn();
void AttachShaderFn(GLuint program, GLuint shader);
void LinkProgramFn(GLuint program);
void GetProgramivFn(GLuint program, GLenum pname, GLint* params);
void GetProgramInfoLogFn(GLuint program, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
void DeleteProgramFn(GLuint program);
void UseProgramFn(GLuint program);
GLint GetUniformLocationFn(GLuint program, const GLchar* name);
GLint GetAttribLocationFn(GLuint program, const GLchar* name);
void Uniform1iFn(GLint location, GLint v0);
void Uniform1fFn(GLint location, GLfloat v0);
void Uniform2fFn(GLint location, GLfloat v0, GLfloat v1);
void Uniform3fFn(GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
void Uniform4fFn(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3);
void UniformMatrix4fvFn(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
void GenVertexArraysFn(GLsizei n, GLuint* arrays);
void BindVertexArrayFn(GLuint array);
void DeleteVertexArraysFn(GLsizei n, const GLuint* arrays);
void GenBuffersFn(GLsizei n, GLuint* buffers);
void BindBufferFn(GLenum target, GLuint buffer);
void DeleteBuffersFn(GLsizei n, const GLuint* buffers);
void BufferDataFn(GLenum target, GLsizeiptr size, const void* data, GLenum usage);
void EnableVertexAttribArrayFn(GLuint index);
void VertexAttribPointerFn(GLuint index, GLint size, GLenum type, GLboolean normalized,
                           GLsizei stride, const void* pointer);
void VertexAttribDivisorFn(GLuint index, GLuint divisor);
void GenTexturesFn(GLsizei n, GLuint* textures);
void BindTextureFn(GLenum target, GLuint texture);
void DeleteTexturesFn(GLsizei n, const GLuint* textures);
void TexImage2DFn(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height,
                  GLint border, GLenum format, GLenum type, const void* data);
void TexParameteriFn(GLenum target, GLenum pname, GLint param);
void ActiveTextureFn(GLenum texture);
void GenerateMipmapFn(GLenum target);
void DrawArraysFn(GLenum mode, GLint first, GLsizei count);
void DrawElementsFn(GLenum mode, GLsizei count, GLenum type, const void* indices);
void DrawArraysInstancedFn(GLenum mode, GLint first, GLsizei count, GLsizei instancecount);
void DrawElementsInstancedFn(GLenum mode, GLsizei count, GLenum type, const void* indices,
                             GLsizei instancecount);

struct FuncEntry {
    const char* name;
    void** target;
};

const FuncEntry kFunctions[] = {
    {"glViewport", reinterpret_cast<void**>(&Viewport)},
    {"glClearColor", reinterpret_cast<void**>(&ClearColor)},
    {"glClear", reinterpret_cast<void**>(&Clear)},
    {"glEnable", reinterpret_cast<void**>(&Enable)},
    {"glDisable", reinterpret_cast<void**>(&Disable)},
    {"glBlendFunc", reinterpret_cast<void**>(&BlendFunc)},
    {"glDepthFunc", reinterpret_cast<void**>(&DepthFunc)},
    {"glFrontFace", reinterpret_cast<void**>(&FrontFace)},
    {"glCullFace", reinterpret_cast<void**>(&CullFace)},
    {"glPixelStorei", reinterpret_cast<void**>(&PixelStorei)},
    {"glGetString", reinterpret_cast<void**>(&GetString)},
    {"glGetError", reinterpret_cast<void**>(&GetError)},
    {"glCreateShader", reinterpret_cast<void**>(&CreateShader)},
    {"glShaderSource", reinterpret_cast<void**>(&ShaderSource)},
    {"glCompileShader", reinterpret_cast<void**>(&CompileShader)},
    {"glGetShaderiv", reinterpret_cast<void**>(&GetShaderiv)},
    {"glGetShaderInfoLog", reinterpret_cast<void**>(&GetShaderInfoLog)},
    {"glDeleteShader", reinterpret_cast<void**>(&DeleteShader)},
    {"glCreateProgram", reinterpret_cast<void**>(&CreateProgram)},
    {"glAttachShader", reinterpret_cast<void**>(&AttachShader)},
    {"glLinkProgram", reinterpret_cast<void**>(&LinkProgram)},
    {"glGetProgramiv", reinterpret_cast<void**>(&GetProgramiv)},
    {"glGetProgramInfoLog", reinterpret_cast<void**>(&GetProgramInfoLog)},
    {"glDeleteProgram", reinterpret_cast<void**>(&DeleteProgram)},
    {"glUseProgram", reinterpret_cast<void**>(&UseProgram)},
    {"glGetUniformLocation", reinterpret_cast<void**>(&GetUniformLocation)},
    {"glGetAttribLocation", reinterpret_cast<void**>(&GetAttribLocation)},
    {"glUniform1i", reinterpret_cast<void**>(&Uniform1i)},
    {"glUniform1f", reinterpret_cast<void**>(&Uniform1f)},
    {"glUniform2f", reinterpret_cast<void**>(&Uniform2f)},
    {"glUniform3f", reinterpret_cast<void**>(&Uniform3f)},
    {"glUniform4f", reinterpret_cast<void**>(&Uniform4f)},
    {"glUniformMatrix4fv", reinterpret_cast<void**>(&UniformMatrix4fv)},
    {"glGenVertexArrays", reinterpret_cast<void**>(&GenVertexArrays)},
    {"glBindVertexArray", reinterpret_cast<void**>(&BindVertexArray)},
    {"glDeleteVertexArrays", reinterpret_cast<void**>(&DeleteVertexArrays)},
    {"glGenBuffers", reinterpret_cast<void**>(&GenBuffers)},
    {"glBindBuffer", reinterpret_cast<void**>(&BindBuffer)},
    {"glDeleteBuffers", reinterpret_cast<void**>(&DeleteBuffers)},
    {"glBufferData", reinterpret_cast<void**>(&BufferData)},
    {"glEnableVertexAttribArray", reinterpret_cast<void**>(&EnableVertexAttribArray)},
    {"glVertexAttribPointer", reinterpret_cast<void**>(&VertexAttribPointer)},
    {"glVertexAttribDivisor", reinterpret_cast<void**>(&VertexAttribDivisor)},
    {"glGenTextures", reinterpret_cast<void**>(&GenTextures)},
    {"glBindTexture", reinterpret_cast<void**>(&BindTexture)},
    {"glDeleteTextures", reinterpret_cast<void**>(&DeleteTextures)},
    {"glTexImage2D", reinterpret_cast<void**>(&TexImage2D)},
    {"glTexParameteri", reinterpret_cast<void**>(&TexParameteri)},
    {"glActiveTexture", reinterpret_cast<void**>(&ActiveTexture)},
    {"glGenerateMipmap", reinterpret_cast<void**>(&GenerateMipmap)},
    {"glDrawArrays", reinterpret_cast<void**>(&DrawArrays)},
    {"glDrawElements", reinterpret_cast<void**>(&DrawElements)},
    {"glDrawArraysInstanced", reinterpret_cast<void**>(&DrawArraysInstanced)},
    {"glDrawElementsInstanced", reinterpret_cast<void**>(&DrawElementsInstanced)},
};

void ClearColorFn(GLfloat, GLfloat, GLfloat, GLfloat) {}
void ClearFn(GLbitfield) {}
void ViewportFn(GLint, GLint, GLsizei, GLsizei) {}
void EnableFn(GLenum) {}
void DisableFn(GLenum) {}
void BlendFuncFn(GLenum, GLenum) {}
void DepthFuncFn(GLenum) {}
void FrontFaceFn(GLenum) {}
void CullFaceFn(GLenum) {}
void PixelStoreiFn(GLenum, GLint) {}
const GLubyte* GetStringFn(GLenum) { return nullptr; }
GLenum GetErrorFn() { return GL_NO_ERROR; }
GLuint CreateShaderFn(GLenum) { return 0; }
void ShaderSourceFn(GLuint, GLsizei, const GLchar* const*, const GLint*) {}
void CompileShaderFn(GLuint) {}
void GetShaderivFn(GLuint, GLenum, GLint*) {}
void GetShaderInfoLogFn(GLuint, GLsizei, GLsizei*, GLchar*) {}
void DeleteShaderFn(GLuint) {}
GLuint CreateProgramFn() { return 0; }
void AttachShaderFn(GLuint, GLuint) {}
void LinkProgramFn(GLuint) {}
void GetProgramivFn(GLuint, GLenum, GLint*) {}
void GetProgramInfoLogFn(GLuint, GLsizei, GLsizei*, GLchar*) {}
void DeleteProgramFn(GLuint) {}
void UseProgramFn(GLuint) {}
GLint GetUniformLocationFn(GLuint, const GLchar*) { return -1; }
GLint GetAttribLocationFn(GLuint, const GLchar*) { return -1; }
void Uniform1iFn(GLint, GLint) {}
void Uniform1fFn(GLint, GLfloat) {}
void Uniform2fFn(GLint, GLfloat, GLfloat) {}
void Uniform3fFn(GLint, GLfloat, GLfloat, GLfloat) {}
void Uniform4fFn(GLint, GLfloat, GLfloat, GLfloat, GLfloat) {}
void UniformMatrix4fvFn(GLint, GLsizei, GLboolean, const GLfloat*) {}
void GenVertexArraysFn(GLsizei, GLuint*) {}
void BindVertexArrayFn(GLuint) {}
void DeleteVertexArraysFn(GLsizei, const GLuint*) {}
void GenBuffersFn(GLsizei, GLuint*) {}
void BindBufferFn(GLenum, GLuint) {}
void DeleteBuffersFn(GLsizei, const GLuint*) {}
void BufferDataFn(GLenum, GLsizeiptr, const void*, GLenum) {}
void EnableVertexAttribArrayFn(GLuint) {}
void VertexAttribPointerFn(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*) {}
void VertexAttribDivisorFn(GLuint, GLuint) {}
void GenTexturesFn(GLsizei, GLuint*) {}
void BindTextureFn(GLenum, GLuint) {}
void DeleteTexturesFn(GLsizei, const GLuint*) {}
void TexImage2DFn(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*) {}
void TexParameteriFn(GLenum, GLenum, GLint) {}
void ActiveTextureFn(GLenum) {}
void GenerateMipmapFn(GLenum) {}
void DrawArraysFn(GLenum, GLint, GLsizei) {}
void DrawElementsFn(GLenum, GLsizei, GLenum, const void*) {}
void DrawArraysInstancedFn(GLenum, GLint, GLsizei, GLsizei) {}
void DrawElementsInstancedFn(GLenum, GLsizei, GLenum, const void*, GLsizei) {}

}  // namespace

void (*Viewport)(GLint, GLint, GLsizei, GLsizei) = &ViewportFn;
void (*ClearColor)(GLfloat, GLfloat, GLfloat, GLfloat) = &ClearColorFn;
void (*Clear)(GLbitfield) = &ClearFn;
void (*Enable)(GLenum) = &EnableFn;
void (*Disable)(GLenum) = &DisableFn;
void (*BlendFunc)(GLenum, GLenum) = &BlendFuncFn;
void (*DepthFunc)(GLenum) = &DepthFuncFn;
void (*FrontFace)(GLenum) = &FrontFaceFn;
void (*CullFace)(GLenum) = &CullFaceFn;
void (*PixelStorei)(GLenum, GLint) = &PixelStoreiFn;
const GLubyte* (*GetString)(GLenum) = &GetStringFn;
GLenum (*GetError)() = &GetErrorFn;
GLuint (*CreateShader)(GLenum) = &CreateShaderFn;
void (*ShaderSource)(GLuint, GLsizei, const GLchar* const*, const GLint*) = &ShaderSourceFn;
void (*CompileShader)(GLuint) = &CompileShaderFn;
void (*GetShaderiv)(GLuint, GLenum, GLint*) = &GetShaderivFn;
void (*GetShaderInfoLog)(GLuint, GLsizei, GLsizei*, GLchar*) = &GetShaderInfoLogFn;
void (*DeleteShader)(GLuint) = &DeleteShaderFn;
GLuint (*CreateProgram)() = &CreateProgramFn;
void (*AttachShader)(GLuint, GLuint) = &AttachShaderFn;
void (*LinkProgram)(GLuint) = &LinkProgramFn;
void (*GetProgramiv)(GLuint, GLenum, GLint*) = &GetProgramivFn;
void (*GetProgramInfoLog)(GLuint, GLsizei, GLsizei*, GLchar*) = &GetProgramInfoLogFn;
void (*DeleteProgram)(GLuint) = &DeleteProgramFn;
void (*UseProgram)(GLuint) = &UseProgramFn;
GLint (*GetUniformLocation)(GLuint, const GLchar*) = &GetUniformLocationFn;
GLint (*GetAttribLocation)(GLuint, const GLchar*) = &GetAttribLocationFn;
void (*Uniform1i)(GLint, GLint) = &Uniform1iFn;
void (*Uniform1f)(GLint, GLfloat) = &Uniform1fFn;
void (*Uniform2f)(GLint, GLfloat, GLfloat) = &Uniform2fFn;
void (*Uniform3f)(GLint, GLfloat, GLfloat, GLfloat) = &Uniform3fFn;
void (*Uniform4f)(GLint, GLfloat, GLfloat, GLfloat, GLfloat) = &Uniform4fFn;
void (*UniformMatrix4fv)(GLint, GLsizei, GLboolean, const GLfloat*) = &UniformMatrix4fvFn;
void (*GenVertexArrays)(GLsizei, GLuint*) = &GenVertexArraysFn;
void (*BindVertexArray)(GLuint) = &BindVertexArrayFn;
void (*DeleteVertexArrays)(GLsizei, const GLuint*) = &DeleteVertexArraysFn;
void (*GenBuffers)(GLsizei, GLuint*) = &GenBuffersFn;
void (*BindBuffer)(GLenum, GLuint) = &BindBufferFn;
void (*DeleteBuffers)(GLsizei, const GLuint*) = &DeleteBuffersFn;
void (*BufferData)(GLenum, GLsizeiptr, const void*, GLenum) = &BufferDataFn;
void (*EnableVertexAttribArray)(GLuint) = &EnableVertexAttribArrayFn;
void (*VertexAttribPointer)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*) =
    &VertexAttribPointerFn;
void (*VertexAttribDivisor)(GLuint, GLuint) = &VertexAttribDivisorFn;
void (*GenTextures)(GLsizei, GLuint*) = &GenTexturesFn;
void (*BindTexture)(GLenum, GLuint) = &BindTextureFn;
void (*DeleteTextures)(GLsizei, const GLuint*) = &DeleteTexturesFn;
void (*TexImage2D)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*) =
    &TexImage2DFn;
void (*TexParameteri)(GLenum, GLenum, GLint) = &TexParameteriFn;
void (*ActiveTexture)(GLenum) = &ActiveTextureFn;
void (*GenerateMipmap)(GLenum) = &GenerateMipmapFn;
void (*DrawArrays)(GLenum, GLint, GLsizei) = &DrawArraysFn;
void (*DrawElements)(GLenum, GLsizei, GLenum, const void*) = &DrawElementsFn;
void (*DrawArraysInstanced)(GLenum, GLint, GLsizei, GLsizei) = &DrawArraysInstancedFn;
void (*DrawElementsInstanced)(GLenum, GLsizei, GLenum, const void*, GLsizei) =
    &DrawElementsInstancedFn;

bool load(GetProcAddressFn loader, void* user) {
    g_loaded = false;
    g_missing = nullptr;

    for (const FuncEntry& entry : kFunctions) {
        void* address = loader(entry.name, user);
        if (address == nullptr) {
            g_missing = entry.name;
            return false;
        }
        *entry.target = address;
    }

    g_loaded = true;
    return true;
}

bool is_loaded() { return g_loaded; }

const char* missing_function() { return g_missing; }

}  // namespace dreamsky::gl33
