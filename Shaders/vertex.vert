#version 330 core // Версия GLSL — 3.30, используем Core Profile

layout(location = 0) in vec3 aPos; // Объявляем входную переменную aPos, которая получает 3 числа через вход с индексом 0
layout(location = 1) in vec2 aTexCoord;
 
uniform float screenHalf;

//out vec3 Color; //На выходе шейдера мы получим vertexColor. С.М далее фрагментный шейдер
out vec2 TexCoord;

void main() {
    gl_Position = vec4(aPos.x * screenHalf, aPos.yz, 1.0); // Задаём позицию вершины: берём координаты X, Y, Z из aPos и создаём vec4, добавляя W = 1.0
    TexCoord = aTexCoord;
}