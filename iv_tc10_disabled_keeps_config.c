// TC-10: Dizi disable edilse bile son pointer konfigürasyonu okunur
#define GLFW_INCLUDE_ES2
#include <GLFW/glfw3.h>
#include <stdio.h>

int main(void){
    if(!glfwInit()){ fprintf(stderr,"init fail\n"); return 1; }
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,0);

    GLFWwindow* w = glfwCreateWindow(320,240,"IV-TC10",NULL,NULL);
    if(!w){ fprintf(stderr,"window fail\n"); glfwTerminate(); return 1; }
    glfwMakeContextCurrent(w);

    GLuint vbo=0; glGenBuffers(1,&vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, 128, NULL, GL_STATIC_DRAW);

    GLuint index = 6;
    glVertexAttribPointer(index, 4, GL_FLOAT, GL_FALSE, 16, (const void*)0);
    glDisableVertexAttribArray(index); // dizi kapalı

    GLint sz,ty,norm,st,bb;
    glGetVertexAttribiv(index, GL_VERTEX_ATTRIB_ARRAY_SIZE, &sz);
    glGetVertexAttribiv(index, GL_VERTEX_ATTRIB_ARRAY_TYPE, &ty);
    glGetVertexAttribiv(index, GL_VERTEX_ATTRIB_ARRAY_NORMALIZED, &norm);
    glGetVertexAttribiv(index, GL_VERTEX_ATTRIB_ARRAY_STRIDE, &st);
    glGetVertexAttribiv(index, GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING, &bb);

    printf("SIZE=%d (beklenen 4)\n", sz);
    printf("TYPE=0x%X (beklenen 0x%X=GL_FLOAT)\n", ty, GL_FLOAT);
    printf("NORMALIZED=%d (beklenen 0)\n", norm);
    printf("STRIDE=%d (beklenen 16)\n", st);
    printf("BUFFER_BINDING=%d (beklenen %d)\n", bb, (int)vbo);

    glDeleteBuffers(1,&vbo);
    glfwDestroyWindow(w); glfwTerminate();
    return 0;
}
