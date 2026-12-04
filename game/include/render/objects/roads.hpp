#ifndef ROADS_HPP
#define ROADS_HPP

#include <render/glad/gl.h>
#include <GLFW/glfw3.h>
#include <render/glm/glm.hpp>
#include <render/glm/gtc/matrix_transform.hpp>
#include <render/glm/gtc/type_ptr.hpp>

#include <background_traffic.hpp>
#include <render/my/helper_functions.hpp>


namespace game::render::objects{


class Roads{

    GLuint vao, vbo, shader_program;
    size_t vertex_count;

public:

    Roads( game::traffic::backgound::Graph& graph, const char* vs, const char* fs );

    inline void set_lines( const std::vector<glm::vec2>& ps ){

        glUseProgram(shader_program);


        GLint loc = get_uniform_location(shader_program, "points");
        GLint size_loc = get_uniform_location(shader_program, "points_len");

        int size = ps.size();
        size = (1000<size) ? 1000 : size;

        glUniform1i(size_loc, ps.size());
        glUniform2fv( loc, size, (float*)ps.data() );


    }

    void draw( glm::vec2 middle, float scale );

};


}





#endif
