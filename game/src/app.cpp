#include <iostream>
#include <vector>
#include <cmath>

#include <render/glad/gl.h>
#include <GLFW/glfw3.h>

#include <render/my/app.hpp>
#include <render/objects/roads.hpp>
#include <background_traffic.hpp>
#include <render/objects/buildings.hpp>


struct {

    bool move_north=false, move_south=false, move_west=false, move_east=false;
    bool zoom_in=false, zoom_out=false;
    
    void update(GLFWwindow* window){
        move_north = glfwGetKey( window, GLFW_KEY_W ) == GLFW_PRESS;
        move_south = glfwGetKey( window, GLFW_KEY_S ) == GLFW_PRESS;
        move_west  = glfwGetKey( window, GLFW_KEY_A ) == GLFW_PRESS;
        move_east  = glfwGetKey( window, GLFW_KEY_D ) == GLFW_PRESS;
        zoom_in    = glfwGetKey( window, GLFW_KEY_Q ) == GLFW_PRESS;
        zoom_out   = glfwGetKey( window, GLFW_KEY_E ) == GLFW_PRESS;
    }

} Inputs;




class GameApp: public App{


    int window_width = 1280;
    int window_height = 720;

    GLFWwindow* window = nullptr;

    game::render::objects::Roads* roads;
    game::render::objects::Roads* walk_roads;
    game::render::objects::Buildings* buildings;

    glm::vec2 middle{3500, 1500};
    float scale = 0.00360729;

    std::vector<glm::vec2> pointsssssssssssss;
    game::npc::World* world;
    game::traffic::backgound::Time_table time_table;
    game::map::Map map;
    game::traffic::backgound::Graph drive_graph;

public:

    GameApp() : App() {

        // Initialize GLFW
        if( ! glfwInit() ){
            throw "glfwInit";
        }


        // Request OpenGL 3.3 Core
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


        // Create window
        window = glfwCreateWindow(
            window_width,
            window_height,
            "My OpenGL App",
            nullptr,
            nullptr
        );

        if (!window)
        {
            glfwTerminate();
            throw "glfwCreateWindow";
        }

        // Make OpenGL context current
        glfwMakeContextCurrent(window);


        // 4. Load OpenGL functions using GLAD
        int version = gladLoadGL(glfwGetProcAddress);

        if (version == 0)
        {
            throw "Failed to initialize GLAD";
        }

        std::cout << "OpenGL version: "
                << glGetString(GL_VERSION)
                << '\n';

        // Set viewport
        glViewport(0, 0, window_width, window_height);


        glEnable(GL_DEPTH_TEST);



    }

    void load_content() override {
      
        drive_graph = game::traffic::backgound::Graph::read_from_text_file("lanes.txt");
        roads = new game::render::objects::Roads(drive_graph, "shaders/line.vert","shaders/line.frag");
    
        game::traffic::backgound::Graph wg = game::traffic::backgound::Graph::read_from_text_file("walk.txt");
        walk_roads = new game::render::objects::Roads(wg, "shaders/line.vert","shaders/line.frag");

        map.load_buildings("buildings.txt");
        buildings = new game::render::objects::Buildings{ map, "shaders/basic.vert","shaders/basic.frag" };

        world = new game::npc::World{map};

        for(int i=0;  i<30;  i++) world->update(game::npc::Time_range{1, i%24}, false, map);

    }

    void update( double deltatime )override {

        float speed = deltatime * 0.7 / scale;
        if( Inputs.move_north ) middle.y+=speed;
        if( Inputs.move_south ) middle.y-=speed;
        if( Inputs.move_west  ) middle.x-=speed;
        if( Inputs.move_east  ) middle.x+=speed;
        if( Inputs.zoom_in    ) scale *= 1-deltatime;
        if( Inputs.zoom_out   ) scale /= 1-deltatime;


        static double hour_part = 0;
        static int hour = 30;
        hour_part += pointsssssssssssss.size()==0? deltatime : deltatime / 720;


        game::npc::Time_range time{1, hour};

        if( hour_part >= 1 ){
            hour_part = 0;
            hour = (hour+1);
            time = game::npc::Time_range{1, hour};
            world->update(time, false, map);
        }

        if( hour >= 24 ){
            hour = 0;
            time_table = game::traffic::backgound::Time_table::from_world( game::npc::HETFO_FLAG, *world, drive_graph );
        }

        pointsssssssssssss = {};
        double tn = hour + hour_part;
        time_table.do_all(
            [&](game::traffic::backgound::Edge_idx idx, const std::vector<game::traffic::backgound::Time_table::Time_range> & tr){

                auto end = drive_graph.node( drive_graph.edge(idx).to ).position;

                for( const auto& t : tr ){
                    if( t.start <= tn && tn <= t.end ){
                        auto from = drive_graph.get_edge_from_node(idx).position;


                        // lerping
                        glm::vec2 fromv{from.x, from.y}, tov{end.x, end.y};
                        float lambda = (tn-t.start)/(t.end-t.start);

                        pointsssssssssssss.push_back( fromv*(1-lambda) + tov*(lambda) );

                    }
                }

            }
        );

        std::cout << tn << "\r                                          \r" <<
                    tn << " " << pointsssssssssssss.size() << std::flush;
        


    }

    void display(  ) override {

        // Clear screen
        glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        
        roads->set_lines(pointsssssssssssss);
        walk_roads->set_lines(pointsssssssssssss);

        roads->draw( middle, scale );

        walk_roads->draw(middle, scale);

        buildings->draw( middle, scale );

        // Display rendered frame
        glfwSwapBuffers(window);

        // Process keyboard/mouse/window events
        glfwPollEvents();
        Inputs.update(window);

    }

    void terminate() override {
        glfwDestroyWindow(window);
        glfwTerminate();
    }

    ~GameApp() override {
    }

};


App* main_app_instance = nullptr;
void init_main_app_instance(){
    if( main_app_instance != nullptr ){
        throw "whatafack  main_app_istance already initialised";
    }
    main_app_instance = new GameApp{};
}
App* get_main_app_instance(){
    if( main_app_instance == nullptr ){
        throw "whatafack  main_app_istance isnt initialised";
    }
    return main_app_instance;
}
