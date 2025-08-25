// TC-8: BUFFER_BINDING, glVertexAttribPointer sırasında bağlı VBO id'sini döndürmeli
#define GLFW_INCLUDE_ES2
#include <GLFW/glfw3.h>
#include <stdio.h>

int main(void){
    if(!glfwInit()){ fprintf(stderr,"init fail\n"); return 1; }
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,0);

    GLFWwindow* w = glfwCreateWindow(320,240,"IV-TC8",NULL,NULL);
    if(!w){ fprintf(stderr,"window fail\n"); glfwTerminate(); return 1; }
    glfwMakeContextCurrent(w);

    GLuint vbo=0; glGenBuffers(1,&vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, 128, NULL, GL_STATIC_DRAW);

    GLuint index = 5;
    glVertexAttribPointer(index, 3, GL_FLOAT, GL_FALSE, 12, (const void*)16);

    GLint bb=-1;
    glGetVertexAttribiv(index, GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING, &bb);
    printf("BUFFER_BINDING = %d (beklenen %d)\n", bb, (int)vbo);

    glDeleteBuffers(1,&vbo);
    glfwDestroyWindow(w); glfwTerminate();
    return 0;
}
