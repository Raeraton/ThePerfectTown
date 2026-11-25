#include <render/objects/buildings.hpp>

#include <algorithm>
#include <render/my/helper_functions.hpp>
#include <render/my/vertex_magic.hpp>

using namespace game::render::objects;

Buildings::Buildings(game::map::Map& map, const char* vs, const char* fs){

    struct Vertex{
        glm::vec2 pos;
        glm::vec3 color;
    };

    std::vector<Vertex> vertecies;

    for( game::map::Building_idx building_idx=0;  building_idx<map.building_count();  building_idx++ ){
        auto& b = map.building(building_idx);

        std::vector<glm::vec2> points;
        std::transform( b.location.corners.begin(), b.location.corners.end(), std::back_inserter(points), 
                [](const game::map::location::Position& p){
            return glm::vec2{ p.x, p.y };
        } );

        std::vector<Vertex> triangles;
        points = triangulation::triangulate( points );
        std::transform( points.begin(), points.end(), std::back_inserter(triangles),
                [&](const glm::vec2 point){
            return Vertex{ point, map::get_color(b.type) };
        } );

        vertecies.insert( vertecies.end(), triangles.begin(), triangles.end() );
    }

    vertex_count = vertecies.size();

    shader_program = create_shader_program( vs, fs );

    glGenVertexArrays( 1, &vao );
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertecies.size() * sizeof(Vertex),
        vertecies.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

}

void Buildings::draw( glm::vec2 middle, float scale ){

    glUseProgram(shader_program);
    glBindVertexArray(vao);

    set_uniform(
        get_uniform_location(shader_program, "middle"),
        middle
    );
    set_uniform(
        get_uniform_location(shader_program, "scale"),
        scale
    );
    
    glDrawArrays( GL_TRIANGLES, 0, vertex_count );

}