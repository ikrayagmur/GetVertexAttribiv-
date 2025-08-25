// TC-1: index aralık dışı → GL_INVALID_VALUE
#define GLFW_INCLUDE_ES2
#include <GLFW/glfw3.h>
#include <stdio.h>

int main(void){
    if(!glfwInit()){ fprintf(stderr,"GLFW init fail\n"); return 1; }

    // ES 2.0 bağlamı
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,0);
    GLFWwindow* w = glfwCreateWindow(320,240,"IV-TC1",NULL,NULL);
    if(!w){ fprintf(stderr,"Window fail\n"); glfwTerminate(); return 1; }
    glfwMakeContextCurrent(w);

    GLint N=0; glGetIntegerv(GL_MAX_VERTEX_ATTRIBS,&N);
    printf("GL_MAX_VERTEX_ATTRIBS = %d\n", N);

    GLint v=0;
    // Bilerek geçersiz index
    glGetVertexAttribiv((GLuint)N, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &v);

    GLenum err = glGetError();
    printf("glGetError: 0x%X (beklenen 0x501: GL_INVALID_VALUE)\n", err);

    glfwDestroyWindow(w);
    glfwTerminate();
    return 0;
}
