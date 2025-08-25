// TC-9: Geçerli parametrelerle okuma GL_NO_ERROR olmalı; peş peşe okuma aynı değerleri vermeli
#define GLFW_INCLUDE_ES2
#include <GLFW/glfw3.h>
#include <stdio.h>

static void read_iv(GLuint idx, GLint* en, GLint* sz, GLint* ty, GLint* norm, GLint* stride, GLint* buf){
    glGetVertexAttribiv(idx, GL_VERTEX_ATTRIB_ARRAY_ENABLED, en);
    glGetVertexAttribiv(idx, GL_VERTEX_ATTRIB_ARRAY_SIZE, sz);
    glGetVertexAttribiv(idx, GL_VERTEX_ATTRIB_ARRAY_TYPE, ty);
    glGetVertexAttribiv(idx, GL_VERTEX_ATTRIB_ARRAY_NORMALIZED, norm);
    glGetVertexAttribiv(idx, GL_VERTEX_ATTRIB_ARRAY_STRIDE, stride);
    glGetVertexAttribiv(idx, GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING, buf);
}

int main(void){
    if(!glfwInit()){ fprintf(stderr,"init fail\n"); return 1; }
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,0);

    GLFWwindow* w = glfwCreateWindow(320,240,"IV-TC9",NULL,NULL);
    if(!w){ fprintf(stderr,"window fail\n"); glfwTerminate(); return 1; }
    glfwMakeContextCurrent(w);

    GLuint idx=0, vbo=0;
    glGenBuffers(1,&vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, 256, NULL, GL_STATIC_DRAW);
    glVertexAttribPointer(idx, 3, GL_FLOAT, GL_FALSE, 12, (const void*)0);
    glEnableVertexAttribArray(idx);

    GLint en1,sz1,ty1,norm1,st1,bb1;
    read_iv(idx,&en1,&sz1,&ty1,&norm1,&st1,&bb1);
    GLenum e1 = glGetError();

    GLint en2,sz2,ty2,norm2,st2,bb2;
    read_iv(idx,&en2,&sz2,&ty2,&norm2,&st2,&bb2);
    GLenum e2 = glGetError();

    int same = (en1==en2 && sz1==sz2 && ty1==ty2 && norm1==norm2 && st1==st2 && bb1==bb2);
    printf("GL errors: first=0x%X, second=0x%X (beklenen ikisi de 0x0)\n", e1, e2);
    printf("Degerler ayni mi? %s\n", same ? "EVET (PASS)" : "HAYIR (FAIL)");

    glDeleteBuffers(1,&vbo);
    glfwDestroyWindow(w); glfwTerminate();
    return same && e1==0 && e2==0 ? 0 : 1;
}
