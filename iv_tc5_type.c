// TC-5: TYPE, glVertexAttribPointer ile verilen type'i döndürmeli
#define GLFW_INCLUDE_ES2
#include <GLFW/glfw3.h>
#include <GLES2/gl2.h>
#include <stdio.h>

int main(void){
    if(!glfwInit()){ fprintf(stderr,"init fail\n"); return 1; }
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,0);

    GLFWwindow* w = glfwCreateWindow(320,240,"IV-TC5",NULL,NULL);
    if(!w){ fprintf(stderr,"window fail\n"); glfwTerminate(); return 1; }
    glfwMakeContextCurrent(w);

    GLuint vbo=0; glGenBuffers(1,&vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, 64, NULL, GL_STATIC_DRAW);

    GLuint index = 2;
    glVertexAttribPointer(index, 2, GL_UNSIGNED_BYTE, GL_TRUE, 2, (const void*)0);

    GLint ty=-1;
    glGetVertexAttribiv(index, GL_VERTEX_ATTRIB_ARRAY_TYPE, &ty);
    printf("TYPE = 0x%X (beklenen 0x%X = GL_UNSIGNED_BYTE)\n", ty, GL_UNSIGNED_BYTE);

    glDeleteBuffers(1,&vbo);
    glfwDestroyWindow(w); glfwTerminate();
    return 0;
}
