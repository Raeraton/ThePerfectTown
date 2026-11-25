#version 330 core

in vec3 Position;
in vec2 WorldP;
out vec4 FragColor;

uniform int points_len=0;
uniform vec2 points[100];


vec3 lerp( vec3 a, vec3 b, float l ){
    if(l < 0) l = 0;
    if(l > 1) l = 1;
    return a*(1-l) + b*l;
}

void main()
{

    float lambda = 0;
    for( int i=0;  i<points_len;  i++ ){
        vec2 diff = points[i] - WorldP;
        lambda += max(1-dot(diff, diff) / 10000, 0);
    }

    FragColor = vec4( lerp(vec3(1,1,1), vec3(1,0,0), lambda),  1.0);
}
