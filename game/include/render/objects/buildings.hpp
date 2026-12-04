#ifndef BUILDINGS_HPP
#define BUILDINGS_HPP


#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <engine/map.hpp>

namespace game::render::objects{



class Buildings{

    GLuint vao, vbo, shader_program;
    size_t vertex_count;
    glm::vec3 color;

public:

    Buildings(game::map::Map& map, const char* vs, const char* fs);

    void draw( glm::vec2 middle, float scale );

};



}



#endif