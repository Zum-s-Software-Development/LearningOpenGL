#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

#define WINDOW_W 1280
#define WINDOW_H 1080

//no me acuerdo como se llaman, pero aca se declaran los metodos
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);


int main()
{
	float vertices[] = {
		-0.5f, -0.5f, 0.0f,
		0.5f, 0.5f, 0.0f,
		0.0f, 0.5f, 0.0f
	};

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WINDOW_W, WINDOW_H, "Mi primera ventana", NULL, NULL);
    if(window == NULL){
        std::cout << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glViewport(0, 0, WINDOW_W, WINDOW_H);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    //aca empieza lo chido
    while(!glfwWindowShouldClose(window)){ //Render loop. Cada iteración es un frame
        processInput(window);
        //aca van los rendering commands
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f); //Está define un color con el que se borrará  (State-setting function)
        glClear(GL_COLOR_BUFFER_BIT); //Esta usa el color de arriba para borrar             (State-using function)

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height){
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
        glfwSetWindowShouldClose(window, true);
    }
}


