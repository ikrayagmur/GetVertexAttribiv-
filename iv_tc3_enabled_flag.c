// TC-3: ENABLED bayrağı enable/disable ile uyumlu okunmalı
#define GLFW_INCLUDE_ES2
#include <GLFW/glfw3.h>
#include <stdio.h>

int main(void){
    if(!glfwInit()){ fprintf(stderr,"init fail\n"); return 1; }
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,0);

    GLFWwindow* w = glfwCreateWindow(320,240,"IV-TC3",NULL,NULL);
    if(!w){ fprintf(stderr,"window fail\n"); glfwTerminate(); return 1; }
    glfwMakeContextCurrent(w);

    GLuint index = 0;
    GLint v=-1;

    glDisableVertexAttribArray(index);
    glGetVertexAttribiv(index, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &v);
    printf("Adim1 ENABLED = %d (beklenen 0)\n", v);

    glEnableVertexAttribArray(index);
    glGetVertexAttribiv(index, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &v);
    printf("Adim2 ENABLED = %d (beklenen 1)\n", v);

    glfwDestroyWindow(w); glfwTerminate();
    return 0;
}
