// TC-2 (rev2): glGetVertexAttribiv icin kesin GECERSIZ pname (0xFFFFFFFF) denemesi.
// Ardindan karsilastirma icin glGetIntegerv'e de kesin gecersiz pname veriyoruz.
// Boylece hata mekanizmasi calisiyor mu, yoksa sadece glGetVertexAttribiv yolu gevsek mi, anlasilacak.

#define GLFW_INCLUDE_ES2
#include <GLFW/glfw3.h>
#include <GLES2/gl2.h>
#include <stdio.h>

static void drain_errors(void){
    GLenum e;
    while ((e = glGetError()) != GL_NO_ERROR) {
        // hata kuyruğunu boşalt
    }
}

int main(void){
    if(!glfwInit()){ fprintf(stderr,"init fail\n"); return 1; }

    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,0);

    GLFWwindow* w = glfwCreateWindow(320,240,"IV-TC2",NULL,NULL);
    if(!w){ fprintf(stderr,"window fail\n"); glfwTerminate(); return 1; }
    glfwMakeContextCurrent(w);

    const GLubyte* ver = glGetString(GL_VERSION);
    printf("GL_VERSION: %s\n", ver ? (const char*)ver : "(null)");

    // 1) glGetVertexAttribiv + kesin geçersiz pname
    drain_errors();
    GLint vals4[4] = {0,0,0,0};
    GLenum definitely_invalid = (GLenum)0xFFFFFFFF; // her surum icin gecersiz
    glGetVertexAttribiv(0, definitely_invalid, vals4);
    GLenum err1 = glGetError();
    printf("glGetVertexAttribiv INVALID_ENUM testi -> glGetError: 0x%X (beklenen 0x500)\n", err1);

    // 2) Kıyas: glGetIntegerv'e de kesin geçersiz pname ver (hata mekanizmasi calisiyor mu?)
    drain_errors();
    GLint dummy = 0;
    glGetIntegerv((GLenum)0xFFFFFFFF, &dummy);
    GLenum err2 = glGetError();
    printf("glGetIntegerv INVALID_ENUM testi      -> glGetError: 0x%X (beklenen 0x500)\n", err2);

    glfwDestroyWindow(w);
    glfwTerminate();
    return 0;
}
